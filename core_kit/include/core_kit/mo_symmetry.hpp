/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_MO_SYMMETRY_HPP
#define NIEDOIDA_CORE_KIT_MO_SYMMETRY_HPP

#include "core_kit/system.hpp"

#include <array>
#include <memory>
#include <string>
#include <vector>

namespace niedoida {
    namespace core {
        Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> mo_degeneracy(const core::System& system,
                                 const Eigen::VectorXd& energies,
                                 const double eps = 1e-6);
        Eigen::MatrixXd symmetrize_mo(const core::System& system,
                                const Eigen::VectorXd& energies,
                                const Eigen::MatrixXd& C,
                                const double eps = 1e-6);
        Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> mo_symmetry(const core::System& system, const Eigen::MatrixXd& C);
        std::vector<std::string> mo_symmetry_labels(const core::System& system,
                                                    const Eigen::MatrixXd& C);
        std::size_t state_symmetry(const Eigen::MatrixXd& rct,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
                                   const Eigen::VectorXd& occ,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& mo_symmetry);

        /*
         * The symmetry of a configuration built from separate alpha and
         * beta orbitals (an unrestricted reference): occ[s] are the
         * occupations (0 or 1) of the MOs of spin s, which have the
         * degeneracies degeneracy[s] and the irreps mo_symmetry[s].
         * The singly occupied MOs of partly filled levels are multiplied
         * together; a filled degenerate level of one spin counts as totally
         * symmetric when paired with a filled level of the same irrep (of
         * either spin). Returns -1 when an MO's irrep is not known, a
         * filled degenerate level has no such partner, or the product is not
         * one irrep.
         */
        std::size_t state_symmetry(
            const Eigen::MatrixXd& rct,
            const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
            const std::array<Eigen::VectorXd, 2>& occ,
            const std::array<Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>, 2>& degeneracy,
            const std::array<Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>, 2>& mo_symmetry);

        class AOGroupAction;

        /**
         * The irreps of the point group G of the molecule, as the rows of
         * its real character table, that matrices in the AO basis such as
         * transition densities belong to. The irrep of the transition
         * density is that of the excitation, for a component of a
         * degenerate state too, where the dominant configuration does not
         * tell it.
         */
        class MatrixSymmetry {
        public:
            explicit MatrixSymmetry(const System& system);
            ~MatrixSymmetry();

            /// The irrep of the matrices T (of the two spins, say) taken
            /// together, R(g) T R(g)^T being the image of T under g, if at
            /// least 0.99 of them (as MOs are assigned) belongs to one;
            /// -1 otherwise, for T = 0, and if G relates atoms with
            /// different basis sets.
            std::size_t irrep(const std::vector<Eigen::MatrixXd>& T) const;

        private:
            Eigen::MatrixXd m_overlap;
            Eigen::MatrixXd m_characters;
            // the column of the table of each element of G
            std::vector<std::size_t> m_class;
            // null if G relates atoms with different basis sets
            std::unique_ptr<const AOGroupAction> m_group;
        };
    }
}

#endif
