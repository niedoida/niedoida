/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_integrals.hpp"

#include <atomic>
#include <stdexcept>
#include <vector>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "misc_kit/threadpool.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            namespace {
                std::size_t pair_index(std::size_t p, std::size_t q)
                {
                    return p * (p + 1) / 2 + q;
                }

                // Writes Y(v,w) = (vw|tu), t >= u, into the blocks whose
                // ket (the last chemist pair) is {t, u}.  Every element
                // of every block has one such ket, so concurrent calls
                // for different (t, u) write disjoint elements.
                void scatter(const Eigen::MatrixXd& Y,
                             std::size_t t,
                             std::size_t u,
                             std::size_t no,
                             std::size_t nv,
                             MOIntegrals& ints)
                {
                    const bool t_occ = t < no;
                    const bool u_occ = u < no;

                    if (t_occ && u_occ) {
                        for (std::size_t k = 0; k < no; ++k)
                            for (std::size_t i = 0; i < no; ++i) {
                                ints.oooo(k, i, t, u) = Y(k, i);
                                ints.oooo(k, i, u, t) = Y(k, i);
                            }
                        for (std::size_t l = 0; l < no; ++l)
                            for (std::size_t c = 0; c < nv; ++c) {
                                ints.ovoo(l, c, t, u) = Y(l, no + c);
                                ints.ovoo(l, c, u, t) = Y(l, no + c);
                            }
                    } else if (u_occ) {
                        // t virtual, u occupied: (kc|ud)
                        const std::size_t d = t - no;
                        for (std::size_t k = 0; k < no; ++k)
                            for (std::size_t c = 0; c < nv; ++c)
                                ints.ovov(k, c, u, d) = Y(k, no + c);
                    } else {
                        const std::size_t a = t - no;
                        const std::size_t c = u - no;
                        for (std::size_t k = 0; k < no; ++k)
                            for (std::size_t i = 0; i < no; ++i) {
                                ints.oovv(k, i, a, c) = Y(k, i);
                                ints.oovv(k, i, c, a) = Y(k, i);
                            }
                        for (std::size_t k = 0; k < no; ++k)
                            for (std::size_t d = 0; d < nv; ++d) {
                                ints.ovvv(k, d, a, c) = Y(k, no + d);
                                ints.ovvv(k, d, c, a) = Y(k, no + d);
                            }
                        // vvvv[x,a,y,c] = (xy|ac)
                        for (std::size_t x = 0; x < nv; ++x)
                            for (std::size_t y = 0; y < nv; ++y) {
                                ints.vvvv(x, a, y, c) = Y(no + x, no + y);
                                ints.vvvv(x, c, y, a) = Y(no + x, no + y);
                            }
                    }
                }
            }

            double integral_transformation_memory(std::size_t n,
                                                  std::size_t no,
                                                  std::size_t nv)
            {
                const double m = no + nv;
                const double half = double(n) * (n + 1) / 2 * m * (m + 1) / 2;
                const double blocks =
                    double(no) * no * no * no + 2.0 * no * nv * no * no +
                    2.0 * no * no * nv * nv + double(no) * nv * nv * nv +
                    double(nv) * nv * nv * nv;
                return 8 * (half + blocks);
            }

            MOIntegrals transform_integrals(
                std::shared_ptr<const core::System> system,
                const core::TwoElectronIntegralEngineFactory& factory,
                const Eigen::MatrixXd& C,
                std::size_t no,
                double threshold)
            {
                const core::BasisSetInfo bsi(system->basis_set);
                const core::SchwartzEstimator& schwartz =
                    *system->basis_set.schwartz_estimator;
                const std::size_t n = C.rows();
                const std::size_t m = C.cols();
                const std::size_t nv = m - no;
                const std::size_t no_shells = bsi.m_no_shells;
                const std::size_t max_shell_size = bsi.m_max_shell_size;

                // (pq|tu) for p >= q (AOs) and t >= u (MOs)
                Eigen::MatrixXd H(n * (n + 1) / 2, m * (m + 1) / 2);

                std::vector<std::pair<std::size_t, std::size_t>> shell_pairs;
                for (std::size_t P = 0; P < no_shells; ++P)
                    for (std::size_t Q = 0; Q <= P; ++Q)
                        shell_pairs.emplace_back(P, Q);

                // first half: for each AO pair pq, the (pq|rs) over all rs
                // transformed to (pq|tu)
                {
                    const std::size_t no_threads = std::max<std::size_t>(
                        1, misc::GlobalThreadPool::no_threads());
                    std::vector<
                        std::unique_ptr<core::TwoElectronIntegralEngine>>
                        engines;
                    for (std::size_t t = 0; t < no_threads; ++t)
                        engines.push_back(factory.make(system));

                    std::atomic<std::size_t> next(0);

                    auto work = [&](core::TwoElectronIntegralEngine& engine) {
                        const std::size_t no_requests = std::max<std::size_t>(
                            1, engine.preferred_no_requests());
                        std::vector<core::Request> requests;
                        requests.reserve(no_requests);
                        std::vector<double> buffer(
                            no_requests * max_shell_size * max_shell_size *
                            max_shell_size * max_shell_size);
                        std::vector<double> X(max_shell_size * max_shell_size *
                                              n * n);
                        Eigen::MatrixXd Z(n, m), Y(m, m);

                        for (;;) {
                            const std::size_t i = next++;
                            if (i >= shell_pairs.size())
                                return;
                            const std::size_t P = shell_pairs[i].first;
                            const std::size_t Q = shell_pairs[i].second;
                            const std::size_t nP = bsi.m_shell_sizes[P];
                            const std::size_t nQ = bsi.m_shell_sizes[Q];
                            const std::size_t p0 =
                                bsi.m_first_contraction_in_shell[P];
                            const std::size_t q0 =
                                bsi.m_first_contraction_in_shell[Q];
                            std::fill(
                                X.begin(), X.begin() + nP * nQ * n * n, 0.0);

                            auto flush = [&]() {
                                if (requests.empty())
                                    return;
                                engine.calc(requests);
                                for (const core::Request& r : requests) {
                                    const std::size_t R = r.shells[2];
                                    const std::size_t S = r.shells[3];
                                    const std::size_t r0 =
                                        bsi.m_first_contraction_in_shell[R];
                                    const std::size_t s0 =
                                        bsi.m_first_contraction_in_shell[S];
                                    const std::size_t nR = bsi.m_shell_sizes[R];
                                    const std::size_t nS = bsi.m_shell_sizes[S];
                                    const double* g = r.results;
                                    for (std::size_t p = 0; p < nP; ++p)
                                        for (std::size_t q = 0; q < nQ; ++q) {
                                            double* x =
                                                X.data() + (p * nQ + q) * n * n;
                                            for (std::size_t r = r0;
                                                 r < r0 + nR;
                                                 ++r)
                                                for (std::size_t s = s0;
                                                     s < s0 + nS;
                                                     ++s) {
                                                    const double v = *g++;
                                                    x[r * n + s] = v;
                                                    x[s * n + r] = v;
                                                }
                                        }
                                }
                                requests.clear();
                            };

                            double* b = buffer.data();
                            for (std::size_t R = 0; R < no_shells; ++R)
                                for (std::size_t S = 0; S <= R; ++S) {
                                    const core::ShellQuartetIndex sqi = {
                                        {unsigned(P),
                                         unsigned(Q),
                                         unsigned(R),
                                         unsigned(S)}};
                                    if (schwartz.max_integral(sqi) < threshold)
                                        continue;
                                    requests.push_back({sqi, false, b});
                                    b += nP * nQ * bsi.m_shell_sizes[R] *
                                         bsi.m_shell_sizes[S];
                                    if (requests.size() == no_requests) {
                                        flush();
                                        b = buffer.data();
                                    }
                                }
                            flush();

                            for (std::size_t p = 0; p < nP; ++p)
                                for (std::size_t q = 0; q < nQ; ++q) {
                                    if (q0 + q > p0 + p)
                                        continue;
                                    const Eigen::Map<const Eigen::MatrixXd> x(
                                        X.data() + (p * nQ + q) * n * n, n, n);
                                    Z.noalias() = x * C;
                                    Y.noalias() = C.transpose() * Z;
                                    const std::size_t pq =
                                        pair_index(p0 + p, q0 + q);
                                    for (std::size_t t = 0; t < m; ++t)
                                        for (std::size_t u = 0; u <= t; ++u)
                                            H(pq, pair_index(t, u)) = Y(t, u);
                                }
                        }
                    };

                    misc::ThreadPool& pool = misc::GlobalThreadPool::instance();
                    for (std::size_t t = 0; t < no_threads; ++t) {
                        core::TwoElectronIntegralEngine* engine =
                            engines[t].get();
                        pool.schedule([&work, engine]() { work(*engine); });
                    }
                    pool.wait();
                }

                MOIntegrals ints;
                ints.oooo = Tensor({no, no, no, no});
                ints.ovoo = Tensor({no, nv, no, no});
                ints.ovov = Tensor({no, nv, no, nv});
                ints.oovv = Tensor({no, no, nv, nv});
                ints.ovvv = Tensor({no, nv, nv, nv});
                ints.vvvv = Tensor({nv, nv, nv, nv});

                // second half: (vw|tu) from the (pq|tu) of each MO pair tu
                std::vector<std::pair<std::size_t, std::size_t>> mo_pairs;
                for (std::size_t t = 0; t < m; ++t)
                    for (std::size_t u = 0; u <= t; ++u)
                        mo_pairs.emplace_back(t, u);

                parallel_for(
                    mo_pairs.size(), [&](std::size_t begin, std::size_t end) {
                        Eigen::MatrixXd G(n, n), Z(n, m), Y(m, m);
                        for (std::size_t tu = begin; tu < end; ++tu) {
                            for (std::size_t p = 0; p < n; ++p)
                                for (std::size_t q = 0; q <= p; ++q)
                                    G(p, q) = G(q, p) = H(pair_index(p, q), tu);
                            Z.noalias() = G * C;
                            Y.noalias() = C.transpose() * Z;
                            scatter(Y,
                                    mo_pairs[tu].first,
                                    mo_pairs[tu].second,
                                    no,
                                    nv,
                                    ints);
                        }
                    });

                return ints;
            }
        }
    }
}
