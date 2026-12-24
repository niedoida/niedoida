/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "posthf_kit/coupled_cluster.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <new>
#include <stdexcept>
#include <string_view>

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/communicator.hpp>

#include "cc_distribution.hpp"
#include "cc_integrals.hpp"
#include "cc_tensor.hpp"
#include "io_kit/log.hpp"

namespace niedoida {

    namespace posthf {

        using cc::ConstView;
        using cc::einsum;
        using cc::gather_rows;
        using cc::parallel_tasks;
        using cc::permute;
        using cc::permute_add;
        using cc::rows;
        using cc::sum_over_processes;
        using cc::Tensor;
        using cc::UNINITIALIZED;
        using cc::View;

        namespace {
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
                void extrapolate(Tensor& x, const Tensor& error)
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
                std::deque<Tensor> m_vectors;
                std::deque<Tensor> m_errors;
                Eigen::MatrixXd m_products; // of the error vectors
            };

            // W[abc] += T[labels], where the first index of T runs over
            // N < V orbitals only and the others, and those of W, over V
            void add_slices(const double* T,
                            std::size_t n,
                            std::string_view labels,
                            std::size_t v,
                            double* W)
            {
                // the strides in W of the indices of T
                std::size_t s[3];
                for (std::size_t p = 0; p < 3; ++p)
                    s[p] = labels[p] == 'a' ? v * v : labels[p] == 'b' ? v : 1;

                if (s[2] == 1) {
                    for (std::size_t x = 0; x < n; ++x)
                        for (std::size_t y = 0; y < v; ++y) {
                            const double* t = T + (x * v + y) * v;
                            double* w = W + x * s[0] + y * s[1];
                            for (std::size_t z = 0; z < v; ++z)
                                w[z] += t[z];
                        }
                } else if (s[1] == 1) {
                    // in blocks, so that the rows of W stay in the cache
                    const std::size_t B = 16;
                    for (std::size_t x = 0; x < n; ++x)
                        for (std::size_t z0 = 0; z0 < v; z0 += B)
                            for (std::size_t y = 0; y < v; ++y) {
                                const double* t = T + (x * v + y) * v;
                                double* w = W + x * s[0] + y;
                                for (std::size_t z = z0;
                                     z < std::min(v, z0 + B);
                                     ++z)
                                    w[z * s[2]] += t[z];
                            }
                } else {
                    for (std::size_t y = 0; y < v; ++y)
                        for (std::size_t z = 0; z < v; ++z) {
                            const double* t = T + y * v + z;
                            double* w = W + y * s[1] + z * s[2];
                            for (std::size_t x = 0; x < n; ++x)
                                w[x] += t[x * v * v];
                        }
                }
            }
        }

        // The amplitudes and what is computed from them are in every
        // process; each process computes the rows of its share of the
        // virtual orbitals of the new amplitudes.  "Its rows" of a tensor
        // below are those with the first index, a, of this share.
        struct RHFCoupledCluster::Impl {
            Options options;
            boost::mpi::communicator comm;
            std::size_t no = 0, nv = 0;
            Eigen::VectorXd eo, ev;

            cc::MOIntegrals ints;
            // [a,i,b,j]: (ib|ja), 2 (ia|jb) - (ib|ja)
            Tensor K_vovo, L_vovo;
            // [k,c,l,i] = 2 (lc|ki) - (kc|li)
            Tensor L_ovoo;
            // its rows of [c,d,k,l] = (kc|ld) and [a,k,j,i] = (ia|jk)
            Tensor vvoo, vooo;

            // [a,i] = t_i^a, [a,i,b,j] = t_ij^ab
            Tensor t1, t2;
            // [x,a,b,d] = (xa|bd), made for (T)
            Tensor ovvv;
            double e_mp2 = 0, e_ccsd = 0;
            bool converged = false;
            unsigned no_iterations = 0;

            // the number of virtual orbitals of this process
            std::size_t no_rows() const
            {
                return ints.end_virtual - ints.first_virtual;
            }
            // its rows of a tensor with those of all processes
            ConstView my_rows(const Tensor& t) const
            {
                return rows(t, ints.first_virtual, ints.end_virtual);
            }
            View my_rows(Tensor& t) const
            {
                return rows(t, ints.first_virtual, ints.end_virtual);
            }

            // Its rows of the amplitudes after a Jacobi step
            struct Workspace;
            void update(Workspace& work, const View& r1, const View& r2) const;
            // [ab,i,j]: the terms of the doubles equations with W_abcd and
            // W_klij, for its pairs ab
            Tensor ladders(const Tensor& tau, const Tensor& Woooo) const;

            double energy() const;
            void prepare_triples();
            double triples() const;
        };

        // What update() keeps from one call to the next: tensors of the size
        // of t2, so as not to allocate them again each time.
        struct RHFCoupledCluster::Impl::Workspace {
            Workspace(std::size_t no, std::size_t nv) :
                tau({nv, no, nv, no}, UNINITIALIZED),
                tau_vvoo({nv, nv, no, no}, UNINITIALIZED),
                t2x({nv, no, nv, no}, UNINITIALIZED),
                u({nv, no, nv, no}, UNINITIALIZED),
                theta({no, nv, nv, no}, UNINITIALIZED)
            {
            }

            Tensor tau;      // [a,i,b,j] = t_ij^ab + t_i^a t_j^b
            Tensor tau_vvoo; // the same, [a,b,i,j]
            Tensor t2x;      // [a,i,b,j] = t_ij^ba
            Tensor u;        // 2 t2 - t2x
            Tensor theta;    // [k,d,c,i] = 2 tau_ik^cd - tau_ik^dc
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

            d.no = n_occ - options.no_frozen;
            d.nv = n_mo - n_occ - options.no_deleted;

            // The processes put the integrals and amplitudes together from
            // their parts, so their orbitals have to be the same, while the
            // SCF may leave them with different signs or, if degenerate,
            // different combinations.
            Eigen::VectorXd e_active =
                e.segment(options.no_frozen, d.no + d.nv);
            Eigen::MatrixXd C_active =
                C.middleCols(options.no_frozen, d.no + d.nv);
            boost::mpi::broadcast(
                d.comm, e_active.data(), int(e_active.size()), 0);
            boost::mpi::broadcast(
                d.comm, C_active.data(), int(C_active.size()), 0);
            d.eo = e_active.head(d.no);
            d.ev = e_active.tail(d.nv);

            io::Logger& log = io::Log::instance();
            log.write(io::Logger::NORMAL, "no_correlated_occupied", d.no);
            log.write(io::Logger::NORMAL, "no_correlated_virtual", d.nv);
            log.write(io::Logger::NORMAL,
                      "integral_memory_mb",
                      cc::integral_transformation_memory(
                          C.rows(), d.no, d.nv, d.comm.size()) /
                          (1024 * 1024));

            {
                io::Log::Section section("integral transformation");
                d.ints = cc::transform_integrals(d.comm,
                                                 system,
                                                 *two_e_ie_factory,
                                                 C_active,
                                                 d.no,
                                                 options.integral_threshold);
            }

            const Tensor& vovo = d.ints.vovo;
            d.K_vovo = permute(vovo, "aibj", "ajbi");
            d.L_vovo = permute(vovo, "aibj", "aibj");
            d.L_vovo *= 2;
            d.L_vovo -= d.K_vovo;
            d.L_ovoo = permute(d.ints.ovoo, "lcki", "kcli");
            d.L_ovoo *= 2;
            d.L_ovoo -= d.ints.ovoo;
            d.vvoo = permute(d.my_rows(vovo), "ckdl", "cdkl");
            {
                const Tensor vooo = permute(d.ints.ovoo, "iajk", "akji");
                d.vooo = permute(d.my_rows(vooo), "akji", "akji");
            }

            // first-order amplitudes: t1 = 0, t2 = (ia|jb) / D_ijab
            d.t1 = Tensor({d.nv, d.no});
            d.t2 = Tensor({d.nv, d.no, d.nv, d.no}, UNINITIALIZED);
            parallel_tasks(d.nv, [&](std::size_t a) {
                for (std::size_t i = 0; i < d.no; ++i)
                    for (std::size_t b = 0; b < d.nv; ++b)
                        for (std::size_t j = 0; j < d.no; ++j)
                            d.t2(a, i, b, j) =
                                vovo(a, i, b, j) /
                                (d.eo(i) + d.eo(j) - d.ev(a) - d.ev(b));
            });
            d.e_mp2 = d.energy();
            d.e_ccsd = d.e_mp2;
        }

        RHFCoupledCluster::~RHFCoupledCluster() = default;

        double RHFCoupledCluster::Impl::energy() const
        {
            const ConstView L = my_rows(L_vovo);
            Tensor tau = permute(my_rows(t2), "aibj", "aibj");
            einsum("ai,bj->aibj", 1, my_rows(t1), t1, 1, tau);
            return sum_over_processes(comm, cc::dot(L, tau));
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
                                             const View& r1,
                                             const View& r2) const
        {
            const std::size_t nl = no_rows();
            const std::size_t v2 = nv * nv;

            const Tensor& VOVO = ints.vovo;
            const Tensor& OVOO = ints.ovoo;
            // its rows of the integrals
            const ConstView VOVO_a = my_rows(VOVO);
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
            permute_add(2, tau_vvoo, "cdik", theta, "kdci", 0);
            permute_add(-1, tau_vvoo, "dcik", theta, "kdci");

            const ConstView t1_a = my_rows(t1);
            const ConstView t2_a = my_rows(t2);
            const ConstView t2x_a = my_rows(t2x);
            const ConstView tau_a = my_rows(tau);

            // intermediates of occupied orbitals only: sums over a virtual
            // orbital c, a share of it in each process
            Tensor Foo = einsum("ckdl,cidl->ki", my_rows(L_vovo), tau_a);
            sum_over_processes(comm, Foo);
            Tensor Woooo = einsum("cdkl,cdij->klij", vvoo, my_rows(tau_vvoo));
            sum_over_processes(comm, Woooo);
            permute_add(1, ints.oooo, "kilj", Woooo, "klij");
            einsum("lcki,cj->klij", 1, OVOO, t1, 1, Woooo);
            einsum("kclj,ci->klij", 1, OVOO, t1, 1, Woooo);

            // one-particle intermediates, without the diagonal Fock
            // terms, which are on the left-hand side
            const Tensor Fov = einsum("ckdl,dl->ck", L_vovo, t1);
            Tensor Loo = einsum("kcli,cl->ki", L_ovoo, t1);
            Loo += Foo;
            const Tensor Fvv = einsum("akdl,ckdl->ac", tau_a, L_vovo, -1);
            // Lvv[a,c] = Fvv[a,c] + sum_kd [2 (kd|ac) - (kc|ad)] t_k^d
            Tensor Lvv = Fvv;
            const Tensor t1_ov = permute(t1, "dk", "kd");
            parallel_tasks(nl, [&](std::size_t a) {
                double* l = Lvv.data() + a * nv;
                for (std::size_t k = 0; k < no; ++k) {
                    const double* g = VOVV.data() + (a * no + k) * v2;
                    const double* t = t1_ov.data() + k * nv;
                    cc::gemm(false,
                             false,
                             1,
                             nv,
                             nv,
                             2,
                             t,
                             nv,
                             g,
                             nv,
                             1,
                             l,
                             nv,
                             false);
                    cc::gemm(false,
                             false,
                             nv,
                             1,
                             nv,
                             -1,
                             g,
                             nv,
                             t,
                             1,
                             1,
                             l,
                             1,
                             false);
                }
            });

            // singles
            einsum("ac,ci->ai", 1, Fvv, t1, 0, r1);
            einsum("ak,ki->ai", -1, t1_a, Foo, 1, r1);
            einsum("aick,ck->ai", 1, my_rows(u), Fov, 1, r1);
            {
                const Tensor x = einsum("ck,ci->ki", Fov, t1);
                einsum("ak,ki->ai", 1, t1_a, x, 1, r1);
            }
            einsum("aick,ck->ai", 2, VOVO_a, t1, 1, r1);
            einsum("aick,ck->ai", -1, VVOO, t1, 1, r1);
            einsum("akdc,kdci->ai", 1, VOVV, theta, 1, r1);
            einsum("akcl,kcli->ai", -1, tau_a, L_ovoo, 1, r1);

            // doubles
            Tensor x({nl, no, nv, no}, UNINITIALIZED);
            {
                // [a,k,j,i]: (kd|ac) tau_ij^cd + (ia|jk) + (kc|ia) t_j^c
                //            + (kj|ac) t_i^c
                Tensor W = einsum("akdc,dcji->akji", VOVV, tau_vvoo);
                W += vooo;
                einsum("aick,cj->akji", 1, VOVO_a, t1, 1, W);
                einsum("ajck,ci->akji", 1, VVOO, t1, 1, W);
                einsum("akji,bk->aibj", -1, W, t1, 0, x);
            }
            einsum("ajbc,ci->aibj", 1, VOVV, t1, 1, x);
            einsum("ac,cibj->aibj", 1, Lvv, t2, 1, x);
            einsum("ki,akbj->aibj", -1, Loo, t2_a, 1, x);
            {
                // W_akic and W_akci of PySCF, as [a,i,c,k]
                Tensor Wakci = permute(VVOO, "aick", "aick");
                {
                    // (kd|ac) t_i^d
                    Tensor y({nl, no, no, nv}, UNINITIALIZED);
                    parallel_tasks(nl * no, [&](std::size_t ak) {
                        cc::gemm(true,
                                 false,
                                 no,
                                 nv,
                                 nv,
                                 1,
                                 t1.data(),
                                 no,
                                 VOVV.data() + ak * v2,
                                 nv,
                                 0,
                                 y.data() + ak * no * nv,
                                 nv,
                                 false);
                    });
                    permute_add(1, y, "akic", Wakci, "aick");
                }
                einsum("al,lcki->aick", -1, t1_a, OVOO, 1, Wakci);

                Tensor Wakic = permute(VOVO_a, "aick", "aick");
                einsum("akcd,di->aick", 1, VOVV, t1, 1, Wakic);
                einsum("al,kcli->aick", -1, t1_a, OVOO, 1, Wakic);

                {
                    // t_il^da / 2 + t_i^d t_l^a
                    Tensor y = einsum("al,di->aidl", t1_a, t1);
                    permute_add(0.5, t2x_a, "aidl", y, "aidl");
                    einsum("aidl,dlck->aick", -1, y, K_vovo, 1, Wakci);
                    // t_il^ad - t_il^da / 2 - t_i^d t_l^a
                    permute_add(1, t2_a, "aidl", y, "aidl", -1);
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
            {
                // symmetric terms, computed for the pairs ab once: all of
                // them goes to x_ij^ab, and nothing to x_ji^ba, unless a = b
                const Tensor y = ladders(tau_vvoo, Woooo);
                const std::size_t a0 = ints.first_virtual;
                parallel_tasks(nl, [&](std::size_t a) {
                    std::size_t ab = ints.pairs.first_row(a0 + a);
                    for (std::size_t t = 0; t < ints.pairs.no_partners(a0 + a);
                         ++t, ++ab) {
                        const std::size_t b = ints.pairs.partner(a0 + a, t);
                        const double f = t == 0 ? 0.5 : 1;
                        for (std::size_t i = 0; i < no; ++i)
                            for (std::size_t j = 0; j < no; ++j)
                                x(a, i, b, j) += f * y(ab, i, j);
                    }
                });
            }

            permute_add(1, VOVO_a, "aibj", r2, "aibj", 0);
            permute_add(1, x, "aibj", r2, "aibj");
            cc::add_transposed(comm, ints.virtuals, x, r2);

            parallel_tasks(nl, [&](std::size_t a) {
                const double e_a = ev(ints.first_virtual + a);
                double* r = r1.data() + a * no;
                for (std::size_t i = 0; i < no; ++i)
                    r[i] /= eo(i) - e_a;
                r = r2.data() + a * no * nv * no;
                for (std::size_t i = 0; i < no; ++i)
                    for (std::size_t b = 0; b < nv; ++b)
                        for (std::size_t j = 0; j < no; ++j)
                            *r++ /= eo(i) + eo(j) - e_a - ev(b);
            });
        }

        // (ac|bd) tau_ij^cd + W_klij tau_kl^ab.  The rest of W_abcd,
        // - t_k^b (kd|ac) - t_k^a (kc|bd), is applied in update().
        Tensor RHFCoupledCluster::Impl::ladders(const Tensor& tau_vvoo,
                                                const Tensor& Woooo) const
        {
            const std::size_t o2 = no * no;
            Tensor y({ints.pairs.no_rows(), no, no}, UNINITIALIZED);
            // x is ab here
            einsum("xcd,cdij->xij", 1, ints.vvvv, tau_vvoo, 0, y);
            parallel_tasks(no_rows(), [&](std::size_t n) {
                const std::size_t a = ints.first_virtual + n;
                // the b are consecutive, up to the last orbital and then
                // from the first one on
                const std::size_t no_b = ints.pairs.no_partners(a);
                const std::size_t split = std::min(no_b, nv - a);
                const double* tau_a = tau_vvoo.data() + a * nv * o2;
                double* y_a = y.data() + ints.pairs.first_row(a) * o2;
                const auto add =
                    [&](std::size_t b, std::size_t t, std::size_t count) {
                        cc::gemm(false,
                                 false,
                                 count,
                                 o2,
                                 o2,
                                 1,
                                 tau_a + b * o2,
                                 o2,
                                 Woooo.data(),
                                 o2,
                                 1,
                                 y_a + t * o2,
                                 o2,
                                 false);
                    };
                add(a, 0, split);
                add(0, split, no_b - split);
            });
            return y;
        }

        bool RHFCoupledCluster::solve_ccsd()
        {
            Impl& d = *m_impl;
            if (d.ovvv.size() > 0)
                throw std::logic_error("coupled cluster: the CCSD equations "
                                       "have to be solved before (T)");
            io::Logger& log = io::Log::instance();

            // this process's rows of t2 and t1, one after another
            const std::size_t nl = d.no_rows();
            const std::size_t n2 = nl * d.no * d.nv * d.no, n1 = nl * d.no;
            const auto t2_part = [&](Tensor& x) {
                return View({nl, d.no, d.nv, d.no}, x.data());
            };
            const auto t1_part = [&](Tensor& x) {
                return View({nl, d.no}, x.data() + n2);
            };
            Tensor x({n1 + n2}), error({n1 + n2});

            DIIS diis(d.comm, d.options.diis_size);
            Impl::Workspace work(d.no, d.nv);

            d.converged = false;
            double E = d.energy();

            io::Log::Section section("ccsd iterations");
            for (d.no_iterations = 0;
                 d.no_iterations < d.options.max_no_iterations;) {
                ++d.no_iterations;
                d.update(work, t1_part(x), t2_part(x));

                permute_add(
                    -1, d.my_rows(d.t2), "aibj", t2_part(error), "aibj", 0);
                permute_add(-1, d.my_rows(d.t1), "ai", t1_part(error), "ai", 0);
                error += x;
                const double dT =
                    std::sqrt(sum_over_processes(d.comm, error.dot(error)));

                diis.extrapolate(x, error);
                permute_add(1, t2_part(x), "aibj", d.my_rows(d.t2), "aibj", 0);
                permute_add(1, t1_part(x), "ai", d.my_rows(d.t1), "ai", 0);
                gather_rows(d.comm, d.ints.virtuals, d.t2);
                gather_rows(d.comm, d.ints.virtuals, d.t1);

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
            double m = 0;
            for (std::size_t i = 0; i < m_impl->t1.size(); ++i)
                m = std::max(m, std::abs(m_impl->t1.data()[i]));
            return m;
        }

        double RHFCoupledCluster::max_t2() const
        {
            double m = 0;
            for (std::size_t i = 0; i < m_impl->t2.size(); ++i)
                m = std::max(m, std::abs(m_impl->t2.data()[i]));
            return m;
        }

        double RHFCoupledCluster::t1_diagnostic() const
        {
            return std::sqrt(m_impl->t1.dot(m_impl->t1) / (2.0 * m_impl->no));
        }

        double RHFCoupledCluster::triples_energy_correction()
        {
            m_impl->prepare_triples();
            return m_impl->triples();
        }

        // (T) needs the (xa|bd) with the a, b and d of all processes.  They
        // take the place of the parts of vvvv and vovv, which only CCSD needs.
        void RHFCoupledCluster::Impl::prepare_triples()
        {
            if (ovvv.size() > 0)
                return;
            ints.vvvv = Tensor();

            const std::size_t v3 = nv * nv * nv;
            bool enough_memory = true;
            Tensor slice; // [b,a,d] = (xa|bd) for one x
            try {
                ovvv = Tensor({no, nv, nv, nv}, UNINITIALIZED);
                slice = Tensor({nv, nv, nv}, UNINITIALIZED);
            } catch (const std::bad_alloc&) {
                enough_memory = false;
            }
            cc::require_in_all(comm,
                               enough_memory,
                               "coupled cluster: not enough memory for (T)");

            const std::size_t row = nv * nv;
            for (std::size_t x = 0; x < no; ++x) {
                parallel_tasks(no_rows(), [&](std::size_t b) {
                    const double* from = ints.vovv.data() + (b * no + x) * row;
                    std::copy(from,
                              from + row,
                              slice.data() + (ints.first_virtual + b) * row);
                });
                gather_rows(comm, ints.virtuals, slice);
                permute_add(1,
                            slice,
                            "bad",
                            View({nv, nv, nv}, ovvv.data() + x * v3),
                            "abd",
                            0);
            }
            ints.vovv = Tensor();
        }

        // (T) by the loop over occupied triples i >= j >= k: for each,
        // W_ijk^abc = P [ sum_d (ia|bd) t_kj^cd - sum_m (ia|jm) t_mk^bc ],
        // P the sum over the permutations of the pairs (ia), (jb), (kc),
        // V = W + (jb|kc) t_i^a + (ia|kc) t_j^b + (ia|jb) t_k^c, and
        // E(T) = sum_ijk sum_abc (4 W_abc + W_bca + W_cab)
        //                        (V_abc - V_cba) / (3 D_ijk^abc).
        // The other orderings of i, j and k have the permutations of W_ijk
        // and V_ijk, so that for a triple and a set {a, b, c} the sum over
        // all orderings of both is
        //     [6 sum_p W_p V_p + 2 (W+ V+ + W- V-) - 4 (W+ V- + W- V+)] / D,
        // where p are the six permutations of abc and W+ (W-) is the sum of
        // W over the even (odd) ones.
        //
        // The triples are dealt out to the processes and, in each, to the
        // threads.
        double RHFCoupledCluster::Impl::triples() const
        {
            const std::size_t o = no, v = nv;
            const std::size_t v2 = v * v, v3 = v2 * v;
            const Tensor& OVOO = ints.ovoo;
            const Tensor& VOVO = ints.vovo;
            // [i,j,a,b] = t_ij^ab
            const Tensor t_oovv = permute(t2, "aibj", "ijab");

            std::vector<std::array<std::size_t, 3>> triples;
            std::size_t n_all = 0;
            for (std::size_t i = 0; i < o; ++i)
                for (std::size_t j = 0; j <= i; ++j)
                    for (std::size_t k = 0; k <= j; ++k)
                        if (n_all++ % comm.size() == std::size_t(comm.rank()))
                            triples.push_back({i, j, k});

            cc::TaskCounter tasks(triples.size());
            std::vector<double> energies(cc::no_threads(), 0.0);

            // T_xyz is made for a few of its first indices at a time, which
            // stay in the cache until they are added to W
            const std::size_t no_slices =
                std::clamp<std::size_t>((std::size_t(1) << 17) / v2, 4, 16);

            cc::parallel_workers(energies.size(), [&](std::size_t thread) {
                Tensor T({no_slices, v, v}, UNINITIALIZED);
                Tensor W({v, v, v}, UNINITIALIZED);
                Tensor g_jk({v, v}), g_ik({v, v}), g_ij({v, v});
                double E = 0;

                // W[abc] += T_xyz[labels], where
                // T_xyz[a,b,c] = sum_d (xa|bd) t_zy^cd - sum_m (xa|ym) t_mz^bc
                const auto add_T = [&](std::size_t x,
                                       std::size_t y,
                                       std::size_t z,
                                       std::string_view labels) {
                    // the stride in W of the first index of T
                    const std::size_t stride = labels[0] == 'a'   ? v2
                                               : labels[0] == 'b' ? v
                                                                  : 1;
                    for (std::size_t a0 = 0; a0 < v; a0 += no_slices) {
                        const std::size_t na = std::min(no_slices, v - a0);
                        cc::gemm(false,
                                 true,
                                 na * v,
                                 v,
                                 v,
                                 1,
                                 ovvv.data() + x * v3 + a0 * v2,
                                 v,
                                 t_oovv.data() + (z * o + y) * v2,
                                 v,
                                 0,
                                 T.data(),
                                 v,
                                 false);
                        cc::gemm(false,
                                 false,
                                 na,
                                 v2,
                                 o,
                                 -1,
                                 OVOO.data() + ((x * v + a0) * o + y) * o,
                                 o * o,
                                 t_oovv.data() + z * v2,
                                 o * v2,
                                 1,
                                 T.data(),
                                 v2,
                                 false);
                        add_slices(
                            T.data(), na, labels, v, W.data() + a0 * stride);
                    }
                };

                for (std::size_t n; tasks.take(n);) {
                    const std::size_t i = triples[n][0];
                    const std::size_t j = triples[n][1];
                    const std::size_t k = triples[n][2];

                    // W[a,b,c] = T_ijk[a,b,c] + T_ikj[a,c,b] + T_jik[b,a,c]
                    //          + T_jki[b,c,a] + T_kij[c,a,b] + T_kji[c,b,a]
                    std::fill(W.data(), W.data() + v3, 0.0);
                    add_T(i, j, k, "abc");
                    add_T(i, k, j, "acb");
                    add_T(j, i, k, "bac");
                    add_T(j, k, i, "bca");
                    add_T(k, i, j, "cab");
                    add_T(k, j, i, "cba");

                    for (std::size_t a = 0; a < v; ++a)
                        for (std::size_t b = 0; b < v; ++b) {
                            g_jk(a, b) = VOVO(a, j, b, k);
                            g_ik(a, b) = VOVO(a, i, b, k);
                            g_ij(a, b) = VOVO(a, i, b, j);
                        }

                    // the orderings of i, j, k that differ, out of the six
                    // the energy expression adds up
                    const double weight = i == j && j == k   ? 1.0 / 6
                                          : i == j || j == k ? 0.5
                                                             : 1.0;
                    const double e_ijk = eo(i) + eo(j) + eo(k);
                    double e = 0;

                    // a >= b >= c, in blocks that keep the permuted elements
                    // of W in the cache
                    const std::size_t B = 16;
                    const auto add = [&](std::size_t a,
                                         std::size_t b,
                                         std::size_t c) {
                        const std::size_t p[6][3] = {{a, b, c},
                                                     {b, c, a},
                                                     {c, a, b},
                                                     {a, c, b},
                                                     {b, a, c},
                                                     {c, b, a}};
                        double WV = 0, sum_w[2] = {0, 0}, sum_v[2] = {0, 0};
                        for (std::size_t s = 0; s < 6; ++s) {
                            const std::size_t x = p[s][0];
                            const std::size_t y = p[s][1];
                            const std::size_t z = p[s][2];
                            const double w_p = W(x, y, z);
                            const double v_p = w_p + g_jk(y, z) * t1(x, i) +
                                               g_ik(x, z) * t1(y, j) +
                                               g_ij(x, y) * t1(z, k);
                            WV += w_p * v_p;
                            sum_w[s / 3] += w_p;
                            sum_v[s / 3] += v_p;
                        }
                        // the same for the equal ones of the permutations
                        const double f = a == b && b == c   ? 1.0 / 6
                                         : a == b || b == c ? 0.5
                                                            : 1.0;
                        e += f *
                             (6 * WV +
                              2 * (sum_w[0] * sum_v[0] + sum_w[1] * sum_v[1]) -
                              4 * (sum_w[0] * sum_v[1] + sum_w[1] * sum_v[0])) /
                             (e_ijk - ev(a) - ev(b) - ev(c));
                    };
                    for (std::size_t a0 = 0; a0 < v; a0 += B)
                        for (std::size_t b0 = 0; b0 <= a0; b0 += B)
                            for (std::size_t c0 = 0; c0 <= b0; c0 += B)
                                for (std::size_t a = a0;
                                     a < std::min(v, a0 + B);
                                     ++a)
                                    for (std::size_t b = b0;
                                         b < std::min(a + 1, b0 + B);
                                         ++b)
                                        for (std::size_t c = c0;
                                             c < std::min(b + 1, c0 + B);
                                             ++c)
                                            add(a, b, c);
                    E += weight * e;
                }
                energies[thread] = E;
            });

            double E = 0;
            for (const double x : energies)
                E += x;
            return sum_over_processes(comm, E);
        }
    }
}
