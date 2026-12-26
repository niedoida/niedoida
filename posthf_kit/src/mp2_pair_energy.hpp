/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_MP2_PAIR_ENERGY_HPP
#define NIEDOIDA_POSTHF_KIT_MP2_PAIR_ENERGY_HPP

#include <cstddef>
#include <vector>

#include <Eigen/Dense>
#include <boost/mpi/communicator.hpp>

#include "core_kit/system.hpp"
#include "levels.hpp"
#include "orbitals.hpp"

namespace niedoida {
    namespace posthf {

        /// The pairs of occupied orbitals i and j, and how their energy
        /// follows from K(a,b) = (ai|bj)
        enum class PairType {
            /// spatial orbitals of a closed-shell reference: the pair stands
            /// for ij and ji
            CLOSED_SHELL,
            /// the same with the energy expression of DCPT2
            DEGENERACY_CORRECTED,
            /// spin orbitals of the same spin, i != j
            SAME_SPIN,
            /// i of one spin, j of the other
            OPPOSITE_SPIN
        };

        /// The MP2 energy of a pair of occupied orbitals.  E_IJ is the sum of
        /// their energies; I_IS_J whether they are the same (closed-shell
        /// types only).  Only the elements K(a,b) are used whose irreps have
        /// the product H, that of the irreps of i and j; the others are zero
        /// by symmetry.  A and B are the orbitals the virtual orbitals a and
        /// b belong to.  SCRATCH is any matrix.
        double pair_energy(PairType type,
                           double e_ij,
                           bool i_is_j,
                           std::size_t h,
                           const Orbitals& a,
                           const Orbitals& b,
                           const Eigen::MatrixXd& K,
                           Eigen::MatrixXd& scratch);

        /// The pairs of the occupied ones of ORBITALS that are enough for the
        /// energy of TYPE, one of the closed-shell types: all of them if
        /// USE_LEVELS is false.  All processes of COMM have to call this.
        std::vector<OccupiedPair>
        closed_shell_pairs(const boost::mpi::communicator& comm,
                           const core::System& system,
                           const Orbitals& orbitals,
                           PairType type,
                           bool use_levels = true);

        /// Logs the number of all pairs and that of PAIRS, which stand for
        /// them.
        void log_pairs(const std::vector<OccupiedPair>& pairs);
    }
}

#endif
