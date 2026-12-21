/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/grid_integral_implementation.hpp"

#include "misc_kit/misc_utils.hpp"

#include <cstring>

#include <algorithm>
#include <numeric>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace grid {
        GridIntegralImplementation::GridIntegralImplementation(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<core::AOValueEngine> ao_value_engine) :
            m_bs_info(system->basis_set),
            m_ao_value_engine(std::move(ao_value_engine))
        {
        }

        std::shared_ptr<GridIntegralImplementation::BlockAOData>
        GridIntegralImplementation::block_ao_data(
            const core::Grid::Block& block,
            double threshold,
            unsigned derivs_order,
            bool /* prescreening */) const
        {
            const std::size_t no_points = block.size;
            const std::size_t no_contractions = m_bs_info.m_no_contractions;
            const Eigen::Index nc = Eigen::Index(no_contractions);
            const Eigen::Index np = Eigen::Index(no_points);

            // scratch for the values (and derivatives) of the significant
            // shells of each point, point by point
            if (m_ao_values_buf.rows() < nc || m_ao_values_buf.cols() < np)
                m_ao_values_buf.resize(nc, std::max(np, m_ao_values_buf.cols()));
            if (derivs_order > 0 && (m_ao_derivs_buf.dimension(1) < nc ||
                                     m_ao_derivs_buf.dimension(2) < np))
                m_ao_derivs_buf.resize(
                    3, nc, std::max(np, Eigen::Index(m_ao_derivs_buf.dimension(2))));
            if (derivs_order > 1 && (m_ao_derivs2_buf.dimension(1) < nc ||
                                     m_ao_derivs2_buf.dimension(2) < np))
                m_ao_derivs2_buf.resize(
                    6, nc, std::max(np, Eigen::Index(m_ao_derivs2_buf.dimension(2))));

            auto values_at = [&](std::size_t p) {
                return m_ao_values_buf.col(Eigen::Index(p)).data();
            };
            auto derivs_at = [&](std::size_t p) {
                return derivs_order > 0
                           ? la::slice(m_ao_derivs_buf, Eigen::Index(p)).data()
                           : nullptr;
            };
            auto derivs2_at = [&](std::size_t p) {
                return derivs_order > 1
                           ? la::slice(m_ao_derivs2_buf, Eigen::Index(p)).data()
                           : nullptr;
            };

            BlockAOData* d = new BlockAOData;
            d->point_ao_data.reset(new PointAOData[no_points]);

            // The values and derivatives of the significant shells of each
            // point, and the contractions significant for the block: those
            // whose value or a derivative exceeds
            // threshold / (w_p max_k |phi_k(p)|) at some point p of the
            // block (taken while the values of the point are in cache).
            m_significant.assign(no_contractions, 0);

            for (std::size_t p = 0; p < no_points; ++p) {
                const std::vector<std::size_t>& shells =
                    block.significant_shells[p];

                m_ao_value_engine->calc(block.coords.col(Eigen::Index(p)),
                                        shells,
                                        values_at(p),
                                        derivs_at(p),
                                        derivs2_at(p));

                std::size_t no_point_contractions = 0;
                for (std::size_t si : shells)
                    no_point_contractions += m_bs_info.m_shell_sizes[si];

                const double* NIEDOIDA_RESTRICT values = values_at(p);
                const double* NIEDOIDA_RESTRICT derivs = derivs_at(p);
                const double* NIEDOIDA_RESTRICT derivs2 = derivs2_at(p);

                double max_value = 0;
                for (std::size_t j = 0; j < no_point_contractions; ++j)
                    max_value = std::max(max_value, std::abs(values[j]));

                d->point_ao_data[p].max_value = max_value;

                // a point without significant values has nothing to add
                if (max_value == 0)
                    continue;

                const double cutoff =
                    threshold / (block.weights[Eigen::Index(p)] * max_value);

                std::size_t k = 0;
                for (std::size_t si : shells) {
                    const std::size_t fc =
                        m_bs_info.m_first_contraction_in_shell[si];
                    const std::size_t lc = fc + m_bs_info.m_shell_sizes[si];

                    for (std::size_t j = fc; j < lc; ++j, ++k) {
                        double m = std::abs(values[k]);
                        if (derivs_order > 0)
                            for (std::size_t t = 3 * k; t < 3 * k + 3; ++t)
                                m = std::max(m, std::abs(derivs[t]));
                        if (derivs_order > 1)
                            for (std::size_t t = 6 * k; t < 6 * k + 6; ++t)
                                m = std::max(m, std::abs(derivs2[t]));
                        if (m > cutoff)
                            m_significant[j] = 1;
                    }
                }
            }

            // block index of each significant contraction
            m_block_index.resize(no_contractions);
            std::size_t no_block_contractions = 0;
            for (std::size_t j = 0; j < no_contractions; ++j)
                if (m_significant[j])
                    m_block_index[j] = no_block_contractions++;

            d->no_points = no_points;
            d->no_contractions = no_points * no_block_contractions;

            // only one copy of indices (they are the same in the whole block)
            d->indices.reset(new std::size_t[no_block_contractions]);
            for (std::size_t j = 0; j < no_contractions; ++j)
                if (m_significant[j])
                    d->indices[m_block_index[j]] = j;

            // the values (and derivatives) of the significant contractions,
            // point by point; the contractions that are not significant at
            // a point (not among its shells) are 0 there
            const std::size_t n = d->no_contractions;
            auto array = [n]() { return std::unique_ptr<double[]>(new double[n]); };

            d->values = array();
            if (derivs_order > 0) {
                d->derivs_x = array();
                d->derivs_y = array();
                d->derivs_z = array();
            }
            if (derivs_order > 1) {
                d->derivs_xx = array();
                d->derivs_xy = array();
                d->derivs_xz = array();
                d->derivs_yy = array();
                d->derivs_yz = array();
                d->derivs_zz = array();
            }

            for (std::size_t p = 0; p < no_points; ++p) {
                const std::size_t offset = p * no_block_contractions;

                PointAOData& point_ao_data = d->point_ao_data[p];

                // there's only a single copy of indices
                point_ao_data.no_contractions = no_block_contractions;
                point_ao_data.indices = d->indices.get();

                auto at = [offset](const std::unique_ptr<double[]>& v) {
                    return v ? v.get() + offset : nullptr;
                };

                double* NIEDOIDA_RESTRICT v = at(d->values);
                double* NIEDOIDA_RESTRICT d_x = at(d->derivs_x);
                double* NIEDOIDA_RESTRICT d_y = at(d->derivs_y);
                double* NIEDOIDA_RESTRICT d_z = at(d->derivs_z);
                double* NIEDOIDA_RESTRICT d_xx = at(d->derivs_xx);
                double* NIEDOIDA_RESTRICT d_xy = at(d->derivs_xy);
                double* NIEDOIDA_RESTRICT d_xz = at(d->derivs_xz);
                double* NIEDOIDA_RESTRICT d_yy = at(d->derivs_yy);
                double* NIEDOIDA_RESTRICT d_yz = at(d->derivs_yz);
                double* NIEDOIDA_RESTRICT d_zz = at(d->derivs_zz);

                for (double* row : {v, d_x, d_y, d_z, d_xx, d_xy, d_xz, d_yy, d_yz, d_zz})
                    if (row)
                        std::fill_n(row, no_block_contractions, 0.0);

                point_ao_data.values = v;
                point_ao_data.derivs_x = d_x;
                point_ao_data.derivs_y = d_y;
                point_ao_data.derivs_z = d_z;
                point_ao_data.derivs_xx = d_xx;
                point_ao_data.derivs_xy = d_xy;
                point_ao_data.derivs_xz = d_xz;
                point_ao_data.derivs_yy = d_yy;
                point_ao_data.derivs_yz = d_yz;
                point_ao_data.derivs_zz = d_zz;

                const double* NIEDOIDA_RESTRICT values = values_at(p);
                const double* NIEDOIDA_RESTRICT derivs = derivs_at(p);
                const double* NIEDOIDA_RESTRICT derivs2 = derivs2_at(p);

                std::size_t k = 0;
                for (std::size_t si : block.significant_shells[p]) {
                    const std::size_t fc =
                        m_bs_info.m_first_contraction_in_shell[si];
                    const std::size_t lc = fc + m_bs_info.m_shell_sizes[si];

                    for (std::size_t j = fc; j < lc; ++j, ++k) {
                        if (!m_significant[j])
                            continue;

                        const std::size_t i = m_block_index[j];
                        v[i] = values[k];

                        if (derivs_order > 0) {
                            d_x[i] = derivs[3 * k];
                            d_y[i] = derivs[3 * k + 1];
                            d_z[i] = derivs[3 * k + 2];
                        }
                        if (derivs_order > 1) {
                            d_xx[i] = derivs2[6 * k];
                            d_xy[i] = derivs2[6 * k + 1];
                            d_xz[i] = derivs2[6 * k + 2];
                            d_yy[i] = derivs2[6 * k + 3];
                            d_yz[i] = derivs2[6 * k + 4];
                            d_zz[i] = derivs2[6 * k + 5];
                        }
                    }
                }
            }

            return std::shared_ptr<BlockAOData>(d);
        }

        double density(const Eigen::MatrixXd& P,
                       std::size_t no_significant_contractions,
                       double const* NIEDOIDA_RESTRICT overlap,
                       std::size_t const* NIEDOIDA_RESTRICT contractions)
        {
            // contracting overlap matrix with density matrix to density
            // contractions vector maps indices on density matrix structure
            double rho_alpha = 0;

            for (std::size_t i = 0; i < no_significant_contractions; ++i) {
                const std::size_t c1 = contractions[i];
                // column c1 of the column-major P: P_a[c2] = P(c2, c1)
                const double* NIEDOIDA_RESTRICT P_a = &P(0, c1);
                for (std::size_t j = 0; j < i; ++j) {
                    const double value = *overlap++;
                    const std::size_t c2 = contractions[j];
                    rho_alpha += 2 * value * P_a[c2];
                }
                const double value = *overlap++;
                rho_alpha += value * P_a[c1];
            }

            return rho_alpha;
        }

        std::pair<double, double>
        density(const Eigen::MatrixXd P[2],
                std::size_t no_significant_contractions,
                double const* NIEDOIDA_RESTRICT overlap,
                std::size_t const* NIEDOIDA_RESTRICT contractions)
        {
            // contracting overlap matrix with density matrix to density
            // contractions vector maps indices on density matrix structure
            double rho_alpha = 0, rho_beta = 0;

            for (std::size_t i = 0; i < no_significant_contractions; ++i) {
                const std::size_t c1 = contractions[i];
                // columns c1 of the column-major P: P_a[c2] = P(c2, c1)
                const double* NIEDOIDA_RESTRICT P_a =
                    &P[core::SPIN_ALPHA](0, c1);
                const double* NIEDOIDA_RESTRICT P_b =
                    &P[core::SPIN_BETA](0, c1);
                for (std::size_t j = 0; j < i; ++j) {
                    const double value = *overlap++;
                    const std::size_t c2 = contractions[j];
                    rho_alpha += 2 * value * P_a[c2];
                    rho_beta += 2 * value * P_b[c2];
                }
                const double value = *overlap++;
                rho_alpha += value * P_a[c1];
                rho_beta += value * P_b[c1];
            }

            return std::make_pair(rho_alpha, rho_beta);
        }
    }
}
