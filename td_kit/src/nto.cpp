/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/nto.hpp"

#include <stdexcept>

#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace td {
        NTO::NTO(const Eigen::MatrixXd& T)
        {
            Eigen::VectorXd s;
            if (!la::svd_econ(_o_orbs, s, _v_orbs, T))
                throw std::runtime_error(
                    "NTO: singular value decomposition failed");
            _coeffs = s.cwiseAbs2();
        }

        const Eigen::VectorXd& NTO::coeffs() const { return _coeffs; }

        const Eigen::MatrixXd& NTO::e_orbs() const { return _v_orbs; }

        const Eigen::MatrixXd& NTO::h_orbs() const { return _o_orbs; }
    }
}
