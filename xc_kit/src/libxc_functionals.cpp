/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The xc functionals of xc_functionals.hpp evaluated with libxc
// (NIEDOIDA_USE_LIBXC).  Each functional is the libxc functional that
// reproduces the corresponding built-in one; the conventions of the two
// agree:
//
//  - libxc's spin-polarized input is (rho_a, rho_b) and
//    (sigma_aa, sigma_ab, sigma_bb), niedoida's (rhoa, rhob) and
//    (gammaaa, gammaab, gammabb);
//  - libxc returns the energy per particle, niedoida the energy density,
//    hence the factor rho_a + rho_b; libxc's derivatives are those of the
//    energy density, as niedoida's are;
//  - libxc stores the derivatives with respect to the same variables in
//    the same order as XCFunctionalData declares them.

#include "xc_kit/xc_functionals.hpp"
#include "xc_kit/xc_library.hpp"

#include <xc.h>
// the functional ids (XC_LDA_X, ...): not every libxc version's xc.h
// includes this header
#include <xc_funcs.h>

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>

namespace niedoida {
    namespace xc {
        namespace {
            class LibxcFunctional {
            public:
                explicit LibxcFunctional(int id)
                {
                    if (xc_func_init(&_func, id, XC_POLARIZED) != 0)
                        throw std::runtime_error(
                            "libxc does not provide functional " +
                            std::to_string(id));
                    _flags = xc_func_get_info(&_func)->flags;
                }

                LibxcFunctional(const LibxcFunctional&) = delete;
                LibxcFunctional& operator=(const LibxcFunctional&) = delete;

                ~LibxcFunctional() { xc_func_end(&_func); }

                // libxc only reads the functional while evaluating it, so
                // one instance serves all threads.
                const xc_func_type* get(unsigned n) const
                {
                    static const int required[] = {XC_FLAGS_HAVE_EXC,
                                                   XC_FLAGS_HAVE_VXC,
                                                   XC_FLAGS_HAVE_FXC,
                                                   XC_FLAGS_HAVE_KXC};

                    if (n > 3)
                        throw std::invalid_argument(
                            "xc functional derivatives of order higher "
                            "than 3 are not available");

                    for (unsigned i = 0; i <= n; ++i)
                        if (!(_flags & required[i]))
                            throw std::runtime_error(
                                std::string("libxc was built without "
                                            "derivatives of order ") +
                                std::to_string(i) + " of " +
                                xc_func_get_info(&_func)->name +
                                " (reconfigure libxc with them enabled)");

                    return &_func;
                }

            private:
                xc_func_type _func;
                int _flags;
            };

            // Functionals are initialized on first use; static
            // initialization of locals is thread safe.
            template <int ID> const LibxcFunctional& functional()
            {
                static const LibxcFunctional f(ID);
                return f;
            }

            // The built-in functionals treat a spin channel without
            // density as absent: they return zero for every derivative
            // with respect to its variables (rho_s, and gamma_ss and
            // gamma_ab), as do the reference data of the tests.  libxc
            // returns the one-sided derivatives there instead, whose
            // second and third derivatives diverge as rho_s goes to zero;
            // they are cleared to keep the built-in behaviour.
            const double empty_density = std::numeric_limits<double>::epsilon();

            void clear_channel_a(XCFunctionalData& r)
            {
                for (double XCFunctionalData::*d :
                     {&XCFunctionalData::de_dra,
                      &XCFunctionalData::de_dgaa,
                      &XCFunctionalData::de_dgab,
                      &XCFunctionalData::d2e_drara,
                      &XCFunctionalData::d2e_drarb,
                      &XCFunctionalData::d2e_dragaa,
                      &XCFunctionalData::d2e_dragab,
                      &XCFunctionalData::d2e_dragbb,
                      &XCFunctionalData::d2e_drbgaa,
                      &XCFunctionalData::d2e_drbgab,
                      &XCFunctionalData::d2e_dgaagaa,
                      &XCFunctionalData::d2e_dgaagab,
                      &XCFunctionalData::d2e_dgaagbb,
                      &XCFunctionalData::d2e_dgbbgab,
                      &XCFunctionalData::d2e_dgabgab,
                      &XCFunctionalData::d3e_drarara,
                      &XCFunctionalData::d3e_drararb,
                      &XCFunctionalData::d3e_drarbrb,
                      &XCFunctionalData::d3e_draragaa,
                      &XCFunctionalData::d3e_draragab,
                      &XCFunctionalData::d3e_draragbb,
                      &XCFunctionalData::d3e_drarbgaa,
                      &XCFunctionalData::d3e_drarbgab,
                      &XCFunctionalData::d3e_drarbgbb,
                      &XCFunctionalData::d3e_drbrbgaa,
                      &XCFunctionalData::d3e_drbrbgab,
                      &XCFunctionalData::d3e_dragaagaa,
                      &XCFunctionalData::d3e_dragaagab,
                      &XCFunctionalData::d3e_dragaagbb,
                      &XCFunctionalData::d3e_dragabgab,
                      &XCFunctionalData::d3e_dragabgbb,
                      &XCFunctionalData::d3e_dragbbgbb,
                      &XCFunctionalData::d3e_drbgaagaa,
                      &XCFunctionalData::d3e_drbgaagab,
                      &XCFunctionalData::d3e_drbgaagbb,
                      &XCFunctionalData::d3e_drbgabgab,
                      &XCFunctionalData::d3e_drbgabgbb,
                      &XCFunctionalData::d3e_dgaagaagaa,
                      &XCFunctionalData::d3e_dgaagaagab,
                      &XCFunctionalData::d3e_dgaagaagbb,
                      &XCFunctionalData::d3e_dgaagabgab,
                      &XCFunctionalData::d3e_dgaagabgbb,
                      &XCFunctionalData::d3e_dgaagbbgbb,
                      &XCFunctionalData::d3e_dgabgabgab,
                      &XCFunctionalData::d3e_dgabgabgbb,
                      &XCFunctionalData::d3e_dgabgbbgbb})
                    r.*d = 0;
            }

            void clear_channel_b(XCFunctionalData& r)
            {
                for (double XCFunctionalData::*d :
                     {&XCFunctionalData::de_drb,
                      &XCFunctionalData::de_dgab,
                      &XCFunctionalData::de_dgbb,
                      &XCFunctionalData::d2e_drarb,
                      &XCFunctionalData::d2e_drbrb,
                      &XCFunctionalData::d2e_dragab,
                      &XCFunctionalData::d2e_dragbb,
                      &XCFunctionalData::d2e_drbgaa,
                      &XCFunctionalData::d2e_drbgab,
                      &XCFunctionalData::d2e_drbgbb,
                      &XCFunctionalData::d2e_dgaagab,
                      &XCFunctionalData::d2e_dgaagbb,
                      &XCFunctionalData::d2e_dgbbgab,
                      &XCFunctionalData::d2e_dgbbgbb,
                      &XCFunctionalData::d2e_dgabgab,
                      &XCFunctionalData::d3e_drararb,
                      &XCFunctionalData::d3e_drarbrb,
                      &XCFunctionalData::d3e_drbrbrb,
                      &XCFunctionalData::d3e_draragab,
                      &XCFunctionalData::d3e_draragbb,
                      &XCFunctionalData::d3e_drarbgaa,
                      &XCFunctionalData::d3e_drarbgab,
                      &XCFunctionalData::d3e_drarbgbb,
                      &XCFunctionalData::d3e_drbrbgaa,
                      &XCFunctionalData::d3e_drbrbgab,
                      &XCFunctionalData::d3e_drbrbgbb,
                      &XCFunctionalData::d3e_dragaagab,
                      &XCFunctionalData::d3e_dragaagbb,
                      &XCFunctionalData::d3e_dragabgab,
                      &XCFunctionalData::d3e_dragabgbb,
                      &XCFunctionalData::d3e_dragbbgbb,
                      &XCFunctionalData::d3e_drbgaagaa,
                      &XCFunctionalData::d3e_drbgaagab,
                      &XCFunctionalData::d3e_drbgaagbb,
                      &XCFunctionalData::d3e_drbgabgab,
                      &XCFunctionalData::d3e_drbgabgbb,
                      &XCFunctionalData::d3e_drbgbbgbb,
                      &XCFunctionalData::d3e_dgaagaagab,
                      &XCFunctionalData::d3e_dgaagaagbb,
                      &XCFunctionalData::d3e_dgaagabgab,
                      &XCFunctionalData::d3e_dgaagabgbb,
                      &XCFunctionalData::d3e_dgaagbbgbb,
                      &XCFunctionalData::d3e_dgabgabgab,
                      &XCFunctionalData::d3e_dgabgabgbb,
                      &XCFunctionalData::d3e_dgabgbbgbb,
                      &XCFunctionalData::d3e_dgbbgbbgbb})
                    r.*d = 0;
            }

            XCFunctionalData finish(XCFunctionalData r, const double rho[2])
            {
                if (rho[0] < empty_density)
                    clear_channel_a(r);
                if (rho[1] < empty_density)
                    clear_channel_b(r);
                return r;
            }

            XCFunctionalData
            lda(const LibxcFunctional& f, double rhoa, double rhob, unsigned n)
            {
                const xc_func_type* p = f.get(n);

                const double rho[2] = {std::max(rhoa, 0.), std::max(rhob, 0.)};

                double zk = 0;
                double vrho[2] = {};
                double v2rho2[3] = {};
                double v3rho3[4] = {};

                switch (n) {
                case 0:
                    xc_lda_exc(p, 1, rho, &zk);
                    break;
                case 1:
                    xc_lda_exc_vxc(p, 1, rho, &zk, vrho);
                    break;
                case 2:
                    xc_lda_exc_vxc_fxc(p, 1, rho, &zk, vrho, v2rho2);
                    break;
                default:
                    xc_lda_exc_vxc_fxc_kxc(
                        p, 1, rho, &zk, vrho, v2rho2, v3rho3);
                    break;
                }

                XCFunctionalData r;

                r.e = zk * (rho[0] + rho[1]);

                if (n < 1)
                    return finish(r, rho);

                r.de_dra = vrho[0];
                r.de_drb = vrho[1];

                if (n < 2)
                    return finish(r, rho);

                r.d2e_drara = v2rho2[0];
                r.d2e_drarb = v2rho2[1];
                r.d2e_drbrb = v2rho2[2];

                if (n < 3)
                    return finish(r, rho);

                r.d3e_drarara = v3rho3[0];
                r.d3e_drararb = v3rho3[1];
                r.d3e_drarbrb = v3rho3[2];
                r.d3e_drbrbrb = v3rho3[3];

                return finish(r, rho);
            }

            XCFunctionalData gga(const LibxcFunctional& f,
                                 double rhoa,
                                 double rhob,
                                 double gammaaa,
                                 double gammaab,
                                 double gammabb,
                                 unsigned n)
            {
                const xc_func_type* p = f.get(n);

                const double rho[2] = {std::max(rhoa, 0.), std::max(rhob, 0.)};
                const double sigma[3] = {
                    std::max(gammaaa, 0.), gammaab, std::max(gammabb, 0.)};

                double zk = 0;
                double vrho[2] = {}, vsigma[3] = {};
                double v2rho2[3] = {}, v2rhosigma[6] = {}, v2sigma2[6] = {};
                double v3rho3[4] = {}, v3rho2sigma[9] = {},
                       v3rhosigma2[12] = {}, v3sigma3[10] = {};

                switch (n) {
                case 0:
                    xc_gga_exc(p, 1, rho, sigma, &zk);
                    break;
                case 1:
                    xc_gga_exc_vxc(p, 1, rho, sigma, &zk, vrho, vsigma);
                    break;
                case 2:
                    xc_gga_exc_vxc_fxc(p,
                                       1,
                                       rho,
                                       sigma,
                                       &zk,
                                       vrho,
                                       vsigma,
                                       v2rho2,
                                       v2rhosigma,
                                       v2sigma2);
                    break;
                default:
                    xc_gga_exc_vxc_fxc_kxc(p,
                                           1,
                                           rho,
                                           sigma,
                                           &zk,
                                           vrho,
                                           vsigma,
                                           v2rho2,
                                           v2rhosigma,
                                           v2sigma2,
                                           v3rho3,
                                           v3rho2sigma,
                                           v3rhosigma2,
                                           v3sigma3);
                    break;
                }

                XCFunctionalData r;

                r.e = zk * (rho[0] + rho[1]);

                if (n < 1)
                    return finish(r, rho);

                r.de_dra = vrho[0];
                r.de_drb = vrho[1];
                r.de_dgaa = vsigma[0];
                r.de_dgab = vsigma[1];
                r.de_dgbb = vsigma[2];

                if (n < 2)
                    return finish(r, rho);

                r.d2e_drara = v2rho2[0];
                r.d2e_drarb = v2rho2[1];
                r.d2e_drbrb = v2rho2[2];

                r.d2e_dragaa = v2rhosigma[0];
                r.d2e_dragab = v2rhosigma[1];
                r.d2e_dragbb = v2rhosigma[2];
                r.d2e_drbgaa = v2rhosigma[3];
                r.d2e_drbgab = v2rhosigma[4];
                r.d2e_drbgbb = v2rhosigma[5];

                r.d2e_dgaagaa = v2sigma2[0];
                r.d2e_dgaagab = v2sigma2[1];
                r.d2e_dgaagbb = v2sigma2[2];
                r.d2e_dgabgab = v2sigma2[3];
                r.d2e_dgbbgab = v2sigma2[4];
                r.d2e_dgbbgbb = v2sigma2[5];

                if (n < 3)
                    return finish(r, rho);

                r.d3e_drarara = v3rho3[0];
                r.d3e_drararb = v3rho3[1];
                r.d3e_drarbrb = v3rho3[2];
                r.d3e_drbrbrb = v3rho3[3];

                r.d3e_draragaa = v3rho2sigma[0];
                r.d3e_draragab = v3rho2sigma[1];
                r.d3e_draragbb = v3rho2sigma[2];
                r.d3e_drarbgaa = v3rho2sigma[3];
                r.d3e_drarbgab = v3rho2sigma[4];
                r.d3e_drarbgbb = v3rho2sigma[5];
                r.d3e_drbrbgaa = v3rho2sigma[6];
                r.d3e_drbrbgab = v3rho2sigma[7];
                r.d3e_drbrbgbb = v3rho2sigma[8];

                r.d3e_dragaagaa = v3rhosigma2[0];
                r.d3e_dragaagab = v3rhosigma2[1];
                r.d3e_dragaagbb = v3rhosigma2[2];
                r.d3e_dragabgab = v3rhosigma2[3];
                r.d3e_dragabgbb = v3rhosigma2[4];
                r.d3e_dragbbgbb = v3rhosigma2[5];
                r.d3e_drbgaagaa = v3rhosigma2[6];
                r.d3e_drbgaagab = v3rhosigma2[7];
                r.d3e_drbgaagbb = v3rhosigma2[8];
                r.d3e_drbgabgab = v3rhosigma2[9];
                r.d3e_drbgabgbb = v3rhosigma2[10];
                r.d3e_drbgbbgbb = v3rhosigma2[11];

                r.d3e_dgaagaagaa = v3sigma3[0];
                r.d3e_dgaagaagab = v3sigma3[1];
                r.d3e_dgaagaagbb = v3sigma3[2];
                r.d3e_dgaagabgab = v3sigma3[3];
                r.d3e_dgaagabgbb = v3sigma3[4];
                r.d3e_dgaagbbgbb = v3sigma3[5];
                r.d3e_dgabgabgab = v3sigma3[6];
                r.d3e_dgabgabgbb = v3sigma3[7];
                r.d3e_dgabgbbgbb = v3sigma3[8];
                r.d3e_dgbbgbbgbb = v3sigma3[9];

                return finish(r, rho);
            }
        }

        const char* xc_library_name()
        {
            static const std::string name =
                std::string("libxc ") + xc_version_string();
            return name.c_str();
        }

        // LDA

        XCFunctionalData
        slater_x_functional(double rhoa, double rhob, unsigned n)
        {
            return lda(functional<XC_LDA_X>(), rhoa, rhob, n);
        }

        XCFunctionalData vwn_c_functional(double rhoa, double rhob, unsigned n)
        {
            return lda(functional<XC_LDA_C_VWN>(), rhoa, rhob, n);
        }

        // VWN's functional form with the parameters fitted to the RPA
        // correlation energy; the built-in vwn3_c_functional is the same
        // functional, which is the one B3LYP is defined with.
        XCFunctionalData
        vwn_rpa_c_functional(double rhoa, double rhob, unsigned n)
        {
            return lda(functional<XC_LDA_C_VWN_RPA>(), rhoa, rhob, n);
        }

        XCFunctionalData vwn3_c_functional(double rhoa, double rhob, unsigned n)
        {
            return lda(functional<XC_LDA_C_VWN_RPA>(), rhoa, rhob, n);
        }

        XCFunctionalData pw92_c_functional(double rhoa, double rhob, unsigned n)
        {
            return lda(functional<XC_LDA_C_PW>(), rhoa, rhob, n);
        }

        // GGA

        XCFunctionalData becke88_x_functional(double rhoa,
                                              double rhob,
                                              double gammaaa,
                                              double gammaab,
                                              double gammabb,
                                              unsigned n)
        {
            return gga(functional<XC_GGA_X_B88>(),
                       rhoa,
                       rhob,
                       gammaaa,
                       gammaab,
                       gammabb,
                       n);
        }

        XCFunctionalData pw91_x_functional(double rhoa,
                                           double rhob,
                                           double gammaaa,
                                           double gammaab,
                                           double gammabb,
                                           unsigned n)
        {
            return gga(functional<XC_GGA_X_PW91>(),
                       rhoa,
                       rhob,
                       gammaaa,
                       gammaab,
                       gammabb,
                       n);
        }

        XCFunctionalData mpw91_x_functional(double rhoa,
                                            double rhob,
                                            double gammaaa,
                                            double gammaab,
                                            double gammabb,
                                            unsigned n)
        {
            return gga(functional<XC_GGA_X_MPW91>(),
                       rhoa,
                       rhob,
                       gammaaa,
                       gammaab,
                       gammabb,
                       n);
        }

        XCFunctionalData pbe_x_functional(double rhoa,
                                          double rhob,
                                          double gammaaa,
                                          double gammaab,
                                          double gammabb,
                                          unsigned n)
        {
            return gga(functional<XC_GGA_X_PBE>(),
                       rhoa,
                       rhob,
                       gammaaa,
                       gammaab,
                       gammabb,
                       n);
        }

        XCFunctionalData revpbe_x_functional(double rhoa,
                                             double rhob,
                                             double gammaaa,
                                             double gammaab,
                                             double gammabb,
                                             unsigned n)
        {
            return gga(functional<XC_GGA_X_PBE_R>(),
                       rhoa,
                       rhob,
                       gammaaa,
                       gammaab,
                       gammabb,
                       n);
        }

        XCFunctionalData lyp_c_functional(double rhoa,
                                          double rhob,
                                          double gammaaa,
                                          double gammaab,
                                          double gammabb,
                                          unsigned n)
        {
            return gga(functional<XC_GGA_C_LYP>(),
                       rhoa,
                       rhob,
                       gammaaa,
                       gammaab,
                       gammabb,
                       n);
        }

        XCFunctionalData pbe_c_functional(double rhoa,
                                          double rhob,
                                          double gammaaa,
                                          double gammaab,
                                          double gammabb,
                                          unsigned n)
        {
            return gga(functional<XC_GGA_C_PBE>(),
                       rhoa,
                       rhob,
                       gammaaa,
                       gammaab,
                       gammabb,
                       n);
        }

        XCFunctionalData pw91_c_functional(double rhoa,
                                           double rhob,
                                           double gammaaa,
                                           double gammaab,
                                           double gammabb,
                                           unsigned n)
        {
            return gga(functional<XC_GGA_C_PW91>(),
                       rhoa,
                       rhob,
                       gammaaa,
                       gammaab,
                       gammabb,
                       n);
        }
    }
}
