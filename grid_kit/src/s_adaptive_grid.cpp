/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/s_adaptive_grid.hpp"

#include <limits>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    std::size_t
    adjust_angular_size(std::size_t requested_size,
                        const std::vector<std::size_t>& allowed_sizes)
    {
        for (std::size_t i = 0; i < allowed_sizes.size(); ++i)
            if (allowed_sizes[i] >= requested_size)
                return i;

        return allowed_sizes.size() - 1;
    }
}

namespace niedoida {
    namespace grid {
        SAdaptiveGrid::SAdaptiveGrid(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<PartitionFunction> pf,
            std::unique_ptr<RadialGrid> rg,
            std::unique_ptr<SphericalGrid> sg,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            double accuracy,
            std::size_t max_no_radial_grid_points,
            std::size_t max_spherical_grid_size) :
            ProductGrid(system,
                        std::move(pf),
                        std::move(rg),
                        std::move(sg),
                        ao_value_engine_factory),
            GridIntegralImplementation(system,
                                       ao_value_engine_factory->make(system)),
            _overlap_buf(new double[(m_bs_info.m_no_contractions *
                                     (m_bs_info.m_no_contractions + 1)) /
                                    2]),
            _accuracy(accuracy),
            _max_spherical_grid_size(max_spherical_grid_size)
        {
        }

        std::size_t
        SAdaptiveGrid::spherical_grid_size(std::size_t a,
                                           double r,
                                           const PartitionFunction& pf,
                                           const SphericalGrid& sg) const
        {
            const double r2 = r * r;

            const std::size_t n = adjust_angular_size(_max_spherical_grid_size,
                                                      sg.allowed_sizes());

            // the smallest size whose overlap matrix agrees within accuracy
            // (1-norm) with those of the next smaller and the next larger
            // size (two consecutive sizes alone can agree by chance)
            Eigen::MatrixXd s_2, s_1;
            for (std::size_t i = 0; i <= n; ++i) {
                std::shared_ptr<Grid::Block> block =
                    sg(a, r, i, _accuracy / 1e3);
                pf(a, block->size, block->coords.data(), block->weights.data());
                block->weights *= r2;

                Eigen::MatrixXd s = overlap(*block);
                if (i >= 2 && la::norm1(s - s_1) < _accuracy &&
                    la::norm1(s_1 - s_2) < _accuracy)
                    return i - 1;
                s_2 = std::move(s_1);
                s_1 = std::move(s);
            }

            return n;
        }

        Eigen::MatrixXd SAdaptiveGrid::overlap(const Grid::Block& block) const
        {
            Eigen::MatrixXd result = Eigen::MatrixXd::Zero(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions);

            std::shared_ptr<const BlockAOData> data =
                block_ao_data(block, _accuracy / 1e3, 0);

            // in each point of the block...
            for (std::size_t p = 0; p < block.size; ++p) {

                const std::size_t n = data->point_ao_data[p].no_contractions;
                const double* const NIEDOIDA_RESTRICT v =
                    data->point_ao_data[p].values;
                double* NIEDOIDA_RESTRICT s = _overlap_buf.get();

                calc_overlap(n, v, s);

                const double w = block.weights[p];

                const std::size_t* NIEDOIDA_RESTRICT const indices =
                    data->point_ao_data[p].indices;

                // the lower triangle of the overlap matrix
                for (std::size_t i = 0; i < n; ++i) {
                    const std::size_t c1 = indices[i];
                    for (std::size_t j = 0; j <= i; ++j) {
                        const std::size_t c2 = indices[j];
                        result(c1, c2) += w * *s++;
                    }
                }
            }

            return result;
        }
    }
}
