/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Integral-direct MP2 for closed-shell and unrestricted references, by irrep
// of the abelian group the SCF uses.
//
// The occupied orbitals i are treated in passes, as many at a time as the
// memory allows, or if it does not allow one, some of its pairs ij.  In a pass
//
//   (pr|qs) -> (pr|ai)        for the AO pairs pr of a batch
//           -> (sj|ai)        summed over p; s is a symmetry orbital (SO)
//           -> K(a,b) = (ai|bj)   for one pair ij at a time
//
// so that only the integrals (sj|ai) are kept for all of the pass.  Those
// with a product of the irreps of s, j, a and i that is not totally symmetric
// are zero and left out.  Of the shell pairs PR related by symmetry one is
// used, with their number as its weight: its images add the same to each of
// the (sj|ai) that are kept.  Of the pairs ij only those are used that are
// distinct under the whole point group (see levels.hpp).

#include "posthf_kit/canonical_mp2.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <boost/mpi/collectives.hpp>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/integral_cache.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "core_kit/symmetric_shell_pairs.hpp"
#include "half_transformation.hpp"
#include "io_kit/log.hpp"
#include "levels.hpp"
#include "misc_kit/dispatcher.hpp"
#include "mp2_pair_energy.hpp"
#include "orbitals.hpp"
#include "parallel.hpp"

namespace niedoida {
    namespace posthf {

        namespace {
            // the (pr|ai) of a batch in each thread, in doubles, and the
            // largest number of its AO pairs pr
            constexpr std::size_t BATCH_SIZE = std::size_t(1) << 22;
            constexpr std::size_t MAX_BATCH_PAIRS = 1024;

            typedef Eigen::Map<const Eigen::MatrixXd, 0, Eigen::OuterStride<>>
                ConstStridedMap;

            // The pairs of an occupied orbital i with occupied orbitals j of
            // a kind, and the factors of their energies.  The kinds are the
            // spins, or one kind if closed-shell, and the orbitals of a kind
            // are counted irrep by irrep.
            struct OrbitalPairs {
                PairType type;
                std::size_t kind_i, i;
                std::size_t kind_j;
                std::vector<std::size_t> j;
                std::vector<double> weight;
            };

            // PAIRS, all with the energy expression SAME_KIND or, if i and j
            // are of different kinds, OTHER_KIND
            std::vector<OrbitalPairs>
            sort_pairs(const std::vector<OccupiedPair>& pairs,
                       PairType same_kind,
                       PairType other_kind)
            {
                std::vector<OrbitalPairs> x;
                for (const OccupiedPair& p : pairs) {
                    const PairType type =
                        p.kind_i == p.kind_j ? same_kind : other_kind;
                    if (x.empty() || x.back().kind_i != p.kind_i ||
                        x.back().i != p.i || x.back().kind_j != p.kind_j)
                        x.push_back({type, p.kind_i, p.i, p.kind_j, {}, {}});
                    x.back().j.push_back(p.j);
                    x.back().weight.push_back(p.weight);
                }
                return x;
            }

            class DirectMP2 {
            public:
                DirectMP2(std::shared_ptr<const core::System> system,
                          std::shared_ptr<
                              const core::TwoElectronIntegralEngineFactory>
                              engine_factory,
                          const std::vector<Orbitals>& orbitals,
                          std::vector<OrbitalPairs> pairs,
                          std::size_t memory,
                          double threshold,
                          std::size_t cache_size);

                double energy(boost::mpi::communicator& comm);

            private:
                // an AO pair p <= r, and the number of pairs it stands for
                struct AOPair {
                    std::size_t p, r;
                    double weight;
                };

                // The integrals (sj|ai) of a pass: for each irrep of s, in
                // turn s, the pairs ij, and the a of the irrep that goes
                // with those of s, j and i
                struct Integrals {
                    std::vector<double, UninitializedAllocator<double>> data;
                    // for each irrep of s: where the first s begins and the
                    // number of integrals for each s
                    std::vector<std::size_t> first, stride;
                    // for each irrep of s and pair ij, where the a begin
                    std::vector<std::vector<std::size_t>> offset;
                };

                std::size_t irrep(std::size_t kind, std::size_t i) const
                {
                    return m_irreps[kind][i];
                }
                // the number of the integrals (sj|ai) for i of these pairs
                // and j
                std::size_t size(const OrbitalPairs& pairs,
                                 std::size_t j) const;

                double pass_energy(const std::vector<OrbitalPairs>& pairs);
                void half_transform(const std::vector<OrbitalPairs>& pairs);
                void add_batch(const std::vector<OrbitalPairs>& pairs,
                               const KetSpace& space,
                               const std::vector<AOPair>& batch,
                               const double* half);
                double pair_energies(const std::vector<OrbitalPairs>& pairs);

                const std::shared_ptr<const core::System> m_system;
                const std::shared_ptr<
                    const core::TwoElectronIntegralEngineFactory>
                    m_engine_factory;
                const core::BasisSetInfo m_bsi;
                const std::vector<Orbitals>& m_orbitals; // of each kind
                const std::vector<OrbitalPairs> m_pairs;
                const std::size_t m_memory; // for the (sj|ai), in bytes
                const double m_threshold;
                const SymmetryOrbitals m_sos;
                const core::SymmetricShellPairs m_shell_pairs;

                // for each kind: the irreps and the AO coefficients of the
                // occupied orbitals, and the largest coefficients
                std::vector<std::vector<std::size_t>> m_irreps;
                std::vector<Eigen::MatrixXd> m_C_occupied;
                double m_max_C_occupied, m_max_C_virtual;

                Integrals m_integrals;
                std::unique_ptr<std::mutex[]> m_mutexes; // of each s
            };

            DirectMP2::DirectMP2(
                std::shared_ptr<const core::System> system,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                    engine_factory,
                const std::vector<Orbitals>& orbitals,
                std::vector<OrbitalPairs> pairs,
                std::size_t memory,
                double threshold,
                std::size_t cache_size) :
                m_system(system),
                m_engine_factory(engine_factory),
                m_bsi(system->basis_set),
                m_orbitals(orbitals),
                m_pairs(std::move(pairs)),
                m_memory(memory),
                m_threshold(threshold),
                m_sos(orbitals.front(), m_bsi.m_no_contractions),
                m_shell_pairs(m_bsi,
                              *system->basis_set.schwartz_estimator,
                              threshold,
                              orbitals.front().symmetry
                                  ? &orbitals.front().symmetry->subgroup()
                                  : nullptr),
                m_max_C_occupied(0),
                m_max_C_virtual(0),
                m_mutexes(new std::mutex[m_bsi.m_no_contractions])
            {
                if (!m_system->integral_cache)
                    m_system->integral_cache.reset(
                        new core::IntegralCache(m_system, cache_size));

                for (const Orbitals& x : m_orbitals) {
                    m_irreps.emplace_back();
                    for (std::size_t g = 0; g < x.no_irreps(); ++g)
                        m_irreps.back().insert(
                            m_irreps.back().end(), x.occupied.size(g), g);
                    m_C_occupied.push_back(occupied_in_aos(x, m_sos));
                    for (std::size_t p = 0; p < m_bsi.m_no_contractions; ++p)
                        for (const SymmetryOrbitals::Part& y : m_sos.parts(p)) {
                            const auto C = x.C[y.irrep].row(y.so);
                            const std::size_t no_occ = x.occupied.size(y.irrep);
                            for (std::size_t t = 0; t < std::size_t(C.size());
                                 ++t) {
                                double& max = t < no_occ ? m_max_C_occupied
                                                         : m_max_C_virtual;
                                max = std::max(max, std::abs(y.c * C(t)));
                            }
                        }
                }
            }

            std::size_t DirectMP2::size(const OrbitalPairs& pairs,
                                        std::size_t j) const
            {
                const Range& virt = m_orbitals[pairs.kind_i].virtuals;
                const std::size_t h =
                    irrep(pairs.kind_i, pairs.i) ^ irrep(pairs.kind_j, j);
                std::size_t n = 0;
                for (std::size_t gs = 0; gs < m_sos.no_irreps(); ++gs)
                    n += m_sos.size(gs) * virt.size(gs ^ h);
                return n;
            }

            double DirectMP2::energy(boost::mpi::communicator& comm)
            {
                io::Logger& log = io::Log::instance();

                std::vector<std::vector<OrbitalPairs>> passes;
                std::size_t used = 0, largest = 0;
                const std::size_t available = m_memory / sizeof(double);
                const auto add = [&](const OrbitalPairs& x, std::size_t n) {
                    if (n == 0)
                        return;
                    if (passes.empty() || used + n > available) {
                        passes.emplace_back();
                        used = 0;
                    }
                    passes.back().push_back(x);
                    used += n;
                };
                for (const OrbitalPairs& x : m_pairs) {
                    // the pairs of i stay together if they fit in one pass
                    OrbitalPairs part{x.type, x.kind_i, x.i, x.kind_j, {}, {}};
                    std::size_t part_size = 0;
                    for (std::size_t j = 0; j < x.j.size(); ++j) {
                        const std::size_t n = size(x, x.j[j]);
                        largest = std::max(largest, n);
                        if (part_size + n > available) {
                            add(part, part_size);
                            part.j.clear();
                            part.weight.clear();
                            part_size = 0;
                        }
                        part.j.push_back(x.j[j]);
                        part.weight.push_back(x.weight[j]);
                        part_size += n;
                    }
                    add(part, part_size);
                }
                if (largest > available) {
                    const std::size_t mb =
                        largest * sizeof(double) / (1024 * 1024) + 1;
                    log.write(
                        io::Logger::NORMAL, "minimal memory required (MB)", mb);
                    throw std::runtime_error(
                        "MP2 needs a memory_pool of at least " +
                        std::to_string(mb) + " MB");
                }
                log.write(io::Logger::NORMAL, "no_passes", passes.size());
                if (passes.empty())
                    return 0;

                double partial = 0;
                const std::unique_ptr<misc::Dispatcher> dispatcher =
                    misc::dispatcher(comm,
                                     passes.size(),
                                     misc::STATIC_DISPATCHING_ALGORITHM);
                while (const misc::Dispatcher::TaskInfo task =
                           dispatcher->get_task())
                    for (std::size_t pass = task->first; pass < task->second;
                         ++pass) {
                        io::Log::Section section("pass");
                        log.write(io::Logger::NORMAL, "pass", pass);
                        partial += pass_energy(passes[pass]);
                    }

                double total = 0;
                boost::mpi::all_reduce(
                    comm, partial, total, std::plus<double>());
                return total;
            }

            double
            DirectMP2::pass_energy(const std::vector<OrbitalPairs>& pairs)
            {
                const std::size_t no_irreps = m_sos.no_irreps();
                Integrals& x = m_integrals;
                x.first.assign(1, 0);
                x.stride.assign(no_irreps, 0);
                x.offset.assign(no_irreps, {});
                for (std::size_t gs = 0; gs < no_irreps; ++gs) {
                    for (const OrbitalPairs& ij : pairs)
                        for (const std::size_t j : ij.j) {
                            const std::size_t ga = gs ^ irrep(ij.kind_i, ij.i) ^
                                                   irrep(ij.kind_j, j);
                            x.offset[gs].push_back(x.stride[gs]);
                            x.stride[gs] +=
                                m_orbitals[ij.kind_i].virtuals.size(ga);
                        }
                    x.first.push_back(x.first.back() +
                                      m_sos.size(gs) * x.stride[gs]);
                }
                if (x.data.size() < x.first.back()) {
                    x.data = {};
                    x.data.resize(x.first.back());
                }
                parallel_for(
                    x.first.back(), [&x](std::size_t begin, std::size_t end) {
                        std::fill(
                            x.data.begin() + begin, x.data.begin() + end, 0.0);
                    });

                {
                    io::Log::Section section("integral transformation");
                    half_transform(pairs);
                }
                io::Log::Section section("pair energies");
                return pair_energies(pairs);
            }

            void
            DirectMP2::half_transform(const std::vector<OrbitalPairs>& pairs)
            {
                // the i of the pass; the pairs with the same i are together
                std::vector<KetSpace::Kind> kinds;
                for (std::size_t k = 0; k < m_orbitals.size(); ++k) {
                    kinds.push_back({&m_orbitals[k], {}});
                    for (const OrbitalPairs& x : pairs)
                        if (x.kind_i == k &&
                            (kinds[k].i.empty() || kinds[k].i.back() != x.i))
                            kinds[k].i.push_back(x.i);
                }
                const KetSpace space(m_bsi, m_sos, kinds);

                // the shell pairs QS, with bounds of what (pr|qs) can add to
                // the (ai|bj) but for the factor of pr
                std::vector<double> max_C(m_bsi.m_no_shells, 0.0);
                for (std::size_t Q = 0; Q < m_bsi.m_no_shells; ++Q)
                    for (std::size_t k = 0; k < kinds.size(); ++k)
                        for (const std::size_t i : kinds[k].i)
                            max_C[Q] = std::max(
                                max_C[Q],
                                m_C_occupied[k]
                                    .col(i)
                                    .segment(
                                        m_bsi.m_first_contraction_in_shell[Q],
                                        m_bsi.m_shell_sizes[Q])
                                    .cwiseAbs()
                                    .maxCoeff());
                struct Ket {
                    unsigned Q, S;
                    double bound;
                };
                std::vector<Ket> kets;
                const double factor =
                    m_max_C_virtual * m_max_C_virtual * m_max_C_occupied;
                for (std::size_t x = 0; x < m_shell_pairs.size(); ++x) {
                    const auto [Q, S] = m_shell_pairs.pair(x);
                    kets.push_back({Q,
                                    S,
                                    m_shell_pairs.schwarz(x) *
                                        std::max(max_C[Q], max_C[S]) * factor});
                }

                // the shell pairs PR, one of each set related by symmetry,
                // in batches of about as many AO pairs; close ones together,
                // as add_batch() is faster if the pairs share AOs
                struct Bra {
                    unsigned P, R;
                    double schwarz, weight;
                    std::size_t no_pairs;
                };
                std::vector<Bra> bras;
                std::size_t no_ao_pairs = 0;
                for (std::size_t x = 0; x < m_shell_pairs.size(); ++x) {
                    double weight = 1;
                    if (m_shell_pairs.group()) {
                        if (m_shell_pairs
                                .representatives()[m_shell_pairs.orbit(x)] != x)
                            continue;
                        weight = double(m_shell_pairs.order()) /
                                 double(m_shell_pairs.stabilizer(x).count());
                    }
                    const auto [P, R] = m_shell_pairs.pair(x);
                    const std::size_t nP = m_bsi.m_shell_sizes[P];
                    const std::size_t n = P == R ? nP * (nP + 1) / 2
                                                 : nP * m_bsi.m_shell_sizes[R];
                    bras.push_back({P, R, m_shell_pairs.schwarz(x), weight, n});
                    no_ao_pairs += n;
                }

                std::stable_sort(kets.begin(),
                                 kets.end(),
                                 [&space](const Ket& x, const Ket& y) {
                                     return space.tiles(x.Q, x.S) <
                                            space.tiles(y.Q, y.S);
                                 });
                std::stable_sort(bras.begin(),
                                 bras.end(),
                                 [&space](const Bra& x, const Bra& y) {
                                     return space.tiles(x.P, x.R) <
                                            space.tiles(y.P, y.R);
                                 });

                const std::size_t max_shell_size = m_bsi.m_max_shell_size;
                const std::size_t max_shell_pair =
                    max_shell_size * max_shell_size;
                const std::size_t batch_pairs = std::clamp<std::size_t>(
                    no_ao_pairs / (16 * no_threads()),
                    1,
                    std::min(
                        MAX_BATCH_PAIRS,
                        std::max<std::size_t>(1, BATCH_SIZE / space.size())));
                std::vector<std::size_t> batches(1, 0);
                for (std::size_t x = 0, n = 0; x < bras.size(); ++x) {
                    n += bras[x].no_pairs;
                    if (n >= batch_pairs || x + 1 == bras.size()) {
                        batches.push_back(x + 1);
                        n = 0;
                    }
                }

                TaskCounter tasks(batches.size() - 1);
                parallel_workers(no_threads(), [&](std::size_t) {
                    const std::unique_ptr<core::TwoElectronIntegralEngine>
                        engine = m_engine_factory->make(m_system);
                    const std::size_t no_requests = std::max<std::size_t>(
                        1, engine->preferred_no_requests());
                    std::vector<core::Request> requests;
                    std::vector<double> buffer(no_requests * max_shell_pair *
                                               max_shell_pair);
                    KetTransformer transformer(space, max_shell_pair);
                    std::vector<AOPair> batch;
                    std::vector<double, UninitializedAllocator<double>> half(
                        (batch_pairs + max_shell_pair) * space.size());
                    std::vector<std::size_t> x;

                    for (std::size_t t; tasks.take(t);) {
                        batch.clear();
                        for (std::size_t b = batches[t]; b < batches[t + 1];
                             ++b) {
                            const auto& [P, R, schwarz, weight, n] = bras[b];
                            const std::size_t nP = m_bsi.m_shell_sizes[P];
                            const std::size_t nR = m_bsi.m_shell_sizes[R];
                            x.clear();
                            for (std::size_t p = 0; p < nP; ++p)
                                for (std::size_t r = P == R ? p : 0; r < nR;
                                     ++r)
                                    x.push_back(p * nR + r);
                            transformer.start(x);

                            const auto flush = [&]() {
                                m_system->integral_cache->calc(*engine,
                                                               requests);
                                for (const core::Request& q : requests)
                                    transformer.add(
                                        q.shells[2], q.shells[3], q.results);
                                requests.clear();
                            };
                            double* g = buffer.data();
                            for (const Ket& ket : kets) {
                                if (schwarz * ket.bound < m_threshold)
                                    continue;
                                requests.push_back(
                                    {{{P, R, ket.Q, ket.S}}, false, g});
                                g += nP * nR * m_bsi.m_shell_sizes[ket.Q] *
                                     m_bsi.m_shell_sizes[ket.S];
                                if (requests.size() == no_requests) {
                                    flush();
                                    g = buffer.data();
                                }
                            }
                            if (!requests.empty())
                                flush();
                            if (transformer.empty())
                                continue;

                            transformer.finish(half.data() +
                                                   batch.size() * space.size(),
                                               space.size());
                            for (const std::size_t pr : x)
                                batch.push_back(
                                    {m_bsi.m_first_contraction_in_shell[P] +
                                         pr / nR,
                                     m_bsi.m_first_contraction_in_shell[R] +
                                         pr % nR,
                                     weight});
                        }
                        add_batch(pairs, space, batch, half.data());
                    }
                });
            }

            // Adds what the AO pairs of BATCH, with their (pr|ai) at HALF in
            // the order of SPACE, contribute to the (sj|ai): each with r in s
            // and p in j, and the other way round
            void DirectMP2::add_batch(const std::vector<OrbitalPairs>& pairs,
                                      const KetSpace& space,
                                      const std::vector<AOPair>& batch,
                                      const double* half)
            {
                // the AO s0 that is a part of the SOs s, and the one of j
                struct Term {
                    std::size_t s0, p, column;
                    double weight;
                };
                std::vector<Term> terms;
                for (std::size_t x = 0; x < batch.size(); ++x) {
                    const AOPair& pr = batch[x];
                    terms.push_back({pr.r, pr.p, x, pr.weight});
                    if (pr.p != pr.r)
                        terms.push_back({pr.p, pr.r, x, pr.weight});
                }
                std::stable_sort(
                    terms.begin(),
                    terms.end(),
                    [](const Term& x, const Term& y) { return x.s0 < y.s0; });

                // the C(p,j) of each term, for all j of a kind and for those
                // of some pairs
                std::vector<Eigen::MatrixXd> C(m_orbitals.size());
                Eigen::MatrixXd C_j, X, Y;
                for (auto begin = terms.begin(); begin != terms.end();) {
                    const std::size_t s0 = begin->s0;
                    const auto end =
                        std::find_if(begin, terms.end(), [s0](const Term& x) {
                            return x.s0 != s0;
                        });
                    const std::size_t n = end - begin;

                    for (std::size_t k = 0; k < C.size(); ++k) {
                        C[k].resize(n, m_C_occupied[k].cols());
                        for (std::size_t x = 0; x < n; ++x)
                            C[k].row(x) = begin[x].weight *
                                          m_C_occupied[k].row(begin[x].p);
                    }

                    std::size_t first_pair = 0;
                    // where the (pr|ai) of the next i of each kind are
                    std::vector<std::size_t> next(m_orbitals.size());
                    for (std::size_t k = 0; k < next.size(); ++k)
                        next[k] = space.offset(k);
                    const OrbitalPairs* previous = nullptr;
                    for (const OrbitalPairs& ij : pairs) {
                        const KetSpace::Kind& kind = space.kinds()[ij.kind_i];
                        const Range& virt = kind.orbitals->virtuals;
                        const std::size_t no_a = kind.no_a();
                        // X(a,x) = (pr|ai) for the pair pr of term x
                        if (!previous || previous->kind_i != ij.kind_i ||
                            previous->i != ij.i) {
                            const double* from = half + next[ij.kind_i];
                            next[ij.kind_i] += no_a;
                            X.resize(no_a, n);
                            for (std::size_t x = 0; x < n; ++x)
                                std::copy_n(from +
                                                begin[x].column * space.size(),
                                            no_a,
                                            X.data() + x * no_a);
                        }
                        previous = &ij;
                        C_j.resize(n, ij.j.size());
                        for (std::size_t j = 0; j < ij.j.size(); ++j)
                            C_j.col(j) = C[ij.kind_j].col(ij.j[j]);
                        Y.noalias() = X * C_j;

                        const std::size_t gi = irrep(ij.kind_i, ij.i);
                        for (const SymmetryOrbitals::Part& s :
                             m_sos.parts(s0)) {
                            double* to = m_integrals.data.data() +
                                         m_integrals.first[s.irrep] +
                                         s.so * m_integrals.stride[s.irrep];
                            const std::size_t* offset =
                                m_integrals.offset[s.irrep].data() + first_pair;
                            const std::lock_guard<std::mutex> lock(
                                m_mutexes[m_sos.offset(s.irrep) + s.so]);
                            for (std::size_t j = 0; j < ij.j.size(); ++j) {
                                const std::size_t ga =
                                    s.irrep ^ gi ^ irrep(ij.kind_j, ij.j[j]);
                                const std::size_t size = virt.size(ga);
                                const double* y =
                                    Y.data() + j * no_a + virt.offset(ga);
                                double* NIEDOIDA_RESTRICT z = to + offset[j];
                                for (std::size_t a = 0; a < size; ++a)
                                    z[a] += s.c * y[a];
                            }
                        }
                        first_pair += ij.j.size();
                    }
                    begin = end;
                }
            }

            double
            DirectMP2::pair_energies(const std::vector<OrbitalPairs>& pairs)
            {
                std::vector<std::pair<const OrbitalPairs*, std::size_t>> all;
                for (const OrbitalPairs& ij : pairs)
                    for (std::size_t j = 0; j < ij.j.size(); ++j)
                        all.emplace_back(&ij, j);

                std::vector<double> energies(all.size(), 0.0);
                TaskCounter tasks(all.size());
                parallel_workers(no_threads(), [&](std::size_t) {
                    Eigen::MatrixXd K, scratch;
                    for (std::size_t n; tasks.take(n);) {
                        const OrbitalPairs& ij = *all[n].first;
                        const std::size_t j = ij.j[all[n].second];
                        const Orbitals& a = m_orbitals[ij.kind_i];
                        const Orbitals& b = m_orbitals[ij.kind_j];
                        const std::size_t h =
                            irrep(ij.kind_i, ij.i) ^ irrep(ij.kind_j, j);
                        K.resize(a.virtuals.total(), b.virtuals.total());
                        for (std::size_t gb = 0; gb < m_sos.no_irreps(); ++gb) {
                            const std::size_t ga = gb ^ h;
                            const std::size_t no_a = a.virtuals.size(ga);
                            const std::size_t no_b = b.virtuals.size(gb);
                            if (no_a == 0 || no_b == 0)
                                continue;
                            K.block(a.virtuals.offset(ga),
                                    b.virtuals.offset(gb),
                                    no_a,
                                    no_b)
                                .noalias() =
                                ConstStridedMap(m_integrals.data.data() +
                                                    m_integrals.first[gb] +
                                                    m_integrals.offset[gb][n],
                                                no_a,
                                                m_sos.size(gb),
                                                Eigen::OuterStride<>(
                                                    m_integrals.stride[gb])) *
                                b.C[gb].rightCols(no_b);
                        }
                        energies[n] =
                            ij.weight[all[n].second] *
                            pair_energy(ij.type,
                                        a.e_occupied(ij.i) + b.e_occupied(j),
                                        &a == &b && ij.i == j,
                                        h,
                                        a,
                                        b,
                                        K,
                                        scratch);
                    }
                });
                double energy = 0;
                for (const double e : energies)
                    energy += e;
                return energy;
            }
        }

        RHF_MP2_IMP_2::RHF_MP2_IMP_2(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                two_e_ie_factory,
            const Eigen::VectorXd& e,
            const Eigen::MatrixXd& C,
            unsigned long memory_pool,
            unsigned no_frozen,
            unsigned no_deleted,
            double threshold,
            std::size_t cache_size,
            const bool dc)
        {
            const io::Log::Section section("mp2");
            boost::mpi::communicator comm;
            const std::size_t no_occ = system->no_electrons(core::SPIN_ALPHA);
            check_active_orbitals(
                "MP2", C.cols(), no_occ, no_frozen, no_deleted);

            const std::vector<Orbitals> orbitals(
                1,
                make_orbitals(
                    comm, *system, e, C, no_occ, no_frozen, no_deleted));
            if (orbitals[0].symmetry)
                io::Log::instance().write(io::Logger::NORMAL,
                                          "symmetry",
                                          orbitals[0].symmetry->group_name());
            log_irreps(orbitals[0], "correlated orbitals by irrep");

            const PairType type =
                dc ? PairType::DEGENERACY_CORRECTED : PairType::CLOSED_SHELL;
            const std::vector<OccupiedPair> pairs =
                closed_shell_pairs(comm, *system, orbitals[0], type);
            log_pairs(pairs);

            m_e2 = DirectMP2(system,
                             two_e_ie_factory,
                             orbitals,
                             sort_pairs(pairs, type, type),
                             memory_pool,
                             threshold,
                             cache_size)
                       .energy(comm);
        }

        UHF_MP2_IMP_2::UHF_MP2_IMP_2(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                two_e_ie_factory,
            const Eigen::VectorXd e[2],
            const Eigen::MatrixXd C[2],
            unsigned long memory_pool,
            const unsigned no_frozen[2],
            const unsigned no_deleted[2],
            double threshold,
            std::size_t cache_size)
        {
            const io::Log::Section section("mp2");
            boost::mpi::communicator comm;

            // both spins with symmetry or none
            std::vector<Orbitals> orbitals;
            for (const bool use_symmetry : {true, false}) {
                orbitals.clear();
                for (const core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA}) {
                    const std::size_t no_occ = system->no_electrons(s);
                    check_active_orbitals("MP2",
                                          C[s].cols(),
                                          no_occ,
                                          no_frozen[s],
                                          no_deleted[s]);
                    orbitals.push_back(make_orbitals(comm,
                                                     *system,
                                                     e[s],
                                                     C[s],
                                                     no_occ,
                                                     no_frozen[s],
                                                     no_deleted[s],
                                                     use_symmetry));
                }
                if (orbitals[0].symmetry && orbitals[1].symmetry)
                    break;
            }
            if (orbitals[0].symmetry)
                io::Log::instance().write(io::Logger::NORMAL,
                                          "symmetry",
                                          orbitals[0].symmetry->group_name());
            log_irreps(orbitals[0], "correlated alpha orbitals by irrep");
            log_irreps(orbitals[1], "correlated beta orbitals by irrep");

            // the energy of a pair of both spins needs the symmetry of both
            std::vector<std::vector<Level>> levels;
            for (const Orbitals& x : orbitals)
                if (auto y = occupied_levels(comm, *system, x))
                    levels.push_back(std::move(*y));
            if (levels.size() != orbitals.size()) {
                levels.clear();
                for (const Orbitals& x : orbitals)
                    levels.push_back(single_orbitals(x.occupied.total()));
            }
            std::vector<OccupiedPair> pairs = distinct_pairs(levels);
            // an orbital has no pair with itself in the same spin
            pairs.erase(std::remove_if(pairs.begin(),
                                       pairs.end(),
                                       [](const OccupiedPair& p) {
                                           return p.kind_i == p.kind_j &&
                                                  p.i == p.j;
                                       }),
                        pairs.end());
            log_pairs(pairs);

            m_e2 = DirectMP2(system,
                             two_e_ie_factory,
                             orbitals,
                             sort_pairs(pairs,
                                        PairType::SAME_SPIN,
                                        PairType::OPPOSITE_SPIN),
                             memory_pool,
                             threshold,
                             cache_size)
                       .energy(comm);
        }
    }
}
