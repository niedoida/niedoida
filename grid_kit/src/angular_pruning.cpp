/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/angular_pruning.hpp"

#include <limits>

namespace {
    // Lebedev grids of 14, 26, 194 and 302 points are exact for spherical
    // harmonics up to the degree 5, 7, 23 and 29.  With 14 points in the
    // core the energy of GeH4 is 2.4 microhartree off, with 26 it is not.
    constexpr std::size_t core_size = 26;

    // CuCl2, NiCl2 and Fe(CO)5 are up to 940 microhartree off without a
    // lower bound, up to 1.6 with 110 points and up to 0.8 with 194
    constexpr std::size_t d_size = 194;

    // f shells have densities of a higher degree (6 instead of 4); no basis
    // set distributed with niedoida has f elements, so this is not tested
    constexpr std::size_t f_size = 302;

    // The radius of the core, in bohr.  The open d shells reach closer to
    // the nucleus than the valence shells of the other elements: with 0.2
    // bohr for the d elements too, CuCl2/3-21G is 15 microhartree off.  The
    // partition functions are constant within 0.18 of the distance to the
    // nearest nucleus, i.e. for all bonds longer than 1.1 bohr.
    constexpr double core_radius = 0.2;
    constexpr double d_core_radius = 0.1;

    // the open d and f shells do not matter beyond this radius, in bohr
    constexpr double d_radius = 3;

    bool is_d_element(unsigned z)
    {
        return (z >= 21 && z <= 30) || (z >= 39 && z <= 48) ||
               (z >= 72 && z <= 80) || (z >= 104 && z <= 112);
    }

    bool is_f_element(unsigned z)
    {
        return (z >= 57 && z <= 71) || (z >= 89 && z <= 103);
    }
}

namespace niedoida {
    namespace grid {
        std::size_t
        angular_grid_index(std::size_t requested_size,
                           const std::vector<std::size_t>& allowed_sizes)
        {
            for (std::size_t i = 0; i < allowed_sizes.size(); ++i)
                if (allowed_sizes[i] >= requested_size)
                    return i;

            return allowed_sizes.size() - 1;
        }

        AngularBounds angular_bounds(unsigned z, double r)
        {
            constexpr std::size_t unlimited =
                std::numeric_limits<std::size_t>::max();

            const bool d = is_d_element(z);
            const bool f = is_f_element(z);

            if (r < (d || f ? d_core_radius : core_radius))
                return {core_size, core_size};

            if ((d || f) && r < d_radius)
                return {f ? f_size : d_size, unlimited};

            return {0, unlimited};
        }
    }
}
