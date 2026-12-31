/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_VV10_HPP
#define NIEDOIDA_GRID_KIT_VV10_HPP

#include "xc_kit/xc_methods.hpp"

#include <Eigen/Dense>

#include <cstddef>
#include <vector>

namespace niedoida {
    namespace grid {
        // The non-local correlation energy VV10 (O. A. Vydrov, T. Van
        // Voorhis, J. Chem. Phys. 133, 244103 (2010)) of a density given at
        // the points r_i of a grid, w_i their weights:
        //
        //   E = sum_i w_i rho_i (beta + F_i / 2),
        //   F_i = sum_j w_j rho_j Phi_ij,
        //   Phi_ij = -3/2 / (g_ij g_ji (g_ij + g_ji)),
        //   g_ij = omega_i |r_i - r_j|^2 + kappa_i,
        //   omega = (C gamma^2 / rho^4 + 4 pi / 3 rho)^(1/2),
        //   kappa = 3/2 pi b (rho / (9 pi))^(1/6),
        //   beta = (3 / b^2)^(3/4) / 32,
        //
        // rho the density of all electrons and gamma = |grad rho|^2.
        //
        // The time grows with the square of the number of points.  Those with
        // a density below density_threshold are left out: they hold some 1e-6
        // electrons, whose energy is beta = 0.005 hartree each.
        //
        // On a symmetric grid with a symmetric density, a point may stand for
        // its images, which have the same F_i: the sum over i takes one point
        // of each set and only the sum over j all of them, which divides the
        // time by the number of the operations.
        class VV10 {
        public:
            static constexpr double density_threshold = 1e-8;

            // the points for which those of the grid stand besides themselves
            struct Images {
                // 3 x the number of the images of all the points
                Eigen::MatrixXd coords;
                // those of point p are first[p] <= k < first[p + 1]; empty if
                // no point has any
                std::vector<Eigen::Index> first;
            };

            // What evaluate() gives for a point: the energy density e, w_i e_i
            // summing up to E, and the derivatives of E, divided by the
            // weight of the point but for that with respect to the weight.
            // The images of the point change with it.
            enum Value {
                ENERGY,
                D_RHO,
                D_GAMMA,
                // with respect to the weight
                D_WEIGHT,
                // with respect to the coordinates of the point, at fixed
                // density
                D_X,
                D_Y,
                D_Z,
                NO_VALUES
            };

            // coords is 3 x the number of points; the weight of a point with
            // images is that of all of them together, of equal weights
            VV10(const xc::VV10Parameters& parameters,
                 const Eigen::MatrixXd& coords,
                 const Eigen::VectorXd& weights,
                 const Eigen::VectorXd& rho,
                 const Eigen::VectorXd& gamma,
                 const Images& images = {});

            // the points not left out
            std::size_t no_points() const { return _index.size(); }
            // these and their images
            std::size_t no_points_with_images() const { return _x.size(); }

            // Writes the values of the points first <= i < last of those not
            // left out to their columns of values, NO_VALUES x the number of
            // all points.  Those with respect to the coordinates are not
            // evaluated, and not written, unless coordinates is true.
            void evaluate(std::size_t first,
                          std::size_t last,
                          bool coordinates,
                          Eigen::MatrixXd& values) const;

        private:
            // appends a point to those of the sum over j; by value, as they
            // may be elements of the vectors it appends to
            void add_point(const Eigen::Vector3d& r,
                           double w_rho,
                           double omega,
                           double kappa);

            template <bool COORDINATES>
            void evaluate(std::size_t first,
                          std::size_t last,
                          Eigen::MatrixXd& values) const;

            double _beta;

            // of the points not left out, followed by their images: the
            // coordinates, w rho, omega and kappa
            std::vector<double> _x, _y, _z, _w_rho, _omega, _kappa;
            // of the points not left out: the number of the point, rho and
            // the derivatives of omega and of kappa
            std::vector<std::size_t> _index;
            std::vector<double> _rho, _domega_drho, _domega_dgamma,
                _dkappa_drho;
        };
    }
}

#endif
