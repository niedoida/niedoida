/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated file, do not modify
#include "xc_kit/xc_functionals.hpp"

#include <cmath>
#include <limits>

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated, do not modify
namespace niedoida {
    namespace xc {
        XCFunctionalData slater_x_functional(
            double rhoa, double rhob,
            unsigned n)
        {
            const double eps = std::numeric_limits<double>::epsilon();
            const double Pi = 3.1415926535897932384626433832795028842;

            XCFunctionalData result;

            if (rhoa + rhob < 2 * eps)
                return result;

            // The derivatives share their subexpressions, so the variables
            // of each order serve the higher orders too.  They are computed
            // whatever the guards on the derivatives: those keep only the
            // derivatives with respect to a density below eps zero, and the
            // variables only they need may come out infinite or NaN, unused.

            // Value of the functional itself, and its limits where one of
            // the densities is below eps

            const double c1 = 4. / 3.;
            const double c2 = std::pow(rhoa, c1);
            const double c3 = std::pow(rhob, c1);
            const double c4 = 3. * std::pow(6. / Pi, 1. / 3.);
            if (rhoa >= eps && rhob >= eps)
                result.e =  - ( ( c2 + c3)  * c4)  / 4.;
            if (rhoa < eps) {
                result.e =  - ( c3 * c4)  / 4.;
            }
            if (rhob < eps) {
                result.e =  - ( c2 * c4)  / 4.;
            }


            if (n < 1)
                return result;

            // First derivatives

            const double c5 = c1 - 1;
            if (rhoa >= eps)
                result.de_dra =  - ( c4 * c1 * std::pow(rhoa, c5))  / 4.;
            if (rhob >= eps)
                result.de_drb =  - ( c4 * c1 * std::pow(rhob, c5))  / 4.;


            if (n < 2)
                return result;

            // Second derivatives

            const double c6 = c5 - 1;
            if (rhoa >= eps)
                result.d2e_drara =  - ( c4 * c1 * c5 * std::pow(rhoa, c6))  / 4.;
            if (rhob >= eps)
                result.d2e_drbrb =  - ( c4 * c1 * c5 * std::pow(rhob, c6))  / 4.;


            if (n < 3)
                return result;

            // Third derivatives

            const double c7 = c6 - 1;
            if (rhoa >= eps)
                result.d3e_drarara =  - ( c4 * c1 * c5 * c6 * std::pow(rhoa, c7))  / 4.;
            if (rhob >= eps)
                result.d3e_drbrbrb =  - ( c4 * c1 * c5 * c6 * std::pow(rhob, c7))  / 4.;


            return result;
        }
    }
}

