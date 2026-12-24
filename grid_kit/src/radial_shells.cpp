/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/radial_grids.hpp"

#include <algorithm>
#include <iterator>

namespace {
    // the last elements of the rows of the periodic table
    constexpr unsigned noble_gases[] = {2, 10, 18, 36, 54};

    // The shells of the elements of each row, in per cent of those of Li-Ne.
    // The more electron shells, the more radial shells it takes: for 0.3
    // microhartree in the hydrides of most elements of rows 2 to 5 (B3LYP)
    // the treutler mapping needs 60, 70, 90 and 100, and for that of Cs 100.
    // H needs as many as Li-Ne, not fewer: its part of a molecule reaches
    // far into that of its neighbour, whose density varies more.
    constexpr std::size_t percentages[] = {100, 100, 110, 125, 140, 150};
}

namespace niedoida {
    namespace grid {
        std::size_t no_radial_shells(unsigned atomic_number,
                                     std::size_t max_no_radial_points)
        {
            const auto row = std::lower_bound(std::begin(noble_gases),
                                              std::end(noble_gases),
                                              atomic_number) -
                             std::begin(noble_gases);
            return max_no_radial_points * percentages[row] / 100;
        }
    }
}
