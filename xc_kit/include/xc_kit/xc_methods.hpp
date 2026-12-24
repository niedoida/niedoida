/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_METHODS_HPP
#define NIEDOIDA_XC_KIT_XC_METHODS_HPP

#include "xc_kit/xc_functional.hpp"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace niedoida {
    namespace xc {
        // the parameters of the D3 dispersion correction with zero damping
        struct D3Parameters {
            double rs6;
            double s8;
            double s6 = 1;
            double rs8 = 1;
        };

        // The exact exchange that a range-separated hybrid adds at long range:
        // the exchange energy of electrons that repel each other with
        // erf(omega r) / r instead of 1 / r.
        struct LongRangeExchange {
            double exact_exchange = 0;
            double omega = 0;
        };

        // The parameters b and C of the non-local correlation VV10,
        // grid_kit/vv10.hpp.
        struct VV10Parameters {
            double b;
            double c;
        };

        // A method of the Kohn-Sham calculations, as the user chooses it:
        //
        //   E = E_xc[functional] + exact_exchange E_x[HF]
        //       + long_range.exact_exchange E_x[HF, erf(omega r) / r]
        //       + mp2_correlation E_c[MP2] + E_c[VV10]
        struct XCMethod {
            // in the input: lower case
            std::string name;

            // in the output
            std::string display_name;

            XCFunctional functional;

            // the fraction of the exact exchange; that at short range, if
            // there is long_range too
            double exact_exchange = 0;

            // the fraction of the MP2 correlation of a double hybrid
            double mp2_correlation = 0;

            std::optional<D3Parameters> d3 = std::nullopt;

            // For large distances the fraction of the exact exchange is
            // exact_exchange + long_range.exact_exchange.
            LongRangeExchange long_range = {};

            std::optional<VV10Parameters> vv10 = std::nullopt;
        };

        // All methods, Hartree-Fock ("hf") the first.  The list is in
        // xc_methods.cpp.
        const std::vector<XCMethod>& xc_methods();

        // The method of that name, 0 if there is none.  Case and everything
        // but letters and digits are ignored: M06-2X, m062x and m06_2x are
        // the same.
        const XCMethod* find_xc_method(std::string_view name);
    }
}

#endif
