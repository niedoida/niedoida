/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/radial_grids.hpp"
#include "grid_kit/radial_mapping.hpp"

namespace niedoida {
    namespace grid {
        misc::Quadrature koester_radial_grid(
            std::function<misc::Quadrature(double, double, std::size_t)> q,
            std::size_t n)
        {
            const KoesterMapping mapping;

            misc::Quadrature g = q(0, 1, n);
            for (auto& [r, w] : g) {
                const double x = r;
                r = mapping.radius(x);
                w *= mapping.derivative(x);
            }
            return g;
        }

        misc::Quadrature
        KoesterRadialGrid::operator()(const core::AtomicBasisSet& abs) const
        {
            const unsigned z = abs.atom().isotope->element->atomic_number;
            return koester_radial_grid(_q, no_radial_shells(z, _no_points));
        }
    }
}
