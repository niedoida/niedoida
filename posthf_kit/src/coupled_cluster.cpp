/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "posthf_kit/coupled_cluster.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <memory>
#include <stdexcept>
#include <vector>

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/communicator.hpp>

#include "cc_distribution.hpp"
#include "cc_integrals.hpp"
#include "cc_tensor.hpp"
#include "cc_triples.hpp"
#include "io_kit/log.hpp"

namespace niedoida {

    namespace posthf {

        using cc::einsum;
        using cc::gather_rows;
        using cc::Layout;
        using cc::parallel_tasks;
        using cc::permute;
        using cc::permute_add;
        using cc::Range;
        using cc::sum_over_processes;
        using cc::Tensor;
        using cc::UNINITIALIZED;

        namespace {
            // t1[a,i] = t_i^a and t2[a,i,b,j] = t_ij^ab, or a change of them
            struct Amplitudes {
                Tensor t1, t2;

                Amplitudes(const Range& a, const Range& i, const Range& b) :
                    t1({a, i}, UNINITIALIZED), t2({a, i, b, i}, UNINITIALIZED)
                {
                }

                void set_zero()
                {
                    t1.set_zero();
                    t2.set_zero();
                }
                void axpy(double alpha, const Amplitudes& x)
                {
                    t1.axpy(alpha, x.t1);
                    t2.axpy(alpha, x.t2);
                }
                double dot(const Amplitudes& x) const
                {
                    return t1.dot(x.t1) + t2.dot(x.t2);
                }
            };

            // The elements of a tensor whose first index is in a range: a
            // copy of them, unless these are all
            class Rows {
            public:
                Rows(const Tensor& t, const Range& range) :
                    m_all(t.range(0) == range ? &t : nullptr)
                {
                    if (!m_all)
                        m_copy = part(t, range);
                }

                operator const Tensor&() const
                {
                    return m_all ? *m_all : m_copy;
                }

            private:
                const Tensor* m_all;
                Tensor m_copy;
            };

            // Pulay's DIIS on the amplitudes, with the change of the
            // amplitudes in one Jacobi step as the error vector.  Each
            // process keeps its part of the vectors.
            class DIIS {
            public:
                DIIS(const boost::mpi::communicator& comm, std::size_t size) :
                    m_comm(comm), m_size(size)
                {
                }

                // replaces X by the extrapolation
                void extrapolate(Amplitudes& x, const Amplitudes& error)
                {
                    if (m_size < 2)
                        return;
                    if (m_vectors.size() == m_size) {
                        m_vectors.pop_front();
                        m_errors.pop_front();
                        m_products =
                            m_products.bottomRightCorner(m_size - 1, m_size - 1)
                                .eval();
                    }
                    m_vectors.push_back(x);
                    m_errors.push_back(error);

                    // the products of the new error vector with all of them
                    const std::size_t n = m_vectors.size();
                    Tensor products({n});
                    for (std::size_t i = 0; i < n; ++i)
                        products.data()[i] = m_errors[i].dot(error);
                    sum_over_processes(m_comm, products);
                    m_products.conservativeResize(n, n);
                    for (std::size_t i = 0; i < n; ++i)
                        m_products(i, n - 1) = m_products(n - 1, i) =
                            products.data()[i];
                    if (n < 2)
                        return;

                    Eigen::MatrixXd B =
                        Eigen::MatrixXd::Constant(n + 1, n + 1, -1);
                    B(n, n) = 0;
                    B.topLeftCorner(n, n) = m_products;
                    // scale the error block, which may be tiny near convergence
                    const double scale = m_products.diagonal().maxCoeff();
                    if (scale > 0)
                        B.topLeftCorner(n, n) /= scale;
                    Eigen::VectorXd rhs = Eigen::VectorXd::Zero(n + 1);
                    rhs(n) = -1;
                    Eigen::VectorXd c =
                        B.completeOrthogonalDecomposition().solve(rhs);
                    // the solution of nearly dependent equations magnifies
                    // the rounding, which may differ between the processes
                    boost::mpi::broadcast(m_comm, c.data(), int(c.size()), 0);
                    if (!c.allFinite())
                        return;
                    x.set_zero();
                    for (std::size_t i = 0; i < n; ++i)
                        x.axpy(c(i), m_vectors[i]);
                }

            private:
                boost::mpi::communicator m_comm;
                std::size_t m_size;
                std::deque<Amplitudes> m_vectors;
                std::deque<Amplitudes> m_errors;
                Eigen::MatrixXd m_products; // of the error vectors
            };

            // T1[a,i] /= e_i - e_a and T2[a,i,b,j] /= e_i + e_j - e_a - e_b
            void divide_by_energies(Tensor& t1,
                                    Tensor& t2,
                                    const cc::Orbitals& orbitals)
            {
                const std::size_t no_irreps = orbitals.no_irreps();
                const auto occupied = [&](std::size_t g) {
                    return orbitals.e_occupied.data() +
                           orbitals.occupied.offset(g);
                };
                // of the virtual orbitals in the range of index k of T
                const auto virtual_ = [&](const Tensor& t,
                                          std::size_t k,
                                          std::size_t g) {
                    return orbitals.e_virtual.data() +
                           orbitals.virtuals.offset(g) + t.range(k).first(g);
                };

                for (std::size_t g = 0; g < no_irreps; ++g) {
                    const Layout::Block b = t1.layout().block(g, g);
                    const double* e_i = occupied(g);
                    const double* e_a = virtual_(t1, 0, g);
                    double* x = t1.matrix(b.matrix) + b.offset;
                    for (std::size_t a = 0; a < b.dims[0]; ++a)
                        for (std::size_t i = 0; i < b.dims[1]; ++i)
                            x[a * b.strides[0] + i] /= e_i[i] - e_a[a];
                }

                // the rows ai of the matrix of each irrep
                struct Row {
                    std::size_t ga, a, gi, i;
                };
                std::vector<Row> rows;
                for (std::size_t ga = 0; ga < no_irreps; ++ga)
                    for (std::size_t gi = 0; gi < no_irreps; ++gi)
                        for (std::size_t a = 0; a < t2.range(0).size(ga); ++a)
                            for (std::size_t i = 0; i < t2.range(1).size(gi);
                                 ++i)
                                rows.push_back({ga, a, gi, i});
                parallel_tasks(rows.size(), [&](std::size_t r) {
                    const auto& [ga, a, gi, i] = rows[r];
                    const double e_ia =
                        occupied(gi)[i] - virtual_(t2, 0, ga)[a];
                    for (std::size_t gb = 0; gb < no_irreps; ++gb) {
                        const std::size_t gj = ga ^ gi ^ gb;
                        const Layout::Block b =
                            t2.layout().block(ga, gi, gb, gj);
                        const double* e_j = occupied(gj);
                        const double* e_b = virtual_(t2, 2, gb);
                        double* x = t2.matrix(b.matrix) + b.offset +
                                    a * b.strides[0] + i * b.strides[1];
                        for (std::size_t v = 0; v < b.dims[2]; ++v)
                            for (std::size_t j = 0; j < b.dims[3]; ++j)
                                *x++ /= e_ia + e_j[j] - e_b[v];
                    }
                });
            }
        }

        // The amplitudes and what is computed from them are in every
        // process; each process computes the rows of its share of the
        // virtual orbitals of the new amplitudes.  "Its rows" of a tensor
        // below are those with the first index, a, of this share.
        struct RHFCoupledCluster::Impl {
            Options options;
            boost::mpi::communicator comm;
            cc::Orbitals orbitals;

            cc::MOIntegrals ints;
            // [a,i,b,j]: (ib|ja), 2 (ia|jb) - (ib|ja)
            Tensor K_vovo, L_vovo;
            // [k,c,l,i] = 2 (lc|ki) - (kc|li)
            Tensor L_ovoo;
            // its rows of [c,d,k,l] = (kc|ld) and [a,k,j,i] = (ia|jk)
            Tensor vvoo, vooo;

            // [a,i] = t_i^a, [a,i,b,j] = t_ij^ab
            Tensor t1, t2;
            std::unique_ptr<const cc::Triples> triples; // made for (T)
            double e_mp2 = 0, e_ccsd = 0;
            bool converged = false;
            unsigned no_iterations = 0;

            // its rows of a tensor with those of all processes
            Rows my_rows(const Tensor& t) const
            {
                return Rows(t, ints.my_virtuals);
            }

            // Its rows of the amplitudes after a Jacobi step
            struct Workspace;
            void update(Workspace& work, Amplitudes& r) const;
            // Sums over an index d of its (kd|ac) and T [d,i]:
            // Y1[a,k,c,i] = sum_d (kc|ad) t_i^d,
            // Y2[a,k,i,c] = sum_d (kd|ac) t_i^d
            void contract_vovv(const Tensor& t, Tensor& y1, Tensor& y2) const;
            // R[a,i] += sum_kdc (kd|ac) theta[i,k,d,c]
            void add_vovv_theta(const Tensor& theta, Tensor& r) const;
            // X[a,i,b,j] += the terms of the doubles equations with W_abcd
            // and W_klij
            void add_ladders(const Tensor& tau,
                             const Tensor& Woooo,
                             Tensor& x) const;

            double energy() const;
        };

        // What update() keeps from one call to the next: tensors of the size
        // of t2, so as not to allocate them again each time.
        struct RHFCoupledCluster::Impl::Workspace {
            Workspace(const Range& o, const Range& v) :
                tau({v, o, v, o}, UNINITIALIZED),
                tau_vvoo({v, v, o, o}, UNINITIALIZED),
                t2x({v, o, v, o}, UNINITIALIZED),
                u({v, o, v, o}, UNINITIALIZED),
                theta({o, o, v, v}, UNINITIALIZED)
            {
            }

            Tensor tau;      // [a,i,b,j] = t_ij^ab + t_i^a t_j^b
            Tensor tau_vvoo; // the same, [a,b,i,j]
            Tensor t2x;      // [a,i,b,j] = t_ij^ba
            Tensor u;        // 2 t2 - t2x
            Tensor theta;    // [i,k,d,c] = 2 tau_ik^cd - tau_ik^dc
        };

        RHFCoupledCluster::RHFCoupledCluster(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                two_e_ie_factory,
            const Eigen::VectorXd& e,
            const Eigen::MatrixXd& C,
            const Options& options) :
            m_impl(new Impl)
        {
            Impl& d = *m_impl;
            d.options = options;

            const std::size_t n_occ = system->no_electrons(core::SPIN_ALPHA);
            if (system->no_electrons(core::SPIN_BETA) != n_occ)
                throw std::runtime_error(
                    "coupled cluster: closed-shell reference needed");
            const std::size_t n_mo = C.cols();
            if (options.no_frozen >= n_occ)
                throw std::runtime_error(
                    "coupled cluster: no occupied orbitals left to correlate");
            if (n_occ + options.no_deleted >= n_mo)
                throw std::runtime_error(
                    "coupled cluster: no virtual orbitals left to correlate");

            const std::size_t no = n_occ - options.no_frozen;
            const std::size_t nv = n_mo - n_occ - options.no_deleted;

            // The processes put the integrals and amplitudes together from
            // their parts, so their orbitals have to be the same, while the
            // SCF may leave them with different signs or, if degenerate,
            // different combinations.
            Eigen::VectorXd e_active = e.segment(options.no_frozen, no + nv);
            Eigen::MatrixXd C_active = C.middleCols(options.no_frozen, no + nv);
            boost::mpi::broadcast(
                d.comm, e_active.data(), int(e_active.size()), 0);
            boost::mpi::broadcast(
                d.comm, C_active.data(), int(C_active.size()), 0);
            d.orbitals =
                cc::make_orbitals(d.comm, *system, e_active, C_active, no);
            const Range& o = d.orbitals.occupied;
            const Range& v = d.orbitals.virtuals;

            io::Logger& log = io::Log::instance();
            log.write(io::Logger::NORMAL, "no_correlated_occupied", no);
            log.write(io::Logger::NORMAL, "no_correlated_virtual", nv);
            if (const core::SymmetryData* symmetry = d.orbitals.symmetry) {
                log.write(
                    io::Logger::NORMAL, "symmetry", symmetry->group_name());
                io::Log::Section section("correlated orbitals by irrep");
                for (std::size_t g = 0; g < d.orbitals.no_irreps(); ++g) {
                    log.write(io::Logger::NORMAL,
                              "irrep",
                              symmetry->irrep_label(d.orbitals.irreps[g]));
                    log.write(io::Logger::NORMAL, "no_occupied", o.size(g));
                    log.write(io::Logger::NORMAL, "no_virtual", v.size(g));
                }
            }
            log.write(io::Logger::NORMAL,
                      "integral_memory_mb",
                      cc::integral_transformation_memory(
                          *system, d.orbitals, d.comm.size()) /
                          (1024 * 1024));

            {
                io::Log::Section section("integral transformation");
                d.ints = cc::transform_integrals(d.comm,
                                                 system,
                                                 *two_e_ie_factory,
                                                 d.orbitals,
                                                 options.integral_threshold);
            }

            const Tensor& vovo = d.ints.vovo;
            d.K_vovo = permute(vovo, "aibj", "ajbi");
            d.L_vovo = vovo;
            d.L_vovo *= 2;
            d.L_vovo -= d.K_vovo;
            d.L_ovoo = permute(d.ints.ovoo, "lcki", "kcli");
            d.L_ovoo *= 2;
            d.L_ovoo -= d.ints.ovoo;
            d.vvoo = permute(d.my_rows(vovo), "ckdl", "cdkl");
            d.vooo =
                part(permute(d.ints.ovoo, "iajk", "akji"), d.ints.my_virtuals);

            // first-order amplitudes: t1 = 0, t2 = (ia|jb) / D_ijab
            d.t1 = Tensor({v, o});
            d.t2 = vovo;
            divide_by_energies(d.t1, d.t2, d.orbitals);
            d.e_mp2 = d.energy();
            d.e_ccsd = d.e_mp2;
        }

        RHFCoupledCluster::~RHFCoupledCluster() = default;

        double RHFCoupledCluster::Impl::energy() const
        {
            Tensor tau = part(t2, ints.my_virtuals);
            einsum("ai,bj->aibj", 1, my_rows(t1), t1, 1, tau);
            return sum_over_processes(comm, tau.dot(my_rows(L_vovo)));
        }

        // One Jacobi step of the closed-shell CCSD equations (PySCF's
        // rccsd.update_amps for canonical orbitals, f_ov = 0, with the
        // t1 t1 terms folded into tau and W_abcd applied without storing
        // it).
        //
        // The doubles equations are r_ij^ab = (ia|jb) + x_ij^ab + x_ji^ba.
        // This process computes its rows of x[a,i,b,j] = x_ij^ab; where a
        // term needs other integrals than those with a of its share, it
        // takes the term of x_ji^ba instead, which adds up to the same.
        void RHFCoupledCluster::Impl::update(Workspace& work,
                                             Amplitudes& r) const
        {
            const Range& o = orbitals.occupied;
            const Range& v = orbitals.virtuals;
            const Range& mine = ints.my_virtuals;

            const Tensor& VOVO = ints.vovo;
            const Tensor& OVOO = ints.ovoo;
            // its rows of the integrals
            const Rows VOVO_a = my_rows(VOVO);
            const Tensor& VVOO = ints.vvoo; // [a,i,c,k] = (ac|ik)
            const Tensor& VOVV = ints.vovv; // [a,k,d,c] = (kd|ac)

            Tensor& tau = work.tau;
            Tensor& tau_vvoo = work.tau_vvoo;
            Tensor& t2x = work.t2x;
            Tensor& u = work.u;
            Tensor& theta = work.theta;
            permute_add(1, t2, "aibj", tau, "aibj", 0);
            einsum("ai,bj->aibj", 1, t1, t1, 1, tau);
            permute_add(1, tau, "aibj", tau_vvoo, "abij", 0);
            permute_add(1, t2, "aibj", t2x, "biaj", 0);
            permute_add(2, t2, "aibj", u, "aibj", 0);
            u -= t2x;
            permute_add(2, tau_vvoo, "cdik", theta, "ikdc", 0);
            permute_add(-1, tau_vvoo, "dcik", theta, "ikdc");

            const Rows t1_a = my_rows(t1);
            const Rows t2_a = my_rows(t2);
            const Rows tau_a = my_rows(tau);

            // intermediates of occupied orbitals only: sums over a virtual
            // orbital c, a share of it in each process
            Tensor Foo = einsum("ckdl,cidl->ki", my_rows(L_vovo), tau_a);
            sum_over_processes(comm, Foo);
            Tensor Woooo = einsum("cdkl,cdij->klij", vvoo, my_rows(tau_vvoo));
            sum_over_processes(comm, Woooo);
            permute_add(1, ints.oooo, "kilj", Woooo, "klij");
            einsum("lcki,cj->klij", 1, OVOO, t1, 1, Woooo);
            einsum("kclj,ci->klij", 1, OVOO, t1, 1, Woooo);

            // [a,k,c,i] = sum_d (kc|ad) t_i^d, [a,k,i,c] = sum_d (kd|ac) t_i^d
            Tensor V1({mine, o, v, o}, UNINITIALIZED);
            Tensor V2({mine, o, o, v}, UNINITIALIZED);
            contract_vovv(t1, V1, V2);

            // one-particle intermediates, without the diagonal Fock
            // terms, which are on the left-hand side
            const Tensor Fov = einsum("ckdl,dl->ck", L_vovo, t1);
            Tensor Loo = einsum("kcli,cl->ki", L_ovoo, t1);
            Loo += Foo;
            const Tensor Fvv = einsum("akdl,ckdl->ac", tau_a, L_vovo, -1);
            // Lvv[a,c] = Fvv[a,c] + sum_kd [2 (kd|ac) - (kc|ad)] t_k^d
            Tensor Lvv = Fvv;
            for (std::size_t ga = 0; ga < v.no_irreps(); ++ga) {
                const Layout::Block l = Lvv.layout().block(ga, ga);
                double* to = Lvv.matrix(l.matrix) + l.offset;
                for (std::size_t gk = 0; gk < o.no_irreps(); ++gk) {
                    const Layout::Block b1 = V1.layout().block(ga, gk, ga, gk);
                    const Layout::Block b2 = V2.layout().block(ga, gk, gk, ga);
                    const double* y1 = V1.matrix(b1.matrix) + b1.offset;
                    const double* y2 = V2.matrix(b2.matrix) + b2.offset;
                    for (std::size_t a = 0; a < l.dims[0]; ++a)
                        for (std::size_t k = 0; k < o.size(gk); ++k) {
                            const double* y1_ak =
                                y1 + a * b1.strides[0] +
                                k * (b1.strides[1] + b1.strides[3]);
                            const double* y2_ak =
                                y2 + a * b2.strides[0] +
                                k * (b2.strides[1] + b2.strides[2]);
                            for (std::size_t c = 0; c < l.dims[1]; ++c)
                                to[a * l.strides[0] + c] +=
                                    2 * y2_ak[c] - y1_ak[c * b1.strides[2]];
                        }
                }
            }

            // singles
            einsum("ac,ci->ai", 1, Fvv, t1, 0, r.t1);
            einsum("ak,ki->ai", -1, t1_a, Foo, 1, r.t1);
            einsum("aick,ck->ai", 1, my_rows(u), Fov, 1, r.t1);
            {
                const Tensor x = einsum("ck,ci->ki", Fov, t1);
                einsum("ak,ki->ai", 1, t1_a, x, 1, r.t1);
            }
            einsum("aick,ck->ai", 2, VOVO_a, t1, 1, r.t1);
            einsum("aick,ck->ai", -1, VVOO, t1, 1, r.t1);
            add_vovv_theta(theta, r.t1);
            einsum("akcl,kcli->ai", -1, tau_a, L_ovoo, 1, r.t1);

            // doubles
            Tensor x({mine, o, v, o}, UNINITIALIZED);
            {
                // [a,k,j,i]: (kd|ac) tau_ij^cd + (ia|jk) + (kc|ia) t_j^c
                //            + (kj|ac) t_i^c
                Tensor W = einsum("akdc,dcji->akji", VOVV, tau_vvoo);
                W += vooo;
                einsum("aick,cj->akji", 1, VOVO_a, t1, 1, W);
                einsum("ajck,ci->akji", 1, VVOO, t1, 1, W);
                einsum("akji,bk->aibj", -1, W, t1, 0, x);
            }
            permute_add(1, V1, "ajbi", x, "aibj");
            einsum("ac,cibj->aibj", 1, Lvv, t2, 1, x);
            einsum("ki,akbj->aibj", -1, Loo, t2_a, 1, x);
            {
                // W_akic and W_akci of PySCF, as [a,i,c,k]
                Tensor Wakci = VVOO;
                permute_add(1, V2, "akic", Wakci, "aick");
                einsum("al,lcki->aick", -1, t1_a, OVOO, 1, Wakci);

                Tensor Wakic = part(VOVO, mine);
                permute_add(1, V1, "akci", Wakic, "aick");
                einsum("al,kcli->aick", -1, t1_a, OVOO, 1, Wakic);

                {
                    // t_il^da / 2 + t_i^d t_l^a
                    Tensor y = einsum("al,di->aidl", t1_a, t1);
                    permute_add(0.5, t2x, "aidl", y, "aidl");
                    einsum("aidl,dlck->aick", -1, y, K_vovo, 1, Wakci);
                    // t_il^ad - t_il^da / 2 - t_i^d t_l^a
                    permute_add(1, t2, "aidl", y, "aidl", -1);
                    einsum("aidl,dlck->aick", 1, y, VOVO, 1, Wakic);
                }
                einsum("aidl,dlck->aick", -0.5, t2_a, K_vovo, 1, Wakic);

                // W_akic (2 t_kj^cb - t_kj^bc) - W_akci t_kj^cb
                // - W_bkci t_kj^ac in two products instead of four:
                // with y = W_akci t_kj^bc, the last two terms are
                // - W_akci (2 t_kj^cb - t_kj^bc) / 2 - y / 2 and, in
                // x_ji^ba, - y with i and j interchanged
                Wakic.axpy(-0.5, Wakci);
                einsum("aick,ckbj->aibj", 1, Wakic, u, 1, x);
                const Tensor y = einsum("aick,ckbj->aibj", Wakci, t2x);
                x.axpy(-0.5, y);
                permute_add(-1, y, "ajbi", x, "aibj");
            }
            add_ladders(tau_vvoo, Woooo, x);

            permute_add(1, VOVO, "aibj", r.t2, "aibj", 0);
            r.t2 += x;
            cc::add_transposed(comm, ints.shares, x, r.t2);

            divide_by_energies(r.t1, r.t2, orbitals);
        }

        void RHFCoupledCluster::Impl::contract_vovv(const Tensor& t,
                                                    Tensor& y1,
                                                    Tensor& y2) const
        {
            const Tensor& VOVV = ints.vovv;
            const std::size_t no_irreps = VOVV.no_irreps();

            // some rows ak of the matrix of irrep h
            struct Task {
                std::size_t h, begin, end;
            };
            std::vector<Task> tasks;
            const std::size_t max_no_rows = 64;
            for (std::size_t h = 0; h < no_irreps; ++h) {
                const std::size_t no_rows = VOVV.layout().rows(h);
                const std::size_t no_parts =
                    (no_rows + max_no_rows - 1) / max_no_rows;
                for (std::size_t p = 0; p < no_parts; ++p)
                    tasks.push_back({h,
                                     no_rows * p / no_parts,
                                     no_rows * (p + 1) / no_parts});
            }

            parallel_tasks(tasks.size(), [&](std::size_t n) {
                const auto& [h, begin, end] = tasks[n];
                const std::size_t stride = VOVV.layout().cols(h);
                const std::size_t stride1 = y1.layout().cols(h);
                const std::size_t stride2 = y2.layout().cols(h);
                for (std::size_t gd = 0; gd < no_irreps; ++gd) {
                    const std::size_t gc = gd ^ h;
                    const std::size_t nd = VOVV.range(2).size(gd);
                    const std::size_t nc = VOVV.range(3).size(gc);
                    const Layout::Block b = t.layout().block(gd, gd);
                    const std::size_t ni = b.dims[1];
                    if (nc == 0 || ni == 0)
                        continue;
                    const double* t_di = t.matrix(b.matrix) + b.offset;

                    // for each c a product [ak,d] [d,i]
                    const double* cd = VOVV.matrix(h) + begin * stride +
                                       VOVV.layout().first_col(gc, gd);
                    double* ci = y1.matrix(h) + begin * stride1 +
                                 y1.layout().first_col(gc, gd);
                    for (std::size_t c = 0; c < nc; ++c)
                        cc::gemm(false,
                                 false,
                                 end - begin,
                                 ni,
                                 nd,
                                 1,
                                 cd + c * nd,
                                 stride,
                                 t_di,
                                 ni,
                                 0,
                                 ci + c * ni,
                                 stride1,
                                 false);
                    // for each ak a product [i,d] [d,c]
                    const double* dc =
                        VOVV.matrix(h) + VOVV.layout().first_col(gd, gc);
                    double* ic = y2.matrix(h) + y2.layout().first_col(gd, gc);
                    for (std::size_t ak = begin; ak < end; ++ak)
                        cc::gemm(true,
                                 false,
                                 ni,
                                 nc,
                                 nd,
                                 1,
                                 t_di,
                                 ni,
                                 dc + ak * stride,
                                 nc,
                                 0,
                                 ic + ak * stride2,
                                 nc,
                                 false);
                }
            });
        }

        void RHFCoupledCluster::Impl::add_vovv_theta(const Tensor& theta,
                                                     Tensor& r) const
        {
            const Tensor& VOVV = ints.vovv;

            // some of the a of an irrep: as many as there are for a thread,
            // since the products take less time with more rows
            struct Task {
                std::size_t g, begin, end;
            };
            std::vector<Task> tasks;
            const std::size_t max_no_rows =
                VOVV.range(0).total() / cc::no_threads() + 1;
            for (std::size_t g = 0; g < VOVV.no_irreps(); ++g) {
                const std::size_t n = VOVV.range(0).size(g);
                const std::size_t no_parts =
                    (n + max_no_rows - 1) / max_no_rows;
                for (std::size_t p = 0; p < no_parts; ++p)
                    tasks.push_back(
                        {g, n * p / no_parts, n * (p + 1) / no_parts});
            }

            parallel_tasks(tasks.size(), [&](std::size_t n) {
                const auto& [g, begin, end] = tasks[n];
                const Layout::Block b = r.layout().block(g, g);
                const std::size_t ni = b.dims[1];
                for (std::size_t gk = 0; gk < VOVV.no_irreps(); ++gk) {
                    // the rows ak and ik, one k after another
                    const std::size_t h = g ^ gk;
                    const std::size_t nk = VOVV.range(1).size(gk);
                    const std::size_t no_cols = VOVV.layout().cols(h);
                    const double* akdc =
                        VOVV.matrix(h) +
                        VOVV.layout().first_row(g, gk) * no_cols;
                    const double* ikdc =
                        theta.matrix(h) +
                        theta.layout().first_row(g, gk) * no_cols;
                    for (std::size_t k = 0; k < nk; ++k)
                        cc::gemm(false,
                                 true,
                                 end - begin,
                                 ni,
                                 no_cols,
                                 1,
                                 akdc + (begin * nk + k) * no_cols,
                                 nk * no_cols,
                                 ikdc + k * no_cols,
                                 nk * no_cols,
                                 1,
                                 r.matrix(b.matrix) + b.offset +
                                     begin * b.strides[0],
                                 b.strides[0],
                                 false);
                }
            });
        }

        // (ac|bd) tau_ij^cd + W_klij tau_kl^ab.  The rest of W_abcd,
        // - t_k^b (kd|ac) - t_k^a (kc|bd), is applied in update().
        //
        // These terms are symmetric.  They are computed for the pairs ab
        // once, and all of them goes to x_ij^ab, and nothing to x_ji^ba,
        // unless a = b.
        void RHFCoupledCluster::Impl::add_ladders(const Tensor& tau,
                                                  const Tensor& Woooo,
                                                  Tensor& x) const
        {
            const Range& o = orbitals.occupied;
            const Range& mine = ints.my_virtuals;
            const std::size_t no_irreps = o.no_irreps();

            // the pairs of each a of its share
            struct Task {
                std::size_t irrep, first;
            };
            std::vector<Task> tasks;
            for (std::size_t g = 0; g < no_irreps; ++g)
                for (std::size_t a = 0; a < mine.size(g); ++a)
                    tasks.push_back({g, a});

            // [ab,k,l] = tau_kl^ab for the pairs ab
            Tensor tau_pairs({ints.pairs.range(), o, o}, UNINITIALIZED);
            const std::size_t no_a = tasks.size();
            parallel_tasks(no_a, [&](std::size_t a) {
                for (const cc::Pairs::Pair* p = ints.pairs.begin(a);
                     p != ints.pairs.end(a);
                     ++p) {
                    const std::size_t h = p->irrep();
                    const std::size_t n = tau.layout().cols(h);
                    const std::size_t row =
                        tau.layout().first_row(p->irrep_a, p->irrep_b) +
                        p->a * tau.range(1).size(p->irrep_b) + p->b;
                    const double* from = tau.matrix(h) + row * n;
                    std::copy(from, from + n, tau_pairs.matrix(h) + p->row * n);
                }
            });

            // n is a pair ab here
            Tensor y = einsum("ncd,cdij->nij", ints.vvvv, tau);
            einsum("nkl,klij->nij", 1, tau_pairs, Woooo, 1, y);

            parallel_tasks(no_a, [&](std::size_t n) {
                const std::size_t ga = tasks[n].irrep, a = tasks[n].first;
                for (std::size_t gb = 0; gb < no_irreps; ++gb)
                    for (std::size_t gi = 0; gi < no_irreps; ++gi) {
                        const std::size_t h = ga ^ gb, gj = h ^ gi;
                        const std::size_t ni = o.size(gi), nj = o.size(gj);
                        if (ni == 0 || nj == 0)
                            continue;
                        const Layout::Block b =
                            x.layout().block(ga, gi, gb, gj);
                        double* to =
                            x.matrix(b.matrix) + b.offset + a * b.strides[0];
                        const double* from =
                            y.matrix(h) + y.layout().first_col(gi, gj);
                        const std::size_t no_cols = y.layout().cols(h);
                        for (const cc::Pairs::Pair* p = ints.pairs.begin(n);
                             p != ints.pairs.end(n);
                             ++p) {
                            if (p->irrep_b != gb)
                                continue;
                            const double f = p->same() ? 0.5 : 1;
                            const double* y_ij = from + p->row * no_cols;
                            double* x_b = to + p->b * b.strides[2];
                            for (std::size_t i = 0; i < ni; ++i)
                                for (std::size_t j = 0; j < nj; ++j)
                                    x_b[i * b.strides[1] + j] +=
                                        f * y_ij[i * nj + j];
                        }
                    }
            });
        }

        bool RHFCoupledCluster::solve_ccsd()
        {
            Impl& d = *m_impl;
            if (d.triples)
                throw std::logic_error("coupled cluster: the CCSD equations "
                                       "have to be solved before (T)");
            io::Logger& log = io::Log::instance();

            // this process's rows
            const Range& mine = d.ints.my_virtuals;
            const Range& o = d.orbitals.occupied;
            const Range& v = d.orbitals.virtuals;
            Amplitudes x(mine, o, v), error(mine, o, v);

            DIIS diis(d.comm, d.options.diis_size);
            Impl::Workspace work(o, v);

            d.converged = false;
            double E = d.energy();

            io::Log::Section section("ccsd iterations");
            for (d.no_iterations = 0;
                 d.no_iterations < d.options.max_no_iterations;) {
                ++d.no_iterations;
                d.update(work, x);

                permute_add(-1, d.t1, "ai", error.t1, "ai", 0);
                permute_add(-1, d.t2, "aibj", error.t2, "aibj", 0);
                error.axpy(1, x);
                const double dT =
                    std::sqrt(sum_over_processes(d.comm, error.dot(error)));

                diis.extrapolate(x, error);
                gather_rows(d.comm, d.ints.shares, x.t1, d.t1);
                gather_rows(d.comm, d.ints.shares, x.t2, d.t2);

                const double E_new = d.energy();
                const double dE = E_new - E;
                E = E_new;

                log.write(io::Logger::NORMAL, "iteration", d.no_iterations);
                log.write(
                    io::Logger::NORMAL, "correlation_energy", E, "% 20.12f");
                log.write(io::Logger::NORMAL, "energy_change", dE, "% .3e");
                log.write(io::Logger::NORMAL, "amplitude_change", dT, "% .3e");

                d.converged = std::abs(dE) < d.options.energy_threshold &&
                              dT < d.options.amplitude_threshold;
                bool stop = d.converged || !std::isfinite(E);
                // the processes have to stop after the same iteration
                boost::mpi::broadcast(d.comm, d.converged, 0);
                boost::mpi::broadcast(d.comm, stop, 0);
                if (stop)
                    break;
            }
            d.e_ccsd = E;
            return d.converged;
        }

        double RHFCoupledCluster::mp2_energy_correction() const
        {
            return m_impl->e_mp2;
        }

        double RHFCoupledCluster::ccsd_energy_correction() const
        {
            return m_impl->e_ccsd;
        }

        bool RHFCoupledCluster::ccsd_converged() const
        {
            return m_impl->converged;
        }

        unsigned RHFCoupledCluster::no_ccsd_iterations() const
        {
            return m_impl->no_iterations;
        }

        double RHFCoupledCluster::max_t1() const
        {
            return m_impl->t1.max_abs();
        }

        double RHFCoupledCluster::max_t2() const
        {
            return m_impl->t2.max_abs();
        }

        double RHFCoupledCluster::t1_diagnostic() const
        {
            const std::size_t no = m_impl->orbitals.occupied.total();
            return std::sqrt(m_impl->t1.dot(m_impl->t1) / (2.0 * no));
        }

        double RHFCoupledCluster::triples_energy_correction()
        {
            Impl& d = *m_impl;
            if (!d.triples) {
                // only CCSD needs these; the integrals for (T) take their
                // place
                d.ints.vvvv = Tensor();
                d.triples =
                    std::make_unique<cc::Triples>(d.comm, d.orbitals, d.ints);
            }
            return d.triples->energy(d.t1, d.t2);
        }
    }
}
