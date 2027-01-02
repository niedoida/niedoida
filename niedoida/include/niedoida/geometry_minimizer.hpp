/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GEOMETRY_MINIMIZER_HPP
#define NIEDOIDA_GEOMETRY_MINIMIZER_HPP

#include <cstddef>
#include <functional>
#include <vector>

#include <Eigen/Core>

// What the geometry optimization needs from the library that minimizes the
// energy: minimize() below and nothing else.  Its implementation,
// src/geometry_minimizer_dlfind.cpp, is the only file that knows DL-FIND;
// another library replaces it by implementing minimize() in a file of its
// own.

namespace niedoida {
    namespace geometry_minimizer {

        enum class Coordinates {
            CARTESIAN,
            // delocalized internal coordinates of the whole molecule; where
            // they do not do, as for a linear one, minimize() takes others
            // and says so in the log
            DELOCALIZED_INTERNAL
        };

        struct Options {
            Coordinates coordinates = Coordinates::CARTESIAN;
            // convergence threshold for the largest component of the
            // gradient, in hartree/bohr; the minimizer may derive further
            // criteria (step, energy change) from it
            double gradient_tolerance = 4.5e-4;
            std::size_t max_evaluations = 100;
        };

        // Returns the energy (hartree) at the Cartesian coordinates x of all
        // atoms (bohr, ordered x1 y1 z1 x2 ...) and stores its gradient
        // (hartree/bohr) in g.  An exception it throws ends the minimization
        // and propagates out of minimize().
        using EnergyAndGradient =
            std::function<double(const Eigen::VectorXd& x, Eigen::VectorXd& g)>;

        struct Result {
            // false: max_evaluations were not enough
            bool converged;
            std::size_t evaluations;
        };

        // Minimizes the energy of the molecule whose atoms have the given
        // atomic numbers, starting from the coordinates x.  On return x holds
        // the last geometry evaluated: the minimum if the run converged.
        Result minimize(const std::vector<unsigned>& atomic_numbers,
                        Eigen::VectorXd& x,
                        const EnergyAndGradient& energy_and_gradient,
                        const Options& options);
    }
}

#endif
