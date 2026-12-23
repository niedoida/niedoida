/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_DIAGONALIZE_FOCK_MATRIX_HPP
#define NIEDOIDA_SCF_KIT_DIAGONALIZE_FOCK_MATRIX_HPP

#include <cstddef>
#include <vector>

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
