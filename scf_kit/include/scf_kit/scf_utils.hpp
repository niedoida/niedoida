/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_SCF_UTILS_HPP
#define NIEDOIDA_SCF_KIT_SCF_UTILS_HPP

#include <cstddef>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/atom.hpp"

namespace niedoida {
    namespace scf {
        Eigen::MatrixXd density_matrix(const Eigen::MatrixXd& C, unsigned no_occ);
        Eigen::MatrixXd hole_density_matrix(const Eigen::MatrixXd& C, unsigned no_occ);
        Eigen::MatrixXd density_matrix(const Eigen::MatrixXd& C, const Eigen::VectorXd& occ);
        
        void shift_fock_matrix(Eigen::MatrixXd& F,
                               const Eigen::MatrixXd& S,
                               const Eigen::MatrixXd& C,
                               double shift_1,
                               unsigned no_electrons_alpha);

        /**
         * @brief Takes the level shift out of the energies of the orbitals,
         * during the SCF.
         *
         * The energies become the expectation values of F, the Fock matrix
         * before the shift, and the orbitals are sorted by them. At
         * convergence the orbitals are eigenvectors of F, and these are its
         * eigenvalues.
         *
         * @param F         the Fock matrix without the shift
         * @param C         the orbitals of the shifted Fock matrix
         * @param epsilons  set to their energies without the shift
         * @param mo_irreps the irreps of the orbitals, sorted with them
         */
        void sort_by_unshifted_energies(const Eigen::MatrixXd& F,
                                        Eigen::MatrixXd& C,
                                        Eigen::VectorXd& epsilons,
                                        std::vector<std::size_t>& mo_irreps);

        double nuclear_repulsion(const std::vector<core::Atom*>& atoms);
    }
}

#endif
