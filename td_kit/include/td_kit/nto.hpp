/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEOIDA_TD_KIT_NTO_HPP
#define NIEOIDA_TD_KIT_NTO_HPP

#include <Eigen/Dense>

namespace niedoida {
    namespace td {
        class NTO {
        public:
            NTO(const Eigen::MatrixXd& T);

            const Eigen::VectorXd& coeffs() const;
            const Eigen::MatrixXd& e_orbs() const;
            const Eigen::MatrixXd& h_orbs() const;

        private:
            Eigen::MatrixXd _o_orbs;
            Eigen::MatrixXd _v_orbs;
            Eigen::VectorXd _coeffs;
        };
    }
}

#endif
