/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/vv10_integral_engine.hpp"

#include "io_kit/log.hpp"
#include "io_kit/logger.hpp"
#include "misc_kit/dispatcher.hpp"
#include "misc_kit/threadpool.hpp"

#include <algorithm>
#include <atomic>
#include <stdexcept>

namespace {
    // the points whose sums a thread evaluates at a time
    constexpr std::size_t chunk_size = 64;

    // m of all processes together; collective
    void sum_over_processes(const boost::mpi::communicator& comm,
                            Eigen::MatrixXd& m)
    {
        const Eigen::MatrixXd partial = m;
        boost::mpi::all_reduce(comm,
                               partial.data(),
                               static_cast<int>(partial.size()),
                               m.data(),
                               std::plus<double>());
    }
}

namespace niedoida {
    namespace gto {
        VV10IntegralEngine::VV10IntegralEngine(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<core::Grid> grid,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            const xc::VV10Parameters& parameters,
            std::size_t max_cache_size,
            bool grid_response,
            std::shared_ptr<const grid::GridSymmetry> grid_symmetry) :
            XCIntegralEngine(system,
                             std::move(grid),
                             ao_value_engine_factory,
                             std::make_unique<PointData>(),
                             max_cache_size,
                             grid_response,
                             std::move(grid_symmetry)),
            m_parameters(parameters)
        {
            const std::size_t no_blocks = m_grid->no_blocks();

            Eigen::Index n = 0;
            m_point_data->first_point.reserve(no_blocks);
            for (std::size_t b = 0; b < no_blocks; ++b) {
                m_point_data->first_point.push_back(n);
                n += Eigen::Index(m_grid->get_block(b)->size);
            }

            m_coords.resize(3, n);
            m_weights.resize(n);
            for (std::size_t b = 0; b < no_blocks; ++b) {
                const std::shared_ptr<const core::Grid::Block> block =
                    m_grid->get_block(b);
                const Eigen::Index first = m_point_data->first_point[b];
                m_coords.middleCols(first, Eigen::Index(block->size)) =
                    block->coords;
                m_weights.segment(first, Eigen::Index(block->size)) =
                    block->weights;
            }

            if (!m_grid_symmetry)
                return;

            std::vector<Eigen::Vector3d> images;
            for (std::size_t b = 0; b < no_blocks; ++b) {
                const std::shared_ptr<const core::Grid::Block> block =
                    m_grid->get_block(b);
                for (std::size_t p = 0; p < block->size; ++p) {
                    m_images.first.push_back(Eigen::Index(images.size()));
                    const std::vector<Eigen::Vector3d> others =
                        m_grid_symmetry->other_images(block->atom,
                                                      block->coords.col(p));
                    images.insert(images.end(), others.begin(), others.end());
                }
            }
            m_images.first.push_back(Eigen::Index(images.size()));

            m_images.coords.resize(3, Eigen::Index(images.size()));
            for (std::size_t k = 0; k < images.size(); ++k)
                m_images.coords.col(Eigen::Index(k)) = images[k];
        }

        void VV10IntegralEngine::evaluate_points(bool coordinates)
        {
            boost::mpi::communicator comm;

            Eigen::MatrixXd& density = m_point_data->density;
            density = Eigen::MatrixXd::Zero(2, m_weights.size());
            run_integrators(m_grid->no_blocks(), &Integrator::density);
            sum_over_processes(comm, density);

            const grid::VV10 vv10(m_parameters,
                                  m_coords,
                                  m_weights,
                                  density.row(0).transpose(),
                                  density.row(1).transpose(),
                                  m_images);
            m_no_points = vv10.no_points();
            m_no_points_with_images = vv10.no_points_with_images();

            Eigen::MatrixXd& values = m_point_data->values;
            values =
                Eigen::MatrixXd::Zero(grid::VV10::NO_VALUES, m_weights.size());

            const std::size_t n = m_no_points;
            const std::unique_ptr<misc::Dispatcher> d(
                misc::dispatcher(comm, (n + chunk_size - 1) / chunk_size));

            while (const misc::Dispatcher::TaskInfo task_info = d->get_task()) {
                std::atomic<std::size_t> next = task_info->first;

                // the threads write to different columns of values
                misc::GlobalThreadPool::instance().run(
                    misc::GlobalThreadPool::no_threads(), [&](std::size_t) {
                        for (;;) {
                            const std::size_t c = next++;
                            if (c >= task_info->second)
                                return;
                            vv10.evaluate(c * chunk_size,
                                          std::min((c + 1) * chunk_size, n),
                                          coordinates,
                                          values);
                        }
                    });
            }

            sum_over_processes(comm, values);
        }

        void VV10IntegralEngine::set_closed_shell_density(
            const Eigen::MatrixXd& P_alpha, const Eigen::MatrixXd& P_beta)
        {
            m_P[core::SPIN_ALPHA] = 0.5 * (P_alpha + P_beta);
            m_polarized = false;
        }

        void
        VV10IntegralEngine::set_density_matrix(const Eigen::MatrixXd& P_alpha,
                                               const Eigen::MatrixXd& P_beta)
        {
            io::Log::Section section("vv10");

            set_closed_shell_density(P_alpha, P_beta);
            for (Integrator& w : m_integrators)
                w.reset(m_P, m_polarized);

            evaluate_points(false);

            m_result.energy = 0;
            m_result.density_integral = 0;

            update();

            io::Log::instance().write(io::Logger::NORMAL,
                                      "number of points",
                                      m_no_points_with_images);
            if (m_grid_symmetry)
                io::Log::instance().write(io::Logger::NORMAL,
                                          "number of unique points",
                                          m_no_points);
            io::Log::instance().write(
                io::Logger::NORMAL, "vv10_energy", m_result.energy);
        }

        Eigen::MatrixXd
        VV10IntegralEngine::energy_gradient(const Eigen::MatrixXd& P_alpha,
                                            const Eigen::MatrixXd& P_beta,
                                            const std::vector<unsigned>& atoms)
        {
            io::Log::Section section("vv10");

            set_closed_shell_density(P_alpha, P_beta);
            for (Integrator& w : m_integrators)
                w.reset_for_gradient(m_P, m_polarized);

            evaluate_points(true);

            return integrate_energy_gradient(atoms);
        }

        void
        VV10IntegralEngine::set_density_matrix_for_CPHF(const Eigen::MatrixXd&,
                                                        const Eigen::MatrixXd&,
                                                        const Eigen::MatrixXd&,
                                                        const Eigen::MatrixXd&)
        {
            throw std::logic_error("the response of VV10 is not available");
        }

        void VV10IntegralEngine::calc_matrix_core_gradient(
            const Eigen::MatrixXd&, const std::vector<unsigned>&)
        {
            throw std::logic_error("the response of VV10 is not available");
        }
    }
}
