/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// built without -ffast-math, see CMakeLists.txt

#include "misc_kit/is_finite.hpp"

#include <cmath>

namespace niedoida {
    namespace misc {
        bool is_finite(double x)
        {
            return std::isfinite(x);
        }
    }
}
