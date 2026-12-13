/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "symmetry_kit/symmetry_group.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace symmetry {
        bool is_subgroup(const FiniteSymmetryGroup& sub,
                         const FiniteSymmetryGroup& super)
        {
            const std::vector<Eigen::MatrixXd>& sub_elements = sub.elements();
            const std::vector<Eigen::MatrixXd>& super_elements = super.elements();

            for (std::size_t i = 0; i < sub_elements.size(); ++i) {
                bool found = false;
                for (std::size_t j = 0; j < super_elements.size(); ++j) {
                    const Eigen::MatrixXd& a = sub_elements[i];
                    const Eigen::MatrixXd& b = super_elements[j];
                    if (la::norm_inf(a - b) < 1e-3) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    return false;
                }
            }

            return true;
        }
    }
}
