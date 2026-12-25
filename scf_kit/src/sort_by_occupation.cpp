/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/scf_utils.hpp"

#include <algorithm>
#include <numeric>

namespace niedoida {
    namespace scf {
        void sort_by_occupation(
            const Eigen::VectorXd& occ,
            Eigen::MatrixXd& C,
            Eigen::VectorXd& epsilons,
            std::vector<std::size_t>& irreps,
            std::initializer_list<Eigen::VectorXd*> occupations)
        {
            // fewer than the occupations when the basis is linearly dependent
            const Eigen::Index n = C.cols();

            std::vector<Eigen::Index> order(n);
            std::iota(order.begin(), order.end(), Eigen::Index(0));
            std::stable_sort(order.begin(), order.end(),
                             [&occ](Eigen::Index i, Eigen::Index j) {
                                 return occ(i) > occ(j);
                             });
            if (std::is_sorted(order.begin(), order.end()))
                return;

            C = C(Eigen::all, order).eval();
            epsilons = epsilons(order).eval();
            for (Eigen::VectorXd* o : occupations)
                o->head(n) = (*o)(order).eval();

            const std::vector<std::size_t> old_irreps = irreps;
            for (Eigen::Index i = 0; i < n; ++i)
                irreps[i] = old_irreps[order[i]];
        }
    }
}
