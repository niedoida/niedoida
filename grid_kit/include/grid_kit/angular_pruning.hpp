/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_ANGULAR_PRUNING_HPP
#define NIEDOIDA_GRID_KIT_ANGULAR_PRUNING_HPP

#include <cstddef>

namespace niedoida {
    namespace grid {
        // The least and the largest number of angular points worth using on
        // a radial shell.
        struct AngularBounds {
            std::size_t min;
            std::size_t max;

            // a single size: there is nothing to choose
            bool fixed() const { return min == max; }
        };

        // The bounds for the shell of radius r (bohr) around a nucleus of
        // the atomic number z, from what is known of the density there
        // without looking at the molecule:
        //
        // - in the core the density is nearly spherical and 26 points are
        //   enough, whatever the size used farther out, but 50 with
        //   meta-GGA functionals: with 26 the energy of water is 7
        //   microhartree off with BMK, 4 with M06 and 3 with B97M-V, and
        //   the gradient up to 30 microhartree/bohr;
        //
        // - around the core of the d and f elements it is not, as their
        //   compact, partly filled d or f shells take the symmetry of the
        //   surroundings.  The promolecule, made of spherical atoms, does
        //   not show that, so the grids adapted to it need a lower bound.
        //
        // Elsewhere there are no bounds.
        AngularBounds angular_bounds(unsigned z, double r, bool meta_gga = false);
    }
}

#endif
