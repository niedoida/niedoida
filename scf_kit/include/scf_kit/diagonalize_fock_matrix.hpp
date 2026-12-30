/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_DIAGONALIZE_FOCK_MATRIX_HPP
#define NIEDOIDA_SCF_KIT_DIAGONALIZE_FOCK_MATRIX_HPP

#include <cstddef>
#include <vector>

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

            /// the block of each MO of the last call, see
            /// LinIndDiagonalizeFockMatrix (all 0 without blocks)
            const std::vector<std::size_t>& mo_blocks() const { return _mo_blocks; }

        protected:
            mutable std::vector<std::size_t> _mo_blocks;
        };

        /**
         * @brief Orbitals of a spherical atom
         *
         * The Fock matrix is averaged over the magnetic quantum number, so
         * the orbitals are pure s, p, d... functions, and the 2l + 1
         * orbitals of a subshell share their radial part and their energy.
         * The occupied subshells come first, in the given order; the other
         * orbitals follow by energy.  The first orbitals are thus whole
         * subshells even where energies order them otherwise, as 3d and 4s
         * in the 3d elements.
         */
        class SphericalDiagonalizeFockMatrix : public DiagonalizeFockMatrix {
        public:
            /**
             * @param S         overlap matrix
             * @param functions the angular momenta of the basis functions,
             *                  one for each set of 2l + 1, in their order
             * @param subshells the angular momenta of the occupied subshells
             */
            SphericalDiagonalizeFockMatrix(
                const Eigen::MatrixXd& S,
                const std::vector<unsigned>& functions,
                const std::vector<unsigned>& subshells);

            void operator()(const Eigen::MatrixXd& F,
                            Eigen::MatrixXd& C,
                            Eigen::VectorXd& epsilons) const;

        private:
            // the block of a matrix for the angular momentum l, averaged
            // over the magnetic quantum number
            Eigen::MatrixXd block(const Eigen::MatrixXd& A, unsigned l) const;

            std::size_t _size;
            // for each angular momentum the first basis functions of its
            // sets, and the inverse square root of its overlap matrix
            std::vector<std::vector<std::size_t>> _first;
            std::vector<Eigen::MatrixXd> _S_12;
            std::vector<unsigned> _subshells;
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

        private:
            Eigen::MatrixXd _B;
            std::vector<std::size_t> _blocks;
        };
    }
}

#endif
