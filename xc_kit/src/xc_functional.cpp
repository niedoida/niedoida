/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "xc_kit/xc_functional.hpp"

#include <algorithm>
#include <stdexcept>

namespace niedoida {
    namespace xc {
        XCFunctional::XCFunctional(LDAXCFunctional f): _family(XCFamily::LDA)
        {
            _terms.push_back({1, _family, {}});
            _terms.back().lda = f;
        }

        XCFunctional::XCFunctional(GGAXCFunctional f): _family(XCFamily::GGA)
        {
            _terms.push_back({1, _family, {}});
            _terms.back().gga = f;
        }

        XCFunctional::XCFunctional(MGGAXCFunctional f): _family(XCFamily::MGGA)
        {
            _terms.push_back({1, _family, {}});
            _terms.back().mgga = f;
        }

        XCFunctional& XCFunctional::operator+=(const XCFunctional& f)
        {
            // by value, since f may be *this
            const std::vector<Term> terms = f._terms;
            _terms.insert(_terms.end(), terms.begin(), terms.end());
            _family = std::max(_family, f._family);
            return *this;
        }

        XCFunctional& XCFunctional::operator*=(double c)
        {
            for (Term& t : _terms)
                t.coefficient *= c;
            return *this;
        }

        XCFunctionalData
        XCFunctional::operator()(const XCVariables& x, unsigned n) const
        {
            if (n > max_order())
                throw std::invalid_argument(
                    "xc functional derivatives of this order are not "
                    "available");

            XCFunctionalData r;

            for (const Term& t : _terms)
                switch (t.family) {
                case XCFamily::LDA:
                    r.add(t.coefficient, t.lda(x.rhoa, x.rhob, n), n);
                    break;
                case XCFamily::GGA:
                    r.add(t.coefficient,
                          t.gga(x.rhoa,
                                x.rhob,
                                x.gammaaa,
                                x.gammaab,
                                x.gammabb,
                                n),
                          n);
                    break;
                case XCFamily::MGGA:
                    r.add(t.coefficient,
                          t.mgga(x.rhoa,
                                 x.rhob,
                                 x.gammaaa,
                                 x.gammaab,
                                 x.gammabb,
                                 x.taua,
                                 x.taub,
                                 n),
                          n);
                    break;
                case XCFamily::NONE:
                    break;
                }

            return r;
        }
    }
}
