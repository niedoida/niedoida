/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/vv10.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

// The program is compiled for any x86-64 processor.  These have the compiler
// make versions of a function for the newer ones, too, one of which is chosen
// when the program starts.
#if defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__) &&         \
    defined(__ELF__)
#    define NIEDOIDA_TARGET_CLONES                                             \
        __attribute__((                                                        \
            target_clones("default", "arch=x86-64-v3", "arch=x86-64-v4")))
#    define NIEDOIDA_ALWAYS_INLINE __attribute__((always_inline)) inline
#else
#    define NIEDOIDA_TARGET_CLONES
#    define NIEDOIDA_ALWAYS_INLINE inline
#endif

namespace {
    // The sums over the points j, at a point i, of
    //
    //   t_j = w_j rho_j / (g_ij g_ji (g_ij + g_ji)),
    //   s_ij = t_j (1 / g_ij + 1 / (g_ij + g_ji)),
    //
    // that make up F and its derivatives.
    struct Sums {
        double t = 0;
        double s = 0;
        double s_r2 = 0;
        // (omega_i s_ij + omega_j s_ji) (r_j - r_i)
        double x = 0;
        double y = 0;
        double z = 0;
    };

    struct Points {
        const double* x;
        const double* y;
        const double* z;
        const double* w_rho;
        const double* omega;
        const double* kappa;
    };

    // adds the terms of the points j0 <= j < j1 to the sums at point i
    template <bool COORDINATES>
    NIEDOIDA_ALWAYS_INLINE void add_pairs(const Points& p,
                                          std::size_t i,
                                          std::size_t j0,
                                          std::size_t j1,
                                          Sums& sums)
    {
        const double x_i = p.x[i];
        const double y_i = p.y[i];
        const double z_i = p.z[i];
        const double omega_i = p.omega[i];
        const double kappa_i = p.kappa[i];

        double sum_t = 0, sum_s = 0, sum_s_r2 = 0;
        double sum_x = 0, sum_y = 0, sum_z = 0;

        for (std::size_t j = j0; j < j1; ++j) {
            const double dx = p.x[j] - x_i;
            const double dy = p.y[j] - y_i;
            const double dz = p.z[j] - z_i;
            const double r2 = dx * dx + dy * dy + dz * dz;
            const double g_i = omega_i * r2 + kappa_i;
            const double g_j = p.omega[j] * r2 + p.kappa[j];
            const double g = g_i + g_j;
            // the only division: 1 / g_i = g_j g f, and so on
            const double f = 1 / (g_i * g_j * g);
            const double t = p.w_rho[j] * f;
            const double s_i = t * f * g_j * (g + g_i);

            sum_t += t;
            sum_s += s_i;
            sum_s_r2 += s_i * r2;

            if constexpr (COORDINATES) {
                const double s_j = t * f * g_i * (g + g_j);
                const double h = omega_i * s_i + p.omega[j] * s_j;
                sum_x += h * dx;
                sum_y += h * dy;
                sum_z += h * dz;
            }
        }

        sums.t += sum_t;
        sums.s += sum_s;
        sums.s_r2 += sum_s_r2;
        if constexpr (COORDINATES) {
            sums.x += sum_x;
            sums.y += sum_y;
            sums.z += sum_z;
        }
    }

    // Nearly all the time of VV10 is spent here, so there is a version of
    // these for each instruction set.
    NIEDOIDA_TARGET_CLONES
    void add_pairs(const Points& p,
                   std::size_t i,
                   std::size_t j0,
                   std::size_t j1,
                   Sums& sums)
    {
        add_pairs<false>(p, i, j0, j1, sums);
    }

    NIEDOIDA_TARGET_CLONES
    void add_pairs_with_coordinates(const Points& p,
                                    std::size_t i,
                                    std::size_t j0,
                                    std::size_t j1,
                                    Sums& sums)
    {
        add_pairs<true>(p, i, j0, j1, sums);
    }
}

namespace niedoida {
    namespace grid {
        VV10::VV10(const xc::VV10Parameters& parameters,
                   const Eigen::MatrixXd& coords,
                   const Eigen::VectorXd& weights,
                   const Eigen::VectorXd& rho,
                   const Eigen::VectorXd& gamma,
                   const Images& images) :
            _beta(std::pow(3 / (parameters.b * parameters.b), 0.75) / 32)
        {
            using std::numbers::pi;

            const double kappa_0 =
                1.5 * pi * parameters.b * std::pow(9 * pi, -1.0 / 6);

            for (Eigen::Index p = 0; p < rho.size(); ++p) {
                const double r = rho(p);
                if (r < density_threshold)
                    continue;

                const double r2 = r * r;
                // C gamma^2 / rho^4 and its derivative with respect to gamma
                const double dq_dgamma =
                    2 * parameters.c * gamma(p) / (r2 * r2);
                const double q = 0.5 * dq_dgamma * gamma(p);
                const double omega = std::sqrt(q + 4 * pi / 3 * r);
                const double kappa = kappa_0 * std::pow(r, 1.0 / 6);

                const Eigen::Index no_images =
                    images.first.empty()
                        ? 0
                        : images.first[p + 1] - images.first[p];

                _index.push_back(std::size_t(p));
                add_point(coords.col(p),
                          weights(p) * r / double(1 + no_images),
                          omega,
                          kappa);
                _rho.push_back(r);
                _domega_drho.push_back((2 * pi / 3 - 2 * q / r) / omega);
                _domega_dgamma.push_back(0.5 * dq_dgamma / omega);
                _dkappa_drho.push_back(kappa / (6 * r));
            }

            if (images.first.empty())
                return;

            const std::size_t n = no_points();
            for (std::size_t i = 0; i < n; ++i)
                for (Eigen::Index k = images.first[_index[i]];
                     k < images.first[_index[i] + 1];
                     ++k)
                    add_point(images.coords.col(k), _w_rho[i], _omega[i], _kappa[i]);
        }

        void VV10::add_point(const Eigen::Vector3d& r,
                             double w_rho,
                             double omega,
                             double kappa)
        {
            _x.push_back(r(0));
            _y.push_back(r(1));
            _z.push_back(r(2));
            _w_rho.push_back(w_rho);
            _omega.push_back(omega);
            _kappa.push_back(kappa);
        }

        void VV10::evaluate(std::size_t first,
                            std::size_t last,
                            bool coordinates,
                            Eigen::MatrixXd& values) const
        {
            if (coordinates)
                evaluate<true>(first, last, values);
            else
                evaluate<false>(first, last, values);
        }

        template <bool COORDINATES>
        void VV10::evaluate(std::size_t first,
                            std::size_t last,
                            Eigen::MatrixXd& values) const
        {
            // the points j are taken in blocks that stay in the L1 cache
            // while the loop over i goes over them
            constexpr std::size_t block_size = 512;

            std::vector<Sums> sums(last - first);

            const std::size_t n = no_points_with_images();
            const Points points{_x.data(),
                                _y.data(),
                                _z.data(),
                                _w_rho.data(),
                                _omega.data(),
                                _kappa.data()};

            for (std::size_t j0 = 0; j0 < n; j0 += block_size) {
                const std::size_t j1 = std::min(j0 + block_size, n);

                for (std::size_t i = first; i < last; ++i)
                    if constexpr (COORDINATES)
                        add_pairs_with_coordinates(
                            points, i, j0, j1, sums[i - first]);
                    else
                        add_pairs(points, i, j0, j1, sums[i - first]);
            }

            for (std::size_t i = first; i < last; ++i) {
                const Sums& s = sums[i - first];
                const double rho = _rho[i];
                // F and its derivatives with respect to kappa_i and omega_i
                const double f = -1.5 * s.t;
                const double df_dkappa = 1.5 * s.s;
                const double df_domega = 1.5 * s.s_r2;

                auto v = values.col(Eigen::Index(_index[i]));
                v(ENERGY) = rho * (_beta + 0.5 * f);
                v(D_RHO) = _beta + f +
                           rho * (df_dkappa * _dkappa_drho[i] +
                                  df_domega * _domega_drho[i]);
                v(D_GAMMA) = rho * df_domega * _domega_dgamma[i];
                v(D_WEIGHT) = rho * (_beta + f);
                if constexpr (COORDINATES) {
                    v(D_X) = -3 * rho * s.x;
                    v(D_Y) = -3 * rho * s.y;
                    v(D_Z) = -3 * rho * s.z;
                }
            }
        }
    }
}
