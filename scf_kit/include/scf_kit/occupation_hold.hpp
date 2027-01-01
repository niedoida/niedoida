/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_OCCUPATION_HOLD_HPP
#define NIEDOIDA_SCF_KIT_OCCUPATION_HOLD_HPP

#include <cstddef>
#include <vector>

#include <Eigen/Dense>

namespace niedoida {
    namespace scf {
        /**
         * @ingroup scf_kit
         *
         * @brief Ends an SCF in which the aufbau rule swaps orbitals for
         * ever.
         *
         * With a functional the energy of an orbital rises when it is
         * filled, the more so the less exact exchange there is. When the
         * electrons fill only one of two orbitals of nearly equal energy,
         * such as the pi_g* orbitals of CuCl2 (3d^9), the empty one may
         * then be the lower of the two whichever is filled. No density is
         * then reproduced by the aufbau rule: each iteration fills the
         * other orbital, and the SCF goes on until it runs out of
         * iterations.
         *
         * The class counts the iterations in which the aufbau rule swaps
         * orbitals: it leaves empty an orbital that overlaps with the
         * previous density more than one it fills. After max_no_swaps of
         * them the occupied orbitals are held until the end of the SCF, by a
         * level shift that raises the empty ones. The energies of the
         * orbitals are given without this shift, the occupied ones first,
         * so they are not in ascending order when an empty orbital has a
         * lower energy than an occupied one.
         *
         * The convergence accelerator has to combine the Fock matrices with
         * the shifts of their own densities. If the shift of the last density
         * were added to the extrapolated matrix F instead, it would hold the
         * mixing of an occupied and an empty orbital at that of the last
         * density, x. With the mixing y that F alone would give, and the
         * energy of the empty orbital relative to the occupied one, d, the
         * next density would have x + (y - x) d / (d + shift). For a negative
         * d this is a step away from y.
         */
        class OccupationHold {
        public:
            /// The orbitals occupied by the electrons of a spin.
            struct Occupied {
                const Eigen::MatrixXd& P; ///< the previous density matrix
                std::size_t n;            ///< the number of the electrons
            };

            explicit OccupationHold(bool enabled) : m_enabled(enabled) {}

            /// Holds the occupied orbitals from now on, if enabled: for an
            /// SCF that starts from the density of one that did it.
            void hold();

            /// Whether the occupied orbitals are held.
            bool held() const { return m_shift != 0; }

            /**
             * @brief The level shift to add to the Fock matrix: it raises
             * the empty orbitals if the occupied ones are held, and is 0
             * otherwise. It commutes with the density, so it does not change
             * the error that DIIS minimizes.
             *
             * @param S      overlap matrix
             * @param spaces the occupied orbitals, each space within the
             *               one before it: that of a spin for UHF, those of
             *               alpha and beta for ROHF
             */
            Eigen::MatrixXd shift(const Eigen::MatrixXd& S,
                                  const std::vector<Occupied>& spaces) const;

            /**
             * @brief Takes the shift out of the orbital energies after the
             * diagonalization, and decides whether to hold the occupied
             * orbitals from the next one on.
             *
             * @param S        overlap matrix
             * @param spaces   the occupied orbitals, as in shift()
             * @param C        the new orbitals, those to be occupied first
             * @param epsilons their energies
             *
             * @return whether it has just been decided to hold them; the
             * convergence accelerator should then forget the previous
             * iterations, in which other orbitals were occupied
             */
            bool next(const Eigen::MatrixXd& S,
                      const std::vector<Occupied>& spaces,
                      const Eigen::MatrixXd& C,
                      Eigen::VectorXd& epsilons);

        private:
            // the SCFs that converge swap orbitals in up to 11 iterations (NiO
            // with PBE/3-21G), the others go on until they are stopped
            static constexpr unsigned max_no_swaps = 12;
            // hartree; doubled each time orbitals are swapped in spite of it
            static constexpr double first_shift = 0.03;

            bool m_enabled;
            // the first diagonalization starts from a guess of the density
            bool m_first = true;
            double m_shift = 0;
            unsigned m_no_swaps = 0;
        };
    }
}

#endif
