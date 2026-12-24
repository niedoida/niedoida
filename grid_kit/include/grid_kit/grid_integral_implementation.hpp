/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_GRID_INTEGRAL_IMPLEMENTATION_HPP
#define NIEDOIDA_GRID_KIT_GRID_INTEGRAL_IMPLEMENTATION_HPP

#include "core_kit/ao_value_engine.hpp"
#include "core_kit/system.hpp"
#include "core_kit/grid.hpp"
#include "core_kit/basis_set_info.hpp"

#include <memory>
#include <vector>

#include <boost/multi_array.hpp>
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace grid {
        // The exchange-correlation integrators (gto::XCIntegralEngine)
        // drop the value of a contraction phi at the points of a block
        // when w_p |phi(p)| max_k |phi_k(p)| is below a threshold at every
        // point p of the block, w_p the weight of the point.  What is
        // dropped adds up over the points, and the finer the grid, the
        // smaller the weights: a fixed threshold drops more and more near
        // the nuclei.  The threshold is therefore xc_ao_error divided by
        // the number of points of the atom's grid.  The products
        // w_p |phi(p)| max_k |phi_k(p)| dropped for a contraction then sum
        // to at most xc_ao_error per atom, and as w_p times the number of
        // points does not depend on that number, about the same regions of
        // space are left out on any grid.  The excited states have an
        // allowance of their own, td::xc_kernel_ao_error.
        inline constexpr double xc_ao_error = 1e-8;

        // the threshold for the grid of an atom with no_points points, for
        // the allowance error per atom
        inline double xc_ao_threshold(std::size_t no_points,
                                      double error = xc_ao_error)
        {
            return error / double(no_points);
        }

        void calc_overlap(
            const std::size_t n,
            const double* const v,
            double* s);

        void calc_overlap_derivs(
            const std::size_t n,
            const double* NIEDOIDA_RESTRICT const v,
            const double* NIEDOIDA_RESTRICT const d,
            double* NIEDOIDA_RESTRICT ds);


        // sum_ij P_ij v_i v_j over the n contractions with global indices
        // contractions[i], from the packed products of calc_overlap (or
        // their derivatives, calc_overlap_derivs); P is symmetric.
        double density(
            const Eigen::MatrixXd& P,
            std::size_t no_significant_contractions,
            double const* NIEDOIDA_RESTRICT overlap,
            std::size_t const* NIEDOIDA_RESTRICT contractions);

        std::pair<double, double> density(
            const Eigen::MatrixXd P[2],
            std::size_t no_significant_contractions,
            double const* NIEDOIDA_RESTRICT overlap,
            std::size_t const* NIEDOIDA_RESTRICT contractions);


        class GridIntegralImplementation {
        public:
            GridIntegralImplementation(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<core::AOValueEngine> ao_value_engine);

            virtual ~GridIntegralImplementation() = default;

            struct PointAOData {
                std::size_t no_contractions;
                std::size_t* indices;
                double* values;
                double* derivs_x;
                double* derivs_y;
                double* derivs_z;
                double* derivs_xx;
                double* derivs_xy;
                double* derivs_xz;
                double* derivs_yy;
                double* derivs_yz;
                double* derivs_zz;
                // max_k |phi_k(p)| over the contractions of the point
                double max_value;
            };

            struct BlockAOData {
                std::size_t no_points;
                std::size_t no_contractions;
                std::unique_ptr<std::size_t[]> indices;
                std::unique_ptr<double[]> values;
                std::unique_ptr<double[]> derivs_x;
                std::unique_ptr<double[]> derivs_y;
                std::unique_ptr<double[]> derivs_z;
                std::unique_ptr<double[]> derivs_xx;
                std::unique_ptr<double[]> derivs_xy;
                std::unique_ptr<double[]> derivs_xz;
                std::unique_ptr<double[]> derivs_yy;
                std::unique_ptr<double[]> derivs_yz;
                std::unique_ptr<double[]> derivs_zz;
                std::unique_ptr<PointAOData[]> point_ao_data;

                // the memory the arrays take, in bytes
                std::size_t no_bytes() const;
            };

            std::shared_ptr<BlockAOData> block_ao_data(
                const core::Grid::Block& block, 
                double threshold, 
                unsigned derivs_order,
                bool prescreening = true) const;

        protected:
            core::BasisSetInfo m_bs_info;
            std::unique_ptr<core::AOValueEngine> m_ao_value_engine;

        private:
            // block_ao_data: scratch for the values and derivatives of the
            // functions of the shells of a block; the first function of
            // each shell, the contraction of each function, whether it is
            // significant for the block, the significant ones and their
            // rows in the scratch, and whether each shell has any
            mutable std::unique_ptr<double[]> m_ao_buf;
            mutable std::size_t m_ao_buf_size = 0;
            mutable std::vector<std::size_t> m_first_function;
            mutable std::vector<std::size_t> m_contraction;
            mutable std::vector<unsigned char> m_significant;
            mutable std::vector<std::size_t> m_block_functions;
            mutable std::vector<std::size_t> m_rows;
            mutable std::vector<unsigned char> m_needed;
        };


        // The products v_i v_j of the n values v at a point, packed row by
        // row as the lower triangle (s[i (i + 1) / 2 + j] = v_i v_j, j <= i),
        // the layout density() reads.
        inline
        void calc_overlap(
            const std::size_t n,
            const double* NIEDOIDA_RESTRICT const v,
            double* NIEDOIDA_RESTRICT s)
        {
            for (std::size_t i = 0; i < n; ++i) {
                const double v_i = v[i];
                for (std::size_t j = 0; j <= i; ++j)
                    s[j] = v_i * v[j];
                s += i + 1;
            }
        }

        // The derivatives d(v_i v_j) = d_i v_j + v_i d_j of the products of
        // calc_overlap, with d the derivatives of the values v along one
        // direction; packed in the same way.
        inline
        void calc_overlap_derivs(
            const std::size_t n,
            const double* NIEDOIDA_RESTRICT const v,
            const double* NIEDOIDA_RESTRICT const d,
            double* NIEDOIDA_RESTRICT ds)
        {
            for (std::size_t i = 0; i < n; ++i) {
                const double v_i = v[i];
                const double d_i = d[i];
                for (std::size_t j = 0; j <= i; ++j)
                    ds[j] = d_i * v[j] + v_i * d[j];
                ds += i + 1;
            }
        }
    }
}

#endif
