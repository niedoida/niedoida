/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/xc_kernel_generator.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"
#include "misc_kit/dispatcher.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    using namespace niedoida;

    const double threshold = 1e-10;

    inline std::size_t _index(core::Spin s1, core::Spin s2) { return s1 + s2; }
}

namespace niedoida {
    namespace td {
        XCMultiKernelGenerator::XCMultiKernelGenerator(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<core::Grid> grid,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            xc::XCFunctional xc_functional,
            std::size_t max_cache_size) :
            GridIntegralImplementation(system,
                                       ao_value_engine_factory->make(system)),
            m_system(system),
            m_grid(std::move(grid)),
            m_polarized(false),
            m_cache(max_cache_size)
        {
            for (std::size_t i = 0; i < misc::GlobalThreadPool::no_threads();
                 ++i)
                m_integrators.emplace_back(system,
                                   *m_grid,
                                   xc_functional,
                                   ao_value_engine_factory->make(system),
                                   m_P,
                                   m_fake_P,
                                   m_cache,
                                   m_queue,
                                   m_result);
        }

        void XCMultiKernelGenerator::set_density_matrix(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const std::vector<la::Tensor3>& fake_P,
            bool spin_resolved)
        {
            io::Log::Section section("grid integration");

            m_P.resize(P_alpha.rows(), P_alpha.cols(), 2);
            la::slice(m_P, core::SPIN_ALPHA) = P_alpha;
            la::slice(m_P, core::SPIN_BETA) = P_beta;

            m_no_matrices = fake_P[core::SPIN_ALPHA].dimension(2);

            m_fake_P.resize(2);
            m_result.xc_ints.resize(3);

            m_fake_P = fake_P;

            m_result.xc_ints[0] =
                la::zeros(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions, m_no_matrices);
            m_result.xc_ints[1] =
                la::zeros(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions, m_no_matrices);
            m_result.xc_ints[2] =
                la::zeros(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions, m_no_matrices);

            m_result.density_integral = 0;

            // the closed-shell kernel blocks apply to one perturbation
            // density and an unpolarized ground state; anything else needs
            // the spin-resolved response potentials
            if (!spin_resolved && la::norm_inf(P_alpha - P_beta) != 0)
                throw std::logic_error(
                    "XCMultiKernelGenerator: a spin-polarized ground state "
                    "needs the spin-resolved response potentials");

            m_polarized = spin_resolved;

            for (Integrator& i : m_integrators)
                i.reset(m_polarized);

            update();

            // For an unpolarized density the integrators compute only the
            // alpha-alpha and alpha-beta blocks; the beta-beta block equals
            // the alpha-alpha one.  Spin resolved, the alpha-alpha and
            // beta-beta slots hold dV_alpha and dV_beta.
            if (!m_polarized)
                m_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)] =
                    m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)];

            const double cache_hit_ratio =
                double(m_cache.no_hits) / (m_cache.no_hits + m_cache.no_misses);

            io::Log::instance().write(
                io::Logger::DEBUG, "ao_cache_hit_ratio", cache_hit_ratio);

            const std::size_t no_electrons = m_system->no_electrons();
            const double d = m_result.density_integral - no_electrons;

            io::Log::instance().write(io::Logger::NORMAL,
                                      "absolute_grid_accuracy",
                                      -std::log10(std::abs(d)));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "relative_grid_accuracy",
                                      -std::log10(std::abs(d) / no_electrons));
        }

        void XCMultiKernelGenerator::update()
        {
            {
                std::unique_ptr<misc::Dispatcher> d(
                    misc::dispatcher(m_grid->no_blocks()));

                while (const misc::Dispatcher::TaskInfo task_info =
                           d->get_task()) {
                    {
                        std::lock_guard<std::mutex> queue_lock(m_queue.mutex);

                        for (std::size_t b = task_info->first;
                             b < task_info->second;
                             ++b)
                            m_queue.blocks.push(b);
                    }

                    for (Integrator& w : m_integrators) {
                        misc::ThreadPool::Task t(
                            std::bind(&Integrator::run, &w));
                        misc::GlobalThreadPool::instance().schedule(t);
                    }

                    misc::GlobalThreadPool::instance().wait();
                }
            }

            reduce();
        }

        void XCMultiKernelGenerator::reduce()
        {
            boost::mpi::communicator comm;

            const std::size_t no_ints = m_no_matrices *
                                        m_bs_info.m_no_contractions *
                                        m_bs_info.m_no_contractions;

            la::Tensor3 tmp =
                m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)];
            boost::mpi::all_reduce(
                comm,
                tmp.data(),
                no_ints,
                m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)]
                    .data(),
                std::plus<double>());

            tmp = m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)];
            boost::mpi::all_reduce(
                comm,
                tmp.data(),
                no_ints,
                m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)]
                    .data(),
                std::plus<double>());

            if (m_polarized) {
                tmp =
                    m_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)];
                boost::mpi::all_reduce(
                    comm,
                    tmp.data(),
                    no_ints,
                    m_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)]
                        .data(),
                    std::plus<double>());
            }

            const double partial_density_integral = m_result.density_integral;
            boost::mpi::all_reduce(comm,
                                   partial_density_integral,
                                   m_result.density_integral,
                                   std::plus<double>());

            unsigned long t = m_cache.no_hits;
            boost::mpi::all_reduce(
                comm, t, m_cache.no_hits, std::plus<double>());

            t = m_cache.no_misses;
            boost::mpi::all_reduce(
                comm, t, m_cache.no_misses, std::plus<double>());
        }

        Eigen::Map<const Eigen::MatrixXd> XCMultiKernelGenerator::integrals(std::size_t n,
                                                           core::Spin s1,
                                                           core::Spin s2) const
        {
            assert(!m_polarized);
            return la::slice(m_result.xc_ints[_index(s1, s2)], n);
        }

        Eigen::Map<const Eigen::MatrixXd>
        XCMultiKernelGenerator::response_potential(std::size_t n,
                                                   core::Spin s) const
        {
            assert(m_polarized);
            return la::slice(m_result.xc_ints[_index(s, s)], n);
        }

        const la::Field<Eigen::MatrixXd>&
        XCMultiKernelGenerator::gradient(const std::vector<unsigned>& atoms,
                                         std::size_t state,
                                         core::Spin,
                                         core::Spin)
        {
            m_result.xc_derivs.resize(3, la::idx(atoms.size()), m_polarized ? 3 : 2);

            for (int d = 0; d < 3; ++d)
                for (unsigned a = 0; a < atoms.size(); ++a) {
                    m_result.xc_derivs(d, a, 0).setZero(m_P.dimension(0), m_P.dimension(1));
                    m_result.xc_derivs(d, a, 1).setZero(m_P.dimension(0), m_P.dimension(1));
                    if (m_polarized)
                        m_result.xc_derivs(d, a, 2).setZero(m_P.dimension(0), m_P.dimension(1));
                }

            {
                boost::mpi::communicator comm;
                std::unique_ptr<misc::Dispatcher> d(
                    misc::dispatcher(comm, m_grid->no_blocks()));

                while (const misc::Dispatcher::TaskInfo task_info =
                           d->get_task()) {
                    {
                        std::lock_guard<std::mutex> queue_lock(m_queue.mutex);

                        for (std::size_t b = task_info->first;
                             b < task_info->second;
                             ++b)
                            m_queue.blocks.push(b);
                    }

                    for (Integrator& w : m_integrators) {
                        w.reset_gradient(atoms.size());
                        misc::ThreadPool::Task t(
                            std::bind(&Integrator::gradient, &w, atoms, state));
                        misc::GlobalThreadPool::instance().schedule(t);
                    }

                    misc::GlobalThreadPool::instance().wait();
                }
            }

            return m_result.xc_derivs;
        }

        void XCMultiKernelGenerator::Integrator::reset(bool polarized)
        {
            _polarized = polarized;

            _no_matrices = _fake_P[0].dimension(2);
            _block_data.fake_P.resize(_polarized ? 2 : 1);
            _block_data.xc_ints.resize(_polarized ? 3 : 2);

            _cycle += 1;
        }

        void
        XCMultiKernelGenerator::Integrator::reset_gradient(unsigned no_atoms)
        {
        }

        void XCMultiKernelGenerator::Integrator::run()
        {
            for (;;) {
                std::size_t b;
                {
                    std::lock_guard<std::mutex> lock(_queue.mutex);
                    if (_queue.blocks.empty())
                        return;
                    b = _queue.blocks.front();
                    _queue.blocks.pop();
                }

                update_block(b);
            }
        }

        void XCMultiKernelGenerator::Integrator::gradient(
            const std::vector<unsigned>& atoms, unsigned state)
        {
            for (;;) {
                std::size_t b;
                {
                    std::lock_guard<std::mutex> lock(_queue.mutex);
                    if (_queue.blocks.empty())
                        return;
                    b = _queue.blocks.front();
                    _queue.blocks.pop();
                }

                update_block_gradient(atoms, state, b);
            }
        }

        void XCMultiKernelGenerator::Integrator::update_block(std::size_t b)
        {
            // initialize block-specific data
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            // retrieve AO data
            std::shared_ptr<const BlockAOData> data = get_block_data(b, block);

            const std::size_t no_block_contractions =
                data->no_contractions / block->size;

            if (!no_block_contractions)
                return;

            for (std::size_t c = 0; c < no_block_contractions; ++c)
                _block_data.b2g_map[c] = data->indices[c];

            _block_data.P.resize(la::idx(no_block_contractions),
                                   la::idx(no_block_contractions),
                                   _polarized ? 2 : 1);

            for (std::size_t i = 0; i < no_block_contractions; ++i)
                for (std::size_t j = 0; j <= i; ++j)
                    _block_data.P(i, j, core::SPIN_ALPHA) =
                        _P(_block_data.b2g_map[i],
                           _block_data.b2g_map[j],
                           core::SPIN_ALPHA);

            la::slice(_block_data.P, core::SPIN_ALPHA) =
                la::symmatl(la::slice(_block_data.P, core::SPIN_ALPHA));

            if (_polarized) {
                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _block_data.P(i, j, core::SPIN_BETA) =
                            _P(_block_data.b2g_map[i],
                               _block_data.b2g_map[j],
                               core::SPIN_BETA);

                la::slice(_block_data.P, core::SPIN_BETA) =
                    la::symmatl(la::slice(_block_data.P, core::SPIN_BETA));
            }

            _block_data.fake_P[core::SPIN_ALPHA].resize(
                la::idx(no_block_contractions), la::idx(no_block_contractions), la::idx(_no_matrices));
            _block_data.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)]
                 = la::zeros(no_block_contractions, no_block_contractions, _no_matrices);
            _block_data.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)]
                 = la::zeros(no_block_contractions, no_block_contractions, _no_matrices);

            if (_polarized) {
                _block_data.fake_P[core::SPIN_BETA].resize(
                    la::idx(no_block_contractions), la::idx(no_block_contractions), la::idx(_no_matrices));
                _block_data.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)]
                     = la::zeros(no_block_contractions, no_block_contractions, _no_matrices);
            }

            for (Eigen::Index n = 0; n < la::idx(_no_matrices); ++n) {

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _block_data.fake_P[core::SPIN_ALPHA](i, j, n) =
                            _fake_P[core::SPIN_ALPHA](_block_data.b2g_map[i],
                                                      _block_data.b2g_map[j],
                                                      n);

                la::slice(_block_data.fake_P[core::SPIN_ALPHA], n) = la::symmatl(
                    la::slice(_block_data.fake_P[core::SPIN_ALPHA], n));

                if (_polarized) {
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            _block_data.fake_P[core::SPIN_BETA](i, j, n) =
                                _fake_P[core::SPIN_BETA](_block_data.b2g_map[i],
                                                         _block_data.b2g_map[j],
                                                         n);

                    la::slice(_block_data.fake_P[core::SPIN_BETA], n) =
                        la::symmatl(
                            la::slice(_block_data.fake_P[core::SPIN_BETA], n));
                }
            }

            _density_integral = 0;

            // calculate the integrals
            if (_xc_functional.index() == 2)
                if (_polarized)
                    update_block_gga_polarized(*block, *data);
                else
                    update_block_gga_unpolarized(*block, *data);
            else if (_polarized)
                update_block_lda_polarized(*block, *data);
            else
                update_block_lda_unpolarized(*block, *data);

            // propagate the block integrals to global matrices
            std::unique_lock<std::mutex> lock(_result.mutex);

            _result.density_integral += _density_integral;

            for (Eigen::Index n = 0; n < la::idx(_no_matrices); ++n) {

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _result.xc_ints[_index(core::SPIN_ALPHA,
                                               core::SPIN_ALPHA)](
                            _block_data.b2g_map[i],
                            _block_data.b2g_map[j],
                            n) +=
                            _block_data.xc_ints[_index(
                                core::SPIN_ALPHA, core::SPIN_ALPHA)](i, j, n);

                la::slice(_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)], n) = la::symmatl(
                    la::slice(_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)], n));

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _result
                            .xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)](
                                _block_data.b2g_map[i],
                                _block_data.b2g_map[j],
                                n) +=
                            _block_data.xc_ints[_index(
                                core::SPIN_ALPHA, core::SPIN_BETA)](i, j, n);

                la::slice(_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)], n) = la::symmatl(
                    la::slice(_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)], n));

                if (_polarized) {
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            _result.xc_ints[_index(core::SPIN_BETA,
                                                   core::SPIN_BETA)](
                                _block_data.b2g_map[i],
                                _block_data.b2g_map[j],
                                n) +=
                                _block_data.xc_ints[_index(
                                    core::SPIN_BETA, core::SPIN_BETA)](i, j, n);

                    la::slice(_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)], n) = la::symmatl(
                        la::slice(_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)], n));
                }
            }
        }

        void XCMultiKernelGenerator::Integrator::update_block_gradient(
            const std::vector<unsigned>& atoms, unsigned state, std::size_t b)
        {
            // initialize block-specific data
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            // retrieve AO data
            std::shared_ptr<const BlockAOData> data = get_block_data(b, block);

            const std::size_t no_block_contractions =
                data->no_contractions / block->size;

            if (!no_block_contractions)
                return;

            for (std::size_t c = 0; c < no_block_contractions; ++c)
                _block_data.b2g_map[c] = data->indices[c];

            _block_data.P.resize(la::idx(no_block_contractions),
                                   la::idx(no_block_contractions),
                                   _polarized ? 2 : 1);

            for (std::size_t i = 0; i < no_block_contractions; ++i)
                for (std::size_t j = 0; j <= i; ++j)
                    _block_data.P(i, j, core::SPIN_ALPHA) =
                        _P(_block_data.b2g_map[i],
                           _block_data.b2g_map[j],
                           core::SPIN_ALPHA);

            la::slice(_block_data.P, core::SPIN_ALPHA) =
                la::symmatl(la::slice(_block_data.P, core::SPIN_ALPHA));

            if (_polarized) {
                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _block_data.P(i, j, core::SPIN_BETA) =
                            _P(_block_data.b2g_map[i],
                               _block_data.b2g_map[j],
                               core::SPIN_BETA);

                la::slice(_block_data.P, core::SPIN_BETA) =
                    la::symmatl(la::slice(_block_data.P, core::SPIN_BETA));
            }

            _block_data.fake_P[core::SPIN_ALPHA].resize(
                la::idx(no_block_contractions), la::idx(no_block_contractions), la::idx(_no_matrices));
            if (_polarized)
                _block_data.fake_P[core::SPIN_BETA].resize(
                    la::idx(no_block_contractions), la::idx(no_block_contractions), la::idx(_no_matrices));

            for (Eigen::Index n = 0; n < la::idx(_no_matrices); ++n) {

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _block_data.fake_P[core::SPIN_ALPHA](i, j, n) =
                            _fake_P[core::SPIN_ALPHA](_block_data.b2g_map[i],
                                                      _block_data.b2g_map[j],
                                                      n);

                la::slice(_block_data.fake_P[core::SPIN_ALPHA], n) = la::symmatl(
                    la::slice(_block_data.fake_P[core::SPIN_ALPHA], n));

                if (_polarized) {
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            _block_data.fake_P[core::SPIN_BETA](i, j, n) =
                                _fake_P[core::SPIN_BETA](_block_data.b2g_map[i],
                                                         _block_data.b2g_map[j],
                                                         n);

                    la::slice(_block_data.fake_P[core::SPIN_BETA], n) =
                        la::symmatl(
                            la::slice(_block_data.fake_P[core::SPIN_BETA], n));
                }
            }

            _block_data.xc_derivs.resize(3, la::idx(atoms.size()), _polarized ? 3 : 2);

            for (int d = 0; d < 3; ++d)
                for (unsigned a = 0; a < atoms.size(); ++a) {
                    _block_data
                        .xc_derivs(
                            d, a, _index(core::SPIN_ALPHA, core::SPIN_ALPHA))
                        .setZero(no_block_contractions, no_block_contractions);
                    _block_data
                        .xc_derivs(
                            d, a, _index(core::SPIN_ALPHA, core::SPIN_BETA))
                        .setZero(no_block_contractions, no_block_contractions);

                    if (_polarized)
                        _block_data
                            .xc_derivs(
                                d, a, _index(core::SPIN_BETA, core::SPIN_BETA))
                            .setZero(no_block_contractions,
                                   no_block_contractions);
                }

            _density_integral = 0;

            // calculate the integrals
            if (_xc_functional.index() == 2)
                if (_polarized)
                    update_block_gradient_gga_polarized(
                        atoms, state, *block, *data);
                else
                    update_block_gradient_gga_unpolarized(
                        atoms, state, *block, *data);
            else if (_polarized)
                update_block_gradient_lda_polarized(
                    atoms, state, *block, *data);
            else
                update_block_gradient_lda_unpolarized(
                    atoms, state, *block, *data);

            // propagate the block integrals to global matrices
            std::unique_lock<std::mutex> lock(_result.mutex);

            _result.density_integral += _density_integral;

            for (Eigen::Index n = 0; n < la::idx(_no_matrices); ++n) {

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _result.xc_ints[_index(core::SPIN_ALPHA,
                                               core::SPIN_ALPHA)](
                            _block_data.b2g_map[i],
                            _block_data.b2g_map[j],
                            n) +=
                            _block_data.xc_ints[_index(
                                core::SPIN_ALPHA, core::SPIN_ALPHA)](i, j, n);

                la::slice(_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)], n) = la::symmatl(
                    la::slice(_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)], n));

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _result
                            .xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)](
                                _block_data.b2g_map[i],
                                _block_data.b2g_map[j],
                                n) +=
                            _block_data.xc_ints[_index(
                                core::SPIN_ALPHA, core::SPIN_BETA)](i, j, n);

                la::slice(_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)], n) = la::symmatl(
                    la::slice(_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)], n));

                if (_polarized) {
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            _result.xc_ints[_index(core::SPIN_BETA,
                                                   core::SPIN_BETA)](
                                _block_data.b2g_map[i],
                                _block_data.b2g_map[j],
                                n) +=
                                _block_data.xc_ints[_index(
                                    core::SPIN_BETA, core::SPIN_BETA)](i, j, n);

                    la::slice(_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)], n) = la::symmatl(
                        la::slice(_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)], n));
                }
            }
        }

        void XCMultiKernelGenerator::Integrator::update_block_lda_unpolarized(
            const core::Grid::Block& block, const BlockAOData& data)
        {
            std::size_t no_block_contractions =
                data.no_contractions / block.size;

            // matrices for local functionals
            Eigen::MatrixXd C = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd Baa = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd Bab = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd vaa = Eigen::MatrixXd::Zero(_no_matrices, block.size);
            Eigen::MatrixXd vab = Eigen::MatrixXd::Zero(_no_matrices, block.size);
            Eigen::MatrixXd full_P;

            for (std::size_t p = 0; p < block.size; ++p)
                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    C(p, i) = data.values[p * no_block_contractions + i];

            Eigen::MatrixXd d = Eigen::MatrixXd::Zero(_no_matrices + 1, block.size);
            for (std::size_t k = 0; k < _no_matrices + 1; ++k) {
                if (k == 0)
                    full_P = la::slice(_block_data.P, core::SPIN_ALPHA);
                else
                    full_P = la::slice(_block_data.fake_P[core::SPIN_ALPHA], k - 1);

                const Eigen::MatrixXd G = C * full_P;

                // density
                for (std::size_t p = 0; p < block.size; ++p)
                    d(k, p) = G.row(p).dot(C.row(p));
            }

            for (std::size_t p = 0; p < block.size; ++p) {

                double rho = d(0, p);
                if (rho < 0)
                    rho = 0;

                const xc::XCFunctionalData functional =
                    std::get<xc::LocalXCFunctional>(_xc_functional)(
                        rho, rho, 2);

                _density_integral += 2 * rho * block.weights[p];

                for (std::size_t k = 0; k < _no_matrices; ++k) {

                    double fake_rho = d(k + 1, p);

                    vaa(k, p) = 0.5 * functional.d2e_drara * fake_rho *
                                block.weights[p];
                    vab(k, p) = 0.5 * functional.d2e_drarb * fake_rho *
                                block.weights[p];
                }
            }

            for (std::size_t k = 0; k < _no_matrices; ++k) {
                for (std::size_t p = 0; p < block.size; ++p)
                    for (std::size_t i = 0; i < no_block_contractions; ++i) {
                        Baa(p, i) = vaa(k, p) * C(p, i);
                        Bab(p, i) = vab(k, p) * C(p, i);
                    }

                Eigen::MatrixXd Vaa = Eigen::MatrixXd::Zero(no_block_contractions, no_block_contractions);
                Eigen::MatrixXd Vab = Eigen::MatrixXd::Zero(no_block_contractions, no_block_contractions);

                Vaa = C.transpose() * Baa;
                Vab = C.transpose() * Bab;

                Eigen::Map<Eigen::MatrixXd> xc_ints_aa =
                    la::slice(_block_data
                        .xc_ints[_index(core::SPIN_ALPHA,  core::SPIN_ALPHA)], k);
                Eigen::Map<Eigen::MatrixXd> xc_ints_ab =
                    la::slice(_block_data
                        .xc_ints[_index(core::SPIN_ALPHA,  core::SPIN_BETA)], k);

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        xc_ints_aa(i, j) = Vaa(i, j) + Vaa(j, i);

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        xc_ints_ab(i, j) = Vab(i, j) + Vab(j, i);
            }
        }

        void XCMultiKernelGenerator::Integrator::update_block_gga_unpolarized(
            const core::Grid::Block& block, const BlockAOData& data)
        {

            std::size_t no_block_contractions =
                data.no_contractions / block.size;

            // matrices for local functionals
            Eigen::MatrixXd C = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd DX = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd DY = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd DZ = Eigen::MatrixXd::Zero(block.size, no_block_contractions);

            Eigen::MatrixXd d = Eigen::MatrixXd::Zero(_no_matrices + 1, block.size);
            Eigen::MatrixXd dx = Eigen::MatrixXd::Zero(_no_matrices + 1, block.size);
            Eigen::MatrixXd dy = Eigen::MatrixXd::Zero(_no_matrices + 1, block.size);
            Eigen::MatrixXd dz = Eigen::MatrixXd::Zero(_no_matrices + 1, block.size);
            Eigen::MatrixXd Baa = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd Bab = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd vaa = Eigen::MatrixXd::Zero(_no_matrices, block.size);
            Eigen::MatrixXd vab = Eigen::MatrixXd::Zero(_no_matrices, block.size);
            Eigen::MatrixXd vgaa = Eigen::MatrixXd::Zero(_no_matrices, block.size);
            Eigen::MatrixXd vgab = Eigen::MatrixXd::Zero(_no_matrices, block.size);
            Eigen::MatrixXd vfgaa = Eigen::MatrixXd::Zero(_no_matrices, block.size);
            Eigen::MatrixXd vfgab = Eigen::MatrixXd::Zero(_no_matrices, block.size);

            for (std::size_t p = 0; p < block.size; ++p) {
                for (std::size_t i = 0; i < no_block_contractions; ++i) {
                    C(p, i) = data.values[p * no_block_contractions + i];
                    DX(p, i) = data.derivs_x[p * no_block_contractions + i];
                    DY(p, i) = data.derivs_y[p * no_block_contractions + i];
                    DZ(p, i) = data.derivs_z[p * no_block_contractions + i];
                }
            }

            for (std::size_t k = 0; k < _no_matrices + 1; ++k) {
                Eigen::MatrixXd G;

                if (k == 0)
                    G = C * la::slice(_block_data.P, core::SPIN_ALPHA);
                else
                    G = C * la::slice(_block_data.fake_P[core::SPIN_ALPHA], k - 1);

                for (std::size_t p = 0; p < block.size; ++p) {
                    d(k, p) = G.row(p).dot(C.row(p));
                    dx(k, p) = 2 * G.row(p).dot(DX.row(p));
                    dy(k, p) = 2 * G.row(p).dot(DY.row(p));
                    dz(k, p) = 2 * G.row(p).dot(DZ.row(p));
                }
            }

            for (std::size_t p = 0; p < block.size; ++p) {

                double rho = d(0, p);
                if (rho < 0)
                    rho = 0;

                _density_integral += 2 * rho * block.weights[p];

                double rho_x = dx(0, p);
                double rho_y = dy(0, p);
                double rho_z = dz(0, p);

                double gamma = rho_x * rho_x + rho_y * rho_y + rho_z * rho_z;

                const xc::XCFunctionalData functional =
                    std::get<xc::GGAXCFunctional>(_xc_functional)(
                        rho, rho, gamma, gamma, gamma, 2);

                for (std::size_t k = 0; k < _no_matrices; ++k) {

                    double fake_rho = d(k + 1, p);
                    double gradrho_x_grad_fakerho = dx(0, p) * dx(k + 1, p) +
                                                    dy(0, p) * dy(k + 1, p) +
                                                    dz(0, p) * dz(k + 1, p);

                    vaa(k, p) =
                        0.5 *
                        (functional.d2e_drara * fake_rho +
                         2 * functional.d2e_dragaa * gradrho_x_grad_fakerho +
                         functional.d2e_dragab * gradrho_x_grad_fakerho) *
                        block.weights[p];
                    vab(k, p) =
                        0.5 *
                        (functional.d2e_drarb * fake_rho +
                         2 * functional.d2e_dragbb * gradrho_x_grad_fakerho +
                         functional.d2e_dragab * gradrho_x_grad_fakerho) *
                        block.weights[p];
                    vgaa(k, p) =
                        (2 * functional.d2e_dragaa * fake_rho +
                         functional.d2e_dragab * fake_rho +
                         4 * functional.d2e_dgaagaa * gradrho_x_grad_fakerho +
                         2 * functional.d2e_dgaagab * gradrho_x_grad_fakerho +
                         2 * functional.d2e_dgaagab * gradrho_x_grad_fakerho +
                         functional.d2e_dgabgab * gradrho_x_grad_fakerho) *
                        block.weights[p];
                    vgab(k, p) =
                        (2 * functional.d2e_drbgaa * fake_rho +
                         functional.d2e_drbgab * fake_rho +
                         4 * functional.d2e_dgaagbb * gradrho_x_grad_fakerho +
                         2 * functional.d2e_dgaagab * gradrho_x_grad_fakerho +
                         2 * functional.d2e_dgbbgab * gradrho_x_grad_fakerho +
                         functional.d2e_dgabgab * gradrho_x_grad_fakerho) *
                        block.weights[p];
                    vfgaa(k, p) = 2 * functional.de_dgaa * block.weights[p];
                    vfgab(k, p) = functional.de_dgab * block.weights[p];
                }
            }

            for (std::size_t k = 0; k < _no_matrices; ++k) {
                for (std::size_t p = 0; p < block.size; ++p)
                    for (std::size_t i = 0; i < no_block_contractions; ++i) {
                        Baa(p, i) = vaa(k, p) * C(p, i) +
                                    vgaa(k, p) * (dx(0, p) * DX(p, i) +
                                                  dy(0, p) * DY(p, i) +
                                                  dz(0, p) * DZ(p, i)) +
                                    vfgaa(k, p) * (dx(k + 1, p) * DX(p, i) +
                                                   dy(k + 1, p) * DY(p, i) +
                                                   dz(k + 1, p) * DZ(p, i));
                        Bab(p, i) = vab(k, p) * C(p, i) +
                                    vgab(k, p) * (dx(0, p) * DX(p, i) +
                                                  dy(0, p) * DY(p, i) +
                                                  dz(0, p) * DZ(p, i)) +
                                    vfgab(k, p) * (dx(k + 1, p) * DX(p, i) +
                                                   dy(k + 1, p) * DY(p, i) +
                                                   dz(k + 1, p) * DZ(p, i));
                    }

                Eigen::MatrixXd Vaa = Eigen::MatrixXd::Zero(no_block_contractions, no_block_contractions);
                Eigen::MatrixXd Vab = Eigen::MatrixXd::Zero(no_block_contractions, no_block_contractions);

                Vaa = C.transpose() * Baa;
                Vab = C.transpose() * Bab;

                Eigen::Map<Eigen::MatrixXd> xc_ints_aa =
                    la::slice(_block_data
                        .xc_ints[_index(core::SPIN_ALPHA,  core::SPIN_ALPHA)], k);
                Eigen::Map<Eigen::MatrixXd> xc_ints_ab =
                    la::slice(_block_data
                        .xc_ints[_index(core::SPIN_ALPHA,  core::SPIN_BETA)], k);

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        xc_ints_aa(i, j) = Vaa(i, j) + Vaa(j, i);

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        xc_ints_ab(i, j) = Vab(i, j) + Vab(j, i);
            }
        }

        // Spin resolved: the first-order XC potential of each spin,
        //   dV_s,uv = int d(e_rho_s) phi_u phi_v
        //             + [2 d(e_gss) grad rho_s + 2 e_gss grad drho_s
        //                + d(e_gab) grad rho_t + e_gab grad drho_t]
        //               . grad(phi_u phi_v)              (t = other spin),
        // where d(.) is the change of a first derivative of e(rho_a, rho_b,
        // g_aa, g_ab, g_bb) with the perturbation densities drho_a, drho_b
        // (dg_aa = 2 grad rho_a . grad drho_a, dg_ab = grad rho_a .
        // grad drho_b + grad rho_b . grad drho_a, dg_bb = 2 grad rho_b .
        // grad drho_b).  LDA keeps the first term.  The xc_ints slots
        // (alpha, alpha) and (beta, beta) receive dV_alpha and dV_beta.
        void XCMultiKernelGenerator::Integrator::update_block_lda_polarized(
            const core::Grid::Block& block, const BlockAOData& data)
        {
            const std::size_t nbc = data.no_contractions / block.size;
            const Eigen::Index nk = la::idx(_no_matrices);

            Eigen::MatrixXd C(block.size, nbc);
            for (std::size_t p = 0; p < block.size; ++p)
                for (std::size_t i = 0; i < nbc; ++i)
                    C(p, i) = data.values[p * nbc + i];

            // densities of the ground state (row 0) and of the perturbations
            std::array<Eigen::MatrixXd, 2> d;
            for (int s = core::SPIN_ALPHA; s <= core::SPIN_BETA; ++s) {
                d[s].resize(nk + 1, block.size);
                for (Eigen::Index k = 0; k <= nk; ++k) {
                    const Eigen::MatrixXd G = k == 0
                        ? Eigen::MatrixXd(C * la::slice(_block_data.P, s))
                        : Eigen::MatrixXd(C * la::slice(_block_data.fake_P[s], k - 1));
                    for (std::size_t p = 0; p < block.size; ++p)
                        d[s](k, p) = G.row(p).dot(C.row(p));
                }
            }

            // half the weighted change of e_rho_s at each point
            std::array<Eigen::MatrixXd, 2> v;
            v[0].resize(nk, block.size);
            v[1].resize(nk, block.size);

            for (std::size_t p = 0; p < block.size; ++p) {
                const double ra = std::max(d[0](0, p), 0.0);
                const double rb = std::max(d[1](0, p), 0.0);

                const xc::XCFunctionalData f =
                    std::get<xc::LocalXCFunctional>(_xc_functional)(ra, rb, 2);

                _density_integral += (ra + rb) * block.weights[p];

                for (Eigen::Index k = 0; k < nk; ++k) {
                    const double dra = d[0](k + 1, p);
                    const double drb = d[1](k + 1, p);
                    const double w = 0.5 * block.weights[p];
                    v[0](k, p) = w * (f.d2e_drara * dra + f.d2e_drarb * drb);
                    v[1](k, p) = w * (f.d2e_drarb * dra + f.d2e_drbrb * drb);
                }
            }

            for (int s = core::SPIN_ALPHA; s <= core::SPIN_BETA; ++s)
                for (Eigen::Index k = 0; k < nk; ++k) {
                    const Eigen::MatrixXd V =
                        C.transpose() * (v[s].row(k).transpose().asDiagonal() * C);

                    Eigen::Map<Eigen::MatrixXd> ints = la::slice(
                        _block_data.xc_ints[_index(core::Spin(s), core::Spin(s))], k);

                    for (std::size_t i = 0; i < nbc; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            ints(i, j) = V(i, j) + V(j, i);
                }
        }

        void XCMultiKernelGenerator::Integrator::update_block_gga_polarized(
            const core::Grid::Block& block, const BlockAOData& data)
        {
            const std::size_t nbc = data.no_contractions / block.size;
            const Eigen::Index nk = la::idx(_no_matrices);

            Eigen::MatrixXd C(block.size, nbc);
            std::array<Eigen::MatrixXd, 3> D;
            for (Eigen::MatrixXd& m : D)
                m.resize(block.size, nbc);

            for (std::size_t p = 0; p < block.size; ++p)
                for (std::size_t i = 0; i < nbc; ++i) {
                    C(p, i) = data.values[p * nbc + i];
                    D[0](p, i) = data.derivs_x[p * nbc + i];
                    D[1](p, i) = data.derivs_y[p * nbc + i];
                    D[2](p, i) = data.derivs_z[p * nbc + i];
                }

            // densities (d) and their gradients (g[x]) of the ground state
            // (row 0) and of the perturbations, per spin
            std::array<Eigen::MatrixXd, 2> d;
            std::array<std::array<Eigen::MatrixXd, 3>, 2> g;
            for (int s = core::SPIN_ALPHA; s <= core::SPIN_BETA; ++s) {
                d[s].resize(nk + 1, block.size);
                for (Eigen::MatrixXd& m : g[s])
                    m.resize(nk + 1, block.size);

                for (Eigen::Index k = 0; k <= nk; ++k) {
                    const Eigen::MatrixXd G = k == 0
                        ? Eigen::MatrixXd(C * la::slice(_block_data.P, s))
                        : Eigen::MatrixXd(C * la::slice(_block_data.fake_P[s], k - 1));
                    for (std::size_t p = 0; p < block.size; ++p) {
                        d[s](k, p) = G.row(p).dot(C.row(p));
                        for (int x = 0; x < 3; ++x)
                            g[s][x](k, p) = 2 * G.row(p).dot(D[x].row(p));
                    }
                }
            }

            // per spin and perturbation: half the weighted change of e_rho_s
            // (v) and the weighted vector multiplying grad(phi_u phi_v) (u)
            std::array<Eigen::MatrixXd, 2> v;
            std::array<std::array<Eigen::MatrixXd, 3>, 2> u;
            for (int s = 0; s < 2; ++s) {
                v[s].resize(nk, block.size);
                for (Eigen::MatrixXd& m : u[s])
                    m.resize(nk, block.size);
            }

            for (std::size_t p = 0; p < block.size; ++p) {
                const double ra = std::max(d[0](0, p), 0.0);
                const double rb = std::max(d[1](0, p), 0.0);

                Eigen::Vector3d ga, gb;
                for (int x = 0; x < 3; ++x) {
                    ga(x) = g[0][x](0, p);
                    gb(x) = g[1][x](0, p);
                }

                const xc::XCFunctionalData f =
                    std::get<xc::GGAXCFunctional>(_xc_functional)(
                        ra, rb, ga.dot(ga), ga.dot(gb), gb.dot(gb), 2);

                _density_integral += (ra + rb) * block.weights[p];

                const double w = block.weights[p];

                for (Eigen::Index k = 0; k < nk; ++k) {
                    const double dra = d[0](k + 1, p);
                    const double drb = d[1](k + 1, p);

                    Eigen::Vector3d Ga, Gb;
                    for (int x = 0; x < 3; ++x) {
                        Ga(x) = g[0][x](k + 1, p);
                        Gb(x) = g[1][x](k + 1, p);
                    }

                    const double dgaa = 2 * ga.dot(Ga);
                    const double dgab = ga.dot(Gb) + gb.dot(Ga);
                    const double dgbb = 2 * gb.dot(Gb);

                    const double de_ra = f.d2e_drara * dra + f.d2e_drarb * drb +
                                         f.d2e_dragaa * dgaa +
                                         f.d2e_dragab * dgab +
                                         f.d2e_dragbb * dgbb;
                    const double de_rb = f.d2e_drarb * dra + f.d2e_drbrb * drb +
                                         f.d2e_drbgaa * dgaa +
                                         f.d2e_drbgab * dgab +
                                         f.d2e_drbgbb * dgbb;
                    const double de_gaa = f.d2e_dragaa * dra + f.d2e_drbgaa * drb +
                                          f.d2e_dgaagaa * dgaa +
                                          f.d2e_dgaagab * dgab +
                                          f.d2e_dgaagbb * dgbb;
                    const double de_gab = f.d2e_dragab * dra + f.d2e_drbgab * drb +
                                          f.d2e_dgaagab * dgaa +
                                          f.d2e_dgabgab * dgab +
                                          f.d2e_dgbbgab * dgbb;
                    const double de_gbb = f.d2e_dragbb * dra + f.d2e_drbgbb * drb +
                                          f.d2e_dgaagbb * dgaa +
                                          f.d2e_dgbbgab * dgab +
                                          f.d2e_dgbbgbb * dgbb;

                    v[0](k, p) = 0.5 * w * de_ra;
                    v[1](k, p) = 0.5 * w * de_rb;

                    const Eigen::Vector3d ua =
                        w * (2 * de_gaa * ga + 2 * f.de_dgaa * Ga +
                             de_gab * gb + f.de_dgab * Gb);
                    const Eigen::Vector3d ub =
                        w * (2 * de_gbb * gb + 2 * f.de_dgbb * Gb +
                             de_gab * ga + f.de_dgab * Ga);

                    for (int x = 0; x < 3; ++x) {
                        u[0][x](k, p) = ua(x);
                        u[1][x](k, p) = ub(x);
                    }
                }
            }

            for (int s = core::SPIN_ALPHA; s <= core::SPIN_BETA; ++s)
                for (Eigen::Index k = 0; k < nk; ++k) {
                    Eigen::MatrixXd B = v[s].row(k).transpose().asDiagonal() * C;
                    for (int x = 0; x < 3; ++x)
                        B += u[s][x].row(k).transpose().asDiagonal() * D[x];

                    const Eigen::MatrixXd V = C.transpose() * B;

                    Eigen::Map<Eigen::MatrixXd> ints = la::slice(
                        _block_data.xc_ints[_index(core::Spin(s), core::Spin(s))], k);

                    for (std::size_t i = 0; i < nbc; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            ints(i, j) = V(i, j) + V(j, i);
                }
        }

        void XCMultiKernelGenerator::Integrator::
            update_block_gradient_lda_unpolarized(
                const std::vector<unsigned>& atoms,
                unsigned state,
                const core::Grid::Block& block,
                const BlockAOData& data)
        {
            std::size_t no_block_contractions =
                data.no_contractions / block.size;

            // matrices for local functionals
            Eigen::MatrixXd C = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd Baa = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            Eigen::MatrixXd Bab = Eigen::MatrixXd::Zero(block.size, no_block_contractions);
            la::Tensor3 dvaa_dR(3, la::idx(atoms.size()), la::idx(block.size));
            la::Tensor3 dvab_dR(3, la::idx(atoms.size()), la::idx(block.size));
            Eigen::MatrixXd full_P;

            Eigen::MatrixXd dfake_rho_dR = Eigen::MatrixXd::Zero(3, atoms.size());
            Eigen::MatrixXd drho_dR = Eigen::MatrixXd::Zero(3, atoms.size());

            for (std::size_t p = 0; p < block.size; ++p)
                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    C(p, i) = data.values[p * no_block_contractions + i];

            Eigen::MatrixXd d = Eigen::MatrixXd::Zero(_no_matrices + 1, block.size);
            for (std::size_t k = 0; k < _no_matrices + 1; ++k) {
                if (k == 0)
                    full_P = la::slice(_block_data.P, core::SPIN_ALPHA);
                else
                    full_P = la::slice(_block_data.fake_P[core::SPIN_ALPHA], k - 1);

                const Eigen::MatrixXd G = C * full_P;

                // density
                for (std::size_t p = 0; p < block.size; ++p)
                    d(k, p) = G.row(p).dot(C.row(p));
            }

            for (std::size_t p = 0; p < block.size; ++p) {

                double rho = d(0, p);
                if (rho < 0)
                    rho = 0;

                const xc::XCFunctionalData functional =
                    std::get<xc::LocalXCFunctional>(_xc_functional)(
                        rho, rho, 3);

                _density_integral += 2 * rho * block.weights[p];

                for (unsigned k = 0; k < 3; ++k) {
                    for (unsigned a = 0; a < atoms.size(); ++a) {

                        double fake_rho = d(state + 1, p);

                        // vaa(k, p) = 0.5 * functional.d2e_drara * fake_rho *
                        // block.weights[p];
                        dvaa_dR(k, a, la::idx(p)) =
                            0.5 * block.weights[p] *
                            (dfake_rho_dR(k, a) * functional.d2e_drara +
                             fake_rho * drho_dR(k, a) *
                                 (functional.d3e_drarara +
                                  functional.d3e_drararb));

                        // vab(k, p) = 0.5 * functional.d2e_drarb * fake_rho *
                        // block.weights[p];
                        dvab_dR(k, a, la::idx(p)) =
                            0.5 * block.weights[p] *
                            (dfake_rho_dR(k, a) * functional.d2e_drarb +
                             2 * fake_rho * drho_dR(k, a) *
                                 functional.d3e_drararb);
                    }
                }
            }

            for (unsigned k = 0; k < 3; ++k) {
                for (unsigned a = 0; a < atoms.size(); ++a) {
                    for (std::size_t p = 0; p < block.size; ++p)
                        for (std::size_t i = 0; i < no_block_contractions;
                             ++i) {
                            Baa(p, i) = dvaa_dR(k, a, la::idx(p)) * C(p, i);
                            Bab(p, i) = dvab_dR(k, a, la::idx(p)) * C(p, i);
                        }

                    Eigen::MatrixXd dVaa = Eigen::MatrixXd::Zero(no_block_contractions, no_block_contractions);
                    Eigen::MatrixXd dVab = Eigen::MatrixXd::Zero(no_block_contractions, no_block_contractions);

                    dVaa = C.transpose() * Baa;
                    dVab = C.transpose() * Bab;

                    Eigen::MatrixXd& xc_derivs_aa = _block_data.xc_derivs(
                        k, a, _index(core::SPIN_ALPHA, core::SPIN_ALPHA));
                    Eigen::MatrixXd& xc_derivs_ab = _block_data.xc_derivs(
                        k, a, _index(core::SPIN_ALPHA, core::SPIN_ALPHA));

                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            xc_derivs_aa(i, j) = dVaa(i, j) + dVaa(j, i);

                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            xc_derivs_ab(i, j) = dVab(i, j) + dVab(j, i);
                }
            }
        }

        void XCMultiKernelGenerator::Integrator::
            update_block_gradient_gga_unpolarized(
                const std::vector<unsigned>& atoms,
                unsigned state,
                const core::Grid::Block& block,
                const BlockAOData& data)
        {
        }

        void
        XCMultiKernelGenerator::Integrator::update_block_gradient_lda_polarized(
            const std::vector<unsigned>& atoms,
            unsigned state,
            const core::Grid::Block& block,
            const BlockAOData& data)
        {
        }

        void
        XCMultiKernelGenerator::Integrator::update_block_gradient_gga_polarized(
            const std::vector<unsigned>& atoms,
            unsigned state,
            const core::Grid::Block& block,
            const BlockAOData& data)
        {
        }

        std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
        XCMultiKernelGenerator::Integrator::get_block_data(
            std::size_t block_idx,
            std::shared_ptr<const core::Grid::Block> block)
        {
            // fast path for all cycles except the first one
            if (_cycle > 1) {
                // retrieve or create block AO data, do not try to put it to the
                // cache
                const BlockAODataCache::const_iterator i =
                    _cache.data.find(block_idx);

                if (i != _cache.data.end()) {
                    _cache.no_hits += 1;
                    return std::shared_ptr<
                        const grid::GridIntegralImplementation::BlockAOData>(
                        (*i).second);
                }

                return block_ao_data(
                    *block, threshold, _xc_functional.index() == 2 ? 1 : 0);
            }

            // slow path with synchronization and an attempt to cache new data
            {
                std::unique_lock<std::mutex> lock(_cache.mutex);

                // retrieve or create block AO data
                const BlockAODataCache::const_iterator i =
                    _cache.data.find(block_idx);

                if (i != _cache.data.end()) {
                    _cache.no_hits += 1;
                    return std::shared_ptr<
                        const grid::GridIntegralImplementation::BlockAOData>(
                        (*i).second);
                }
            }

            std::shared_ptr<const GridIntegralImplementation::BlockAOData>
                data = block_ao_data(
                    *block, threshold, _xc_functional.index() == 2 ? 1 : 0);

            const std::size_t n =
                data->no_contractions *
                ((_xc_functional.index() == 2 ? 4 : 1) * sizeof(double) +
                 sizeof(std::size_t));

            // put the data to cache if possible
            {
                std::unique_lock<std::mutex> lock(_cache.mutex);
                _cache.no_misses += 1;

                if (_cache.size + n < _cache.max_size) {
                    _cache.data.insert(std::make_pair(block_idx, data));
                    _cache.size += n;
                }
            }

            return data;
        }
    }
}
