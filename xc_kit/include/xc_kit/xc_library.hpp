/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_LIBRARY_HPP
#define NIEDOIDA_XC_KIT_XC_LIBRARY_HPP

namespace niedoida {
    namespace xc {
        // What evaluates the xc functionals: "built-in" for the generated
        // code, "libxc <version>" with NIEDOIDA_USE_LIBXC.
        const char* xc_library_name();
    }
}

#endif
