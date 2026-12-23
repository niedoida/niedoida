/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Prints reference_data.inc, the energy densities of libxc's functionals at
// the points of reference_points.hpp.  Built with NIEDOIDA_USE_LIBXC; after
// adding a functional to xc_functionals.def, or a method to those below:
//
//   xc_kit/test/xc_kit_generate_reference > <source>/xc_kit/test/src/reference_data.inc

#include "reference_points.hpp"
#include "xc_kit/xc_library.hpp"

#include <xc.h>
#include <xc_funcs.h>

#include <cstdio>
#include <stdexcept>

using namespace niedoida::xc;

namespace {
    struct Method {
        const char* name;
        // the functionals of libxc whose sum the method is
        std::vector<int> ids;
    };

    const std::vector<Method> methods = {
        {"svwn", {XC_LDA_X, XC_LDA_C_VWN}},
        {"blyp", {XC_GGA_X_B88, XC_GGA_C_LYP}},
        {"bp86", {XC_GGA_X_B88, XC_GGA_C_P86}},
        {"olyp", {XC_GGA_X_OPTX, XC_GGA_C_LYP}},
        {"pw91", {XC_GGA_X_PW91, XC_GGA_C_PW91}},
        {"mpw91", {XC_GGA_X_MPW91, XC_GGA_C_PW91}},
        {"mpw91lyp", {XC_GGA_X_MPW91, XC_GGA_C_LYP}},
        {"pbe", {XC_GGA_X_PBE, XC_GGA_C_PBE}},
        {"revpbe", {XC_GGA_X_PBE_R, XC_GGA_C_PBE}},
        {"rpbe", {XC_GGA_X_RPBE, XC_GGA_C_PBE}},
        {"mpbe", {XC_GGA_X_MPBE, XC_GGA_C_PBE}},
        {"pbesol", {XC_GGA_X_PBE_SOL, XC_GGA_C_PBE_SOL}},
        {"b97-d", {XC_GGA_XC_B97_D}},
        {"hcth93", {XC_GGA_XC_HCTH_93}},
        {"hcth120", {XC_GGA_XC_HCTH_120}},
        {"hcth147", {XC_GGA_XC_HCTH_147}},
        {"hcth407", {XC_GGA_XC_HCTH_407}},
        {"b3lyp", {XC_HYB_GGA_XC_B3LYP}},
        {"b3lyp5", {XC_HYB_GGA_XC_B3LYP5}},
        {"b3pw91", {XC_HYB_GGA_XC_B3PW91}},
        {"b1lyp", {XC_HYB_GGA_XC_B1LYP}},
        {"bhandhlyp", {XC_HYB_GGA_XC_BHANDHLYP}},
        {"x3lyp", {XC_HYB_GGA_XC_X3LYP}},
        {"o3lyp", {XC_HYB_GGA_XC_O3LYP}},
        {"mpw1pw91", {XC_HYB_GGA_XC_MPW1PW}},
        {"mpw1k", {XC_HYB_GGA_XC_MPW1K}},
        {"pbe0", {XC_HYB_GGA_XC_PBEH}},
        {"pbe38", {XC_HYB_GGA_XC_PBE38}},
        {"b97", {XC_HYB_GGA_XC_B97}},
        {"b97-1", {XC_HYB_GGA_XC_B97_1}},
        {"b97-2", {XC_HYB_GGA_XC_B97_2}},
        {"b97-3", {XC_HYB_GGA_XC_B97_3}},
        {"cam-b3lyp", {XC_HYB_GGA_XC_CAM_B3LYP}},
        {"lc-blyp", {XC_HYB_GGA_XC_LC_BLYP}},
        {"hse06", {XC_HYB_GGA_XC_HSE06}},
        {"wb97", {XC_HYB_GGA_XC_WB97}},
        {"wb97x", {XC_HYB_GGA_XC_WB97X}},
        {"wb97x-d3", {XC_HYB_GGA_XC_WB97X_D3}},
        {"wb97x-v", {XC_HYB_GGA_XC_WB97X_V}},
        {"tpss", {XC_MGGA_X_TPSS, XC_MGGA_C_TPSS}},
        {"revtpss", {XC_MGGA_X_REVTPSS, XC_MGGA_C_REVTPSS}},
        {"scan", {XC_MGGA_X_SCAN, XC_MGGA_C_SCAN}},
        {"r2scan", {XC_MGGA_X_R2SCAN, XC_MGGA_C_R2SCAN}},
        {"m06-l", {XC_MGGA_X_M06_L, XC_MGGA_C_M06_L}},
        {"revm06-l", {XC_MGGA_X_REVM06_L, XC_MGGA_C_REVM06_L}},
        {"mn15-l", {XC_MGGA_X_MN15_L, XC_MGGA_C_MN15_L}},
        {"b97m-v", {XC_MGGA_XC_B97M_V}},
        {"tpssh", {XC_HYB_MGGA_XC_TPSSH}},
        {"tpss0", {XC_HYB_MGGA_XC_TPSS0}},
        {"revtpssh", {XC_HYB_MGGA_XC_REVTPSSH}},
        {"scan0", {XC_HYB_MGGA_X_SCAN0, XC_MGGA_C_SCAN}},
        {"r2scanh", {XC_HYB_MGGA_XC_R2SCANH}},
        {"r2scan0", {XC_HYB_MGGA_XC_R2SCAN0}},
        {"r2scan50", {XC_HYB_MGGA_XC_R2SCAN50}},
        {"b1b95", {XC_HYB_MGGA_XC_B88B95}},
        {"bb1k", {XC_HYB_MGGA_XC_BB1K}},
        {"mpw1b95", {XC_HYB_MGGA_XC_MPW1B95}},
        {"mpwb1k", {XC_HYB_MGGA_XC_MPWB1K}},
        {"pw6b95", {XC_HYB_MGGA_XC_PW6B95}},
        {"bmk", {XC_HYB_MGGA_X_BMK, XC_GGA_C_BMK}},
        {"m05", {XC_HYB_MGGA_X_M05, XC_MGGA_C_M05}},
        {"m05-2x", {XC_HYB_MGGA_X_M05_2X, XC_MGGA_C_M05_2X}},
        {"m06", {XC_HYB_MGGA_X_M06, XC_MGGA_C_M06}},
        {"m06-2x", {XC_HYB_MGGA_X_M06_2X, XC_MGGA_C_M06_2X}},
        {"m06-hf", {XC_HYB_MGGA_X_M06_HF, XC_MGGA_C_M06_HF}},
        {"revm06", {XC_HYB_MGGA_X_REVM06, XC_MGGA_C_REVM06}},
        {"m08-hx", {XC_HYB_MGGA_X_M08_HX, XC_MGGA_C_M08_HX}},
        {"mn15", {XC_HYB_MGGA_X_MN15, XC_MGGA_C_MN15}},
        {"wb97m-v", {XC_HYB_MGGA_XC_WB97M_V}},
    };

    // the energy density of a functional of libxc
    double energy(const xc_func_type& f, const XCVariables& x)
    {
        const double rho[] = {x.rhoa, x.rhob};
        const double sigma[] = {x.gammaaa, x.gammaab, x.gammabb};
        const double tau[] = {x.taua, x.taub};
        const double lapl[] = {0, 0};

        double e = 0;
        switch (xc_func_get_info(&f)->family) {
        case XC_FAMILY_LDA:
            xc_lda_exc(&f, 1, rho, &e);
            break;
        case XC_FAMILY_GGA:
        case XC_FAMILY_HYB_GGA:
            xc_gga_exc(&f, 1, rho, sigma, &e);
            break;
        case XC_FAMILY_MGGA:
        case XC_FAMILY_HYB_MGGA:
            xc_mgga_exc(&f, 1, rho, sigma, lapl, tau, &e);
            break;
        default:
            throw std::runtime_error("unknown family of functionals");
        }
        return e * (x.rhoa + x.rhob);
    }
}

int main()
{
    std::printf(
        "/* This Source Code Form is subject to the terms of the Mozilla "
        "Public\n"
        " * License, v. 2.0. If a copy of the MPL was not distributed with "
        "this\n"
        " * file, You can obtain one at http://mozilla.org/MPL/2.0/. */\n"
        "\n"
        "// Printed by generate_reference.cpp with %s: the energy densities "
        "of\n"
        "//\n"
        "//   XC_FUNCTIONAL_REFERENCE(functional, ...)\n"
        "//   XC_METHOD_REFERENCE(method, fraction of the exact exchange, "
        "...)\n"
        "//   XC_RANGE_SEPARATED_METHOD_REFERENCE(method,\n"
        "//       fractions of the exact exchange at short and at long range, "
        "omega, ...)\n"
        "//\n"
        "// at the points of reference_points.hpp.\n\n",
        xc_library_name());

    for (const NamedXCFunctional& f : xc_functionals()) {
        std::printf("XC_FUNCTIONAL_REFERENCE(\"%s\"", f.name.c_str());
        for (const XCVariables& x : xc_test::reference_points)
            std::printf(",\n    %.16e", f.functional(x, 0).e);
        std::printf(")\n");
    }

    std::printf("\n");

    for (const Method& m : methods) {
        double exact_exchange = 0;
        // of a range-separated hybrid
        double long_range = 0;
        double omega = 0;
        std::vector<double> e(xc_test::reference_points.size());

        for (const int id : m.ids) {
            xc_func_type f;
            if (xc_func_init(&f, id, XC_POLARIZED) != 0)
                throw std::runtime_error(std::string("not in libxc: ") +
                                         m.name);
            // 0 for a functional that is not a hybrid
            if (xc_func_get_info(&f)->flags & XC_FLAGS_HYB_CAM) {
                double beta;
                xc_hyb_cam_coef(&f, &omega, &long_range, &beta);
                exact_exchange += long_range + beta;
            } else
                exact_exchange += xc_hyb_exx_coef(&f);
            for (std::size_t i = 0; i < e.size(); ++i)
                e[i] += energy(f, xc_test::reference_points[i]);
            xc_func_end(&f);
        }

        if (omega > 0)
            std::printf("XC_RANGE_SEPARATED_METHOD_REFERENCE(\"%s\", %.10g, "
                        "%.10g, %.10g",
                        m.name,
                        exact_exchange,
                        long_range,
                        omega);
        else
            std::printf("XC_METHOD_REFERENCE(\"%s\", %.10g",
                        m.name,
                        exact_exchange);
        for (const double v : e)
            std::printf(",\n    %.16e", v);
        std::printf(")\n");
    }
}
