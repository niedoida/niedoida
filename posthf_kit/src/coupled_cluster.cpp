/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "posthf_kit/coupled_cluster.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <deque>
#include <mutex>
#include <stdexcept>
#include <string>

#include "cc_integrals.hpp"
#include "cc_tensor.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/threadpool.hpp"

namespace niedoida {

    namespace posthf {

        using cc::contract_all;
        using cc::einsum;
        using cc::permute;
        using cc::permute_add;
        using cc::Tensor;

        namespace {
            // y += alpha (x + x^T), x^T[i,j,a,b] = x[j,i,b,a]: the
            // P(ij,ab) symmetrisation of the doubles equations
            void add_symmetrized(double alpha, const Tensor& x, Tensor& y)
            {
                y.axpy(alpha, x);
                permute_add(alpha, x, "jiba", y, "ijab");
            }

            // Pulay's DIIS on the amplitudes, with the change of the
            // amplitudes in one Jacobi step as the error vector
            class DIIS {
            public:
                explicit DIIS(std::size_t size) : m_size(size) {}

                // replaces X by the extrapolation
                void extrapolate(Eigen::VectorXd& x,
                                 const Eigen::VectorXd& error)
                {
                    if (m_size < 2)
                        return;
                    m_vectors.push_back(x);
                    m_errors.push_back(error);
                    if (m_vectors.size() > m_size) {
                        m_vectors.pop_front();
                        m_errors.pop_front();
                    }
                    const std::size_t n = m_vectors.size();
                    if (n < 2)
                        return;

                    Eigen::MatrixXd B =
                        Eigen::MatrixXd::Constant(n + 1, n + 1, -1);
                    B(n, n) = 0;
                    for (std::size_t i = 0; i < n; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            B(i, j) = B(j, i) = m_errors[i].dot(m_errors[j]);
                    // scale the error block, which may be tiny near convergence
                    const double scale =
                        B.topLeftCorner(n, n).diagonal().maxCoeff();
                    if (scale > 0)
                        B.topLeftCorner(n, n) /= scale;
                    Eigen::VectorXd rhs = Eigen::VectorXd::Zero(n + 1);
                    rhs(n) = -1;
                    const Eigen::VectorXd c =
                        B.completeOrthogonalDecomposition().solve(rhs);
                    if (!c.allFinite())
                        return;
                    x.setZero();
                    for (std::size_t i = 0; i < n; ++i)
                        x += c(i) * m_vectors[i];
                }

            private:
                std::size_t m_size;
                std::deque<Eigen::VectorXd> m_vectors;
                std::deque<Eigen::VectorXd> m_errors;
            };
        }

        struct RHFCoupledCluster::Impl {
            Options options;
            std::size_t no = 0, nv = 0;
            Eigen::VectorXd eo, ev;

            cc::MOIntegrals ints;
            // 2 (kc|ld) - (kd|lc), 2 (kd|ac) - (kc|ad), 2 (lc|ki) - (kc|li)
            Tensor L_ovov, L_ovvv, L_ovoo;

            Tensor t1, t2;
            double e_mp2 = 0, e_ccsd = 0;
            bool converged = false;
            unsigned no_iterations = 0;

            double energy(const Tensor& t1, const Tensor& t2) const;
            void update(const Tensor& t1,
                        const Tensor& t2,
                        Tensor& t1_new,
                        Tensor& t2_new) const;
            double triples() const;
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
            d.eo = e.segment(options.no_frozen, d.no);
            d.ev = e.segment(n_occ, d.nv);

            io::Logger& log = io::Log::instance();
            log.write(io::Logger::NORMAL, "no_correlated_occupied", d.no);
            log.write(io::Logger::NORMAL, "no_correlated_virtual", d.nv);
            log.write(io::Logger::NORMAL,
                      "integral_memory_mb",
                      cc::integral_transformation_memory(C.rows(), d.no, d.nv) /
                          (1024 * 1024));

            const Eigen::MatrixXd C_active =
                C.middleCols(options.no_frozen, d.no + d.nv);
            {
                io::Log::Section section("integral transformation");
                try {
                    d.ints =
                        cc::transform_integrals(system,
                                                *two_e_ie_factory,
                                                C_active,
                                                d.no,
                                                options.integral_threshold);
                } catch (const std::bad_alloc&) {
                    throw std::runtime_error(
                        "coupled cluster: not enough memory for the MO "
                        "integrals");
                }
            }

            d.L_ovov = d.ints.ovov;
            d.L_ovov *= 2;
            permute_add(-1, d.ints.ovov, "kdlc", d.L_ovov, "kcld");
            d.L_ovvv = d.ints.ovvv;
            d.L_ovvv *= 2;
            permute_add(-1, d.ints.ovvv, "kcad", d.L_ovvv, "kdac");
            d.L_ovoo = d.ints.ovoo;
            d.L_ovoo *= 2;
            permute_add(-1, d.ints.ovoo, "kcli", d.L_ovoo, "lcki");

            // first-order amplitudes: t1 = 0, t2 = (ia|jb) / D_ijab
            d.t1 = Tensor({d.no, d.nv});
            d.t2 = permute(d.ints.ovov, "iajb", "ijab");
            for (std::size_t i = 0; i < d.no; ++i)
                for (std::size_t j = 0; j < d.no; ++j)
                    for (std::size_t a = 0; a < d.nv; ++a)
                        for (std::size_t b = 0; b < d.nv; ++b)
                            d.t2(i, j, a, b) /=
                                d.eo(i) + d.eo(j) - d.ev(a) - d.ev(b);
            d.e_mp2 = d.energy(d.t1, d.t2);
            d.e_ccsd = d.e_mp2;
        }

        RHFCoupledCluster::~RHFCoupledCluster() = default;

        double RHFCoupledCluster::Impl::energy(const Tensor& t1,
                                               const Tensor& t2) const
        {
            Tensor tau = t2;
            einsum("ia,jb->ijab", 1, t1, t1, 1, tau);
            return contract_all("iajb,ijab", L_ovov, tau);
        }

        // One Jacobi step of the closed-shell CCSD equations (PySCF's
        // rccsd.update_amps for canonical orbitals, f_ov = 0, with the
        // t1 t1 terms folded into tau and W_abcd applied without storing
        // it).
        void RHFCoupledCluster::Impl::update(const Tensor& t1,
                                             const Tensor& t2,
                                             Tensor& t1_new,
                                             Tensor& t2_new) const
        {
            const Tensor& OOOO = ints.oooo;
            const Tensor& OVOO = ints.ovoo;
            const Tensor& OVOV = ints.ovov;
            const Tensor& OOVV = ints.oovv;
            const Tensor& OVVV = ints.ovvv;
            const Tensor& VVVV = ints.vvvv;

            Tensor tau = t2;
            einsum("ia,jb->ijab", 1, t1, t1, 1, tau);

            // one-particle intermediates, without the diagonal Fock
            // terms, which are on the left-hand side
            const Tensor Foo = einsum("kcld,ilcd->ki", L_ovov, tau);
            const Tensor Fvv = einsum("kcld,klad->ac", L_ovov, tau, -1);
            const Tensor Fov = einsum("kcld,ld->kc", L_ovov, t1);
            Tensor Loo = Foo;
            einsum("lcki,lc->ki", 1, L_ovoo, t1, 1, Loo);
            Tensor Lvv = Fvv;
            einsum("kdac,kd->ac", 1, L_ovvv, t1, 1, Lvv);

            // singles
            Tensor r1({no, nv});
            einsum("ac,ic->ia", 1, Fvv, t1, 1, r1);
            einsum("ki,ka->ia", -1, Foo, t1, 1, r1);
            einsum("kc,kica->ia", 2, Fov, t2, 1, r1);
            einsum("kc,ikca->ia", -1, Fov, t2, 1, r1);
            {
                const Tensor x = einsum("kc,ic->ki", Fov, t1);
                einsum("ki,ka->ia", 1, x, t1, 1, r1);
            }
            einsum("kcia,kc->ia", 2, OVOV, t1, 1, r1);
            einsum("kiac,kc->ia", -1, OOVV, t1, 1, r1);
            einsum("kdac,ikcd->ia", 1, L_ovvv, tau, 1, r1);
            einsum("lcki,klac->ia", -1, L_ovoo, tau, 1, r1);

            // doubles
            Tensor r2 = permute(OVOV, "iajb", "ijab");
            {
                Tensor x = einsum("kibc,ka->abic", OOVV, t1, -1);
                permute_add(1, OVVV, "iacb", x, "abic");
                add_symmetrized(1, einsum("abic,jc->ijab", x, t1), r2);
            }
            {
                Tensor x = einsum("kcia,jc->akij", OVOV, t1);
                permute_add(1, OVOO, "iajk", x, "akij");
                add_symmetrized(-1, einsum("akij,kb->ijab", x, t1), r2);
            }
            {
                Tensor W = permute(OOOO, "kilj", "klij");
                einsum("lcki,jc->klij", 1, OVOO, t1, 1, W);
                einsum("kclj,ic->klij", 1, OVOO, t1, 1, W);
                einsum("kcld,ijcd->klij", 1, OVOV, tau, 1, W);
                einsum("klij,klab->ijab", 1, W, tau, 1, r2);
            }
            // W_abcd tau_ijcd with W_abcd = (ac|bd) - t_kb (kd|ac)
            // - t_ka (kc|bd)
            einsum("abcd,ijcd->ijab", 1, VVVV, tau, 1, r2);
            {
                const Tensor Y = einsum("kdac,ijcd->kaij", OVVV, tau);
                add_symmetrized(-1, einsum("kaij,kb->ijab", Y, t1), r2);
            }

            Tensor x({no, no, nv, nv});
            einsum("ac,ijcb->ijab", 1, Lvv, t2, 1, x);
            einsum("ki,kjab->ijab", -1, Loo, t2, 1, x);
            {
                Tensor W = einsum("kcad,id->akic", OVVV, t1);
                einsum("kcli,la->akic", -1, OVOO, t1, 1, W);
                permute_add(1, OVOV, "kcia", W, "akic");
                einsum("ldkc,ilda->akic", -0.5, OVOV, t2, 1, W);
                einsum("lckd,ilad->akic", -0.5, OVOV, t2, 1, W);
                {
                    const Tensor y = einsum("ldkc,id->lkci", OVOV, t1);
                    einsum("lkci,la->akic", -1, y, t1, 1, W);
                }
                einsum("ldkc,ilad->akic", 1, OVOV, t2, 1, W);
                einsum("akic,kjcb->ijab", 2, W, t2, 1, x);
                einsum("akic,kjbc->ijab", -1, W, t2, 1, x);
            }
            {
                Tensor W = einsum("kdac,id->akci", OVVV, t1);
                einsum("lcki,la->akci", -1, OVOO, t1, 1, W);
                permute_add(1, OOVV, "kiac", W, "akci");
                einsum("lckd,ilda->akci", -0.5, OVOV, t2, 1, W);
                {
                    const Tensor y = einsum("lckd,id->lcki", OVOV, t1);
                    einsum("lcki,la->akci", -1, y, t1, 1, W);
                }
                einsum("akci,kjcb->ijab", -1, W, t2, 1, x);
                einsum("bkci,kjac->ijab", -1, W, t2, 1, x);
            }
            add_symmetrized(1, x, r2);

            for (std::size_t i = 0; i < no; ++i)
                for (std::size_t a = 0; a < nv; ++a)
                    r1(i, a) /= eo(i) - ev(a);
            for (std::size_t i = 0; i < no; ++i)
                for (std::size_t j = 0; j < no; ++j)
                    for (std::size_t a = 0; a < nv; ++a)
                        for (std::size_t b = 0; b < nv; ++b)
                            r2(i, j, a, b) /= eo(i) + eo(j) - ev(a) - ev(b);
            t1_new = std::move(r1);
            t2_new = std::move(r2);
        }

        bool RHFCoupledCluster::solve_ccsd()
        {
            Impl& d = *m_impl;
            io::Logger& log = io::Log::instance();

            const std::size_t n1 = d.t1.size(), n2 = d.t2.size();
            DIIS diis(d.options.diis_size);
            Eigen::VectorXd x(n1 + n2), error(n1 + n2);
            Tensor t1_new, t2_new;

            d.converged = false;
            double E = d.energy(d.t1, d.t2);

            io::Log::Section section("ccsd iterations");
            for (d.no_iterations = 0;
                 d.no_iterations < d.options.max_no_iterations;) {
                ++d.no_iterations;
                d.update(d.t1, d.t2, t1_new, t2_new);

                std::copy(t1_new.data(), t1_new.data() + n1, x.data());
                std::copy(t2_new.data(), t2_new.data() + n2, x.data() + n1);
                std::copy(d.t1.data(), d.t1.data() + n1, error.data());
                std::copy(d.t2.data(), d.t2.data() + n2, error.data() + n1);
                error = x - error;
                const double dT = error.norm();

                diis.extrapolate(x, error);
                std::copy(x.data(), x.data() + n1, d.t1.data());
                std::copy(x.data() + n1, x.data() + n1 + n2, d.t2.data());

                const double E_new = d.energy(d.t1, d.t2);
                const double dE = E_new - E;
                E = E_new;

                log.write(io::Logger::NORMAL, "iteration", d.no_iterations);
                log.write(
                    io::Logger::NORMAL, "correlation_energy", E, "% 20.12f");
                log.write(io::Logger::NORMAL, "energy_change", dE, "% .3e");
                log.write(io::Logger::NORMAL, "amplitude_change", dT, "% .3e");

                if (!std::isfinite(E))
                    break;
                if (std::abs(dE) < d.options.energy_threshold &&
                    dT < d.options.amplitude_threshold) {
                    d.converged = true;
                    break;
                }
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

        double RHFCoupledCluster::triples_energy_correction() const
        {
            return m_impl->triples();
        }

        // (T) by the loop over occupied triples i >= j >= k: for each,
        // W_ijk^abc = P [ sum_d (ia|bd) t_kj^cd - sum_m (ia|jm) t_mk^bc ],
        // P the sum over the permutations of the pairs (ia), (jb), (kc),
        // V = W + (jb|kc) t_i^a + (ia|kc) t_j^b + (ia|jb) t_k^c, and
        // E(T) = sum_ijk sum_abc (4 W_abc + W_bca + W_cab)
        //                        (V_abc - V_cba) / (3 D_ijk^abc),
        // the orderings of a triple being the permutations of W_ijk.
        double RHFCoupledCluster::Impl::triples() const
        {
            const std::size_t o = no, v = nv;
            const std::size_t v2 = v * v, v3 = v2 * v;
            const Tensor& OVVV = ints.ovvv;
            const Tensor& OVOO = ints.ovoo;
            const Tensor& OVOV = ints.ovov;

            std::vector<std::array<std::size_t, 3>> triples;
            for (std::size_t i = 0; i < o; ++i)
                for (std::size_t j = 0; j <= i; ++j)
                    for (std::size_t k = 0; k <= j; ++k)
                        triples.push_back({i, j, k});

            std::atomic<std::size_t> next(0);
            std::mutex mutex;
            double E = 0;

            auto work = [&]() {
                std::vector<double> T(v3), W(v3), V(v3);
                double E_local = 0;

                // T[a,b,c] = sum_d (xa|bd) t_zy^cd - sum_m (xa|ym) t_mz^bc
                auto make_T = [&](std::size_t x,
                                  std::size_t y,
                                  std::size_t z,
                                  double* out) {
                    cc::gemm(false,
                             true,
                             v2,
                             v,
                             v,
                             1,
                             OVVV.data() + x * v3,
                             v,
                             t2.data() + (z * o + y) * v2,
                             v,
                             0,
                             out,
                             v,
                             false);
                    cc::gemm(false,
                             false,
                             v,
                             v2,
                             o,
                             -1,
                             OVOO.data() + (x * v * o + y) * o,
                             o * o,
                             t2.data() + z * v2,
                             o * v2,
                             1,
                             out,
                             v2,
                             false);
                };

                for (;;) {
                    const std::size_t n = next++;
                    if (n >= triples.size())
                        break;
                    const std::size_t i = triples[n][0];
                    const std::size_t j = triples[n][1];
                    const std::size_t k = triples[n][2];

                    // W[a,b,c] = T_ijk[a,b,c] + T_ikj[a,c,b] + T_jik[b,a,c]
                    //          + T_jki[b,c,a] + T_kij[c,a,b] + T_kji[c,b,a]
                    make_T(i, j, k, W.data());
                    // W[abc] += T[sigma(abc)]: strides of T along a, b, c
                    auto add =
                        [&](std::size_t sa, std::size_t sb, std::size_t sc) {
                            for (std::size_t a = 0; a < v; ++a)
                                for (std::size_t b = 0; b < v; ++b) {
                                    double* w = &W[(a * v + b) * v];
                                    const double* t = &T[a * sa + b * sb];
                                    for (std::size_t c = 0; c < v; ++c)
                                        w[c] += t[c * sc];
                                }
                        };
                    make_T(i, k, j, T.data());
                    add(v2, 1, v);
                    make_T(j, i, k, T.data());
                    add(v, v2, 1);
                    make_T(j, k, i, T.data());
                    add(1, v2, v);
                    make_T(k, i, j, T.data());
                    add(v, 1, v2);
                    make_T(k, j, i, T.data());
                    add(1, v, v2);

                    for (std::size_t a = 0; a < v; ++a)
                        for (std::size_t b = 0; b < v; ++b)
                            for (std::size_t c = 0; c < v; ++c)
                                V[(a * v + b) * v + c] =
                                    W[(a * v + b) * v + c] +
                                    OVOV(j, b, k, c) * t1(i, a) +
                                    OVOV(i, a, k, c) * t1(j, b) +
                                    OVOV(i, a, j, b) * t1(k, c);

                    // the distinct orderings (x0, x1, x2) = (o[p0], o[p1],
                    // o[p2]) of the triple; W_x[a0,a1,a2] = W[y] with
                    // y[p[s]] = a_s
                    const std::size_t occ[3] = {i, j, k};
                    static const std::size_t perms[6][3] = {{0, 1, 2},
                                                            {0, 2, 1},
                                                            {1, 0, 2},
                                                            {1, 2, 0},
                                                            {2, 0, 1},
                                                            {2, 1, 0}};
                    const std::size_t stride[3] = {v2, v, 1};
                    const double eijk = eo(i) + eo(j) + eo(k);
                    std::vector<std::array<std::size_t, 3>> seen;
                    for (const auto& p : perms) {
                        const std::array<std::size_t, 3> tuple = {
                            occ[p[0]], occ[p[1]], occ[p[2]]};
                        if (std::find(seen.begin(), seen.end(), tuple) !=
                            seen.end())
                            continue;
                        seen.push_back(tuple);
                        const std::size_t s0 = stride[p[0]];
                        const std::size_t s1 = stride[p[1]];
                        const std::size_t s2 = stride[p[2]];
                        double e = 0;
                        for (std::size_t a = 0; a < v; ++a)
                            for (std::size_t b = 0; b < v; ++b)
                                for (std::size_t c = 0; c < v; ++c) {
                                    const double w_abc =
                                        W[a * s0 + b * s1 + c * s2];
                                    const double w_bca =
                                        W[b * s0 + c * s1 + a * s2];
                                    const double w_cab =
                                        W[c * s0 + a * s1 + b * s2];
                                    const double v_abc =
                                        V[a * s0 + b * s1 + c * s2];
                                    const double v_cba =
                                        V[c * s0 + b * s1 + a * s2];
                                    const double D =
                                        eijk - ev(a) - ev(b) - ev(c);
                                    e += (4 * w_abc + w_bca + w_cab) *
                                         (v_abc - v_cba) / D;
                                }
                        E_local += e / 3;
                    }
                }

                std::lock_guard<std::mutex> lock(mutex);
                E += E_local;
            };

            const std::size_t no_threads =
                std::max<std::size_t>(1, misc::GlobalThreadPool::no_threads());
            misc::ThreadPool& pool = misc::GlobalThreadPool::instance();
            for (std::size_t t = 0; t < no_threads; ++t)
                pool.schedule(work);
            pool.wait();
            return E;
        }
    }
}
