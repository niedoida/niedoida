/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GTO_KIT_VV10_INTEGRAL_ENGINE_HPP
#define NIEDOIDA_GTO_KIT_VV10_INTEGRAL_ENGINE_HPP

#include "gto_kit/xc_integral_engine.hpp"

namespace niedoida {
    namespace gto {
        // The non-local correlation VV10 (grid_kit/vv10.hpp): its energy,
        // matrix and energy gradient.  The integrators of XCIntegralEngine
        // evaluate the density at all points of the grid, the double sum over
        // the points gives the potential there, and the integrators make the
        // matrix or the gradient of it, as they do with a GGA.
        //
        // The density is that of all electrons, whatever their spin, and so
        // the matrices of the two spins are the same.
        //
        // With the unique points of a symmetric grid, the double sum goes over
        // pairs of one of them and one of all the points.
        class VV10IntegralEngine : public XCIntegralEngine {
        public:
            // The grid can be much coarser than that of the functional VV10
            // is added to.
            VV10IntegralEngine(std::shared_ptr<const core::System> system,
                               std::unique_ptr<core::Grid> grid,
                               std::shared_ptr<const core::AOValueEngineFactory>
                                   ao_value_engine_factory,
                               const xc::VV10Parameters& parameters,
                               std::size_t max_cache_size,
                               bool grid_response = true,
                               std::shared_ptr<const grid::GridSymmetry>
                                   grid_symmetry = nullptr);

            void set_density_matrix(const Eigen::MatrixXd&,
                                    const Eigen::MatrixXd&) override;

            Eigen::MatrixXd
            energy_gradient(const Eigen::MatrixXd& P_alpha,
                            const Eigen::MatrixXd& P_beta,
                            const std::vector<unsigned>& atoms) override;

            // the response of the potential is not available: these throw
            // std::logic_error
            void set_density_matrix_for_CPHF(const Eigen::MatrixXd&,
                                             const Eigen::MatrixXd&,
                                             const Eigen::MatrixXd&,
                                             const Eigen::MatrixXd&) override;
            void calc_matrix_core_gradient(
                const Eigen::MatrixXd& P,
                const std::vector<unsigned>& atoms) override;

        private:
            // the closed-shell density matrix of the same total density, to
            // m_P
            void set_closed_shell_density(const Eigen::MatrixXd& P_alpha,
                                          const Eigen::MatrixXd& P_beta);

            // The values of VV10 at the points of the grid, for the density
            // matrix set, in m_point_data.  Collective.
            void evaluate_points(bool coordinates);

            const xc::VV10Parameters m_parameters;

            // the points of the grid, block by block
            Eigen::MatrixXd m_coords;
            Eigen::VectorXd m_weights;
            // of the unique points
            grid::VV10::Images m_images;

            // the points with a density in the last evaluate_points(), and
            // these with their images
            std::size_t m_no_points = 0;
            std::size_t m_no_points_with_images = 0;
        };
    }
}

#endif
