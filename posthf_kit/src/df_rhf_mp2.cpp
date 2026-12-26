/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Density-fitted MP2 for a closed-shell reference, by irrep of the abelian
// group the SCF uses.
//
//   (ai|bj) = sum over K of B(ai,K) B(bj,K),   B = (ai|A) L^-T,   J = L L^T
//
// where J has the Coulomb integrals (A|B) of the auxiliary functions.  In
// their symmetry orbitals (SOs) K, J has a block for each irrep, and (ai|K)
// is zero unless K belongs to the irrep of the product of a and i.  Both
// follow from the integrals of one shell A of each set related by symmetry.

#include "posthf_kit/canonical_mp2.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <memory>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <Eigen/Cholesky>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "core_kit/symmetry_data.hpp"
#include "half_transformation.hpp"
#include "io_kit/log.hpp"
#include "levels.hpp"
#include "mp2_pair_energy.hpp"
#include "orbitals.hpp"
#include "parallel.hpp"

namespace niedoida {
    namespace posthf {

        namespace {
            // rows of B a thread solves for at a time
            constexpr std::size_t NO_SOLVED_ROWS = 256;

            typedef Eigen::Map<Eigen::MatrixXd> MatrixMap;

            // The auxiliary basis set
            class AuxiliaryBasis {
            public:
                // SYMMETRY: the functions under the diagonal elements of the
                // point group, or null without symmetry; IRREPS: see
                // SymmetryOrbitals
                AuxiliaryBasis(const core::BasisSet& basis_set,
                               const core::BasisSetSymmetry* symmetry,
                               const std::vector<std::size_t>& irreps) :
                    bsi(basis_set),
                    sos(symmetry ? SymmetryOrbitals(symmetry->so_basis, irreps)
                                 : SymmetryOrbitals(bsi.m_no_contractions))
                {
                    std::vector<std::size_t> shell_of(bsi.m_no_contractions);
                    for (std::size_t A = 0; A < bsi.m_no_shells; ++A)
                        for (std::size_t x = 0; x < bsi.m_shell_sizes[A]; ++x)
                            shell_of[bsi.m_first_contraction_in_shell[A] + x] =
                                A;

                    distinct_number.resize(bsi.m_no_shells);
                    for (std::size_t A = 0; A < bsi.m_no_shells; ++A) {
                        std::vector<std::size_t> images(1, A);
                        if (symmetry)
                            for (const auto& image : symmetry->image)
                                images.push_back(
                                    shell_of
                                        [image[bsi.m_first_contraction_in_shell
                                                   [A]]]);
                        std::sort(images.begin(), images.end());
                        images.erase(std::unique(images.begin(), images.end()),
                                     images.end());
                        if (images.front() == A) {
                            distinct_number[A] = distinct.size();
                            distinct.push_back(
                                {unsigned(A), double(images.size())});
                        } else
                            distinct_number[A] =
                                distinct_number[images.front()];
                    }
                }

                const core::BasisSetInfo bsi;
                const SymmetryOrbitals sos;

                // the first shell of each set related by symmetry, and the
                // number of the shells in the set
                struct Shell {
                    unsigned A;
                    double weight;
                };
                std::vector<Shell> distinct;
                // the number of the set of each shell
                std::vector<std::size_t> distinct_number;
            };

            class DensityFittedMP2 {
            public:
                DensityFittedMP2(
                    std::shared_ptr<const core::System> system,
                    std::shared_ptr<
                        const core::PostHFQuasiTwoElectronIntegralEngineFactory>
                        engine_factory,
                    const Orbitals& orbitals,
                    const AuxiliaryBasis& aux,
                    double threshold);

                // the energy of TYPE that PAIRS stand for
                double energy(PairType type,
                              const std::vector<OccupiedPair>& pairs);

            private:
                // The matrix B of an irrep h, first with (ai|K).  Its rows
                // are the ai with a product of the irreps h: for each i in
                // turn the a.  Column-major.
                struct Block {
                    std::vector<double, UninitializedAllocator<double>> data;
                    std::size_t no_rows;
                    std::vector<std::size_t> first_row; // of each i
                };

                void calculate_J();
                void factorize_J();
                void half_transform();
                void solve();

                const std::shared_ptr<const core::System> m_system;
                const std::shared_ptr<
                    const core::PostHFQuasiTwoElectronIntegralEngineFactory>
                    m_engine_factory;
                const Orbitals& m_orbitals;
                const AuxiliaryBasis& m_aux;
                const double m_threshold;

                std::vector<std::size_t> m_irreps; // of the occupied orbitals
                // J, and then L, in the SOs of each irrep; only the elements
                // on and below the diagonal
                std::vector<Eigen::MatrixXd> m_J;
                // the largest |(A|A')| of the functions of a distinct shell
                std::vector<double> m_max_J;
                std::vector<Block> m_B; // of each irrep
            };

            DensityFittedMP2::DensityFittedMP2(
                std::shared_ptr<const core::System> system,
                std::shared_ptr<
                    const core::PostHFQuasiTwoElectronIntegralEngineFactory>
                    engine_factory,
                const Orbitals& orbitals,
                const AuxiliaryBasis& aux,
                double threshold) :
                m_system(system),
                m_engine_factory(engine_factory),
                m_orbitals(orbitals),
                m_aux(aux),
                m_threshold(threshold)
            {
                for (std::size_t g = 0; g < orbitals.no_irreps(); ++g)
                    m_irreps.insert(
                        m_irreps.end(), orbitals.occupied.size(g), g);

                {
                    io::Log::Section section("auxiliary Coulomb integrals");
                    calculate_J();
                    factorize_J();
                }
                {
                    io::Log::Section section("integral transformation");
                    half_transform();
                }
                io::Log::Section section("fitting");
                solve();
            }

            void DensityFittedMP2::calculate_J()
            {
                const core::BasisSetInfo& bsi = m_aux.bsi;
                const SymmetryOrbitals& sos = m_aux.sos;
                for (std::size_t h = 0; h < sos.no_irreps(); ++h)
                    m_J.push_back(
                        Eigen::MatrixXd::Zero(sos.size(h), sos.size(h)));
                m_max_J.assign(m_aux.distinct.size(), 0.0);

                // The SOs are in the order of the distinct shells, so that
                // these integrals give the lower triangles
                TaskCounter tasks(m_aux.distinct.size());
                parallel_workers(no_threads(), [&](std::size_t) {
                    const std::unique_ptr<core::QuasiTwoElectronIntegralEngine>
                        engine = m_engine_factory->make(m_system);
                    std::vector<core::PairRequest> requests;
                    std::vector<double> buffer;
                    for (std::size_t x; tasks.take(x);) {
                        const auto& [A, weight] = m_aux.distinct[x];
                        const std::size_t nA = bsi.m_shell_sizes[A];
                        const std::size_t a0 =
                            bsi.m_first_contraction_in_shell[A];
                        buffer.resize(nA * bsi.m_no_contractions);
                        requests.clear();
                        for (unsigned B = 0; B < bsi.m_no_shells; ++B)
                            if (m_aux.distinct_number[B] <= x)
                                requests.push_back(
                                    {{{A, B}},
                                     false,
                                     buffer.data() +
                                         nA * bsi.m_first_contraction_in_shell
                                                  [B]});
                        engine->calc_AC(requests);

                        for (const core::PairRequest& r : requests) {
                            const std::size_t B = r.shells[1];
                            const std::size_t nB = bsi.m_shell_sizes[B];
                            const std::size_t b0 =
                                bsi.m_first_contraction_in_shell[B];
                            const double* g = r.results;
                            for (std::size_t a = a0; a < a0 + nA; ++a)
                                for (std::size_t b = b0; b < b0 + nB; ++b) {
                                    if (A == B)
                                        m_max_J[x] =
                                            std::max(m_max_J[x], std::abs(*g));
                                    for (const SymmetryOrbitals::Part& K :
                                         sos.parts(a))
                                        for (const SymmetryOrbitals::Part& L :
                                             sos.parts(b))
                                            if (K.irrep == L.irrep)
                                                m_J[K.irrep](K.so, L.so) +=
                                                    weight * K.c * L.c * *g;
                                    ++g;
                                }
                        }
                    }
                });
            }

            void DensityFittedMP2::factorize_J()
            {
                parallel_tasks(m_J.size(), [&](std::size_t h) {
                    if (m_J[h].size() == 0)
                        return;
                    const Eigen::LLT<Eigen::Ref<Eigen::MatrixXd>> llt(m_J[h]);
                    if (llt.info() != Eigen::Success)
                        throw std::runtime_error(
                            "MP2: the functions of posthf_aux_basis_set are "
                            "linearly dependent");
                });
            }

            void DensityFittedMP2::half_transform()
            {
                const SymmetryOrbitals& sos = m_aux.sos;
                const Range& virt = m_orbitals.virtuals;
                const std::size_t no_i = m_irreps.size();
                const std::size_t no_a = virt.total();
                for (std::size_t h = 0; h < sos.no_irreps(); ++h) {
                    m_B.emplace_back();
                    Block& B = m_B.back();
                    B.no_rows = 0;
                    for (const std::size_t gi : m_irreps) {
                        B.first_row.push_back(B.no_rows);
                        B.no_rows += virt.size(gi ^ h);
                    }
                    B.data.resize(B.no_rows * sos.size(h));
                }

                const core::BasisSetInfo bsi(m_system->basis_set);
                const core::SchwartzEstimator& schwarz =
                    *m_system->basis_set.schwartz_estimator;
                const SymmetryOrbitals ao_sos(m_orbitals,
                                              bsi.m_no_contractions);
                std::vector<std::size_t> all_i(no_i);
                std::iota(all_i.begin(), all_i.end(), std::size_t(0));
                const KetSpace space(bsi, ao_sos, {{&m_orbitals, all_i}});
                std::vector<std::pair<unsigned, unsigned>> kets;
                for (unsigned Q = 0; Q < bsi.m_no_shells; ++Q)
                    for (unsigned S = Q; S < bsi.m_no_shells; ++S)
                        kets.emplace_back(Q, S);
                std::stable_sort(kets.begin(),
                                 kets.end(),
                                 [&space](const auto& x, const auto& y) {
                                     return space.tiles(x.first, x.second) <
                                            space.tiles(y.first, y.second);
                                 });

                TaskCounter tasks(m_aux.distinct.size());
                parallel_workers(no_threads(), [&](std::size_t) {
                    const std::unique_ptr<core::QuasiTwoElectronIntegralEngine>
                        engine = m_engine_factory->make(m_system);
                    const std::size_t no_requests = std::max<std::size_t>(
                        1, engine->preferred_no_ACD_requests());
                    const std::size_t max_size = m_aux.bsi.m_max_shell_size;
                    std::vector<core::ACDRequest> requests;
                    std::vector<double> buffer(no_requests * max_size *
                                               bsi.m_max_shell_size *
                                               bsi.m_max_shell_size);
                    KetTransformer transformer(space, max_size);
                    std::vector<double> half(max_size * space.size());
                    std::vector<std::size_t> functions;

                    for (std::size_t x; tasks.take(x);) {
                        const auto& [A, weight] = m_aux.distinct[x];
                        const std::size_t nA = m_aux.bsi.m_shell_sizes[A];
                        const std::size_t a0 =
                            m_aux.bsi.m_first_contraction_in_shell[A];
                        const double bound = std::sqrt(m_max_J[x]);
                        functions.clear();
                        for (std::size_t f = 0; f < nA; ++f)
                            functions.push_back(f);

                        transformer.start(functions);
                        const auto flush = [&]() {
                            engine->calc_ACD(requests);
                            for (const core::ACDRequest& q : requests)
                                transformer.add(
                                    q.shells[1], q.shells[2], q.results);
                            requests.clear();
                        };
                        double* g = buffer.data();
                        for (const auto& [Q, S] : kets) {
                            if (schwarz.pair_factor(Q, S) * bound <=
                                m_threshold)
                                continue;
                            requests.push_back({{{A, Q, S}}, false, g});
                            g += nA * bsi.m_shell_sizes[Q] *
                                 bsi.m_shell_sizes[S];
                            if (requests.size() == no_requests) {
                                flush();
                                g = buffer.data();
                            }
                        }
                        if (!requests.empty())
                            flush();
                        transformer.finish(half.data(), space.size());

                        // each SO has one function of the distinct shells
                        for (std::size_t f = 0; f < nA; ++f)
                            for (const SymmetryOrbitals::Part& K :
                                 sos.parts(a0 + f)) {
                                Block& B = m_B[K.irrep];
                                double* to = B.data.data() + K.so * B.no_rows;
                                for (std::size_t i = 0; i < no_i; ++i) {
                                    const std::size_t ga =
                                        m_irreps[i] ^ K.irrep;
                                    const double* from =
                                        half.data() + f * space.size() +
                                        i * no_a + virt.offset(ga);
                                    for (std::size_t a = 0; a < virt.size(ga);
                                         ++a)
                                        *to++ = weight * K.c * from[a];
                                }
                            }
                    }
                });
            }

            void DensityFittedMP2::solve()
            {
                std::vector<std::pair<std::size_t, std::size_t>> parts;
                for (std::size_t h = 0; h < m_B.size(); ++h)
                    if (m_J[h].size() != 0)
                        for (std::size_t row = 0; row < m_B[h].no_rows;
                             row += NO_SOLVED_ROWS)
                            parts.emplace_back(h, row);
                parallel_tasks(parts.size(), [&](std::size_t n) {
                    const auto [h, row] = parts[n];
                    Block& B = m_B[h];
                    MatrixMap all(B.data.data(), B.no_rows, m_J[h].cols());
                    auto rows = all.middleRows(
                        row, std::min(NO_SOLVED_ROWS, B.no_rows - row));
                    m_J[h]
                        .triangularView<Eigen::Lower>()
                        .transpose()
                        .solveInPlace<Eigen::OnTheRight>(rows);
                });
                m_J.clear();
            }

            double
            DensityFittedMP2::energy(PairType type,
                                     const std::vector<OccupiedPair>& pairs)
            {
                const io::Log::Section section("pair energies");
                const Range& virt = m_orbitals.virtuals;
                std::vector<double> energies(pairs.size(), 0.0);
                TaskCounter tasks(pairs.size());
                parallel_workers(no_threads(), [&](std::size_t) {
                    Eigen::MatrixXd K(virt.total(), virt.total()), scratch;
                    for (std::size_t n; tasks.take(n);) {
                        const std::size_t i = pairs[n].i, j = pairs[n].j;
                        const std::size_t h = m_irreps[i] ^ m_irreps[j];
                        for (std::size_t ga = 0; ga < virt.no_irreps(); ++ga) {
                            const std::size_t gb = ga ^ h;
                            const std::size_t no_a = virt.size(ga);
                            const std::size_t no_b = virt.size(gb);
                            const std::size_t gK = ga ^ m_irreps[i];
                            const std::size_t no_K = m_aux.sos.size(gK);
                            if (no_a == 0 || no_b == 0)
                                continue;
                            const Block& B = m_B[gK];
                            const Eigen::Map<const Eigen::MatrixXd> all(
                                B.data.data(), B.no_rows, no_K);
                            K.block(
                                 virt.offset(ga), virt.offset(gb), no_a, no_b)
                                .noalias() =
                                all.middleRows(B.first_row[i], no_a) *
                                all.middleRows(B.first_row[j], no_b)
                                    .transpose();
                        }
                        energies[n] = pairs[n].weight *
                                      pair_energy(type,
                                                  m_orbitals.e_occupied(i) +
                                                      m_orbitals.e_occupied(j),
                                                  i == j,
                                                  h,
                                                  m_orbitals,
                                                  m_orbitals,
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

        DF_RHF_MP2::DF_RHF_MP2(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<
                const core::PostHFQuasiTwoElectronIntegralEngineFactory>
                quasi_two_e_ie_factory,
            const Eigen::VectorXd& e,
            const Eigen::MatrixXd& C,
            unsigned no_frozen,
            unsigned no_deleted,
            double threshold,
            const bool dc)
        {
            const io::Log::Section section("mp2");
            const boost::mpi::communicator comm;
            const std::size_t no_occ = system->no_electrons(core::SPIN_ALPHA);
            check_active_orbitals(
                "MP2", C.cols(), no_occ, no_frozen, no_deleted);
            const core::BasisSet& aux_basis_set = *system->posthf_aux_basis_set;

            // symmetry is used if the auxiliary basis set has it, too
            Orbitals orbitals = make_orbitals(
                comm, *system, e, C, no_occ, no_frozen, no_deleted);
            std::optional<core::BasisSetSymmetry> aux_symmetry;
            if (orbitals.symmetry) {
                aux_symmetry = orbitals.symmetry->basis_set_symmetry(
                    *system, aux_basis_set);
                if (!aux_symmetry)
                    orbitals = make_orbitals(comm,
                                             *system,
                                             e,
                                             C,
                                             no_occ,
                                             no_frozen,
                                             no_deleted,
                                             false);
            }
            if (orbitals.symmetry)
                io::Log::instance().write(io::Logger::NORMAL,
                                          "symmetry",
                                          orbitals.symmetry->group_name());
            log_irreps(orbitals, "correlated orbitals by irrep");

            m_e2 = 0;
            if (orbitals.occupied.total() == 0 ||
                orbitals.virtuals.total() == 0)
                return;
            const AuxiliaryBasis aux(aux_basis_set,
                                     aux_symmetry ? &*aux_symmetry : nullptr,
                                     orbitals.irreps);
            const PairType type =
                dc ? PairType::DEGENERACY_CORRECTED : PairType::CLOSED_SHELL;
            const core::AOGroupAction* point_group =
                orbitals.symmetry ? orbitals.symmetry->full_group() : nullptr;
            const std::vector<OccupiedPair> pairs = closed_shell_pairs(
                comm,
                *system,
                orbitals,
                type,
                point_group &&
                    point_group->same_shells_on_images(aux_basis_set));
            log_pairs(pairs);
            m_e2 = DensityFittedMP2(
                       system, quasi_two_e_ie_factory, orbitals, aux, threshold)
                       .energy(type, pairs);
        }
    }
}
