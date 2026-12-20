/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/gl_spherical_grid.hpp"

#include <cmath>
#include <functional>
#include <numbers>

namespace {
    inline double diff_norm(const double* p, const double* q)
    {
        const double dx = p[0] - q[0];
        const double dy = p[1] - q[1];
        const double dz = p[2] - q[2];

        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }
}

namespace niedoida {
    namespace grid {
        GLSphericalGrid::GLSphericalGrid(
            std::shared_ptr<const core::System> system,
            std::function<double(const core::Shell&, double)> shell_range) :
            SimpleSphericalGrid(system, shell_range)
        {
            for (std::size_t t = 5; t < 120; ++t)
                _allowed_sizes.push_back(2 * t * t);
        }

        const std::vector<std::size_t> GLSphericalGrid::allowed_sizes() const
        {
            return _allowed_sizes;
        }

        std::shared_ptr<core::Grid::Block> GLSphericalGrid::
        operator()(std::size_t a,
                   double r,
                   std::size_t size_index,
                   double threshold) const
        {
            assert(size_index < _allowed_sizes.size());
            const std::size_t no_points = _allowed_sizes[size_index];

            const std::size_t no_theta_points =
                no_points == 1
                    ? 1
                    : static_cast<std::size_t>(std::sqrt(no_points / 2.0));

            const std::size_t no_phi_points =
                no_theta_points == 1 ? 1 : 2 * no_theta_points;

            misc::Quadrature theta_g =
                misc::gauss_legendre_quadrature(-1, 1, no_theta_points);

            for (std::size_t p = 0; p < theta_g.size(); ++p) {
                const double ab = theta_g[p].first;
                theta_g[p].first = std::acos(ab);
                theta_g[p].second *= 1.0 / std::sqrt(1 - ab * ab);
            }

            misc::Quadrature phi_g = misc::simple_quadrature(
                0, 2 * std::numbers::pi, no_phi_points);

            const std::size_t block_size = no_theta_points * no_phi_points;
            std::shared_ptr<core::Grid::Block> block(
                new core::Grid::Block(block_size));
            const double atom_coords[3] = {
                _atom_coords[a](0), _atom_coords[a](1), _atom_coords[a](2)};

            if ((_prev_a != a) || (_prev_r != r) ||
                (_prev_threshold != threshold)) {

                _shell_ranges.clear();

                for (const core::Shell* s : _shells)
                    _shell_ranges.push_back(_shell_range(*s, threshold));

                _significant_sphere_shells.clear();
                _significant_sphere_shells.reserve(_shell_coords.size());

                // find all significant shells for this sphere
                for (std::size_t s = 0; s < _shell_ranges.size(); ++s) {
                    const double d =
                        diff_norm(atom_coords, &(_shell_coords[s](0)));
                    const double sr = _shell_ranges[s];

                    if ((d < r && r < d + sr) || (d >= r && r >= d - sr))
                        _significant_sphere_shells.push_back(s);
                }

                _prev_a = a;
                _prev_r = r;
                _prev_threshold = threshold;
            }

            std::size_t point = 0;

            for (std::size_t j = 0; j < theta_g.size(); ++j) {
                const double theta = theta_g[j].first;
                const double sin_theta = std::sin(theta);
                const double cos_theta = std::cos(theta);

                // find all significant shells for this circle: the points
                // of the circle lie in the plane z = z_A + r cos(theta), at
                // the distance r sin(theta) from the z axis through the
                // atom, so the circle comes closer to the centre of a
                // shell than the shell's range if
                //   (rho_q - r sin(theta))^2 + (z_q - r cos(theta))^2
                // is below the square of the range, where rho_q and z_q are
                // the cylindrical coordinates of the centre relative to the
                // atom
                std::vector<std::size_t> significant_circle_shells;
                significant_circle_shells.reserve(
                    _significant_sphere_shells.size());
                for (std::size_t qi = 0; qi < _significant_sphere_shells.size();
                     ++qi) {
                    const std::size_t q = _significant_sphere_shells[qi];
                    const double srq = _shell_ranges[q];
                    const double dx = _shell_coords[q](0) - atom_coords[0];
                    const double dy = _shell_coords[q](1) - atom_coords[1];
                    const double dz = _shell_coords[q](2) - atom_coords[2];
                    const double drho =
                        std::sqrt(dx * dx + dy * dy) - r * sin_theta;
                    const double dzc = dz - r * cos_theta;
                    // with a little slack for the rounding: the test of
                    // the points below decides
                    if (drho * drho + dzc * dzc < srq * srq * (1 + 1e-10))
                        significant_circle_shells.push_back(q);
                }

                for (std::size_t k = 0; k < phi_g.size(); ++k) {
                    const double phi = phi_g[k].first;

                    Eigen::Vector3d coords{{
                        atom_coords[0] + r * sin_theta * std::cos(phi),
                        atom_coords[1] + r * sin_theta * std::sin(phi),
                        atom_coords[2] + r * std::cos(theta)}};

                    // find all significant shells for this point
                    for (std::size_t qi = 0;
                         qi < significant_circle_shells.size();
                         ++qi) {
                        const std::size_t q = significant_circle_shells[qi];
                        const double srq = _shell_ranges[q];
                        if (diff_norm(coords.data(), _shell_coords[q].data()) < srq)
                            block->significant_shells[point].push_back(q);
                    }

                    block->coords.col(point) = coords;
                    block->weights(point) =
                        theta_g[j].second * sin_theta * phi_g[k].second;

                    point += 1;
                }
            }

            return block;
        }
    }
}
