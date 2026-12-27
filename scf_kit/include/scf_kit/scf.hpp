/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_SCF_HPP
#define NIEDOIDA_SCF_KIT_SCF_HPP

#include <cstddef>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/spin.hpp"

namespace niedoida {
    namespace scf {
        /**
         * @ingroup scf_kit
         *
         * @brief Basis class for SCF algorithms.
         *
         * The class defines common interface for all SCF algorithms.
         *
         */
        class PSCF {
        public:
            virtual ~PSCF() = default;

            /**
             * @brief Tells whether the method is restricted, or unrestricted.
             *
             * @return true if the method is restricted, false otherwise.
             */
            virtual bool is_restricted() const = 0;

            /**
             * @brief Sets the initial density matrix
             *
             */
            virtual void set_initial_density_matrix( 
                const Eigen::MatrixXd&,
                const Eigen::MatrixXd&) = 0;

            /**
             * @brief Performs next SCF iteration.
             *
             * @return true if converged, false otherwise.
             */
            virtual bool next_iteration() = 0;

            /**
             * @brief Checks if SCF is converged.
             *
             * @return true if converged, false otherwise.
             */
            virtual bool is_converged() const = 0;

            /**
             * @brief Molecular orbital energies for given spin.
             *
             */
            virtual const Eigen::VectorXd& mo_energies(core::Spin) const = 0;

            /**
             * @brief Density matrix for given spin.
             *
             */
            virtual const Eigen::MatrixXd& density_matrix(core::Spin) const = 0;

            /**
             * @brief Electronic energy of the system
             *
             */
            virtual double electronic_energy() const = 0;

            /**
             * @brief Energy of external field
             *
             */
            virtual double efield_energy() const = 0;

            /**
             * @brief Total energy of the system
             *
             */
            virtual double energy() const = 0;

            /**
             * @brief Fock matrix for given spin
             *
             */
            virtual const Eigen::MatrixXd& fock_matrix(core::Spin) const = 0;
        };

        class SCF: public PSCF {
        public:
            /**
             * @brief Keeps the orbitals occupied in the initial density
             * matrix occupied, also where the aufbau rule would not.
             *
             * For an SCF that starts from the density of another one that
             * ended so (occupations_held). It has no effect if the SCF was
             * made not to hold occupations.
             */
            virtual void hold_occupations() = 0;

            /**
             * @brief Whether the SCF has stopped following the aufbau rule,
             * see OccupationHold.
             */
            virtual bool occupations_held() const = 0;

            /**
             * @brief Frees the memory needed only for further iterations.
             *
             * The results stay. For an SCF that is kept after it has
             * converged; another iteration is possible, but slower.
             */
            virtual void release_caches() = 0;

            /**
             * @brief Molecular orbital coefficients for given spin.
             *
             */
            virtual const Eigen::MatrixXd& mo_coefficients(core::Spin) const = 0;

            /**
             * @brief Molecular orbital occupation numbers for a given spin
             *
             */
            virtual const Eigen::VectorXd& mo_occupations(core::Spin) const = 0;

            /**
             * @brief The irrep of each molecular orbital of a given spin
             *
             * An index of an irrep of H, the abelian subgroup the SCF uses
             * (core::SymmetryData::character and irrep_label of the
             * system's scf_symmetry). Each orbital of mo_coefficients
             * belongs to one irrep, those of a degenerate level too: the
             * Fock matrix is diagonalized in the blocks of H. All 0 when
             * the SCF uses no symmetry; empty before the first iteration.
             */
            virtual const std::vector<std::size_t>& mo_irreps(core::Spin) const = 0;
        };
    }
}

#endif
