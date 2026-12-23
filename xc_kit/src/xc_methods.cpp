/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "xc_kit/xc_methods.hpp"

#include "xc_kit/xc_functionals.hpp"

#include <algorithm>

namespace niedoida {
    namespace xc {
        namespace {
            std::vector<XCMethod> make_xc_methods()
            {
                // the functionals of xc_functionals.def under their names
#define XC_FUNCTIONAL(family, name, formula, libxc_id)                         \
    [[maybe_unused]] const XCFunctional name = name##_functional;
#include "xc_kit/xc_functionals.def"

                typedef D3Parameters D3;
                typedef VV10Parameters VV10;
                const std::nullopt_t none = std::nullopt;

                // The Slater exchange and the B88 correction of B3LYP and
                // B3PW91, with the coefficients 0.80 and 0.72.
                const XCFunctional b3_x = 0.08 * slater_x + 0.72 * becke88_x;

                const XCFunctional b3lyp = b3_x + 0.19 * vwn3_c + 0.81 * lyp_c;

                // The exact exchange of the QIDH double hybrids, 3^(-1/3),
                // and of the CIDH ones, 6^(-1/3).
                const double qidh = 0.6933612743506347;
                const double cidh = 0.5503212081491045;

                // name, name in the output, functional, fraction of the
                // exact exchange, fraction of the MP2 correlation, D3,
                // fraction of the exact exchange added at long range and
                // its omega, b and C of VV10
                return {
                    {"hf", "HF", {}, 1, 0, D3{1.158, 1.746}},

                    // LDA
                    {"hfvwn", "HFVWN", vwn_c, 1},
                    {"slater", "SLATER", slater_x, 0, 0,
                     D3{0.999, -1.957, 1, 0.697}},
                    {"svwn", "SVWN", slater_x + vwn_c},

                    // GGA
                    {"slyp", "SLYP", slater_x + lyp_c},
                    {"becke", "BECKE", becke88_x},
                    {"blyp", "BLYP", becke88_x + lyp_c, 0, 0,
                     D3{1.094, 1.682}},
                    {"bp86", "BP86", becke88_x + p86_c, 0, 0,
                     D3{1.139, 1.683}},
                    {"olyp", "OLYP", optx_x + lyp_c, 0, 0,
                     D3{0.806, 1.764}},
                    {"pw91", "PW91", pw91_x + pw91_c},
                    {"mpw91", "MPW91", mpw91_x + pw91_c, 0, 0,
                     D3{1.3725, 1.9467}},
                    {"mpw91lyp", "MPW91LYP", mpw91_x + lyp_c, 0, 0,
                     D3{1.239, 1.098}},
                    {"pbe", "PBE", pbe_x + pbe_c, 0, 0,
                     D3{1.217, 0.722}},
                    {"revpbe", "revPBE", revpbe_x + pbe_c, 0, 0,
                     D3{0.923, 1.010}},
                    {"rpbe", "RPBE", rpbe_x + pbe_c, 0, 0,
                     D3{0.872, 0.514}},
                    {"mpbe", "mPBE", mpbe_x + pbe_c},
                    {"pbesol", "PBEsol", pbesol_x + pbesol_c, 0, 0,
                     D3{1.345, 0.612}},
                    {"b97-d", "B97-D", b97_d_xc, 0, 0,
                     D3{0.892, 0.909}},
                    {"hcth93", "HCTH93", hcth93_xc},
                    {"hcth120", "HCTH120", hcth120_xc, 0, 0,
                     D3{1.221, 1.206}},
                    {"hcth147", "HCTH147", hcth147_xc},
                    {"hcth407", "HCTH407", hcth407_xc, 0, 0,
                     D3{4.0426, 2.7694}},

                    // hybrid GGA
                    {"b3lyp", "B3LYP", b3lyp, 0.20, 0,
                     D3{1.261, 1.703}},
                    {"b3lyp5", "B3LYP5",
                     b3_x + 0.19 * vwn_c + 0.81 * lyp_c, 0.20, 0,
                     D3{1.261, 1.703}},
                    {"mb3lyp", "mB3LYP", b3lyp, 0.15},
                    {"b3pw91", "B3PW91",
                     b3_x + 0.19 * pw92_c + 0.81 * pw91_c, 0.20, 0,
                     D3{1.176, 1.775}},
                    {"b1lyp", "B1LYP", 0.75 * becke88_x + lyp_c, 0.25},
                    {"bhandhlyp", "BHandHLYP", 0.5 * becke88_x + lyp_c,
                     0.5, 0,
                     D3{1.370, 1.442}},
                    {"x3lyp", "X3LYP",
                     0.073 * slater_x + 0.542385 * becke88_x +
                         0.166615 * pw91_x + 0.129 * vwn3_c + 0.871 * lyp_c,
                     0.218, 0,
                     D3{1.0, 0.299}},
                    {"o3lyp", "O3LYP",
                     (0.9262 - 1.05151 * 0.8133) * slater_x +
                         0.8133 * optx_x + 0.19 * vwn_c + 0.81 * lyp_c,
                     0.1161, 0,
                     D3{1.406, 1.8058}},
                    {"mpw1pw91", "mPW1PW91", 0.75 * mpw91_x + pw91_c,
                     0.25, 0,
                     D3{1.2892, 1.4758}},
                    {"mpw1k", "mPW1K", 0.572 * mpw91_x + pw91_c, 0.428},
                    {"pbe0", "PBE0", 0.75 * pbe_x + pbe_c, 0.25, 0,
                     D3{1.287, 0.928}},
                    {"pbe38", "PBE38", 0.625 * pbe_x + pbe_c, 0.375, 0,
                     D3{1.333, 0.998}},
                    {"revpbe0", "revPBE0", 0.75 * revpbe_x + pbe_c, 0.25, 0,
                     D3{0.949, 0.792}},
                    {"b97", "B97", b97_xc, 0.1943},
                    {"b97-1", "B97-1", b97_1_xc, 0.21, 0,
                     D3{3.7924, 1.6418}},
                    {"b97-2", "B97-2", b97_2_xc, 0.21, 0,
                     D3{1.7066, 2.4661}},
                    {"b97-3", "B97-3", b97_3_xc, 0.269288},

                    // range-separated hybrid GGA
                    {"cam-b3lyp", "CAM-B3LYP",
                     0.35 * becke88_x + 0.46 * becke88_sr033_x +
                         0.19 * vwn_c + 0.81 * lyp_c,
                     0.19, 0,
                     D3{1.378, 1.217}, {0.46, 0.33}},
                    {"lc-blyp", "LC-BLYP", becke88_sr033_x + lyp_c, 0, 0,
                     none, {1, 0.33}},
                    {"hse06", "HSE06",
                     wpbeh_x + (-0.25) * wpbeh_sr011_x + pbe_c, 0.25, 0,
                     D3{1.129, 0.109}, {-0.25, 0.11}},
                    {"wb97", "wB97", wb97_xc, 0, 0,
                     none, {1, 0.4}},
                    {"wb97x", "wB97X", wb97x_xc, 0.157706, 0,
                     none, {1 - 0.157706, 0.3}},
                    {"wb97x-d3", "wB97X-D3", wb97x_d3_xc, 0.195728, 0,
                     D3{1.281, 1.0, 1, 1.094}, {1 - 0.195728, 0.25}},
                    {"wb97x-v", "wB97X-V", wb97x_v_xc, 0.167, 0,
                     none, {1 - 0.167, 0.3}, VV10{6.0, 0.01}},

                    // meta-GGA
                    {"tpss", "TPSS", tpss_x + tpss_c, 0, 0,
                     D3{1.166, 1.105}},
                    {"revtpss", "revTPSS", revtpss_x + revtpss_c, 0, 0,
                     D3{1.3491, 1.3666}},
                    {"scan", "SCAN", scan_x + scan_c, 0, 0,
                     D3{1.324, 0}},
                    {"r2scan", "r2SCAN", r2scan_x + r2scan_c},
                    {"m06-l", "M06-L", m06_l_x + m06_l_c, 0, 0,
                     D3{1.581, 0}},
                    {"revm06-l", "revM06-L", revm06_l_x + revm06_l_c},
                    {"mn15-l", "MN15-L", mn15_l_x + mn15_l_c, 0, 0,
                     D3{3.3388, 0}},
                    {"b97m-v", "B97M-V", b97m_v_xc, 0, 0,
                     none, {}, VV10{6.0, 0.01}},

                    // hybrid meta-GGA
                    {"tpssh", "TPSSh", 0.90 * tpss_x + tpss_c, 0.10, 0,
                     D3{1.223, 1.219}},
                    {"tpss0", "TPSS0", 0.75 * tpss_x + tpss_c, 0.25, 0,
                     D3{1.252, 1.242}},
                    {"revtpssh", "revTPSSh", 0.90 * revtpss_x + revtpss_c,
                     0.10, 0,
                     D3{1.3224, 1.2504}},
                    {"scan0", "SCAN0", 0.75 * scan_x + scan_c, 0.25},
                    {"r2scanh", "r2SCANh", 0.90 * r2scan_x + r2scan_c, 0.10},
                    {"r2scan0", "r2SCAN0", 0.75 * r2scan_x + r2scan_c, 0.25},
                    {"r2scan50", "r2SCAN50", 0.5 * r2scan_x + r2scan_c, 0.5},
                    {"b1b95", "B1B95", 0.72 * becke88_x + b95_c, 0.28, 0,
                     D3{1.613, 1.868}},
                    {"bb1k", "BB1K", 0.58 * becke88_x + b95_c, 0.42},
                    {"mpw1b95", "mPW1B95", 0.69 * mpw91_x + b95_c, 0.31, 0,
                     D3{1.605, 1.118}},
                    {"mpwb1k", "mPWB1K", 0.56 * mpw91_x + b95_c, 0.44, 0,
                     D3{1.671, 1.061}},
                    {"pw6b95", "PW6B95", pw6b95_xc, 0.28, 0,
                     D3{1.532, 0.862}},
                    {"bmk", "BMK", bmk_x + bmk_c, 0.42, 0,
                     D3{1.931, 2.168}},
                    {"m05", "M05", m05_x + m05_c, 0.28, 0,
                     D3{1.373, 0.595}},
                    {"m05-2x", "M05-2X", m05_2x_x + m05_2x_c, 0.56, 0,
                     D3{1.417, 0}},
                    {"m06", "M06", m06_x + m06_c, 0.27, 0,
                     D3{1.325, 0}},
                    {"m06-2x", "M06-2X", m06_2x_x + m06_2x_c, 0.54, 0,
                     D3{1.619, 0}},
                    {"m06-hf", "M06-HF", m06_hf_x + m06_hf_c, 1, 0,
                     D3{1.446, 0}},
                    {"revm06", "revM06", revm06_x + revm06_c, 0.4041},
                    {"m08-hx", "M08-HX", m08_hx_x + m08_hx_c, 0.5223, 0,
                     D3{1.6247, 0}},
                    {"mn15", "MN15", mn15_x + mn15_c, 0.44},

                    // range-separated hybrid meta-GGA
                    {"wb97m-v", "wB97M-V", wb97m_v_xc, 0.15, 0,
                     none, {1 - 0.15, 0.3}, VV10{6.0, 0.01}},

                    // double hybrids
                    {"b2plyp", "B2PLYP", 0.47 * becke88_x + 0.73 * lyp_c,
                     0.53, 0.27,
                     D3{1.427, 1.022, 0.64}},
                    {"b2gp-plyp", "B2GP-PLYP",
                     0.35 * becke88_x + 0.64 * lyp_c, 0.65, 0.36,
                     D3{1.586, 0.760, 0.56}},
                    {"mpw2plyp", "mPW2PLYP", 0.45 * mpw91_x + 0.75 * lyp_c,
                     0.55, 0.25,
                     D3{1.5527, 0.7529, 0.66}},
                    {"pbe0-dh", "PBE0-DH", 0.5 * pbe_x + 0.875 * pbe_c,
                     0.5, 0.125,
                     D3{1.394, 0.748, 0.84}},
                    {"pbe-qidh", "PBE-QIDH",
                     (1 - qidh) * pbe_x + 2.0 / 3 * pbe_c, qidh, 1.0 / 3},
                    {"r2scan0-dh", "r2SCAN0-DH",
                     0.5 * r2scan_x + 0.875 * r2scan_c, 0.5, 0.125},
                    {"r2scan-cidh", "r2SCAN-CIDH",
                     (1 - cidh) * r2scan_x + 5.0 / 6 * r2scan_c,
                     cidh, 1.0 / 6},
                    {"r2scan-qidh", "r2SCAN-QIDH",
                     (1 - qidh) * r2scan_x + 2.0 / 3 * r2scan_c,
                     qidh, 1.0 / 3},
                };
            }

            // the letters, in lower case, and the digits of the name
            std::string normalized(std::string_view name)
            {
                std::string result;
                for (const char c : name)
                    if (c >= 'A' && c <= 'Z')
                        result += static_cast<char>(c - 'A' + 'a');
                    else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
                        result += c;
                return result;
            }
        }

        const std::vector<XCMethod>& xc_methods()
        {
            static const std::vector<XCMethod> methods = make_xc_methods();
            return methods;
        }

        const XCMethod* find_xc_method(std::string_view name)
        {
            const std::string s = normalized(name);
            const std::vector<XCMethod>& methods = xc_methods();
            const auto i =
                std::find_if(methods.begin(), methods.end(), [&](auto& m) {
                    return normalized(m.name) == s;
                });
            return i != methods.end() ? &*i : nullptr;
        }
    }
}
