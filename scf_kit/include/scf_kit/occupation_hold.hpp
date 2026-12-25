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
             * @brief Raises the empty orbitals before a diagonalization,
             * if the occupied ones are held.
             *
             * @param F      Fock matrix
             * @param S      overlap matrix
             * @param spaces the occupied orbitals, each space within the
             *               one before it: that of a spin for UHF, those of
             *               alpha and beta for ROHF
             */
            void shift(Eigen::MatrixXd& F,
                       const Eigen::MatrixXd& S,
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
            // hartree; doubled each time orbitals are swapped in spite of it.
            // A larger one makes the density lag behind the extrapolated Fock
            // matrix: with 0.1 the SCFs take up to 5 iterations more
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
