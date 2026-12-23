/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_SIMPLE_SPHERICAL_GRID_HPP
#define NIEDOIDA_GRID_KIT_SIMPLE_SPHERICAL_GRID_HPP

#include "grid_kit/product_grid.hpp"
#include "misc_kit/per_thread.hpp"

#include <functional>
#include <Eigen/Dense>

namespace niedoida {
    namespace grid {
        class SimpleSphericalGrid: public SphericalGrid {
        public:
            SimpleSphericalGrid(
                std::shared_ptr<const core::System> system,
                std::function<double (const core::Shell&, double)> shell_range);

            bool in_range(std::size_t a,
                          double r,
                          double threshold) const override;

        protected:
            // The shells that may exceed threshold somewhere on the sphere
            // of radius r around atom a, and the ranges of all shells for
            // threshold.
            struct SphereShells {
                std::size_t a = std::size_t(-1);
                double r = -1;
                double threshold = -1;

                std::vector<double> ranges;
                std::vector<std::size_t> shells;
            };

            // Those of the sphere (a, r, threshold); each thread keeps the
            // last ones it found, which the angular grids of the same
            // sphere reuse.  Safe to call concurrently.
            const SphereShells&
            sphere_shells(std::size_t a, double r, double threshold) const;

            std::function<double (const core::Shell&, double)> _shell_range;

            std::vector<std::size_t> _allowed_sizes;

            std::vector<Eigen::Vector3d> _atom_coords;
            std::vector<const core::Shell*> _shells;
            std::vector<Eigen::Vector3d> _shell_coords;

        private:
            misc::PerThread<SphereShells> _sphere_shells;
        };
    }
}

#endif
