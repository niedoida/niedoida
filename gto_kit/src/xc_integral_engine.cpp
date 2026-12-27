/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/xc_integral_engine.hpp"

#include "core_kit/spin.hpp"

#include "io_kit/logger.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/available_memory.hpp"
#include "misc_kit/dispatcher.hpp"
#include "misc_kit/threadpool.hpp"

#include <algorithm>
#include <cstring>
#include <iterator>
#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>
        RowMatrix;

    // The AO data of a block (BlockAOData) are stored point by point: rows
    // of these row-major maps are points, columns contractions.
    typedef Eigen::Map<const RowMatrix> AOMatrix;

    // sum_k a_pk b_pk for every row p
    template <typename A, typename B>
    Eigen::VectorXd row_dots(const A& a, const B& b)
    {
        return a.cwiseProduct(b).rowwise().sum();
    }

    // tau_p = 1/2 sum_j sum_kl P_kl D_j,pk D_j,pl at the np points of a block
    // of AO data, nb contractions each
    template <typename BlockAOData>
    Eigen::VectorXd kinetic_energy_density(const BlockAOData& data,
                                           Eigen::Index np,
                                           Eigen::Index nb,
                                           const Eigen::MatrixXd& P)
    {
        Eigen::VectorXd tau = Eigen::VectorXd::Zero(np);
        for (const auto* derivs :
             {&data.derivs_x, &data.derivs_y, &data.derivs_z}) {
            const AOMatrix D(derivs->get(), np, nb);
            const RowMatrix H = D * P;
            tau += 0.5 * row_dots(H, D);
        }
        return tau;
    }

    // block(i, j) = M(indices[i], indices[j]) from the lower triangle of the
    // symmetric M (indices ascending)
    void gather_block_matrix(const Eigen::MatrixXd& M,
                             const std::size_t* indices,
                             Eigen::Index n,
                             Eigen::MatrixXd& block)
    {
        block.resize(n, n);
        for (Eigen::Index j = 0; j < n; ++j) {
            const double* NIEDOIDA_RESTRICT m = &M(0, Eigen::Index(indices[j]));
            for (Eigen::Index i = j; i < n; ++i) {
                const double v = m[indices[i]];
                block(i, j) = v;
                block(j, i) = v;
            }
        }
    }

    // F += D^T diag(v) D, the lower triangle
    void add_weighted_square_lower(const AOMatrix& D,
                                   const Eigen::VectorXd& v,
                                   Eigen::MatrixXd& F)
    {
        const RowMatrix vD = v.asDiagonal() * D;
        F.triangularView<Eigen::Lower>() += D.transpose() * vD;
    }

    // the lower triangle of F = C^T B + B^T C
    void symmetric_product_lower(const AOMatrix& C,
                                 const RowMatrix& B,
                                 Eigen::MatrixXd& F)
    {
        const Eigen::MatrixXd V = C.transpose() * B;
        const Eigen::Index n = V.rows();
        F.resize(n, n);
        for (Eigen::Index j = 0; j < n; ++j)
            for (Eigen::Index i = j; i < n; ++i)
                F(i, j) = V(i, j) + V(j, i);
    }

    // M(indices[i], indices[j]) += F(i, j) over the lower triangle of F;
    // the integrators fill the lower triangles of their results, and
    // reduce() and reduce_dC() symmetrize them once all blocks are done
    void scatter_add_lower(const Eigen::MatrixXd& F,
                           const std::size_t* indices,
                           Eigen::MatrixXd& M)
    {
        const Eigen::Index n = F.rows();
        for (Eigen::Index j = 0; j < n; ++j) {
            double* NIEDOIDA_RESTRICT m = &M(0, Eigen::Index(indices[j]));
            for (Eigen::Index i = j; i < n; ++i)
                m[indices[i]] += F(i, j);
        }
    }
}

namespace niedoida {
    namespace gto {
        XCIntegralEngine::XCIntegralEngine(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<core::Grid> grid,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            const xc::XCFunctional& xc_functional,
            std::optional<std::size_t> max_cache_size,
            bool grid_response,
            std::unique_ptr<core::QuasiOneElectronIntegralEngine> non_local,
            std::size_t other_caches) :
            m_system(system),
            m_bs_info(system->basis_set),
            m_grid(std::move(grid)),
            m_xc_functional(xc_functional),
            m_polarized(false),
            m_grid_response(grid_response),
            m_non_local(std::move(non_local)),
            m_cache(max_cache_size, other_caches)
        {
            make_integrators(*ao_value_engine_factory);
        }

        XCIntegralEngine::XCIntegralEngine(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<core::Grid> grid,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            std::unique_ptr<PointData> point_data,
            std::optional<std::size_t> max_cache_size,
            bool grid_response,
            std::size_t other_caches) :
            m_system(system),
            m_bs_info(system->basis_set),
            m_grid(std::move(grid)),
            m_polarized(false),
            m_grid_response(grid_response),
            m_point_data(std::move(point_data)),
            m_cache(max_cache_size, other_caches)
        {
            make_integrators(*ao_value_engine_factory);
        }

        void XCIntegralEngine::make_integrators(
            const core::AOValueEngineFactory& ao_value_engine_factory)
        {
            m_result.xc_ints[core::SPIN_ALPHA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

            m_result.xc_ints[core::SPIN_BETA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

            m_result.xc_ints_dC[core::SPIN_ALPHA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

            m_result.xc_ints_dC[core::SPIN_BETA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

            for (std::size_t i = 0; i < misc::GlobalThreadPool::no_threads();
                 ++i) {
                m_integrators.emplace_back(m_system,
                                   *m_grid,
                                   m_xc_functional,
                                   ao_value_engine_factory.make(m_system),
                                   m_cache,
                                   m_queue,
                                   m_result,
                                   m_bs_info,
                                   m_grid_response,
                                   m_point_data.get());
            }
        }

        void XCIntegralEngine::set_density_matrix(const Eigen::MatrixXd& P_alpha,
                                                  const Eigen::MatrixXd& P_beta)
        {
            io::Log::Section section("grid integration");

            m_P[core::SPIN_ALPHA] = P_alpha;
            m_P[core::SPIN_BETA] = P_beta;

            // m_P_for_CPHF[core::SPIN_ALPHA ] = P_alpha;
            // m_P_for_CPHF[core::SPIN_BETA] = P_beta;

            // Note: I assume that no matter how the expression is actually
            // calculated, difference between _exactly_ the same matrices should
            // give _exactly_ 0. Fingers crossed...
            m_polarized = la::norm_inf(P_alpha - P_beta) != 0;

            for (std::size_t i = 0; i < misc::GlobalThreadPool::no_threads();
                 ++i)
                m_integrators[i].reset(m_P, m_P_for_CPHF, m_polarized);

            m_result.energy = 0;
            m_result.density_integral = 0;

            update();

            const double cache_hit_ratio = m_cache.hit_ratio();

            io::Log::instance().write(
                io::Logger::NORMAL, "ao_cache_hit_ratio", cache_hit_ratio);
            log_cache_size();

            const std::size_t n = m_system->no_electrons();
            const double d = m_result.density_integral - n;

            io::Log::instance().write(io::Logger::NORMAL,
                                      "absolute_grid_accuracy",
                                      -std::log10(std::abs(d)));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "relative_grid_accuracy",
                                      -std::log10(std::abs(d) / n));
            io::Log::instance().write(
                io::Logger::NORMAL, "xc_energy", m_result.energy);

            if (m_non_local) {
                m_non_local->set_density_matrix(P_alpha, P_beta);
                for (const core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA})
                    m_result.xc_ints[s] += m_non_local->integrals(s);
                m_result.energy += m_non_local->energy();
            }
        }

        void XCIntegralEngine::set_density_matrix_for_CPHF(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const Eigen::MatrixXd& P_alpha_for_CPHF,
            const Eigen::MatrixXd& P_beta_for_CPHF)
        {
            io::Log::Section section("grid integration");

            if (m_xc_functional.needs_tau())
                throw std::logic_error(
                    "the response of the exchange-correlation matrix is not "
                    "available for meta-GGA functionals");
            if (m_non_local)
                throw std::logic_error(
                    "the response of the exchange-correlation matrix is not "
                    "available for functionals with VV10");

            m_P[core::SPIN_ALPHA] = P_alpha;
            m_P[core::SPIN_BETA] = P_beta;

            m_P_for_CPHF[core::SPIN_ALPHA] = P_alpha_for_CPHF;
            m_P_for_CPHF[core::SPIN_BETA] = P_beta_for_CPHF;

            // Note: Krzyzowalismy palce przy "normalnych" macierzach
            // gestosci wiec teraz rowniez warto to zrobic.
            m_polarized = la::norm_inf(P_alpha_for_CPHF - P_beta_for_CPHF) != 0;

            for (std::size_t i = 0; i < misc::GlobalThreadPool::no_threads();
                 ++i)
                m_integrators[i].reset(m_P, m_P_for_CPHF, m_polarized);

            m_result.energy = 0;
            m_result.density_integral = 0;

            update_dC();

            const double cache_hit_ratio = m_cache.hit_ratio();

            io::Log::instance().write(
                io::Logger::NORMAL, "ao_cache_hit_ratio", cache_hit_ratio);
            log_cache_size();

            const std::size_t n = m_system->no_electrons();
            const double d = m_result.density_integral - n;

            io::Log::instance().write(io::Logger::NORMAL,
                                      "absolute_grid_accuracy",
                                      -std::log10(std::abs(d)));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "relative_grid_accuracy",
                                      -std::log10(std::abs(d) / n));
            io::Log::instance().write(
                io::Logger::NORMAL, "xc_energy", m_result.energy);
        }

        std::size_t XCIntegralEngine::default_cache_limit(
            std::optional<std::size_t> available,
            std::size_t held,
            std::size_t reserve)
        {
            if (!available)
                return std::size_t(64) << 20;

            const std::size_t all = *available + held;
            return std::min((all - std::min(all, reserve)) / 2,
                            max_default_cache_limit);
        }

        bool XCIntegralEngine::Cache::has_room(std::size_t n)
        {
            if (by_default && size + n > checked_size) {
                limit = default_cache_limit(
                    misc::available_memory(share), size, reserve);
                checked_size = size + n + (std::size_t(16) << 20);
            }

            return size + n <= limit;
        }

        void XCIntegralEngine::Cache::shrink()
        {
            limit = default_cache_limit(
                misc::available_memory(share), size, reserve);
            if (size <= limit)
                return;

            while (size > limit) {
                const auto last = std::prev(data.end());
                size -= last->second->no_bytes();
                data.erase(last);
            }
            misc::return_free_memory();
        }

        void XCIntegralEngine::log_cache_size()
        {
            if (m_cache.logged_size == m_cache.size)
                return;
            m_cache.logged_size = m_cache.size;

            const double mb = 1 << 20;
            io::Log::instance().write(io::Logger::NORMAL,
                                      "ao_cache_limit (MB)",
                                      double(m_cache.limit) / mb);
            io::Log::instance().write(io::Logger::NORMAL,
                                      "ao_cache_size (MB)",
                                      double(m_cache.size) / mb);
        }

        void XCIntegralEngine::release_cache()
        {
            m_cache.data.clear();
            m_cache.size = 0;
            m_cache.checked_size = 0;
            misc::return_free_memory();

            if (m_non_local)
                m_non_local->release_cache();
        }

        void XCIntegralEngine::run_integrators(
            std::size_t no_blocks,
            const std::function<void(Integrator&)>& work)
        {
            if (m_cache.by_default) {
                if (m_cache.share == 0) {
                    const std::size_t no_threads =
                        misc::GlobalThreadPool::no_threads();
                    m_cache.share = misc::share_of_machine(no_threads);
                    m_cache.reserve = cache_reserve(
                        m_bs_info.m_no_contractions,
                        no_threads,
                        m_cache.other_caches);
                }
                m_cache.shrink();
            }

            boost::mpi::communicator comm;
            std::unique_ptr<misc::Dispatcher> d(
                misc::dispatcher(comm, no_blocks));

            while (const misc::Dispatcher::TaskInfo task_info =
                       d->get_task()) {
                {
                    std::lock_guard<std::mutex> queue_lock(m_queue.mutex);

                    for (std::size_t b = task_info->first;
                         b < task_info->second;
                         ++b)
                        m_queue.blocks.push(b);
                }

                for (Integrator& w : m_integrators)
                    misc::GlobalThreadPool::instance().schedule(
                        [&work, &w] { work(w); });

                misc::GlobalThreadPool::instance().wait();
            }
        }

        void XCIntegralEngine::update()
        {
            m_result.xc_ints[core::SPIN_ALPHA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

            if (m_polarized) {
                m_result.xc_ints[core::SPIN_BETA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);
            }

            run_integrators(m_grid->no_blocks(), &Integrator::run);

            reduce();
        }

        void XCIntegralEngine::update_dC()
        {
            m_result.xc_ints[core::SPIN_ALPHA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

            m_result.xc_ints_dC[core::SPIN_ALPHA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

            if (m_polarized) {
                m_result.xc_ints[core::SPIN_BETA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

                m_result.xc_ints_dC[core::SPIN_BETA] = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);
            }

            run_integrators(m_grid->no_blocks(), &Integrator::run_dC);

            reduce_dC();
        }

        void XCIntegralEngine::reduce()
        {
            const std::size_t n =
                m_bs_info.m_no_contractions * m_bs_info.m_no_contractions;

            // the integrators fill the lower triangles
            m_result.xc_ints[core::SPIN_ALPHA] =
                la::symmatl(m_result.xc_ints[core::SPIN_ALPHA]);
            if (m_polarized)
                m_result.xc_ints[core::SPIN_BETA] =
                    la::symmatl(m_result.xc_ints[core::SPIN_BETA]);

            Eigen::MatrixXd partial_xc_ints = m_result.xc_ints[core::SPIN_ALPHA];

            boost::mpi::communicator comm;

            boost::mpi::all_reduce(comm,
                                   partial_xc_ints.data(),
                                   n,
                                   m_result.xc_ints[core::SPIN_ALPHA].data(),
                                   std::plus<double>());

            if (m_polarized) {
                partial_xc_ints = m_result.xc_ints[core::SPIN_BETA];

                boost::mpi::all_reduce(
                    comm,
                    partial_xc_ints.data(),
                    n,
                    m_result.xc_ints[core::SPIN_BETA].data(),
                    std::plus<double>());

            } else {
                m_result.xc_ints[core::SPIN_BETA] =
                    m_result.xc_ints[core::SPIN_ALPHA];
            }

            const double partial_energy = m_result.energy;
            boost::mpi::all_reduce(
                comm, partial_energy, m_result.energy, std::plus<double>());

            const double partial_density_integral = m_result.density_integral;
            boost::mpi::all_reduce(comm,
                                   partial_density_integral,
                                   m_result.density_integral,
                                   std::plus<double>());

            m_cache.total_no_hits = boost::mpi::all_reduce(
                comm, m_cache.no_hits.load(), std::plus<unsigned long>());
            m_cache.total_no_misses = boost::mpi::all_reduce(
                comm, m_cache.no_misses.load(), std::plus<unsigned long>());
        }

        void XCIntegralEngine::reduce_dC()
        {
            const std::size_t n =
                m_bs_info.m_no_contractions * m_bs_info.m_no_contractions;

            // the integrators fill the lower triangles
            for (core::Spin spin : {core::SPIN_ALPHA, core::SPIN_BETA}) {
                if (spin == core::SPIN_BETA && !m_polarized)
                    break;
                m_result.xc_ints[spin] = la::symmatl(m_result.xc_ints[spin]);
                m_result.xc_ints_dC[spin] =
                    la::symmatl(m_result.xc_ints_dC[spin]);
            }

            Eigen::MatrixXd partial_xc_ints = m_result.xc_ints[core::SPIN_ALPHA];

            Eigen::MatrixXd partial_xc_ints_dC =
                m_result.xc_ints_dC[core::SPIN_ALPHA];

            boost::mpi::communicator comm;

            boost::mpi::all_reduce(comm,
                                   partial_xc_ints.data(),
                                   n,
                                   m_result.xc_ints[core::SPIN_ALPHA].data(),
                                   std::plus<double>());
            boost::mpi::all_reduce(
                comm,
                partial_xc_ints_dC.data(),
                n,
                m_result.xc_ints_dC[core::SPIN_ALPHA].data(),
                std::plus<double>());

            if (m_polarized) {
                partial_xc_ints = m_result.xc_ints[core::SPIN_BETA];

                partial_xc_ints_dC = m_result.xc_ints_dC[core::SPIN_BETA];

                boost::mpi::all_reduce(
                    comm,
                    partial_xc_ints.data(),
                    n,
                    m_result.xc_ints[core::SPIN_BETA].data(),
                    std::plus<double>());
                boost::mpi::all_reduce(
                    comm,
                    partial_xc_ints_dC.data(),
                    n,
                    m_result.xc_ints_dC[core::SPIN_BETA].data(),
                    std::plus<double>());

            } else {
                m_result.xc_ints[core::SPIN_BETA] =
                    m_result.xc_ints[core::SPIN_ALPHA];
                m_result.xc_ints_dC[core::SPIN_BETA] =
                    m_result.xc_ints_dC[core::SPIN_ALPHA];
            }

            const double partial_energy = m_result.energy;
            boost::mpi::all_reduce(
                comm, partial_energy, m_result.energy, std::plus<double>());

            const double partial_density_integral = m_result.density_integral;
            boost::mpi::all_reduce(comm,
                                   partial_density_integral,
                                   m_result.density_integral,
                                   std::plus<double>());

            m_cache.total_no_hits = boost::mpi::all_reduce(
                comm, m_cache.no_hits.load(), std::plus<unsigned long>());
            m_cache.total_no_misses = boost::mpi::all_reduce(
                comm, m_cache.no_misses.load(), std::plus<unsigned long>());
        }

        void XCIntegralEngine::Integrator::reset(const Eigen::MatrixXd* const P,
                                                 bool polarized)
        {
            _P = P;
            _polarized = polarized;
            _cycle += 1;
        }

        void
        XCIntegralEngine::Integrator::reset(const Eigen::MatrixXd* const P,
                                            const Eigen::MatrixXd* const P_for_CPHF,
                                            bool polarized)
        {
            _P = P;
            _P_for_CPHF = P_for_CPHF;
            _polarized = polarized;
            _cycle += 1;
        }

        void XCIntegralEngine::Integrator::run()
        {
            for (;;) {
                std::size_t b;
                {
                    std::lock_guard<std::mutex> lock(_queue.mutex);
                    if (_queue.blocks.empty()) {
                        return;
                    }
                    b = _queue.blocks.front();
                    _queue.blocks.pop();
                }

                if (_polarized)
                    update_block_polarized(b);
                else
                    update_block_unpolarized(b);
            }
        }

        void XCIntegralEngine::Integrator::density()
        {
            for (;;) {
                std::size_t b;
                {
                    std::lock_guard<std::mutex> lock(_queue.mutex);
                    if (_queue.blocks.empty()) {
                        return;
                    }
                    b = _queue.blocks.front();
                    _queue.blocks.pop();
                }

                density_block(b);
            }
        }

        void XCIntegralEngine::Integrator::run_dC()
        {
            for (;;) {
                std::size_t b;
                {
                    std::lock_guard<std::mutex> lock(_queue.mutex);
                    if (_queue.blocks.empty()) {
                        return;
                    }
                    b = _queue.blocks.front();
                    _queue.blocks.pop();
                }

                // if (_polarized)
                //    update_block_polarized(b);
                // else
                update_block_unpolarized_dC(b);
            }
        }

        void XCIntegralEngine::Integrator::energy_gradient()
        {
            for (;;) {
                std::size_t b;
                {
                    std::lock_guard<std::mutex> lock(_queue.mutex);
                    if (_queue.blocks.empty()) {
                        return;
                    }
                    b = _queue.blocks.front();
                    _queue.blocks.pop();
                }

                if (_polarized)
                    gradient_update_block_polarized(b);
                else
                    gradient_update_block_unpolarized(b);
            }
        }

        xc::XCFunctionalData XCIntegralEngine::Integrator::evaluate(
            std::size_t b,
            Eigen::Index p,
            const xc::XCVariables& x) const
        {
            if (!_point_data)
                return _functional(x, 1);

            const auto v =
                _point_data->values.col(_point_data->first_point[b] + p);

            // a function of rho = rho_a + rho_b and gamma = gamma_aa
            // + 2 gamma_ab + gamma_bb
            xc::XCFunctionalData r;
            r.e = v(grid::VV10::ENERGY);
            r.de_dra = r.de_drb = v(grid::VV10::D_RHO);
            r.de_dgaa = r.de_dgbb = v(grid::VV10::D_GAMMA);
            r.de_dgab = 2 * v(grid::VV10::D_GAMMA);
            return r;
        }

        // The density of all electrons of a closed-shell density matrix, and
        // the square of its gradient, at the points of block b, for
        // _point_data.
        void XCIntegralEngine::Integrator::density_block(std::size_t b)
        {
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
                data = get_block_data(b, block, 1);

            const Eigen::Index np = Eigen::Index(block->size);
            const Eigen::Index nb =
                Eigen::Index(data->no_contractions / block->size);

            if (!nb)
                return;

            Eigen::MatrixXd& P = _block_data.P[core::SPIN_ALPHA];
            gather_block_matrix(
                _P[core::SPIN_ALPHA], data->indices.get(), nb, P);

            const AOMatrix C(data->values.get(), np, nb);
            const RowMatrix G = C * P;

            Eigen::VectorXd gamma = Eigen::VectorXd::Zero(np);
            for (const auto* derivs :
                 {&data->derivs_x, &data->derivs_y, &data->derivs_z})
                gamma += (4 * row_dots(G, AOMatrix(derivs->get(), np, nb)))
                             .cwiseAbs2();

            // no other thread writes to these columns
            auto density = _point_data->density.middleCols(
                _point_data->first_point[b], np);
            density.row(0) = 2 * row_dots(G, C).transpose();
            density.row(1) = gamma.transpose();
        }

        // The block routines below hold the AO data of a block as row-major
        // matrices (see AOMatrix): C_pk = phi_k(r_p) and D_j,pk =
        // d_j phi_k(r_p), with the rows the points.  With G = C P the
        // density at the points is rho_p = sum_k G_pk C_pk, the gradient of
        // the density 2 sum_k G_pk D_j,pk, and the block adds C^T B + B^T C
        // to the exchange-correlation matrix, with B_pk = v_p C_pk +
        // v_g,p (grad rho_p . D_pk).  The kinetic energy density of a spin
        // is tau_p = 1/2 sum_jk (D_j P)_pk D_j,pk, and its potential v_t adds
        // 1/2 sum_j D_j^T diag(v_t) D_j.
        void XCIntegralEngine::Integrator::update_block_polarized(std::size_t b)
        {
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            const bool gga = _functional.needs_gradient();

            std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
                data = get_block_data(b, block, gga ? 1 : 0);

            const Eigen::Index np = Eigen::Index(block->size);
            const Eigen::Index nb =
                Eigen::Index(data->no_contractions / block->size);

            if (!nb)
                return;

            const std::size_t* const indices = data->indices.get();

            Eigen::MatrixXd& P_a = _block_data.P[core::SPIN_ALPHA];
            Eigen::MatrixXd& P_b = _block_data.P[core::SPIN_BETA];
            gather_block_matrix(_P[core::SPIN_ALPHA], indices, nb, P_a);
            gather_block_matrix(_P[core::SPIN_BETA], indices, nb, P_b);

            const AOMatrix C(data->values.get(), np, nb);

            const RowMatrix G_a = C * P_a;
            const RowMatrix G_b = C * P_b;

            const Eigen::VectorXd d_a = row_dots(G_a, C);
            const Eigen::VectorXd d_b = row_dots(G_b, C);

            // gradients of the densities
            Eigen::VectorXd dx_a, dy_a, dz_a, dx_b, dy_b, dz_b;
            if (gga) {
                const AOMatrix DX(data->derivs_x.get(), np, nb);
                const AOMatrix DY(data->derivs_y.get(), np, nb);
                const AOMatrix DZ(data->derivs_z.get(), np, nb);

                dx_a = 2 * row_dots(G_a, DX);
                dy_a = 2 * row_dots(G_a, DY);
                dz_a = 2 * row_dots(G_a, DZ);

                dx_b = 2 * row_dots(G_b, DX);
                dy_b = 2 * row_dots(G_b, DY);
                dz_b = 2 * row_dots(G_b, DZ);
            }

            // kinetic energy densities
            const bool mgga = _functional.needs_tau();
            Eigen::VectorXd tau_a, tau_b, vvt_a, vvt_b;
            if (mgga) {
                tau_a = kinetic_energy_density(*data, np, nb, P_a);
                tau_b = kinetic_energy_density(*data, np, nb, P_b);
                vvt_a.resize(np);
                vvt_b.resize(np);
            }

            Eigen::VectorXd vv_a(np), vv_b(np);
            Eigen::VectorXd vvg_aa, vvg_ab, vvg_bb;
            if (gga) {
                vvg_aa.resize(np);
                vvg_ab.resize(np);
                vvg_bb.resize(np);
            }

            double energy = 0, density_integral = 0;

            for (Eigen::Index p = 0; p < np; ++p) {
                const double rho_a = std::max(d_a(p), 0.0);
                const double rho_b = std::max(d_b(p), 0.0);
                const double w = block->weights[p];

                xc::XCVariables x;
                x.rhoa = rho_a;
                x.rhob = rho_b;
                if (gga) {
                    x.gammaaa =
                        dx_a(p) * dx_a(p) + dy_a(p) * dy_a(p) + dz_a(p) * dz_a(p);
                    x.gammaab =
                        dx_a(p) * dx_b(p) + dy_a(p) * dy_b(p) + dz_a(p) * dz_b(p);
                    x.gammabb =
                        dx_b(p) * dx_b(p) + dy_b(p) * dy_b(p) + dz_b(p) * dz_b(p);
                }
                if (mgga) {
                    x.taua = tau_a(p);
                    x.taub = tau_b(p);
                }

                const xc::XCFunctionalData functional = _functional(x, 1);

                if (gga) {
                    vvg_aa(p) = 2 * functional.de_dgaa * w;
                    vvg_ab(p) = functional.de_dgab * w;
                    vvg_bb(p) = 2 * functional.de_dgbb * w;
                }
                if (mgga) {
                    vvt_a(p) = 0.5 * functional.de_dta * w;
                    vvt_b(p) = 0.5 * functional.de_dtb * w;
                }

                vv_a(p) = 0.5 * functional.de_dra * w;
                vv_b(p) = 0.5 * functional.de_drb * w;

                energy += functional.e * w;
                density_integral += (rho_a + rho_b) * w;
            }

            RowMatrix B_a(np, nb), B_b(np, nb);
            if (gga) {
                const AOMatrix DX(data->derivs_x.get(), np, nb);
                const AOMatrix DY(data->derivs_y.get(), np, nb);
                const AOMatrix DZ(data->derivs_z.get(), np, nb);

                // grad rho_s . grad phi_k at a point
                Eigen::RowVectorXd t_a(nb), t_b(nb);
                for (Eigen::Index p = 0; p < np; ++p) {
                    t_a.noalias() = dx_a(p) * DX.row(p) + dy_a(p) * DY.row(p) +
                                    dz_a(p) * DZ.row(p);
                    t_b.noalias() = dx_b(p) * DX.row(p) + dy_b(p) * DY.row(p) +
                                    dz_b(p) * DZ.row(p);
                    B_a.row(p) = vv_a(p) * C.row(p) + vvg_aa(p) * t_a +
                                 vvg_ab(p) * t_b;
                    B_b.row(p) = vv_b(p) * C.row(p) + vvg_ab(p) * t_a +
                                 vvg_bb(p) * t_b;
                }
            } else {
                B_a.noalias() = vv_a.asDiagonal() * C;
                B_b.noalias() = vv_b.asDiagonal() * C;
            }

            Eigen::MatrixXd& F_a = _block_data.xc_ints[core::SPIN_ALPHA];
            Eigen::MatrixXd& F_b = _block_data.xc_ints[core::SPIN_BETA];
            symmetric_product_lower(C, B_a, F_a);
            symmetric_product_lower(C, B_b, F_b);

            if (mgga)
                for (const auto* derivs :
                     {&data->derivs_x, &data->derivs_y, &data->derivs_z}) {
                    const AOMatrix D(derivs->get(), np, nb);
                    add_weighted_square_lower(D, vvt_a, F_a);
                    add_weighted_square_lower(D, vvt_b, F_b);
                }

            // propagate the block integrals to global matrices
            std::lock_guard<std::mutex> lock(_result.mutex);

            _result.energy += energy;
            _result.density_integral += density_integral;

            scatter_add_lower(F_a, indices, _result.xc_ints[core::SPIN_ALPHA]);
            scatter_add_lower(F_b, indices, _result.xc_ints[core::SPIN_BETA]);
        }

        void
        XCIntegralEngine::Integrator::update_block_unpolarized(std::size_t b)
        {
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            const bool gga = needs_gradient();

            std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
                data = get_block_data(b, block, gga ? 1 : 0);

            const Eigen::Index np = Eigen::Index(block->size);
            const Eigen::Index nb =
                Eigen::Index(data->no_contractions / block->size);

            if (!nb)
                return;

            const std::size_t* const indices = data->indices.get();

            Eigen::MatrixXd& P = _block_data.P[core::SPIN_ALPHA];
            gather_block_matrix(_P[core::SPIN_ALPHA], indices, nb, P);

            const AOMatrix C(data->values.get(), np, nb);

            const RowMatrix G = C * P;

            // density
            const Eigen::VectorXd d = row_dots(G, C);

            // density gradient
            Eigen::VectorXd dx, dy, dz;
            if (gga) {
                const AOMatrix DX(data->derivs_x.get(), np, nb);
                const AOMatrix DY(data->derivs_y.get(), np, nb);
                const AOMatrix DZ(data->derivs_z.get(), np, nb);

                dx = 2 * row_dots(G, DX);
                dy = 2 * row_dots(G, DY);
                dz = 2 * row_dots(G, DZ);
            }

            // kinetic energy density of either spin
            const bool mgga = _functional.needs_tau();
            Eigen::VectorXd tau, vvt;
            if (mgga) {
                tau = kinetic_energy_density(*data, np, nb, P);
                vvt.resize(np);
            }

            Eigen::VectorXd vv(np), vvg;
            if (gga)
                vvg.resize(np);

            double energy = 0, density_integral = 0;

            for (Eigen::Index p = 0; p < np; ++p) {
                const double rho = std::max(d(p), 0.0);
                const double w = block->weights[p];

                const double gamma =
                    gga ? dx(p) * dx(p) + dy(p) * dy(p) + dz(p) * dz(p) : 0;
                const double tau_p = mgga ? tau(p) : 0;

                const xc::XCFunctionalData functional = evaluate(
                    b, p, {rho, rho, gamma, gamma, gamma, tau_p, tau_p});

                if (gga)
                    vvg(p) = (2 * functional.de_dgaa + functional.de_dgab) * w;
                if (mgga)
                    vvt(p) = 0.5 * functional.de_dta * w;

                vv(p) = 0.5 * functional.de_dra * w;

                energy += functional.e * w;
                density_integral += 2 * rho * w;
            }

            RowMatrix B(np, nb);
            if (gga) {
                const AOMatrix DX(data->derivs_x.get(), np, nb);
                const AOMatrix DY(data->derivs_y.get(), np, nb);
                const AOMatrix DZ(data->derivs_z.get(), np, nb);

                for (Eigen::Index p = 0; p < np; ++p)
                    B.row(p) = vv(p) * C.row(p) +
                               vvg(p) * (dx(p) * DX.row(p) + dy(p) * DY.row(p) +
                                         dz(p) * DZ.row(p));
            } else {
                B.noalias() = vv.asDiagonal() * C;
            }

            Eigen::MatrixXd& F = _block_data.xc_ints[core::SPIN_ALPHA];
            symmetric_product_lower(C, B, F);

            if (mgga)
                for (const auto* derivs :
                     {&data->derivs_x, &data->derivs_y, &data->derivs_z})
                    add_weighted_square_lower(
                        AOMatrix(derivs->get(), np, nb), vvt, F);

            // propagate the block integrals to global matrices
            std::lock_guard<std::mutex> lock(_result.mutex);

            _result.energy += energy;
            _result.density_integral += density_integral;

            scatter_add_lower(F, indices, _result.xc_ints[core::SPIN_ALPHA]);
        }

        void
        XCIntegralEngine::Integrator::update_block_unpolarized_dC(std::size_t b)
        {
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            const bool gga = _functional.needs_gradient();

            std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
                data = get_block_data(b, block, gga ? 1 : 0);

            const Eigen::Index np = Eigen::Index(block->size);
            const Eigen::Index nb =
                Eigen::Index(data->no_contractions / block->size);

            if (!nb)
                return;

            const std::size_t* const indices = data->indices.get();

            Eigen::MatrixXd& P = _block_data.P[core::SPIN_ALPHA];
            Eigen::MatrixXd& P_dC = _block_data.P_for_CPHF[core::SPIN_ALPHA];
            gather_block_matrix(_P[core::SPIN_ALPHA], indices, nb, P);
            gather_block_matrix(_P_for_CPHF[core::SPIN_ALPHA], indices, nb, P_dC);

            const AOMatrix C(data->values.get(), np, nb);

            const RowMatrix G = C * P;
            const RowMatrix G_dC = C * P_dC;

            // density
            const Eigen::VectorXd d = row_dots(G, C);
            const Eigen::VectorXd d_dC = row_dots(G_dC, C);

            // density gradient
            Eigen::VectorXd dx, dy, dz;
            if (gga) {
                const AOMatrix DX(data->derivs_x.get(), np, nb);
                const AOMatrix DY(data->derivs_y.get(), np, nb);
                const AOMatrix DZ(data->derivs_z.get(), np, nb);

                dx = 2 * row_dots(G, DX);
                dy = 2 * row_dots(G, DY);
                dz = 2 * row_dots(G, DZ);
            }

            Eigen::VectorXd vv(np), vv_dC(np), vvg;
            if (gga)
                vvg.resize(np);

            double energy = 0, density_integral = 0;

            for (Eigen::Index p = 0; p < np; ++p) {
                const double rho = std::max(d(p), 0.0);
                const double w = block->weights[p];

                const double gamma =
                    gga ? dx(p) * dx(p) + dy(p) * dy(p) + dz(p) * dz(p) : 0;

                xc::XCFunctionalData functional = _functional(
                    {rho, rho, gamma, gamma, gamma, 0, 0}, gga ? 1 : 2);

                if (gga)
                    vvg(p) = (2 * functional.de_dgaa + functional.de_dgab) * w;

                vv(p) = 0.5 * functional.de_dra * w;
                vv_dC(p) = 0.5 * functional.d2e_drara * w * d_dC(p);

                energy += functional.e * w;
                density_integral += 2 * rho * w;
            }

            RowMatrix B(np, nb);
            if (gga) {
                const AOMatrix DX(data->derivs_x.get(), np, nb);
                const AOMatrix DY(data->derivs_y.get(), np, nb);
                const AOMatrix DZ(data->derivs_z.get(), np, nb);

                for (Eigen::Index p = 0; p < np; ++p)
                    B.row(p) = vv(p) * C.row(p) +
                               vvg(p) * (dx(p) * DX.row(p) + dy(p) * DY.row(p) +
                                         dz(p) * DZ.row(p));
            } else {
                B.noalias() = vv.asDiagonal() * C;
            }

            RowMatrix B_dC(np, nb);
            B_dC.noalias() = vv_dC.asDiagonal() * C;

            Eigen::MatrixXd& F = _block_data.xc_ints[core::SPIN_ALPHA];
            Eigen::MatrixXd& F_dC = _block_data.xc_ints_dC[core::SPIN_ALPHA];
            symmetric_product_lower(C, B, F);
            symmetric_product_lower(C, B_dC, F_dC);

            // propagate the block integrals to global matrices
            std::lock_guard<std::mutex> lock(_result.mutex);

            _result.energy += energy;
            _result.density_integral += density_integral;

            scatter_add_lower(F, indices, _result.xc_ints[core::SPIN_ALPHA]);
            scatter_add_lower(F_dC, indices, _result.xc_ints_dC[core::SPIN_ALPHA]);
        }

        std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
        XCIntegralEngine::Integrator::get_block_data(
            std::size_t block_idx,
            std::shared_ptr<const core::Grid::Block> block,
            unsigned deriv_order)
        {
            const double threshold =
                grid::xc_ao_threshold(block->no_atom_points);

            // fast path for all cycles except the first one
            if (_cycle > 1) {
                // retrieve or create block AO data, cache if possible
                BlockAODataCache::const_iterator i =
                    _cache.data.find(block_idx);

                if (i != _cache.data.end() &&
                    (deriv_order > 0 && !i->second->derivs_x.get()))
                    i = _cache.data.end();

                if (i != _cache.data.end() &&
                    (deriv_order > 1 && !i->second->derivs_xx.get()))
                    i = _cache.data.end();

                if (i != _cache.data.end()) {
                    _cache.no_hits += 1;
                    return std::shared_ptr<
                        const grid::GridIntegralImplementation::BlockAOData>(
                        (*i).second);
                }

                _cache.no_misses += 1;
                return block_ao_data(*block, threshold, deriv_order);
            }

            // slow path with synchronization and an attempt to cache new data
            {
                std::lock_guard<std::mutex> lock(_cache.mutex);

                // retrieve or create block AO data, cache if possible
                BlockAODataCache::const_iterator i =
                    _cache.data.find(block_idx);

                if (i != _cache.data.end() &&
                    (deriv_order > 0 && !i->second->derivs_x.get()))
                    i = _cache.data.end();

                if (i != _cache.data.end() &&
                    (deriv_order > 1 && !i->second->derivs_xx.get()))
                    i = _cache.data.end();

                if (i != _cache.data.end()) {
                    _cache.no_hits += 1;
                    return std::shared_ptr<
                        const GridIntegralImplementation::BlockAOData>(
                        (*i).second);
                }
            }

            std::shared_ptr<const GridIntegralImplementation::BlockAOData>
                data = block_ao_data(*block, threshold, deriv_order);

            {
                const std::size_t n = data->no_bytes();

                std::lock_guard<std::mutex> lock(_cache.mutex);
                _cache.no_misses += 1;

                // a block held without the derivatives needed here stays as
                // it is
                if (_cache.has_room(n) &&
                    _cache.data.insert(std::make_pair(block_idx, data)).second)
                    _cache.size += n;
            }

            return data;
        }

        // The exchange-correlation energy of a closed-shell density
        // rho = 2 rho_a, rho_a = sum_kl P_kl phi_k phi_l, is
        //
        //   E = sum_p w_p e(rho_a(r_p), rho_a(r_p), gamma(r_p), ...),
        //
        // with gamma = |grad rho_a|^2.  Moving the atom b at fixed density
        // matrix moves the contractions phi_k centred on it, k in b, so at
        // fixed grid
        //
        //   dE/dR_b = sum_p w_p (2 de/drho_a drho_a/dR_b
        //                        + (2 de/dgamma_aa + de/dgamma_ab)
        //                          dgamma/dR_b),
        //   drho_a/dR_b = -2 sum_{k in b} G_pk grad phi_k,
        //   dgamma/dR_b = -4 sum_{k in b} (G_pk hess phi_k grad rho_a
        //                                  + grad phi_k (grad rho_a . H_pk)),
        //
        // where G = C P and H_j = D_j P with C_pk = phi_k(r_p) and D_j,pk
        // = d_j phi_k(r_p).  A meta-GGA adds 2 de/dtau_a dtau_a/dR_b, with
        //
        //   tau_a = 1/2 sum_jk H_j,pk D_j,pk,
        //   dtau_a/dR_b = -sum_{k in b} sum_j H_j,pk d_j grad phi_k.
        //
        // The points of an atomic grid, however, move with their atom A and
        // their weights depend on the positions of all atoms.  Since
        // translating the whole molecule changes nothing, the contribution
        // of the points of A to dE/dR_A is minus the sum of their
        // contributions to the other atoms, which accounts for the movement
        // of the points (Johnson, Gill and Pople, J. Chem. Phys. 98, 5612
        // (1993)), and the derivatives of the weights add
        // sum_p e_p dw_p/dR_b.
        void XCIntegralEngine::Integrator::gradient_update_block_unpolarized(
            std::size_t b)
        {
            // initialize block-specific data
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            const bool gga = needs_gradient();

            // retrieve AO data
            std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
                data = get_block_data(b, block, gga ? 2 : 1);

            const std::size_t no_points = block->size;
            const std::size_t no_block_contractions =
                data->no_contractions / no_points;

            if (!no_block_contractions)
                return;

            for (std::size_t c = 0; c < no_block_contractions; ++c)
                _block_data.b2g_map[c] = data->indices[c];

            gather_block_matrix(_P[core::SPIN_ALPHA],
                                data->indices.get(),
                                Eigen::Index(no_block_contractions),
                                _block_data.P[core::SPIN_ALPHA]);

            const Eigen::MatrixXd& P = _block_data.P[core::SPIN_ALPHA];

            auto ao_matrix = [&](const std::unique_ptr<double[]>& v) {
                return AOMatrix(v.get(), no_points, no_block_contractions);
            };

            const AOMatrix C = ao_matrix(data->values);
            const AOMatrix D[3] = {ao_matrix(data->derivs_x),
                                   ao_matrix(data->derivs_y),
                                   ao_matrix(data->derivs_z)};

            const RowMatrix G = C * P;

            // density and its gradient
            const Eigen::VectorXd rho = row_dots(G, C);
            Eigen::MatrixXd grad_rho;

            if (gga) {
                grad_rho.resize(no_points, 3);
                for (int j = 0; j < 3; ++j)
                    grad_rho.col(j) = 2 * row_dots(G, D[j]);
            }

            // D_j P and the kinetic energy density of either spin
            const bool mgga = _functional.needs_tau();
            RowMatrix H[3];
            Eigen::VectorXd tau, v_tau;
            if (gga)
                for (int j = 0; j < 3; ++j)
                    H[j] = D[j] * P;
            if (mgga) {
                tau = Eigen::VectorXd::Zero(no_points);
                for (int j = 0; j < 3; ++j)
                    tau += 0.5 * row_dots(H[j], D[j]);
                v_tau.resize(no_points);
            }

            // functional
            Eigen::VectorXd e(no_points);
            Eigen::VectorXd v_rho(no_points);
            Eigen::VectorXd v_gamma;
            if (gga)
                v_gamma.resize(no_points);

            for (std::size_t p = 0; p < no_points; ++p) {
                const double rho_p = std::max(rho(p), 0.0);
                const double w = block->weights[p];

                const double gamma =
                    gga ? grad_rho.row(p).squaredNorm() : 0;
                const double tau_p = mgga ? tau(p) : 0;

                const xc::XCFunctionalData functional = evaluate(
                    b,
                    Eigen::Index(p),
                    {rho_p, rho_p, gamma, gamma, gamma, tau_p, tau_p});

                e(p) = functional.e;
                v_rho(p) = 2 * functional.de_dra * w;
                if (gga)
                    v_gamma(p) =
                        (2 * functional.de_dgaa + functional.de_dgab) * w;
                if (mgga)
                    v_tau(p) = 2 * functional.de_dta * w;
            }

            // derivatives of the energy with respect to the centres of the
            // contractions, 3 x no_block_contractions
            Eigen::MatrixXd dc(3, no_block_contractions);

            {
                const RowMatrix vG = v_rho.asDiagonal() * G;
                for (int x = 0; x < 3; ++x)
                    dc.row(x) = -2 * vG.cwiseProduct(D[x]).colwise().sum();
            }

            if (gga) {
                const AOMatrix D2[6] = {ao_matrix(data->derivs_xx),
                                        ao_matrix(data->derivs_xy),
                                        ao_matrix(data->derivs_xz),
                                        ao_matrix(data->derivs_yy),
                                        ao_matrix(data->derivs_yz),
                                        ao_matrix(data->derivs_zz)};

                // index of d_x d_y phi in D2
                static const int xy[3][3] = {{0, 1, 2}, {1, 3, 4}, {2, 4, 5}};

                // grad rho_a . H_pk
                RowMatrix t = RowMatrix::Zero(no_points, no_block_contractions);
                for (int j = 0; j < 3; ++j)
                    t += grad_rho.col(j).asDiagonal() * H[j];

                const RowMatrix vG = v_gamma.asDiagonal() * G;
                const RowMatrix vt = v_gamma.asDiagonal() * t;

                for (int x = 0; x < 3; ++x) {
                    // hess phi_k grad rho_a
                    RowMatrix h =
                        RowMatrix::Zero(no_points, no_block_contractions);
                    for (int j = 0; j < 3; ++j)
                        h += grad_rho.col(j).asDiagonal() * D2[xy[x][j]];

                    dc.row(x) -= 4 * (vG.cwiseProduct(h).colwise().sum() +
                                      vt.cwiseProduct(D[x]).colwise().sum());

                    if (mgga)
                        for (int j = 0; j < 3; ++j)
                            dc.row(x) -= (v_tau.asDiagonal() * H[j])
                                             .cwiseProduct(D2[xy[x][j]])
                                             .colwise()
                                             .sum();
                }
            }

            if (_point_data) {
                // the energy depends on the weights, and on the coordinates
                // of the points at fixed density, through the sums over the
                // points too
                const auto values =
                    _point_data->values.middleCols(_point_data->first_point[b],
                                                   Eigen::Index(no_points));
                e = values.row(grid::VV10::D_WEIGHT).transpose();
                const Eigen::Vector3d dr =
                    values.middleRows<3>(grid::VV10::D_X) * block->weights;
                add_block_gradient(*block, dc, e, dr);
            } else {
                add_block_gradient(*block, dc, e);
            }
        }

        // For a spin-polarized density, with rho_s = sum_kl P_s,kl phi_k
        // phi_l and gamma_st = grad rho_s . grad rho_t, the same steps give
        //
        //   dE/dR_b = sum_p w_p sum_s (de/drho_s drho_s/dR_b
        //                              + u_s . d grad rho_s/dR_b),
        //   u_a = 2 de/dgamma_aa grad rho_a + de/dgamma_ab grad rho_b,
        //   d grad rho_s/dR_b = -2 sum_{k in b} (G_s,pk hess phi_k
        //                                     + grad phi_k H_s,pk),
        //
        // and de/dtau_s dtau_s/dR_b in a meta-GGA, with u_b likewise,
        // G_s = C P_s and H_s,j = D_j P_s, which for
        // P_a = P_b is the closed-shell expression above.
        void XCIntegralEngine::Integrator::gradient_update_block_polarized(
            std::size_t b)
        {
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            const bool gga = _functional.needs_gradient();

            std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
                data = get_block_data(b, block, gga ? 2 : 1);

            const std::size_t no_points = block->size;
            const std::size_t no_block_contractions =
                data->no_contractions / no_points;

            if (!no_block_contractions)
                return;

            for (std::size_t c = 0; c < no_block_contractions; ++c)
                _block_data.b2g_map[c] = data->indices[c];

            for (int s = 0; s < 2; ++s)
                gather_block_matrix(_P[s],
                                    data->indices.get(),
                                    Eigen::Index(no_block_contractions),
                                    _block_data.P[s]);

            const Eigen::MatrixXd* const P = _block_data.P;

            auto ao_matrix = [&](const std::unique_ptr<double[]>& v) {
                return AOMatrix(v.get(), no_points, no_block_contractions);
            };

            const AOMatrix C = ao_matrix(data->values);
            const AOMatrix D[3] = {ao_matrix(data->derivs_x),
                                   ao_matrix(data->derivs_y),
                                   ao_matrix(data->derivs_z)};

            const RowMatrix G[2] = {C * P[0], C * P[1]};

            // the spin densities and their gradients
            Eigen::VectorXd rho[2];
            Eigen::MatrixXd grad_rho[2];

            for (int s = 0; s < 2; ++s) {
                rho[s] = row_dots(G[s], C);

                if (gga) {
                    grad_rho[s].resize(no_points, 3);
                    for (int j = 0; j < 3; ++j)
                        grad_rho[s].col(j) = 2 * row_dots(G[s], D[j]);
                }
            }

            // H_s,j and the kinetic energy densities
            const bool mgga = _functional.needs_tau();
            RowMatrix H[2][3];
            Eigen::VectorXd tau[2], v_tau[2];
            for (int s = 0; s < 2; ++s) {
                if (gga)
                    for (int j = 0; j < 3; ++j)
                        H[s][j] = D[j] * P[s];
                if (mgga) {
                    tau[s] = Eigen::VectorXd::Zero(no_points);
                    for (int j = 0; j < 3; ++j)
                        tau[s] += 0.5 * row_dots(H[s][j], D[j]);
                    v_tau[s].resize(no_points);
                }
            }

            // functional: e, w de/drho_s, w u_s and w de/dtau_s
            Eigen::VectorXd e(no_points);
            Eigen::VectorXd v_rho[2] = {Eigen::VectorXd(no_points),
                                        Eigen::VectorXd(no_points)};
            Eigen::MatrixXd u[2];
            if (gga) {
                u[0].resize(no_points, 3);
                u[1].resize(no_points, 3);
            }

            for (std::size_t p = 0; p < no_points; ++p) {
                const double rho_a = std::max(rho[0](p), 0.0);
                const double rho_b = std::max(rho[1](p), 0.0);
                const double w = block->weights[p];

                xc::XCVariables x;
                x.rhoa = rho_a;
                x.rhob = rho_b;
                if (gga) {
                    x.gammaaa = grad_rho[0].row(p).squaredNorm();
                    x.gammaab = grad_rho[0].row(p).dot(grad_rho[1].row(p));
                    x.gammabb = grad_rho[1].row(p).squaredNorm();
                }
                if (mgga) {
                    x.taua = tau[0](p);
                    x.taub = tau[1](p);
                }

                const xc::XCFunctionalData functional = _functional(x, 1);

                if (gga) {
                    const auto ga = grad_rho[0].row(p);
                    const auto gb = grad_rho[1].row(p);

                    u[0].row(p) = w * (2 * functional.de_dgaa * ga +
                                       functional.de_dgab * gb);
                    u[1].row(p) = w * (2 * functional.de_dgbb * gb +
                                       functional.de_dgab * ga);
                }
                if (mgga) {
                    v_tau[0](p) = functional.de_dta * w;
                    v_tau[1](p) = functional.de_dtb * w;
                }

                e(p) = functional.e;
                v_rho[0](p) = functional.de_dra * w;
                v_rho[1](p) = functional.de_drb * w;
            }

            // derivatives of the energy with respect to the centres of the
            // contractions, 3 x no_block_contractions
            Eigen::MatrixXd dc =
                Eigen::MatrixXd::Zero(3, no_block_contractions);

            for (int s = 0; s < 2; ++s) {
                const RowMatrix vG = v_rho[s].asDiagonal() * G[s];
                for (int x = 0; x < 3; ++x)
                    dc.row(x) -= 2 * vG.cwiseProduct(D[x]).colwise().sum();
            }

            if (gga) {
                const AOMatrix D2[6] = {ao_matrix(data->derivs_xx),
                                        ao_matrix(data->derivs_xy),
                                        ao_matrix(data->derivs_xz),
                                        ao_matrix(data->derivs_yy),
                                        ao_matrix(data->derivs_yz),
                                        ao_matrix(data->derivs_zz)};

                // index of d_x d_y phi in D2
                static const int xy[3][3] = {{0, 1, 2}, {1, 3, 4}, {2, 4, 5}};

                for (int s = 0; s < 2; ++s) {
                    // u_s . H_s,pk
                    RowMatrix t =
                        RowMatrix::Zero(no_points, no_block_contractions);
                    for (int j = 0; j < 3; ++j)
                        t += u[s].col(j).asDiagonal() * H[s][j];

                    for (int x = 0; x < 3; ++x) {
                        // hess phi_k u_s
                        RowMatrix h =
                            RowMatrix::Zero(no_points, no_block_contractions);
                        for (int j = 0; j < 3; ++j)
                            h += u[s].col(j).asDiagonal() * D2[xy[x][j]];

                        dc.row(x) -= 2 * (G[s].cwiseProduct(h).colwise().sum() +
                                          t.cwiseProduct(D[x]).colwise().sum());

                        if (mgga)
                            for (int j = 0; j < 3; ++j)
                                dc.row(x) -= (v_tau[s].asDiagonal() * H[s][j])
                                                 .cwiseProduct(D2[xy[x][j]])
                                                 .colwise()
                                                 .sum();
                    }
                }
            }

            add_block_gradient(*block, dc, e);
        }

        // Adds the derivatives dc (3 x the contractions of the block) with
        // respect to the centres of the contractions to the gradient,
        // together with the grid response: the movement of the points of
        // the block and the derivatives of their weights, e being the
        // energy density at the points, the derivative of the energy with
        // respect to the weight.  dr is the derivative with respect to a
        // movement of all points of the block at fixed density, which is zero
        // unless the functional is non-local.
        void XCIntegralEngine::Integrator::add_block_gradient(
            const core::Grid::Block& block,
            const Eigen::MatrixXd& dc,
            const Eigen::VectorXd& e,
            const Eigen::Vector3d& dr)
        {
            // all atoms of the system; set up by
            // XCIntegralEngine::energy_gradient before the integrators run
            const Eigen::Index no_atoms = _result.energy_gradient.cols();

            Eigen::MatrixXd de = Eigen::MatrixXd::Zero(3, no_atoms);

            for (Eigen::Index k = 0; k < dc.cols(); ++k)
                de.col(_contraction_atoms[_block_data.b2g_map[k]]) += dc.col(k);

            if (_grid_response && _grid.has_weight_gradient() &&
                block.atom != core::Grid::NO_ATOM) {
                // movement of the points
                const Eigen::Vector3d total = de.rowwise().sum();
                de.col(block.atom) += dr - total;

                // derivatives of the weights
                _grid.add_weight_gradient(block, e.data(), de);
            }

            // propagate the block integrals to global matrices
            std::lock_guard<std::mutex> lock(_result.mutex);

            _result.energy_gradient += de;
        }

        Eigen::MatrixXd
        XCIntegralEngine::energy_gradient(const std::vector<unsigned>& atoms)
        {
            const std::size_t no_atoms = m_system->atoms.size();

            m_result.energy_gradient = Eigen::MatrixXd::Zero(3, no_atoms);

            // m_result.energy_gradient is shared by all integrators: they
            // add to it, and may not reset it.
            run_integrators(m_grid->no_blocks(), &Integrator::energy_gradient);

            boost::mpi::communicator comm;

            // the blocks are distributed among the processes
            const Eigen::MatrixXd partial_gradient = m_result.energy_gradient;
            boost::mpi::all_reduce(comm,
                                   partial_gradient.data(),
                                   static_cast<int>(partial_gradient.size()),
                                   m_result.energy_gradient.data(),
                                   std::plus<double>());

            Eigen::MatrixXd gradient(3, atoms.size());
            for (std::size_t a = 0; a < atoms.size(); ++a)
                gradient.col(a) = m_result.energy_gradient.col(atoms[a]);

            if (m_non_local)
                gradient += m_non_local->energy_gradient(atoms);

            return gradient;
        }
    }
}
