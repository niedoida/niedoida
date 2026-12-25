/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_SCF_UTILS_HPP
#define NIEDOIDA_SCF_KIT_SCF_UTILS_HPP

#include <vector>

#include <Eigen/Dense>

#include "core_kit/atom.hpp"
#include "scf_kit/diagonalize_fock_matrix.hpp"

namespace niedoida {
    namespace scf {
        Eigen::MatrixXd density_matrix(const Eigen::MatrixXd& C, unsigned no_occ);
        Eigen::MatrixXd hole_density_matrix(const Eigen::MatrixXd& C, unsigned no_occ);
        Eigen::MatrixXd density_matrix(const Eigen::MatrixXd& C, const Eigen::VectorXd& occ);
        
        /**
         * @brief Level shift: adds shift to the energies that F gives to the
         * orbitals C (one in each column, as many as there are linearly
         * independent basis functions) from no_electrons on.
         */
        void shift_fock_matrix(Eigen::MatrixXd& F,
                               const Eigen::MatrixXd& S,
                               const Eigen::MatrixXd& C,
                               double shift,
                               unsigned no_electrons);

        /**
         * @brief Turns the orbitals of a converged SCF with a level shift
         * into those of its Fock matrix without the shift.
         *
         * F is the Fock matrix of the converged density, neither shifted nor
         * extrapolated. It is diagonalized within each set of orbitals with
         * the same occupation numbers, so the density matrices do not
         * change, and every set keeps its places among the orbitals: the
         * occupied orbitals stay where they are even if without the shift one
         * of them is above a virtual one. At convergence F does not couple
         * the sets, and the results are its eigenvectors and eigenvalues.
         *
         * @param diagonalize the diagonalization the SCF uses, which keeps
         *                    the orbitals in its symmetry blocks; it has to
         *                    return them in the order of their energies
         * @param occupations the occupation numbers of the orbitals; two
         *                    vectors, of the two spins, for ROHF
         * @param C           the orbitals, changed to those of F
         * @param epsilons    set to their energies
         */
        void unshift_orbitals(const DiagonalizeFockMatrix& diagonalize,
                              const Eigen::MatrixXd& F,
                              const Eigen::MatrixXd& S,
                              const std::vector<Eigen::VectorXd>& occupations,
                              Eigen::MatrixXd& C,
                              Eigen::VectorXd& epsilons);

        double nuclear_repulsion(const std::vector<core::Atom*>& atoms);
    }
}

#endif
