/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_REFERENCE_POINTS_HPP
#define NIEDOIDA_XC_KIT_REFERENCE_POINTS_HPP

#include "functional_test_utils.hpp"

namespace xc_test {
    // The points of reference_data.inc, in the order of its columns.
    inline const std::vector<XCVariables> reference_points = {
        // valence densities, spin-polarized and closed-shell
        point(0.3, 0.18, 0.05, 0.01, 0.02, 3.1, 6.2),
        point(0.05, 0.05, 1e-3, 1e-3, 1e-3, 4.6, 4.6),
        // a bond with slowly varying density, kinetic energy densities below
        // and above that of the homogeneous electron gas
        point(0.12, 0.10, 2e-4, 1e-4, 1.5e-4, 1.2, 12.0),
        // close to a nucleus
        point(60.0, 55.0, 4e4, 3.5e4, 3.2e4, 0.8, 1.1),
        // the tail
        point(2e-4, 1e-4, 1.5e-8, 6e-9, 4e-9, 0.3, 0.1),
        // large reduced gradients
        point(0.01, 0.02, 0.004, -0.001, 0.003, 9.0, 2.0),
        // nearly one spin only
        point(0.4, 1e-3, 0.15, 1e-3, 5e-5, 5.0, 3.0),
    };
}

#endif
