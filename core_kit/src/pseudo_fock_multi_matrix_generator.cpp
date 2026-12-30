/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/pseudo_fock_matrix_generator.hpp"

#include <boost/mpi.hpp>

#include "misc_kit/blackbox.hpp"
#include "misc_kit/dispatcher.hpp"
#include "misc_kit/threadpool.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

#include <boost/mpi/collectives.hpp>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    using namespace niedoida;

    // a tensor as a matrix with a row for each value of the first index
    Eigen::Map<Eigen::MatrixXd> matrix(la::Tensor3& t)
    {
        return {t.data(), t.dimension(0), t.dimension(1) * t.dimension(2)};
    }

    // 1 for the symmetric and -1 for the antisymmetric matrices, the same for
    // both spins; none if some are neither
    std::vector<int> parities(const std::vector<la::Tensor3>& P)
    {
        std::vector<int> result;
        for (Eigen::Index n = 0; n < P[0].dimension(2); ++n) {
            const auto has_parity = [&](int parity) {
                return std::all_of(
                    P.begin(), P.end(), [&](const la::Tensor3& p) {
                        return la::slice(p, n) ==
                               parity * la::slice(p, n).transpose();
                    });
            };
            if (has_parity(1))
                result.push_back(1);
            else if (has_parity(-1))
                result.push_back(-1);
            else
                return {};
        }
        return result;
    }

    // in chunks, which keeps the messages and the copies small
    void sum_over_processes(la::Tensor3& t)
    {
        constexpr Eigen::Index chunk = 1024;
        const boost::mpi::communicator world;
        if (world.size() == 1)
            return;

        std::vector<double> buffer;
        for (Eigen::Index i = 0; i < t.size(); i += chunk) {
            double* data = t.data() + i;
            buffer.assign(data, data + std::min(chunk, t.size() - i));
            boost::mpi::all_reduce(world,
                                   buffer.data(),
                                   int(buffer.size()),
                                   data,
                                   std::plus<double>());
        }
    }
}

namespace niedoida {
    namespace core {
        PseudoFockMultiMatrixGenerator::PseudoFockMultiMatrixGenerator(
            std::shared_ptr<const System> system,
            std::shared_ptr<const TwoElectronIntegralEngineFactory>
                two_e_ie_factory,
            double threshold,
            const TwoElectronOperator& exchange) :
            m_system(system),
            m_bs_info(system->basis_set),
            m_prescreening(threshold, *system, *two_e_ie_factory->make(system)),
            m_pairs(m_bs_info,
                    m_prescreening.schwartz,
                    threshold,
                    system->scf_symmetry ? &system->scf_symmetry->subgroup()
                                         : nullptr),
            m_batch(m_pairs)
        {
            const std::size_t no_shells = m_bs_info.m_shell_sizes.size();

            // shell compressed density matrices
            m_max_P_shells = Eigen::MatrixXd::Zero(no_shells, no_shells);

            const bool common_integrals = exchange == TwoElectronOperator();

            if (!common_integrals && m_system->integral_cache) {
                std::shared_ptr<IntegralCache>& cache =
                    m_system->exchange_integral_cache;
                if (!cache || cache->op() != exchange)
                    cache = std::make_shared<IntegralCache>(
                        m_system,
                        m_system->integral_cache->max_size(),
                        exchange);
                m_exchange_cache = cache;
            }

            for (std::size_t i = 0; i < misc::GlobalThreadPool::no_threads();
                 ++i)
                m_workhorses.emplace_back(system,
                                  two_e_ie_factory->make(system),
                                  m_system->integral_cache.get(),
                                  common_integrals
                                      ? nullptr
                                      : two_e_ie_factory->make(system, exchange),
                                  m_exchange_cache.get(),
                                  m_prescreening,
                                  m_densities,
                                  m_max_P_shells,
                                  m_batch,
                                  m_bs_info);
        }

        void PseudoFockMultiMatrixGenerator::set_density_matrix(
            const std::vector<la::Tensor3>& P)
        {
            m_no_matrices = P[SPIN_ALPHA].dimension(2);

            m_densities.polarized = false;
            for (std::size_t i = 0; i < m_no_matrices; ++i)
                m_densities.polarized =
                    m_densities.polarized ||
                    la::slice(P[SPIN_ALPHA], i) != la::slice(P[SPIN_BETA], i);

            m_irreps = density_irreps(P);
            m_densities.parities = parities(P);

            // Tensor::resize takes Eigen::Index (MSVC rejects the narrowing
            // from std::size_t)
            const auto nc = static_cast<Eigen::Index>(m_bs_info.m_no_contractions);
            const auto nm = static_cast<Eigen::Index>(m_no_matrices);

            la::Tensor3& total = m_densities.total;
            total.resize(nm, nc, nc);
            for (int s = SPIN_ALPHA; s <= SPIN_BETA; ++s)
                if (s == SPIN_ALPHA || m_densities.polarized) {
                    m_densities.P[s].resize(nm, nc, nc);
                    matrix(m_densities.P[s]) =
                        Eigen::Map<const Eigen::MatrixXd>(
                            P[s].data(), nc * nc, nm)
                            .transpose();
                }
            const la::Tensor3& P_alpha = m_densities.P[SPIN_ALPHA];
            const la::Tensor3& P_beta =
                m_densities.P[m_densities.polarized ? SPIN_BETA : SPIN_ALPHA];
            for (Eigen::Index j = 0; j < nc; ++j)
                for (Eigen::Index i = 0; i < nc; ++i)
                    for (Eigen::Index n = 0; n < nm; ++n)
                        total(n, i, j) = P_alpha(n, i, j) + P_alpha(n, j, i) +
                                         P_beta(n, i, j) + P_beta(n, j, i);

            set_max_P_shells();
            if (!m_irreps.empty())
                m_pairs.orbit_max(m_max_P_shells);

            for (std::size_t i = 0; i < misc::GlobalThreadPool::no_threads();
                 ++i)
                m_workhorses[i].reset();

            update();

            if (!m_irreps.empty())
                project();
        }

        std::vector<std::size_t>
        PseudoFockMultiMatrixGenerator::density_irreps(
            const std::vector<la::Tensor3>& P) const
        {
            const SymmetryData* symmetry = m_system->scf_symmetry.get();
            if (!symmetry)
                return {};

            std::vector<std::optional<std::size_t>> irreps(m_no_matrices);
            for (std::size_t n = 0; n < m_no_matrices; ++n) {
                const Eigen::MatrixXd P_alpha = la::slice(P[SPIN_ALPHA], n);
                const Eigen::MatrixXd P_beta =
                    m_densities.polarized
                        ? Eigen::MatrixXd(la::slice(P[SPIN_BETA], n))
                        : Eigen::MatrixXd();
                irreps[n] = symmetry->common_irrep({&P_alpha, &P_beta});
            }

            return agreed_irreps(irreps, boost::mpi::communicator());
        }

        void PseudoFockMultiMatrixGenerator::project()
        {
            const SymmetryData& symmetry = *m_system->scf_symmetry;
            const auto project = [&](la::Tensor3& A, std::size_t n) {
                const Eigen::MatrixXd projection =
                    symmetry.project(m_irreps[n], la::slice(A, n));
                la::slice(A, n) = projection;
            };
            for (std::size_t n = 0; n < m_no_matrices; ++n) {
                project(m_J, n);
                project(m_K[SPIN_ALPHA], n);
                if (m_densities.polarized)
                    project(m_K[SPIN_BETA], n);
            }
        }

        void PseudoFockMultiMatrixGenerator::set_max_P_shells()
        {
            const std::size_t no_shells = m_bs_info.m_shell_sizes.size();
            const std::size_t no_contractions = m_bs_info.m_no_contractions;

            for (unsigned i = 0; i < no_shells; ++i)
                for (unsigned j = 0; j < no_shells; ++j) {
                    m_max_P_shells(i, j) = 0;
                    const unsigned b1 =
                        m_bs_info.m_first_contraction_in_shell[i];
                    const unsigned b2 =
                        m_bs_info.m_first_contraction_in_shell[j];
                    const unsigned n1 = m_bs_info.m_shell_sizes[i];
                    const unsigned n2 = m_bs_info.m_shell_sizes[j];
                    for (int s = SPIN_ALPHA;
                         s <= (m_densities.polarized ? SPIN_BETA : SPIN_ALPHA);
                         ++s)
                        for (unsigned l = b2; l < b2 + n2; ++l)
                            m_max_P_shells(i, j) =
                                std::max(m_max_P_shells(i, j),
                                         matrix(m_densities.P[s])
                                             .middleCols(b1 + no_contractions * l,
                                                         n1)
                                             .cwiseAbs()
                                             .maxCoeff());
                }
        }

        void PseudoFockMultiMatrixGenerator::update()
        {
            {
                const bool distinct = !m_irreps.empty();
                std::unique_ptr<misc::Dispatcher> d(
                    misc::dispatcher(m_pairs.no_quartets(distinct)));
                const DistinctShellQuartetIndexGenerator sq_begin(m_pairs,
                                                                  distinct);
                ShellQuartetIndexGeneratorCache<
                    DistinctShellQuartetIndexGenerator>
                    sqic(sq_begin);

                while (misc::Dispatcher::TaskInfo task_info = d->get_task()) {
                    {
                        std::unique_lock<std::mutex> queue_lock(m_batch.mutex);

                        m_batch.begin = task_info->first;
                        m_batch.end = task_info->second;
                        m_batch.sq = sqic.get(task_info->first);
                    }

                    misc::GlobalThreadPool::instance().run(
                        m_workhorses.size(),
                        [&](std::size_t i) { m_workhorses[i].run(); });

                    {
                        std::unique_lock<std::mutex> queue_lock(m_batch.mutex);

                        sqic.store(m_batch.end, m_batch.sq);
                    }
                }
            }

            reduce();
        }

        void PseudoFockMultiMatrixGenerator::reduce()
        {
            const std::vector<int>& parities = m_densities.parities;

            // The matrices of all the threads, with the index of the density
            // as the last one again. Every process adds the transposes to
            // its own part.
            const auto collect = [&](auto part, la::Tensor3& result) {
                la::Tensor3 sum = part(m_workhorses.front());
                for (std::size_t i = 1; i < m_workhorses.size(); ++i)
                    sum += part(m_workhorses[i]);
                result.resize(
                    sum.dimension(1), sum.dimension(2), sum.dimension(0));
                Eigen::Map<Eigen::MatrixXd>(
                    result.data(), matrix(sum).cols(), matrix(sum).rows()) =
                    matrix(sum).transpose();
            };
            const auto add_transpose = [](la::Tensor3& A, std::size_t n, int c) {
                const Eigen::MatrixXd transpose = la::slice(A, n).transpose();
                la::slice(A, n) += c * transpose;
            };

            collect([](const WorkHorse& w) -> const auto& { return w.m_J; },
                    m_J);
            for (std::size_t n = 0; n < m_no_matrices; ++n)
                add_transpose(m_J, n, 1);
            sum_over_processes(m_J);

            for (int s = SPIN_ALPHA;
                 s <= (m_densities.polarized ? SPIN_BETA : SPIN_ALPHA);
                 ++s) {
                collect([s](const WorkHorse& w) -> const auto& {
                    return w.m_K[s];
                }, m_K[s]);
                for (std::size_t n = 0; n < parities.size(); ++n)
                    add_transpose(m_K[s], n, parities[n]);
                sum_over_processes(m_K[s]);
            }
        }

        PseudoFockMultiMatrixGenerator::WorkHorse::WorkHorse(
            std::shared_ptr<const System> system,
            std::unique_ptr<TwoElectronIntegralEngine> ie,
            IntegralCache* cache,
            std::unique_ptr<TwoElectronIntegralEngine> exchange_ie,
            IntegralCache* exchange_cache,
            const Prescreening& prescreening,
            const Densities& densities,
            const Eigen::MatrixXd& max_P_shells,
            Batch& batch,
            const BasisSetInfo& bs_info) :
            m_bs_info(bs_info),
            m_2ie(std::move(ie)),
            m_exchange_2ie(std::move(exchange_ie)),
            m_max_no_requests(m_2ie->preferred_no_requests()),
            m_cache(cache),
            m_exchange_cache(exchange_cache),
            m_prescreening(prescreening),
            m_densities(densities),
            m_max_P(new double[m_max_no_requests]),
            m_weight(new double[m_max_no_requests]),
            m_max_P_shells(max_P_shells),
            m_batch(batch)
        {
            m_requests.reserve(m_max_no_requests);

            const std::size_t max_shell_size = *std::max_element(
                m_bs_info.m_shell_sizes.begin(), m_bs_info.m_shell_sizes.end());

            const std::size_t max_shell_size2 = max_shell_size * max_shell_size;
            m_buf.resize(max_shell_size2 * max_shell_size2,
                           m_max_no_requests);
        }

        void PseudoFockMultiMatrixGenerator::WorkHorse::reset()
        {
            const la::Tensor3& P = m_densities.P[SPIN_ALPHA];
            const la::Tensor3 zero =
                la::zeros(P.dimension(0), P.dimension(1), P.dimension(2));

            m_J = zero;
            m_K[SPIN_ALPHA] = zero;
            if (m_densities.polarized)
                m_K[SPIN_BETA] = zero;
        }

        double PseudoFockMultiMatrixGenerator::WorkHorse::max_P(
            const ShellQuartetIndex& sq) const
        {
            const unsigned s1 = sq[0];
            const unsigned s2 = sq[1];
            const unsigned s3 = sq[2];
            const unsigned s4 = sq[3];

            double max = 0;

            const double P_12 = m_max_P_shells(s1, s2);
            const double P_13 = m_max_P_shells(s1, s3);
            const double P_14 = m_max_P_shells(s1, s4);
            const double P_23 = m_max_P_shells(s2, s3);
            const double P_24 = m_max_P_shells(s2, s4);
            const double P_34 = m_max_P_shells(s3, s4);

            const double P_21 = m_max_P_shells(s2, s1);
            const double P_31 = m_max_P_shells(s3, s1);
            const double P_41 = m_max_P_shells(s4, s1);
            const double P_32 = m_max_P_shells(s3, s2);
            const double P_42 = m_max_P_shells(s4, s2);
            const double P_43 = m_max_P_shells(s4, s3);

            if (P_12 > max)
                max = P_12;
            if (P_13 > max)
                max = P_13;
            if (P_14 > max)
                max = P_14;
            if (P_23 > max)
                max = P_23;
            if (P_24 > max)
                max = P_24;
            if (P_34 > max)
                max = P_34;

            if (P_21 > max)
                max = P_21;
            if (P_31 > max)
                max = P_31;
            if (P_41 > max)
                max = P_41;
            if (P_32 > max)
                max = P_32;
            if (P_42 > max)
                max = P_42;
            if (P_43 > max)
                max = P_43;

            return max;
        }

        void PseudoFockMultiMatrixGenerator::WorkHorse::run()
        {
            for (;;) {
                // pile up requests
                m_requests.clear();
                unsigned r = 0;
                {
                    std::unique_lock<std::mutex> lock(m_batch.mutex);

                    if (m_batch.begin >= m_batch.end)
                        break;

                    while (m_batch.begin < m_batch.end) {

                        // Schwartz inequality based prescreening
                        const double max_integral = m_batch.sq.max_integral();

                        m_max_P[r] = max_P(*m_batch.sq);
                        m_weight[r] = m_batch.sq.weight();

                        const double max_element =
                            std::abs(m_max_P[r] * max_integral);

                        if (max_element > m_prescreening.threshold) {

                            const Request request = {
                                *m_batch.sq, false, m_buf.col(r).data()};

                            m_requests.push_back(request);

                            r += 1;
                        }

                        ++m_batch.sq;
                        ++m_batch.begin;

                        if (r >= m_max_no_requests)
                            break;
                    }
                }

                calc(*m_2ie, m_cache);

                if (!m_exchange_2ie) {
                    for (unsigned r = 0; r < m_requests.size(); ++r)
                        partial_update<true, true>(
                            m_requests[r], m_max_P[r], m_weight[r]);
                    continue;
                }

                for (unsigned r = 0; r < m_requests.size(); ++r)
                    partial_update<true, false>(
                        m_requests[r], m_max_P[r], m_weight[r]);

                for (Request& r : m_requests)
                    r.done = false;
                calc(*m_exchange_2ie, m_exchange_cache);

                for (unsigned r = 0; r < m_requests.size(); ++r)
                    partial_update<false, true>(
                        m_requests[r], m_max_P[r], m_weight[r]);
            }
        }

        void PseudoFockMultiMatrixGenerator::WorkHorse::calc(
            const TwoElectronIntegralEngine& ie, IntegralCache* cache)
        {
            if (cache)
                cache->calc(ie, m_requests);
            else
                ie.calc(m_requests);
        }

        template <bool coulomb, bool exchange>
        void PseudoFockMultiMatrixGenerator::WorkHorse::partial_update(
            const Request& request, double max_P, double weight)
        {
            if (m_densities.parities.empty())
                partial_update<coulomb, exchange, false>(
                    request, max_P, weight);
            else
                partial_update<coulomb, exchange, true>(request, max_P, weight);
        }

        template <bool coulomb, bool exchange, bool parities>
        void PseudoFockMultiMatrixGenerator::WorkHorse::partial_update(
            const Request& request, double max_P, double weight)
        {
            const unsigned s1 = request.shells[0];
            const unsigned s2 = request.shells[1];
            const unsigned s3 = request.shells[2];
            const unsigned s4 = request.shells[3];

            const unsigned b1 = m_bs_info.m_first_contraction_in_shell[s1];
            const unsigned b2 = m_bs_info.m_first_contraction_in_shell[s2];
            const unsigned b3 = m_bs_info.m_first_contraction_in_shell[s3];
            const unsigned b4 = m_bs_info.m_first_contraction_in_shell[s4];

            const unsigned n1 = m_bs_info.m_shell_sizes[s1];
            const unsigned n2 = m_bs_info.m_shell_sizes[s2];
            const unsigned n3 = m_bs_info.m_shell_sizes[s3];
            const unsigned n4 = m_bs_info.m_shell_sizes[s4];

            const double current_threshold =
                std::abs(max_P) < 1e-20
                    ? m_prescreening.threshold / 1e-20
                    : m_prescreening.threshold / std::abs(max_P);

            const ShellQuartetType type = shell_quartet_type(request.shells[0],
                                                             request.shells[1],
                                                             request.shells[2],
                                                             request.shells[3]);

            switch (type) {
            case SHELL_QUARTET_TYPE_ABCD: {
                double* results = request.results;
                for (unsigned i = b1; i < b1 + n1; ++i)
                    for (unsigned j = b2; j < b2 + n2; ++j)
                        for (unsigned k = b3; k < b3 + n3; ++k)
                            for (unsigned l = b4; l < b4 + n4; ++l) {
                                const double g = *results++;

                                if (std::abs(g) < current_threshold)
                                    continue;

                                contract_integral<coulomb, exchange, parities>(
                                    i, j, k, l, weight * g);
                            }
                break;
            }
            case SHELL_QUARTET_TYPE_AACD: {
                for (unsigned i = b1; i < b1 + n1; ++i)
                    for (unsigned j = std::max(i, b2); j < b2 + n2; ++j)
                        for (unsigned k = b3; k < b3 + n3; ++k)
                            for (unsigned l = b4; l < b4 + n4; ++l) {
                                double g = *(request.results +
                                             ((((i - b1) * n2 + (j - b2)) * n3 +
                                               (k - b3)) *
                                              n4) +
                                             (l - b4));

                                if (std::abs(g) < current_threshold)
                                    continue;

                                if (i == j)
                                    g /= 2;

                                contract_integral<coulomb, exchange, parities>(
                                    i, j, k, l, weight * g);
                            }
                break;
            }
            case SHELL_QUARTET_TYPE_ABCC: {
                for (unsigned i = b1; i < b1 + n1; ++i)
                    for (unsigned j = b2; j < b2 + n2; ++j)
                        for (unsigned k = b3; k < b3 + n3; ++k)
                            for (unsigned l = std::max(k, b4); l < b4 + n4;
                                 ++l) {
                                double g = *(request.results +
                                             ((((i - b1) * n2 + (j - b2)) * n3 +
                                               (k - b3)) *
                                              n4) +
                                             (l - b4));

                                if (std::abs(g) < current_threshold)
                                    continue;

                                if (k == l)
                                    g *= 0.5;

                                contract_integral<coulomb, exchange, parities>(
                                    i, j, k, l, weight * g);
                            }
                break;
            }
            default: {
                for (unsigned i = b1; i < b1 + n1; ++i)
                    for (unsigned j = std::max(i, b2); j < b2 + n2; ++j) {
                        for (unsigned k = std::max(i, b3); k < b3 + n3; ++k) {
                            const unsigned l0 =
                                k == i ? std::max(j, b4) : std::max(k, b4);
                            for (unsigned l = l0; l < b4 + n4; ++l) {
                                double g = *(request.results +
                                             ((((i - b1) * n2 + (j - b2)) * n3 +
                                               (k - b3)) *
                                              n4) +
                                             (l - b4));

                                if (std::abs(g) < current_threshold)
                                    continue;

                                if (i == j)
                                    g *= 0.5;
                                if (k == l)
                                    g *= 0.5;
                                if (i == k && j == l)
                                    g *= 0.5;

                                contract_integral<coulomb, exchange, parities>(
                                    i, j, k, l, weight * g);
                            }
                        }
                    }
                break;
            }
            }
        }
    }
}
