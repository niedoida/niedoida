/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_FUNCTIONAL_DATA_HPP
#define NIEDOIDA_XC_KIT_XC_FUNCTIONAL_DATA_HPP

namespace niedoida {
    namespace xc {
        // The variables of an xc functional at a point: the spin densities,
        // gamma_st = grad rho_s . grad rho_t and the kinetic energy densities
        // tau_s = 1/2 sum_i |grad phi_is|^2.
        struct XCVariables {
            double rhoa = 0;
            double rhob = 0;
            double gammaaa = 0;
            double gammaab = 0;
            double gammabb = 0;
            double taua = 0;
            double taub = 0;
        };

        // The energy density, per volume, of an xc functional at a point and
        // its derivatives with respect to those variables, listed in
        // xc_derivatives.def.
        struct XCFunctionalData {
            double e = 0;

#define XC_DERIVATIVE_1(member, u) double member = 0;
#define XC_DERIVATIVE_2(member, u, v) double member = 0;
#define XC_DERIVATIVE_3(member, u, v, w) double member = 0;
#include "xc_kit/xc_derivatives.def"

            // Add c times d, whose derivatives beyond the n-th are zero.
            void add(double c, const XCFunctionalData& d, unsigned n);
        };

        inline void
        XCFunctionalData::add(double c, const XCFunctionalData& d, unsigned n)
        {
            e += c * d.e;

            if (n < 1)
                return;

#define XC_DERIVATIVE_1(member, u) member += c * d.member;
#include "xc_kit/xc_derivatives.def"

            if (n < 2)
                return;

#define XC_DERIVATIVE_2(member, u, v) member += c * d.member;
#include "xc_kit/xc_derivatives.def"

            if (n < 3)
                return;

#define XC_DERIVATIVE_3(member, u, v, w) member += c * d.member;
#include "xc_kit/xc_derivatives.def"
        }

        inline XCFunctionalData operator*(double c, const XCFunctionalData& d)
        {
            XCFunctionalData r;
            r.add(c, d, 3);
            return r;
        }

        inline XCFunctionalData
        operator+(const XCFunctionalData& a, const XCFunctionalData& b)
        {
            XCFunctionalData r(a);
            r.add(1, b, 3);
            return r;
        }
    }
}

#endif
