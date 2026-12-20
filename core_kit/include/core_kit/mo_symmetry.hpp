/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_MO_SYMMETRY_HPP
#define NIEDOIDA_CORE_KIT_MO_SYMMETRY_HPP

#include "core_kit/system.hpp"

#include <array>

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
    }
}

#endif
