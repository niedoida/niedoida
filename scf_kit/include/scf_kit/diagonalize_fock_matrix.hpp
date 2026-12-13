/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_DIAGONALIZE_FOCK_MATRIX_HPP
#define NIEDOIDA_SCF_KIT_DIAGONALIZE_FOCK_MATRIX_HPP

#include <Eigen/Dense>

namespace niedoida {
    namespace scf {
        class DiagonalizeFockMatrix {
        public:
            virtual ~DiagonalizeFockMatrix() = default;
            
            virtual void operator()(const Eigen::MatrixXd& F,
                                    Eigen::MatrixXd& C,
                                    Eigen::VectorXd& epsilons) const = 0;
        };

        class StdDiagonalizeFockMatrix : public DiagonalizeFockMatrix {
        public:
            StdDiagonalizeFockMatrix(const Eigen::MatrixXd& S);

            void operator()(const Eigen::MatrixXd& F,
                            Eigen::MatrixXd& C,
                            Eigen::VectorXd& epsilons) const;

        private:
            Eigen::MatrixXd _S_12;
        };

        class LinIndDiagonalizeFockMatrix : public DiagonalizeFockMatrix {
        public:
            LinIndDiagonalizeFockMatrix(const Eigen::MatrixXd& B) : _B(B) {}

            void operator()(const Eigen::MatrixXd& F,
                            Eigen::MatrixXd& C,
                            Eigen::VectorXd& epsilons) const;

        private:
            Eigen::MatrixXd _B;
        };
    }
}

#endif
