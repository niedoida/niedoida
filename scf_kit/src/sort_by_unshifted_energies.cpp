/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/scf_utils.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>

namespace niedoida {
    namespace scf {
        void sort_by_unshifted_energies(const Eigen::MatrixXd& F,
                                        Eigen::MatrixXd& C,
                                        Eigen::VectorXd& epsilons,
                                        std::vector<std::size_t>& mo_irreps)
        {
            const std::size_t n = C.cols();

            assert(F.rows() == C.rows());
            assert(F.cols() == C.rows());
            assert(mo_irreps.size() == n);

            const Eigen::VectorXd e =
                (F * C).cwiseProduct(C).colwise().sum().transpose();

            std::vector<std::size_t> order(n);
            std::iota(order.begin(), order.end(), std::size_t(0));
            std::stable_sort(
                order.begin(), order.end(), [&e](std::size_t i, std::size_t j) {
                    return e(i) < e(j);
                });

            const Eigen::MatrixXd D = C;
            const std::vector<std::size_t> irreps = mo_irreps;
            epsilons.resize(n);
            for (std::size_t k = 0; k < n; ++k) {
                epsilons(k) = e(order[k]);
                C.col(k) = D.col(order[k]);
                mo_irreps[k] = irreps[order[k]];
            }
        }
    }
}
