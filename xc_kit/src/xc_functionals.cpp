/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "xc_kit/xc_functionals.hpp"

namespace niedoida {
    namespace xc {
        const std::vector<NamedXCFunctional>& xc_functionals()
        {
            static const std::vector<NamedXCFunctional> functionals = {
#define XC_FUNCTIONAL(family, name, formula, libxc_id)                         \
    {#name, name##_functional},
#include "xc_kit/xc_functionals.def"
            };

            return functionals;
        }
    }
}
