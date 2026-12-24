/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef RADIAL_MAPPING_HPP
#define RADIAL_MAPPING_HPP

namespace niedoida {
    namespace grid {
        // Takes the points x of a quadrature on (0, 1) to the radii of the
        // shells of an atomic grid, on (0, inf).
        class RadialMapping {
        public:
            virtual ~RadialMapping() = default;

            virtual double radius(double x) const = 0;

            // |dr/dx|
            virtual double derivative(double x) const = 0;
        };

        // The mapping of logm_radial_grid: r = alpha atanh^m(x), or
        // alpha (-ln x)^m for He, Li and Be.
        class LogmMapping : public RadialMapping {
        public:
            explicit LogmMapping(unsigned atomic_number);

            double radius(double x) const override;
            double derivative(double x) const override;

        private:
            double _alpha;
            double _m;
            bool _hyperbolic;
        };

        // The mapping of M. Krack and A. M. Koester, J. Chem. Phys. 108,
        // 3226 (1998), the same for every element: r = log2(1 / (1 - u)),
        // where u are the points on (0, 1) of the transformed
        // Gauss-Chebyshev quadrature of the second kind (J. M. Perez-Jorda,
        // E. San-Fabian and F. Moscardo, Comput. Phys. Commun. 70, 271
        // (1992)),
        //
        //   1 - u = (t - sin t cos t (1 + 2/3 sin^2 t)) / pi,
        //
        // given as a function of x = (1 + cos t) / 2, so that the points
        // and weights of misc::gauss_chebyshev_0_quadrature turn into those
        // of that quadrature.  Without the step from x to u, r would end at
        // 11 bohr with 75 points, and the integrals of slowly decaying
        // densities would hardly converge.
        class KoesterMapping : public RadialMapping {
        public:
            double radius(double x) const override;
            double derivative(double x) const override;
        };

        // The mapping M4 of O. Treutler and R. Ahlrichs, J. Chem. Phys. 102,
        // 346 (1995):
        //
        //   r = xi / ln 2 (1 + u)^0.6 ln(2 / (1 - u)),  u = 2 x - 1,
        //
        // where xi, in bohr, depends on the element.
        class TreutlerMapping : public RadialMapping {
        public:
            explicit TreutlerMapping(unsigned atomic_number);

            double radius(double x) const override;
            double derivative(double x) const override;

        private:
            double _scale; // xi / ln 2
        };
    }
}

#endif
