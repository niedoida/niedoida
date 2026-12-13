/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/nto.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace td {
        NTO::NTO(const Eigen::MatrixXd& T)
        {
            const std::size_t no_occ = T.rows();
            const std::size_t no_virt = T.cols();

            Eigen::MatrixXd A = T * T.transpose();

            la::eig_sym(_coeffs, _o_orbs, A);
            for (std::size_t i = 0; i < no_occ / 2; ++i) {
                _o_orbs.col(i).swap(_o_orbs.col(no_occ - i - 1));
                std::swap(_coeffs(i), _coeffs(no_occ - i - 1));
            }

            A = T.transpose() * T;
            Eigen::VectorXd h_coeffs;
            la::eig_sym(h_coeffs, _v_orbs, A);
            for (std::size_t i = 0; i < no_virt / 2; ++i)
                _v_orbs.col(i).swap(_v_orbs.col(no_virt - i - 1));
        }

        const Eigen::VectorXd& NTO::coeffs() const { return _coeffs; }

        const Eigen::MatrixXd& NTO::e_orbs() const { return _v_orbs; }

        const Eigen::MatrixXd& NTO::h_orbs() const { return _o_orbs; }
    }
}
