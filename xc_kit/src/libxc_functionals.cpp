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
//  - tau is 1/2 sum_i |grad phi_i|^2 in both; the functionals of
//    xc_functionals.def do not depend on the Laplacian of the density;
//  - libxc stores the derivatives with respect to variables of the same kinds
//    in the order in which xc_derivatives.def lists them.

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

                // a functional of short-range exchange
                LibxcFunctional(int id, double omega) : LibxcFunctional(id)
                {
                    xc_func_set_ext_params_name(&_func, "_omega", omega);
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
            // with respect to its variables (rho_s, gamma_ss and gamma_ab,
            // and tau_s), as do the reference data of the tests.  libxc
            // returns the one-sided derivatives there instead, whose
            // second and third derivatives diverge as rho_s goes to zero;
            // they are cleared to keep the built-in behaviour.
            const double empty_density = std::numeric_limits<double>::epsilon();

            enum Variable { RHOA, RHOB, GAMMAAA, GAMMAAB, GAMMABB, TAUA, TAUB };

            // libxc's kind of a variable
            enum Kind { RHO, SIGMA, TAU };

            constexpr Kind kind(Variable v)
            {
                return v <= RHOB ? RHO : v <= GAMMABB ? SIGMA : TAU;
            }

            // The output of libxc: one array for each combination of the
            // kinds of the variables, at most as long as here.  Those with
            // respect to the Laplacian, zero, are read by no one.
            struct Output {
                double zk = 0;
                double d1[3][3] = {};
                double d2[3][3][9] = {};
                double d3[3][3][3][18] = {};
                double laplacian[32] = {};
            };

            // The derivatives of out as members of XCFunctionalData: the
            // next element of its array for each line of xc_derivatives.def,
            // or zero for a derivative with respect to a variable of an
            // absent spin channel.
            XCFunctionalData
            result(const Output& out, const double rho[2], unsigned n)
            {
                const bool a = rho[0] >= empty_density;
                const bool b = rho[1] >= empty_density;
                const bool present[] = {a, b, a, a && b, b, a, b};

                XCFunctionalData r;
                r.e = out.zk * (rho[0] + rho[1]);

                if (n >= 1) {
                    unsigned next[3] = {};
#define XC_DERIVATIVE_1(member, u)                                             \
    {                                                                          \
        const double d = out.d1[kind(u)][next[kind(u)]++];                     \
        r.member = present[u] ? d : 0.;                                        \
    }
#include "xc_kit/xc_derivatives.def"
                }

                if (n >= 2) {
                    unsigned next[3][3] = {};
#define XC_DERIVATIVE_2(member, u, v)                                          \
    {                                                                          \
        const double d =                                                       \
            out.d2[kind(u)][kind(v)][next[kind(u)][kind(v)]++];                \
        r.member = present[u] && present[v] ? d : 0.;                          \
    }
#include "xc_kit/xc_derivatives.def"
                }

                if (n >= 3) {
                    unsigned next[3][3][3] = {};
#define XC_DERIVATIVE_3(member, u, v, w)                                       \
    {                                                                          \
        const double d =                                                       \
            out.d3[kind(u)][kind(v)][kind(w)]                                  \
                  [next[kind(u)][kind(v)][kind(w)]++];                         \
        r.member = present[u] && present[v] && present[w] ? d : 0.;            \
    }
#include "xc_kit/xc_derivatives.def"
                }

                return r;
            }

            XCFunctionalData
            lda(const LibxcFunctional& f, double rhoa, double rhob, unsigned n)
            {
                const xc_func_type* p = f.get(n);

                const double rho[2] = {std::max(rhoa, 0.), std::max(rhob, 0.)};

                Output o;

                switch (n) {
                case 0:
                    xc_lda_exc(p, 1, rho, &o.zk);
                    break;
                case 1:
                    xc_lda_exc_vxc(p, 1, rho, &o.zk, o.d1[RHO]);
                    break;
                case 2:
                    xc_lda_exc_vxc_fxc(
                        p, 1, rho, &o.zk, o.d1[RHO], o.d2[RHO][RHO]);
                    break;
                default:
                    xc_lda_exc_vxc_fxc_kxc(p,
                                           1,
                                           rho,
                                           &o.zk,
                                           o.d1[RHO],
                                           o.d2[RHO][RHO],
                                           o.d3[RHO][RHO][RHO]);
                    break;
                }

                return result(o, rho, n);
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

                Output o;

                switch (n) {
                case 0:
                    xc_gga_exc(p, 1, rho, sigma, &o.zk);
                    break;
                case 1:
                    xc_gga_exc_vxc(
                        p, 1, rho, sigma, &o.zk, o.d1[RHO], o.d1[SIGMA]);
                    break;
                case 2:
                    xc_gga_exc_vxc_fxc(p,
                                       1,
                                       rho,
                                       sigma,
                                       &o.zk,
                                       o.d1[RHO],
                                       o.d1[SIGMA],
                                       o.d2[RHO][RHO],
                                       o.d2[RHO][SIGMA],
                                       o.d2[SIGMA][SIGMA]);
                    break;
                default:
                    xc_gga_exc_vxc_fxc_kxc(p,
                                           1,
                                           rho,
                                           sigma,
                                           &o.zk,
                                           o.d1[RHO],
                                           o.d1[SIGMA],
                                           o.d2[RHO][RHO],
                                           o.d2[RHO][SIGMA],
                                           o.d2[SIGMA][SIGMA],
                                           o.d3[RHO][RHO][RHO],
                                           o.d3[RHO][RHO][SIGMA],
                                           o.d3[RHO][SIGMA][SIGMA],
                                           o.d3[SIGMA][SIGMA][SIGMA]);
                    break;
                }

                return result(o, rho, n);
            }

            XCFunctionalData mgga(const LibxcFunctional& f,
                                  double rhoa,
                                  double rhob,
                                  double gammaaa,
                                  double gammaab,
                                  double gammabb,
                                  double taua,
                                  double taub,
                                  unsigned n)
            {
                if (n > 2)
                    throw std::invalid_argument(
                        "third derivatives of meta-GGA functionals are not "
                        "available");

                const xc_func_type* p = f.get(n);

                const double rho[2] = {std::max(rhoa, 0.), std::max(rhob, 0.)};
                const double sigma[3] = {
                    std::max(gammaaa, 0.), gammaab, std::max(gammabb, 0.)};
                const double lapl[2] = {};
                const double tau[2] = {std::max(taua, 0.), std::max(taub, 0.)};

                Output o;
                double* const l = o.laplacian;

                switch (n) {
                case 0:
                    xc_mgga_exc(p, 1, rho, sigma, lapl, tau, &o.zk);
                    break;
                case 1:
                    xc_mgga_exc_vxc(p,
                                    1,
                                    rho,
                                    sigma,
                                    lapl,
                                    tau,
                                    &o.zk,
                                    o.d1[RHO],
                                    o.d1[SIGMA],
                                    l,
                                    o.d1[TAU]);
                    break;
                default:
                    xc_mgga_exc_vxc_fxc(p,
                                        1,
                                        rho,
                                        sigma,
                                        lapl,
                                        tau,
                                        &o.zk,
                                        o.d1[RHO],
                                        o.d1[SIGMA],
                                        l,
                                        o.d1[TAU],
                                        o.d2[RHO][RHO],
                                        o.d2[RHO][SIGMA],
                                        l,
                                        o.d2[RHO][TAU],
                                        o.d2[SIGMA][SIGMA],
                                        l,
                                        o.d2[SIGMA][TAU],
                                        l,
                                        l,
                                        o.d2[TAU][TAU]);
                    break;
                }

                return result(o, rho, n);
            }
        }

        const char* xc_library_name()
        {
            static const std::string name =
                std::string("libxc ") + xc_version_string();
            return name.c_str();
        }

        // XC_LDA_C_VWN_RPA, which stands for vwn3_c and vwn_rpa_c, equals the
        // former.  The built-in vwn_rpa_c, with the same parameters,
        // interpolates between the spin polarizations as vwn_c does.

#define XC_DEFINE_LDA(name, f)                                                 \
    XCFunctionalData name(double rhoa, double rhob, unsigned n)                \
    {                                                                          \
        return lda(f,                rhoa, rhob, n);                           \
    }

#define XC_DEFINE_GGA(name, f)                                                 \
    XCFunctionalData name(double rhoa,                                         \
                          double rhob,                                         \
                          double gammaaa,                                      \
                          double gammaab,                                      \
                          double gammabb,                                      \
                          unsigned n)                                          \
    {                                                                          \
        return gga(f,                                                          \
                   rhoa,                                                       \
                   rhob,                                                       \
                   gammaaa,                                                    \
                   gammaab,                                                    \
                   gammabb,                                                    \
                   n);                                                         \
    }

#define XC_DEFINE_MGGA(name, f)                                                \
    XCFunctionalData name(double rhoa,                                         \
                          double rhob,                                         \
                          double gammaaa,                                      \
                          double gammaab,                                      \
                          double gammabb,                                      \
                          double taua,                                         \
                          double taub,                                         \
                          unsigned n)                                          \
    {                                                                          \
        return mgga(f,                                                         \
                    rhoa,                                                      \
                    rhob,                                                      \
                    gammaaa,                                                   \
                    gammaab,                                                   \
                    gammabb,                                                   \
                    taua,                                                      \
                    taub,                                                      \
                    n);                                                        \
    }

#define XC_FUNCTIONAL(family, name, formula, libxc_id)                         \
    XC_DEFINE_##family(name##_functional, functional<libxc_id>())

#define XC_SHORT_RANGE_FUNCTIONAL(family, name, formula, libxc_id, omega)      \
    static const LibxcFunctional& name##_libxc()                               \
    {                                                                          \
        static const LibxcFunctional f(libxc_id, omega);                       \
        return f;                                                              \
    }                                                                          \
    XC_DEFINE_##family(name##_functional, name##_libxc())

#include "xc_kit/xc_functionals.def"
    }
}
