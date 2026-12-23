/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_DIAGONALIZE_FOCK_MATRIX_HPP
#define NIEDOIDA_SCF_KIT_DIAGONALIZE_FOCK_MATRIX_HPP

#include <Eigen/Dense>

#include <vector>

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

        /**
         * Diagonalizes F in the orthonormal basis B (the columns of an
         * AO x MO matrix, which may span less than the AOs).
         *
         * With blocks, the columns of B come in blocks of these sizes that
         * F does not couple, its symmetry blocks (see
         * core::OrthonormalBasis). Each block of B^T F B is diagonalized
         * on its own, and the MOs of all the blocks are sorted by energy;
         * equal energies keep the order of the blocks. Any coupling of
         * the blocks in F is left out, so every MO belongs to one block.
         */
        class LinIndDiagonalizeFockMatrix : public DiagonalizeFockMatrix {
        public:
            LinIndDiagonalizeFockMatrix(const Eigen::MatrixXd& B) : _B(B) {}
            LinIndDiagonalizeFockMatrix(const Eigen::MatrixXd& B,
                                        const std::vector<std::size_t>& blocks);

            void operator()(const Eigen::MatrixXd& F,
                            Eigen::MatrixXd& C,
                            Eigen::VectorXd& epsilons) const;

            // the block of each MO of the last call (all 0 without blocks)
            const std::vector<std::size_t>& mo_blocks() const { return _mo_blocks; }

        private:
            Eigen::MatrixXd _B;
            std::vector<std::size_t> _blocks;
            mutable std::vector<std::size_t> _mo_blocks;
        };
    }
}

#endif
