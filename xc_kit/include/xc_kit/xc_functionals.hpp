/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_FUNCTIONALS_HPP
#define NIEDOIDA_XC_KIT_XC_FUNCTIONALS_HPP

#include "xc_kit/xc_functional.hpp"

#include <string>
#include <vector>

namespace niedoida {
    namespace xc {
        // <name>_functional() of each line of xc_functionals.def: a function
        // of the type LDAXCFunctional, GGAXCFunctional or MGGAXCFunctional.

#define XC_DECLARE_LDA(name)                                                   \
    XCFunctionalData name(double rhoa, double rhob, unsigned n);

#define XC_DECLARE_GGA(name)                                                   \
    XCFunctionalData name(double rhoa,                                         \
                          double rhob,                                         \
                          double gammaaa,                                      \
                          double gammaab,                                      \
                          double gammabb,                                      \
                          unsigned n);

#define XC_DECLARE_MGGA(name)                                                  \
    XCFunctionalData name(double rhoa,                                         \
                          double rhob,                                         \
                          double gammaaa,                                      \
                          double gammaab,                                      \
                          double gammabb,                                      \
                          double taua,                                         \
                          double taub,                                         \
                          unsigned n);

#define XC_FUNCTIONAL(family, name, formula, libxc_id)                         \
    XC_DECLARE_##family(name##_functional)
#include "xc_kit/xc_functionals.def"

#undef XC_DECLARE_LDA
#undef XC_DECLARE_GGA
#undef XC_DECLARE_MGGA

        struct NamedXCFunctional {
            std::string name;
            XCFunctional functional;
        };

        // all of them, in the order of the list
        const std::vector<NamedXCFunctional>& xc_functionals();
    }
}

#endif
