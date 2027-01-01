/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_SCF_UTILS_HPP
#define NIEDOIDA_SCF_KIT_SCF_UTILS_HPP

#include <cstddef>
#include <initializer_list>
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
         * Sorts the orbitals so that the occupations OCC do not increase;
         * orbitals of equal occupations keep their order. What is done with
         * the orbitals after the SCF, and the level shift during it, take the
         * first ones for the occupied ones, which is not so by energy when
         * the maximum overlap leaves a level empty below an occupied one.
         *
         * @param occ         the occupations to sort by
         * @param occupations the occupations to sort, with C, epsilons and
         *                    irreps (may include occ itself)
         */
        void sort_by_occupation(
            const Eigen::VectorXd& occ,
            Eigen::MatrixXd& C,
            Eigen::VectorXd& epsilons,
            std::vector<std::size_t>& irreps,
            std::initializer_list<Eigen::VectorXd*> occupations);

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
         * @param mo_irreps   set to their irreps, the blocks of diagonalize
         */
        void unshift_orbitals(const DiagonalizeFockMatrix& diagonalize,
                              const Eigen::MatrixXd& F,
                              const Eigen::MatrixXd& S,
                              const std::vector<Eigen::VectorXd>& occupations,
                              Eigen::MatrixXd& C,
                              Eigen::VectorXd& epsilons,
                              std::vector<std::size_t>& mo_irreps);

        double nuclear_repulsion(const std::vector<core::Atom*>& atoms);
    }
}

#endif
