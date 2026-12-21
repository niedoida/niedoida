/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_AO_VALUE_ENGINE_HPP
#define NIEDOIDA_CORE_KIT_AO_VALUE_ENGINE_HPP

#include <cstdint>
#include <vector>

#include <Eigen/Dense>

namespace niedoida {
    namespace core {
        class AOValueEngine {
        public:
            virtual ~AOValueEngine() = default;

            // The values of the functions of the shells significant_shells
            // at the point coords, shell after shell; with derivs, their
            // derivatives along x, y and z (3 per function); with derivs2
            // too, their second derivatives xx, xy, xz, yy, yz and zz (6 per
            // function).
            virtual void calc(
                const Eigen::Vector3d& coords,
                const std::vector<std::size_t>& significant_shells,
                double* const values,
                double* const derivs = 0,
                double* const derivs2 = 0) const = 0;

            // the most points calc_shell takes at a time
            static constexpr std::size_t max_shell_points = 64;

            // The values of the functions of the shell `shell` at the n <=
            // max_shell_points points (x[q], y[q], z[q]) whose bit q of
            // `points` is set, and 0 at the others, in rows of
            // max_shell_points: values[k * max_shell_points + q] for the
            // k-th function of the shell at point q.  With derivs, the
            // rows derivs[0], derivs[1] and derivs[2] hold their
            // derivatives along x, y and z in the same way; with derivs2
            // too, derivs2[0] ... derivs2[5] the second derivatives xx,
            // xy, xz, yy, yz and zz.  The entries for q >= n are left as
            // they are.
            virtual void calc_shell(
                std::size_t shell,
                std::size_t n,
                std::uint64_t points,
                const double* x,
                const double* y,
                const double* z,
                double* values,
                double* const* derivs = nullptr,
                double* const* derivs2 = nullptr) const = 0;
        };
    }
}

#endif
