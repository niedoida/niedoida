/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_GRADIENT_SYMMETRY_HPP
#define NIEDOIDA_CORE_KIT_GRADIENT_SYMMETRY_HPP

#include <Eigen/Dense>

#include <cstddef>
#include <memory>
#include <vector>

namespace niedoida {
    namespace core {

        class AOGroupAction;
        class System;

        /**
         * @ingroup core_kit
         *
         * @brief The gradient of the energy of a state on all the atoms,
         * from that on the atoms its symmetry does not relate.
         *
         * An operation g of the point group G of the molecule takes the
         * gradient on atom a to that on atom g a only if it leaves the
         * density of the state unchanged. One component of a degenerate
         * state, or an SCF solution with a partly filled degenerate level,
         * has a density with a lower symmetry: the operations that leave it
         * unchanged form a subgroup S of G. The gradient is needed on one
         * atom of each orbit of S, unique_atoms(), and all_atoms() copies
         * it to the others with S.
         *
         * If S is smaller than G, the gradient has a part that distorts the
         * molecule (the Jahn-Teller effect), and which depends on the
         * component of the state. average() leaves it out: it gives the
         * derivatives of the energy for the displacements that keep the
         * symmetry of the molecule, the same for every component.
         *
         * Operations that relate atoms with different basis sets are left
         * out of G.
         */
        class GradientSymmetry {
        public:
            /**
             * densities: matrices in the AO basis that an operation has to
             * leave unchanged. transition_densities: groups of matrices in
             * the AO basis, each of one excited state, and it may also turn
             * all the matrices of a group into their negatives, which leaves
             * the density of the state unchanged. Unchanged means to tol relative to the largest
             * element, on every process. Empty matrices are skipped.
             *
             * An operation that is a symmetry of the state changes them by
             * the error of their convergence (up to 1e-6 for the densities
             * of SCF and DFT, 1e-4 for transition densities with the
             * default td: diagonalization_threshold), any other by about
             * 1; an operation taken for the latter by mistake costs time,
             * not accuracy.
             */
            GradientSymmetry(const System& system,
                             const std::vector<const Eigen::MatrixXd*>& densities,
                             const std::vector<std::vector<const Eigen::MatrixXd*>>&
                                 transition_densities = {},
                             double tol = 1e-3);

            /// the orders of G and S
            std::size_t order() const { return m_operations.size(); }
            std::size_t state_order() const { return m_state_operations.size(); }

            /// whether S is G
            bool is_complete() const { return state_order() == order(); }

            /// one atom of each orbit of S, in increasing order
            const std::vector<unsigned>& unique_atoms() const { return m_unique_atoms; }

            /// the gradient on all the atoms from that on unique_atoms(),
            /// both one row per atom, the columns x, y, z of the standard
            /// frame
            Eigen::MatrixXd all_atoms(const Eigen::MatrixXd& unique_atoms_gradient) const;

            /// the average over G of a gradient on all the atoms, its
            /// totally symmetric part
            Eigen::MatrixXd average(const Eigen::MatrixXd& gradient) const;

            /// The operations of S that the symmetry of the SCF of the
            /// system (System::scf_symmetry) allows: all of them with its
            /// full group, otherwise those of its abelian subgroup. nullptr
            /// if the identity only, or if the SCF uses no symmetry.
            std::unique_ptr<const AOGroupAction> scf_group(const System& system) const;

        private:
            struct Operation {
                // the index in the finite symmetry group
                std::size_t element;
                Eigen::Matrix3d matrix;
                std::vector<std::size_t> atom_image;
            };

            std::size_t m_no_atoms;
            // those of G, the identity first
            std::vector<Operation> m_operations;
            // those of S among them, in increasing order
            std::vector<std::size_t> m_state_operations;
            std::vector<unsigned> m_unique_atoms;
        };

        /// The average over the group of a gradient on all the atoms, one row
        /// per atom, the columns x, y, z of the standard frame
        Eigen::MatrixXd average_gradient(const System& system,
                                         const AOGroupAction& group,
                                         const Eigen::MatrixXd& gradient);

        /// Removes the errors of convergence and rounding from matrices in
        /// the AO basis that each operation of the group either leaves as
        /// they are or turns all into their negatives, like the
        /// transition_densities of one state in GradientSymmetry: replaces
        /// them by their averages over the group, with these signs
        void restore_symmetry(const AOGroupAction& group,
                              const std::vector<Eigen::MatrixXd*>& matrices);
    }
}

#endif
