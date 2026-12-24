/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/grid_integral_implementation.hpp"

#include "misc_kit/misc_utils.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace niedoida {
    namespace grid {
        GridIntegralImplementation::GridIntegralImplementation(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<core::AOValueEngine> ao_value_engine) :
            m_bs_info(system->basis_set),
            m_ao_value_engine(std::move(ao_value_engine))
        {
        }

        std::size_t GridIntegralImplementation::BlockAOData::no_bytes() const
        {
            // the values, and the first and the second derivatives, if any
            const std::size_t no_arrays = derivs_xx ? 10 : derivs_x ? 4 : 1;

            return no_contractions * no_arrays * sizeof(double) +
                   no_contractions / no_points * sizeof(std::size_t) +
                   no_points * sizeof(PointAOData);
        }

        std::shared_ptr<GridIntegralImplementation::BlockAOData>
        GridIntegralImplementation::block_ao_data(
            const core::Grid::Block& block,
            double threshold,
            unsigned derivs_order,
            bool /* prescreening */) const
        {
            constexpr std::size_t N = core::AOValueEngine::max_shell_points;
            static_assert(N == core::Grid::Block::points_per_word);

            const std::size_t no_points = block.size;
            const std::size_t no_words = block.no_words();
            const std::size_t no_shells = block.shells.size();

            // The functions of the shells of the block: those of shell
            // block.shells[i] are first_function[i], ...,
            // first_function[i + 1] - 1, and function f is contraction
            // contraction[f] of the basis set.
            std::vector<std::size_t>& first_function = m_first_function;
            std::vector<std::size_t>& contraction = m_contraction;
            first_function.resize(no_shells + 1);
            contraction.clear();
            for (std::size_t i = 0; i < no_shells; ++i) {
                const std::size_t si = block.shells[i];
                first_function[i] = contraction.size();
                const std::size_t fc =
                    m_bs_info.m_first_contraction_in_shell[si];
                for (std::size_t j = 0; j < m_bs_info.m_shell_sizes[si]; ++j)
                    contraction.push_back(fc + j);
            }
            const std::size_t nf = contraction.size();
            first_function[no_shells] = nf;

            // The values (array 0), the first derivatives along x, y and z
            // (arrays 1 to 3) and the second derivatives xx, xy, xz, yy, yz
            // and zz (4 to 9) are computed for N points at a time, shell
            // by shell (AOValueEngine::calc_shell), in two passes over the
            // points: the first finds the functions significant for the
            // block, the second stores those.  When the values of all the
            // points of the block take at most max_kept_size bytes, the
            // first pass keeps them for the second; otherwise, as they
            // would not stay in cache, the second pass computes them again.
            // Scratch: the coordinates of the points, x, y and z of point
            // w N + q at xyz[(3 w + c) N + q]; the largest absolute value of
            // the arrays of function f at max_abs[f N + q]; array a of
            // function f at chunk(w)[(a nf + f) N + q]; and, when the first
            // pass does not keep the values, array a of the k-th function of
            // a shell at shell_buf[(a ms + k) N + q].
            constexpr std::size_t max_kept_size = std::size_t(1) << 20;
            const std::size_t no_arrays =
                derivs_order == 0 ? 1 : derivs_order == 1 ? 4 : 10;
            const std::size_t ms = m_bs_info.m_max_shell_size;
            const std::size_t xyz_size = 3 * no_words * N;
            const std::size_t chunk_size = no_arrays * nf * N;
            const bool keep =
                no_words * chunk_size * sizeof(double) <= max_kept_size;
            const std::size_t size =
                xyz_size + nf * N +
                (keep ? no_words * chunk_size
                      : std::max(no_arrays * ms * N, chunk_size));
            if (m_ao_buf_size < size) {
                m_ao_buf_size = size;
                m_ao_buf.reset(new double[size]);
            }
            double* const xyz = m_ao_buf.get();
            double* const max_abs = xyz + xyz_size;
            double* const shell_buf = max_abs + nf * N;
            auto chunk = [&](std::size_t w) {
                return shell_buf + (keep ? w * chunk_size : 0);
            };

            for (std::size_t w = 0; w < no_words; ++w) {
                const std::size_t p0 = w * N;
                const std::size_t n = std::min(N, no_points - p0);
                for (std::size_t c = 0; c < 3; ++c)
                    for (std::size_t q = 0; q < n; ++q)
                        xyz[(3 * w + c) * N + q] =
                            block.coords(Eigen::Index(c), Eigen::Index(p0 + q));
            }

            // the values of shell i at points w N, ..., w N + n - 1, and
            // their derivatives up to order, into the arrays at rows, rows +
            // stride, ...
            auto calc_shell = [&](std::size_t i, std::size_t w, std::size_t n,
                                  double* rows, std::size_t stride,
                                  unsigned order) {
                double* const derivs[3] = {
                    rows + stride, rows + 2 * stride, rows + 3 * stride};
                double* const derivs2[6] = {
                    rows + 4 * stride, rows + 5 * stride, rows + 6 * stride,
                    rows + 7 * stride, rows + 8 * stride, rows + 9 * stride};
                const double* const x = xyz + 3 * w * N;
                m_ao_value_engine->calc_shell(
                    block.shells[i], n, block.shell_points[i * no_words + w],
                    x, x + N, x + 2 * N, rows,
                    order > 0 ? derivs : nullptr,
                    order > 1 ? derivs2 : nullptr);
            };

            std::unique_ptr<BlockAOData> d(new BlockAOData);
            d->point_ao_data.reset(new PointAOData[no_points]);

            // The functions significant for the block: those whose value or
            // a derivative exceeds threshold / (w_p max_k |phi_k(p)|) at some
            // point p of the block.  A function is 0 at the points out of the
            // range of its shell.
            std::vector<unsigned char>& significant = m_significant;
            significant.assign(nf, 0);

            alignas(64) double max_value[N], cutoff[N];

            for (std::size_t w = 0; w < no_words; ++w) {
                const std::size_t p0 = w * N;
                const std::size_t n = std::min(N, no_points - p0);

                std::fill_n(max_value, n, 0.0);
                for (std::size_t i = 0; i < no_shells; ++i) {
                    const std::size_t f0 = first_function[i];
                    const std::size_t ns = first_function[i + 1] - f0;

                    if (block.shell_points[i * no_words + w] == 0) {
                        std::fill_n(max_abs + f0 * N, ns * N, 0.0);
                        if (keep)
                            for (std::size_t a = 0; a < no_arrays; ++a)
                                std::fill_n(chunk(w) + (a * nf + f0) * N,
                                            ns * N, 0.0);
                        continue;
                    }

                    // Without keeping the values: once all the functions of
                    // the shell are significant, only their values count,
                    // for max_value.
                    if (!keep &&
                        std::all_of(&significant[f0], &significant[f0] + ns,
                                    [](unsigned char c) { return c != 0; })) {
                        calc_shell(i, w, n, shell_buf, ms * N, 0);
                        for (std::size_t k = 0; k < ns; ++k) {
                            const double* NIEDOIDA_RESTRICT const v =
                                shell_buf + k * N;
                            for (std::size_t q = 0; q < n; ++q)
                                max_value[q] =
                                    std::max(max_value[q], std::abs(v[q]));
                        }
                        continue;
                    }

                    // array a of the k-th function at rows[a stride + k N]
                    double* const rows =
                        keep ? chunk(w) + f0 * N : shell_buf;
                    const std::size_t stride = keep ? nf * N : ms * N;
                    calc_shell(i, w, n, rows, stride, derivs_order);

                    for (std::size_t k = 0; k < ns; ++k) {
                        double* NIEDOIDA_RESTRICT const m =
                            max_abs + (f0 + k) * N;
                        const double* NIEDOIDA_RESTRICT const v = rows + k * N;
                        for (std::size_t q = 0; q < n; ++q) {
                            const double t = std::abs(v[q]);
                            max_value[q] = std::max(max_value[q], t);
                            m[q] = t;
                        }
                        for (std::size_t a = 1; a < no_arrays; ++a) {
                            const double* NIEDOIDA_RESTRICT const dv =
                                rows + a * stride + k * N;
                            for (std::size_t q = 0; q < n; ++q)
                                m[q] = std::max(m[q], std::abs(dv[q]));
                        }
                    }
                }

                // a point without significant values has nothing to add
                for (std::size_t q = 0; q < n; ++q) {
                    d->point_ao_data[p0 + q].max_value = max_value[q];
                    cutoff[q] =
                        max_value[q] == 0
                            ? std::numeric_limits<double>::max()
                            : threshold / (block.weights[Eigen::Index(p0 + q)] *
                                           max_value[q]);
                }

                for (std::size_t f = 0; f < nf; ++f) {
                    if (significant[f])
                        continue;
                    const double* NIEDOIDA_RESTRICT const m = max_abs + f * N;
                    unsigned s = 0;
                    for (std::size_t q = 0; q < n; ++q)
                        s |= m[q] > cutoff[q];
                    significant[f] = s != 0;
                }
            }

            // the significant functions, in the order of the contractions,
            // their rows in chunk(w), and the shells with any
            std::vector<std::size_t>& block_functions = m_block_functions;
            std::vector<std::size_t>& rows = m_rows;
            block_functions.clear();
            rows.clear();
            for (std::size_t f = 0; f < nf; ++f)
                if (significant[f]) {
                    block_functions.push_back(f);
                    rows.push_back(f * N);
                }
            const std::size_t no_block_contractions = block_functions.size();

            std::vector<unsigned char>& needed = m_needed;
            needed.assign(no_shells, 0);
            for (std::size_t i = 0; i < no_shells; ++i)
                for (std::size_t f = first_function[i];
                     f < first_function[i + 1];
                     ++f)
                    needed[i] |= significant[f];

            d->no_points = no_points;
            d->no_contractions = no_points * no_block_contractions;

            // only one copy of indices (they are the same in the whole block)
            d->indices.reset(new std::size_t[no_block_contractions]);
            for (std::size_t i = 0; i < no_block_contractions; ++i)
                d->indices[i] = contraction[block_functions[i]];

            // the values (and derivatives) of the significant functions,
            // point by point
            const std::size_t m = d->no_contractions;
            auto array = [m]() {
                return std::unique_ptr<double[]>(new double[m]);
            };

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

            double* const out[10] = {
                d->values.get(), d->derivs_x.get(), d->derivs_y.get(),
                d->derivs_z.get(), d->derivs_xx.get(), d->derivs_xy.get(),
                d->derivs_xz.get(), d->derivs_yy.get(), d->derivs_yz.get(),
                d->derivs_zz.get()};

            if (no_block_contractions != 0)
                for (std::size_t w = 0; w < no_words; ++w) {
                    const std::size_t p0 = w * N;
                    const std::size_t n = std::min(N, no_points - p0);

                    for (std::size_t i = 0; i < no_shells && !keep; ++i) {
                        if (!needed[i])
                            continue;
                        const std::size_t f0 = first_function[i];
                        if (block.shell_points[i * no_words + w] == 0) {
                            const std::size_t ns = first_function[i + 1] - f0;
                            for (std::size_t a = 0; a < no_arrays; ++a)
                                std::fill_n(chunk(w) + (a * nf + f0) * N,
                                            ns * N, 0.0);
                            continue;
                        }
                        calc_shell(i, w, n, chunk(w) + f0 * N, nf * N,
                                   derivs_order);
                    }

                    for (std::size_t a = 0; a < no_arrays; ++a) {
                        const double* NIEDOIDA_RESTRICT const src =
                            chunk(w) + a * nf * N;
                        double* NIEDOIDA_RESTRICT dst =
                            out[a] + p0 * no_block_contractions;
                        const std::size_t nb = no_block_contractions;
                        for (std::size_t q = 0; q < n; ++q) {
                            for (std::size_t i = 0; i < nb; ++i)
                                dst[i] = src[rows[i] + q];
                            dst += nb;
                        }
                    }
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

                point_ao_data.values = at(d->values);
                point_ao_data.derivs_x = at(d->derivs_x);
                point_ao_data.derivs_y = at(d->derivs_y);
                point_ao_data.derivs_z = at(d->derivs_z);
                point_ao_data.derivs_xx = at(d->derivs_xx);
                point_ao_data.derivs_xy = at(d->derivs_xy);
                point_ao_data.derivs_xz = at(d->derivs_xz);
                point_ao_data.derivs_yy = at(d->derivs_yy);
                point_ao_data.derivs_yz = at(d->derivs_yz);
                point_ao_data.derivs_zz = at(d->derivs_zz);
            }

            return std::shared_ptr<BlockAOData>(d.release());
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
