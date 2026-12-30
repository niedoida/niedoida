/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Auto-generated file, do not modify
#include "xc_functional_math.hpp"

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

            const double c1 = std::pow(6. / Pi, 0.33333333333333333333);
            const double c2 = std::pow(rhoa, 1.33333333333333333333);
            const double c3 = std::pow(rhob, 1.33333333333333333333);
            if (rhoa >= eps && rhob >= eps)
                result.e =  - 0.75 * c1 * ( c2 + c3) ;
            if (rhoa < eps) {
                result.e =  - 0.75 * c1 * c3;
            }
            if (rhob < eps) {
                result.e =  - 0.75 * c1 * c2;
            }


            if (n < 1)
                return result;

            // First derivatives

            if (rhoa >= eps)
                result.de_dra =  - 0.75 * c1 * 1.33333333333333333333 * std::pow(rhoa, 0.33333333333333333333);
            if (rhob >= eps)
                result.de_drb =  - 0.75 * c1 * 1.33333333333333333333 * std::pow(rhob, 0.33333333333333333333);


            if (n < 2)
                return result;

            // Second derivatives

            if (rhoa >= eps)
                result.d2e_drara =  - 0.75 * c1 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhoa, -0.66666666666666666666);
            if (rhob >= eps)
                result.d2e_drbrb =  - 0.75 * c1 * 1.33333333333333333333 * 0.33333333333333333333 * std::pow(rhob, -0.66666666666666666666);


            if (n < 3)
                return result;

            // Third derivatives

            if (rhoa >= eps)
                result.d3e_drarara =  - 0.75 * c1 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhoa, -1.66666666666666666666);
            if (rhob >= eps)
                result.d3e_drbrbrb =  - 0.75 * c1 * 1.33333333333333333333 * 0.33333333333333333333 * -0.66666666666666666666 * std::pow(rhob, -1.66666666666666666666);


            return result;
        }
    }
}

