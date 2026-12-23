/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_LEBEDEV_TABLES_HPP
#define NIEDOIDA_GRID_KIT_LEBEDEV_TABLES_HPP

#include <cstddef>
#include <span>

namespace niedoida {
    namespace grid {
        // The points of a Lebedev grid that the symmetry operations of the
        // octahedron turn into each other, all with the same weight; the
        // weights of a grid sum to 1.  kind (1 to 6), a and b are those of
        // the functions gen_oh_<kind> in ll_spherical_grid.cpp, which
        // generate the points; a and b are 0 where they are not used.
        struct LebedevOrbit {
            int kind;
            double a;
            double b;
            double weight;
        };

        struct LebedevTable {
            std::size_t no_points;
            std::span<const LebedevOrbit> orbits;
        };

        // The Lebedev grids with more than 974 points, by size
        std::span<const LebedevTable> large_lebedev_tables();
    }
}

#endif
