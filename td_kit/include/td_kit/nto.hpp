/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEOIDA_TD_KIT_NTO_HPP
#define NIEOIDA_TD_KIT_NTO_HPP

#include <Eigen/Dense>

namespace niedoida {
    namespace td {
        /**
         * Natural transition orbitals of a transition density T (occupied x
         * virtual MOs), its singular value decomposition:
         *
         *     T = sum_i sqrt(w_i) h_i e_i^T,  w_1 >= w_2 >= ...,
         *
         * with min(no_occ, no_virt) pairs of a hole h_i and an electron e_i.
         * h_i and e_i can change sign only together, and pairs of equal
         * weights can be mixed, the holes in the same way as the electrons.
         */
        class NTO {
        public:
            explicit NTO(const Eigen::MatrixXd& T);

            /// The weights w_i.
            const Eigen::VectorXd& coeffs() const;
            /// The electrons, in columns, in terms of the virtual MOs.
            const Eigen::MatrixXd& e_orbs() const;
            /// The holes, in columns, in terms of the occupied MOs.
            const Eigen::MatrixXd& h_orbs() const;

        private:
            Eigen::MatrixXd _o_orbs;
            Eigen::MatrixXd _v_orbs;
            Eigen::VectorXd _coeffs;
        };
    }
}

#endif
