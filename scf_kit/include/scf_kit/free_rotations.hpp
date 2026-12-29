/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_FREE_ROTATIONS_HPP
#define NIEDOIDA_SCF_KIT_FREE_ROTATIONS_HPP

#include <cstddef>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/system.hpp"

namespace niedoida {
    namespace scf {
        /**
         * @ingroup scf_kit
         *
         * @brief Keeps the density from turning about the axis of a linear
         * molecule, or about any axis through an atom.
         *
         * A partly filled degenerate level, such as the pi_g* level of CuCl2
         * (3d^9), gives a density without the symmetry of the nuclei. It can
         * turn about the axis, and its energy does not depend on the angle.
         * The integration grid is not symmetric about the axis, though, so
         * the exchange-correlation potential has a small torque, 1e-10 to
         * 1e-5 hartree per radian for CuCl2. It turns the density towards an
         * angle that only the grid prefers, and that may be far away. In each
         * iteration the density turns by about the torque divided by the
         * small gap within the level, until DIIS, which finds that the error
         * stays the same, extrapolates to larger and larger turns. The energy
         * converges, but the density does not.
         *
         * The class takes the torque out of the Fock matrices: the part that
         * would turn the density as a whole. The density then stays at the
         * angle at which it is, and the rest of it converges like that of any
         * other molecule. All the angles are equivalent, except for the error
         * of the grid.
         *
         * There is nothing to do when the SCF uses the symmetry of the
         * molecule (System::scf_symmetry), which fixes the angle.
         */
        class FreeRotations {
        public:
            /// The Fock matrix, or its two-electron part (the other one has
            /// no torque), and the density matrix of the electrons of a spin,
            /// or of all of them.
            struct Electrons {
                Eigen::MatrixXd& F;
                const Eigen::MatrixXd& P;
            };

            /// The rotations that change neither the nuclei nor the external
            /// charges and electric field of the system, if its SCF does not
            /// use symmetry; needs the overlap matrix.
            explicit FreeRotations(const core::System& system);

            /// The number of the independent rotations: 1 for a linear
            /// molecule, 3 for an atom, 0 for the other systems and with
            /// symmetry.
            std::size_t size() const { return m_G.size(); }

            /// Takes the torque out of the Fock matrices F of the densities
            /// P, which turn together.
            void remove_torque(const std::vector<Electrons>& electrons) const;

        private:
            // the matrix G of each rotation: G P + P G^T is the derivative of
            // a density matrix P with respect to the angle
            std::vector<Eigen::MatrixXd> m_G;
            Eigen::MatrixXd m_S;
        };
    }
}

#endif
