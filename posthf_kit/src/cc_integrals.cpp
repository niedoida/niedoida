/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_integrals.hpp"

#include <algorithm>
#include <new>
#include <utility>
#include <vector>

#include "core_kit/basis_set.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/schwartz_estimator.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            namespace {
                typedef std::pair<unsigned, unsigned> IndexPair;

                // the largest buffer for the exchange of half-transformed
                // integrals, in doubles
                constexpr std::size_t MAX_EXCHANGE_SIZE = std::size_t(1) << 23;

                std::size_t pair_index(std::size_t p, std::size_t q)
                {
                    return p * (p + 1) / 2 + q;
                }

                // The shell pairs P >= Q whose integrals (PQ|..) each
                // process computes.  The pairs are sorted by the time they
                // take, roughly, and dealt out in turn, there and back.
                std::vector<std::vector<IndexPair>>
                share_shell_pairs(const core::BasisSet& basis_set,
                                  std::size_t no_processes)
                {
                    std::vector<double> weights;
                    for (const core::AtomicBasisSet* abs :
                         basis_set.atomic_basis_sets())
                        for (const core::Shell* shell : abs->valence_shells())
                            weights.push_back(double(shell->real_size()) *
                                              shell->primitive_exps().size());

                    std::vector<IndexPair> pairs;
                    for (unsigned P = 0; P < weights.size(); ++P)
                        for (unsigned Q = 0; Q <= P; ++Q)
                            pairs.emplace_back(P, Q);
                    std::stable_sort(
                        pairs.begin(),
                        pairs.end(),
                        [&](const IndexPair& x, const IndexPair& y) {
                            return weights[x.first] * weights[x.second] >
                                   weights[y.first] * weights[y.second];
                        });

                    std::vector<std::vector<IndexPair>> shares(no_processes);
                    for (std::size_t i = 0; i < pairs.size(); ++i) {
                        const std::size_t r = i % (2 * no_processes);
                        shares[std::min(r, 2 * no_processes - 1 - r)].push_back(
                            pairs[i]);
                    }
                    return shares;
                }

                // The AO pairs p >= q of the shell pairs, in their order.
                std::vector<IndexPair>
                ao_pairs(const core::BasisSetInfo& bsi,
                         const std::vector<IndexPair>& shell_pairs)
                {
                    std::vector<IndexPair> pairs;
                    for (const auto& [P, Q] : shell_pairs) {
                        const unsigned p0 = bsi.m_first_contraction_in_shell[P];
                        const unsigned q0 = bsi.m_first_contraction_in_shell[Q];
                        for (unsigned p = p0; p < p0 + bsi.m_shell_sizes[P];
                             ++p)
                            for (unsigned q = q0; q < q0 + bsi.m_shell_sizes[Q];
                                 ++q)
                                if (q <= p)
                                    pairs.emplace_back(p, q);
                    }
                    return pairs;
                }

                // The pairs of MOs t >= u, occupied ones first, for which
                // process r needs the integrals (..|tu): those with a
                // virtual orbital of its share, and its part of the
                // occupied pairs.
                std::vector<IndexPair>
                mo_pairs(const Shares& virtuals, std::size_t no, std::size_t r)
                {
                    const std::size_t begin = virtuals.begin(r);
                    const std::size_t end = virtuals.end(r);
                    std::vector<IndexPair> pairs;
                    for (std::size_t t = 0; t < no; ++t)
                        for (std::size_t u = 0; u <= t; ++u)
                            if (pair_index(t, u) % virtuals.no_shares() == r)
                                pairs.emplace_back(t, u);
                    for (std::size_t a = 0; a < virtuals.no_items(); ++a) {
                        const bool mine = a >= begin && a < end;
                        if (mine)
                            for (std::size_t i = 0; i < no; ++i)
                                pairs.emplace_back(no + a, i);
                        for (std::size_t c = 0; c <= a; ++c)
                            if (mine || (c >= begin && c < end))
                                pairs.emplace_back(no + a, no + c);
                    }
                    return pairs;
                }

                // Writes Y(v,w) = (vw|ac), a and c virtual, into the rows a
                // of the blocks; concurrent calls for different (a, c)
                // write disjoint elements.
                void scatter_virtual(const Eigen::MatrixXd& Y,
                                     std::size_t a,
                                     std::size_t c,
                                     std::size_t no,
                                     MOIntegrals& ints)
                {
                    const std::size_t nv = ints.virtuals.no_items();
                    const std::size_t row = a - ints.first_virtual;
                    for (std::size_t i = 0; i < no; ++i)
                        for (std::size_t k = 0; k < no; ++k)
                            ints.vvoo(row, i, c, k) = Y(k, i);
                    for (std::size_t k = 0; k < no; ++k)
                        for (std::size_t d = 0; d < nv; ++d)
                            ints.vovv(row, k, d, c) = Y(no + d, k);
                    for (std::size_t t = 0; t < ints.pairs.no_partners(a);
                         ++t) {
                        const std::size_t b = ints.pairs.partner(a, t);
                        const double* y = &Y(no, no + b);
                        double* w =
                            &ints.vvvv(ints.pairs.first_row(a) + t, c, 0);
                        std::copy(y, y + nv, w);
                    }
                }

                // Writes Y(v,w) = (vw|tu), t >= u, into the blocks, for one
                // of the mo_pairs() of this process.
                void scatter(const Eigen::MatrixXd& Y,
                             std::size_t t,
                             std::size_t u,
                             std::size_t no,
                             MOIntegrals& ints)
                {
                    const std::size_t nv = ints.virtuals.no_items();
                    const auto mine = [&](std::size_t a) {
                        return a >= ints.first_virtual && a < ints.end_virtual;
                    };

                    if (t < no) {
                        for (std::size_t k = 0; k < no; ++k)
                            for (std::size_t i = 0; i < no; ++i) {
                                ints.oooo(k, i, t, u) = Y(k, i);
                                ints.oooo(k, i, u, t) = Y(k, i);
                            }
                    } else if (u < no) {
                        const std::size_t a = t - no;
                        for (std::size_t k = 0; k < no; ++k)
                            for (std::size_t i = 0; i < no; ++i)
                                ints.ovoo(u, a, k, i) = Y(k, i);
                        for (std::size_t b = 0; b < nv; ++b)
                            for (std::size_t j = 0; j < no; ++j)
                                ints.vovo(a, u, b, j) = Y(no + b, j);
                    } else {
                        const std::size_t a = t - no;
                        const std::size_t c = u - no;
                        if (mine(a))
                            scatter_virtual(Y, a, c, no, ints);
                        if (a != c && mine(c))
                            scatter_virtual(Y, c, a, no, ints);
                    }
                }
            }

            double integral_transformation_memory(std::size_t n,
                                                  std::size_t no,
                                                  std::size_t nv,
                                                  std::size_t no_processes)
            {
                const double o = no, v = nv, m = o + v;
                const double half = double(n) * (n + 1) / 2 * m * (m + 1) / 2;
                const double distributed =
                    half + o * o * v * v + o * v * v * v + v * v * v * v / 2;
                const double replicated =
                    o * o * o * o + o * o * o * v + o * o * v * v;
                return 8 * (distributed / no_processes + replicated);
            }

            MOIntegrals transform_integrals(
                const boost::mpi::communicator& comm,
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
                const std::size_t no_processes = comm.size();
                const std::size_t rank = comm.rank();

                // the AO pairs pq, by the process that has the (pq|..)
                const std::vector<std::vector<IndexPair>> all_shell_pairs =
                    share_shell_pairs(system->basis_set, no_processes);
                std::vector<std::vector<IndexPair>> all_ao_pairs;
                for (const auto& pairs : all_shell_pairs)
                    all_ao_pairs.push_back(ao_pairs(bsi, pairs));

                const std::vector<IndexPair>& shell_pairs =
                    all_shell_pairs[rank];
                const std::size_t no_ao_pairs = all_ao_pairs[rank].size();

                MOIntegrals ints;
                ints.virtuals = Shares(nv, no_processes);
                ints.first_virtual = ints.virtuals.begin(rank);
                ints.end_virtual = ints.virtuals.end(rank);
                ints.pairs = PairRows(nv, ints.first_virtual, ints.end_virtual);
                // (pq|tu) for the AO pairs pq of this process and t >= u
                // (MOs)
                Tensor H;
                bool enough_memory = true;
                try {
                    const std::size_t nl = ints.virtuals.size(rank);
                    H = Tensor({no_ao_pairs, m * (m + 1) / 2}, UNINITIALIZED);
                    ints.oooo = Tensor({no, no, no, no});
                    ints.ovoo = Tensor({no, nv, no, no});
                    ints.vovo = Tensor({nv, no, nv, no}, UNINITIALIZED);
                    ints.vvoo = Tensor({nl, no, nv, no}, UNINITIALIZED);
                    ints.vovv = Tensor({nl, no, nv, nv}, UNINITIALIZED);
                    ints.vvvv =
                        Tensor({ints.pairs.no_rows(), nv, nv}, UNINITIALIZED);
                } catch (const std::bad_alloc&) {
                    enough_memory = false;
                }
                require_in_all(comm,
                               enough_memory,
                               "coupled cluster: not enough memory for the MO "
                               "integrals");

                // first half: for each AO pair pq, the (pq|rs) over all rs
                // transformed to (pq|tu)
                {
                    std::vector<std::size_t> first_row; // of the shell pairs
                    std::size_t no_rows = 0;
                    for (const auto& [P, Q] : shell_pairs) {
                        first_row.push_back(no_rows);
                        const std::size_t nP = bsi.m_shell_sizes[P];
                        no_rows += P == Q ? nP * (nP + 1) / 2
                                          : nP * bsi.m_shell_sizes[Q];
                    }

                    std::vector<
                        std::unique_ptr<core::TwoElectronIntegralEngine>>
                        engines;
                    for (std::size_t t = 0; t < no_threads(); ++t)
                        engines.push_back(factory.make(system));

                    TaskCounter tasks(shell_pairs.size());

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

                        for (std::size_t i; tasks.take(i);) {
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

                            std::size_t row = first_row[i];
                            for (std::size_t p = 0; p < nP; ++p)
                                for (std::size_t q = 0; q < nQ; ++q) {
                                    if (q0 + q > p0 + p)
                                        continue;
                                    const Eigen::Map<const Eigen::MatrixXd> x(
                                        X.data() + (p * nQ + q) * n * n, n, n);
                                    Z.noalias() = x * C;
                                    Y.noalias() = C.transpose() * Z;
                                    double* h = &H(row++, 0);
                                    for (std::size_t t = 0; t < m; ++t)
                                        h = std::copy(
                                            &Y(0, t), &Y(0, t) + t + 1, h);
                                }
                        }
                    };

                    parallel_workers(engines.size(),
                                     [&](std::size_t t) { work(*engines[t]); });
                }

                // second half: (vw|tu) from the (pq|tu) of each MO pair tu,
                // for the tu each process needs.  The (pq|tu) come from the
                // processes that have the pq, for a batch of the tu at a
                // time.
                std::vector<std::vector<IndexPair>> all_mo_pairs;
                std::size_t max_no_mo_pairs = 0;
                for (std::size_t r = 0; r < no_processes; ++r) {
                    all_mo_pairs.push_back(mo_pairs(ints.virtuals, no, r));
                    max_no_mo_pairs =
                        std::max(max_no_mo_pairs, all_mo_pairs[r].size());
                }
                const std::size_t batch_size = std::max<std::size_t>(
                    64, MAX_EXCHANGE_SIZE / (n * (n + 1) / 2));

                std::vector<double, UninitializedAllocator<double>> send, recv;
                for (std::size_t first = 0; first < max_no_mo_pairs;
                     first += batch_size) {
                    // the MO pairs first, ..., last(r) - 1 of process r
                    const auto last = [&](std::size_t r) {
                        return std::min(all_mo_pairs[r].size(),
                                        first + batch_size);
                    };
                    const auto no_pairs = [&](std::size_t r) {
                        return std::max(last(r), first) - first;
                    };

                    std::vector<int> send_counts, send_offsets;
                    std::vector<int> recv_counts, recv_offsets;
                    std::size_t send_size = 0, recv_size = 0;
                    for (std::size_t r = 0; r < no_processes; ++r) {
                        send_offsets.push_back(int(send_size));
                        send_counts.push_back(int(no_pairs(r) * no_ao_pairs));
                        send_size += no_pairs(r) * no_ao_pairs;
                        recv_offsets.push_back(int(recv_size));
                        recv_counts.push_back(
                            int(no_pairs(rank) * all_ao_pairs[r].size()));
                        recv_size += no_pairs(rank) * all_ao_pairs[r].size();
                    }
                    send.resize(send_size);
                    recv.resize(recv_size);

                    // to each process [tu][pq], for some rows pq of H at a
                    // time
                    const std::size_t block = 64;
                    parallel_tasks(
                        (no_ao_pairs + block - 1) / block,
                        [&](std::size_t task) {
                            const std::size_t begin = task * block;
                            const std::size_t end =
                                std::min(no_ao_pairs, begin + block);
                            for (std::size_t r = 0; r < no_processes; ++r)
                                for (std::size_t x = first; x < last(r); ++x) {
                                    const auto& [t, u] = all_mo_pairs[r][x];
                                    const double* h = &H(0, pair_index(t, u));
                                    double* to = send.data() + send_offsets[r] +
                                                 (x - first) * no_ao_pairs;
                                    for (std::size_t pq = begin; pq < end; ++pq)
                                        to[pq] = h[pq * H.dim(1)];
                                }
                        });

                    if (no_processes == 1)
                        std::swap(send, recv);
                    else
                        MPI_Alltoallv(send.data(),
                                      send_counts.data(),
                                      send_offsets.data(),
                                      MPI_DOUBLE,
                                      recv.data(),
                                      recv_counts.data(),
                                      recv_offsets.data(),
                                      MPI_DOUBLE,
                                      comm);

                    TaskCounter tasks(no_pairs(rank));
                    parallel_workers(no_threads(), [&](std::size_t) {
                        Eigen::MatrixXd G(n, n), Z(n, m), Y(m, m);
                        for (std::size_t x; tasks.take(x);) {
                            for (std::size_t r = 0; r < no_processes; ++r) {
                                const std::vector<IndexPair>& pairs =
                                    all_ao_pairs[r];
                                const double* from = recv.data() +
                                                     recv_offsets[r] +
                                                     x * pairs.size();
                                for (std::size_t pq = 0; pq < pairs.size();
                                     ++pq) {
                                    const auto& [p, q] = pairs[pq];
                                    G(p, q) = G(q, p) = from[pq];
                                }
                            }
                            Z.noalias() = G * C;
                            Y.noalias() = C.transpose() * Z;
                            const auto& [t, u] = all_mo_pairs[rank][first + x];
                            scatter(Y, t, u, no, ints);
                        }
                    });
                }

                sum_over_processes(comm, ints.oooo);
                sum_over_processes(comm, ints.ovoo);
                gather_rows(comm, ints.virtuals, ints.vovo);

                return ints;
            }
        }
    }
}
