/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_FUNCTIONAL_HPP
#define NIEDOIDA_XC_KIT_XC_FUNCTIONAL_HPP

#include "xc_kit/xc_functional_data.hpp"

#include <vector>

namespace niedoida {
    namespace xc {
        // The functionals of xc_functionals.def.  They return the energy
        // density and its derivatives up to the n-th.
        typedef XCFunctionalData (*LDAXCFunctional)(double rhoa,
                                                    double rhob,
                                                    unsigned n);

        typedef XCFunctionalData (*GGAXCFunctional)(double rhoa,
                                                    double rhob,
                                                    double gammaaa,
                                                    double gammaab,
                                                    double gammabb,
                                                    unsigned n);

        typedef XCFunctionalData (*MGGAXCFunctional)(double rhoa,
                                                     double rhob,
                                                     double gammaaa,
                                                     double gammaab,
                                                     double gammabb,
                                                     double taua,
                                                     double taub,
                                                     unsigned n);

        // What a functional depends on: nothing (it is zero), the spin
        // densities, their gradients too, or the kinetic energy densities as
        // well.  Each family takes the variables of those before it.
        enum class XCFamily { NONE, LDA, GGA, MGGA };

        // A linear combination of the functionals of xc_functionals.def:
        //
        //   const XCFunctional pbe_x = pbe_x_functional;
        //   const XCFunctional pbe_c = pbe_c_functional;
        //   const XCFunctional pbe0 = 0.75 * pbe_x + pbe_c;
        //
        // Default constructed, it is zero, as in Hartree-Fock.
        class XCFunctional {
        public:
            XCFunctional() = default;
            XCFunctional(LDAXCFunctional f);
            XCFunctional(GGAXCFunctional f);
            XCFunctional(MGGAXCFunctional f);

            XCFamily family() const { return _family; }

            // false for the functional that is zero
            explicit operator bool() const { return _family != XCFamily::NONE; }

            bool needs_gradient() const { return _family >= XCFamily::GGA; }
            bool needs_tau() const { return _family >= XCFamily::MGGA; }

            // the highest order of the derivatives provided
            unsigned max_order() const { return needs_tau() ? 2 : 3; }

            // The energy density and its derivatives up to the n-th.  The
            // variables the functional does not depend on are not used.
            XCFunctionalData operator()(const XCVariables& x, unsigned n) const;

            XCFunctional& operator+=(const XCFunctional& f);
            XCFunctional& operator*=(double c);

        private:
            struct Term {
                double coefficient;
                XCFamily family;
                union {
                    LDAXCFunctional lda;
                    GGAXCFunctional gga;
                    MGGAXCFunctional mgga;
                };
            };

            std::vector<Term> _terms;
            XCFamily _family = XCFamily::NONE;
        };

        inline XCFunctional operator+(XCFunctional f, const XCFunctional& g)
        {
            return f += g;
        }

        inline XCFunctional operator*(double c, XCFunctional f)
        {
            return f *= c;
        }
    }
}

#endif
