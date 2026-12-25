/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_EXCITATION_IRREPS_HPP
#define NIEDOIDA_TD_KIT_EXCITATION_IRREPS_HPP

#include <cstddef>
#include <vector>

#include <Eigen/Dense>

namespace niedoida {
    namespace core {
        class System;
    }

    namespace td {
        /**
         * The irreps of the single excitations i -> a of one spin, in the
         * order i * n_v + a of the amplitudes: the irreps of the products of
         * the occupied MOs C_occ and the virtual MOs C_virt under the
         * subgroup H of the symmetry of the SCF (System::scf_symmetry).
         * Nothing without that symmetry, or if one of the MOs has parts in
         * several irreps.
         *
         * The response matrices have no elements between excitations of
         * different irreps, which are thus the blocks of the Davidson
         * solvers.
         */
        std::vector<std::size_t> excitation_irreps(const core::System& system,
                                                   const Eigen::MatrixXd& C_occ,
                                                   const Eigen::MatrixXd& C_virt);

        /// Writes the group of the irreps to the log, if there are any
        void log_excitation_irreps(const core::System& system,
                                   const std::vector<std::size_t>& irreps);

        /**
         * Starting vectors for the no_roots lowest states: the unit vectors
         * of the no_roots excitations with the lowest orbital energy
         * differences and, with irreps (one for each excitation), the next
         * ones until every irrep has at least two.
         */
        Eigen::MatrixXd starting_vectors(const Eigen::VectorXd& delta_eps,
                                         unsigned no_roots,
                                         const std::vector<std::size_t>& irreps);
    }
}

#endif
