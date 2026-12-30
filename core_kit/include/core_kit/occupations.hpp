/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_OCCUPATIONS_HPP
#define NIEDOIDA_CORE_KIT_OCCUPATIONS_HPP

#include "system.hpp"
#include "spin.hpp"
#include <optional>


namespace niedoida {

    namespace core {

/**
 * @brief Throws std::runtime_error if the electrons of a spin do not fit in
 * the orbitals
 */
        void check_electrons_fit(unsigned /*no_electrons*/,
                                 Spin,
                                 std::size_t /*no_orbitals*/);

/**
 * @brief Abstract based class for occupation numbers generator
 */
        class Occupations {
        public:
            virtual ~Occupations() {}
            /**
             * @brief Function returning a vector of occupation numbers (possibly fractional)
             */
            virtual const Eigen::VectorXd& occupation_numbers(
                const Eigen::VectorXd& /*epsilons*/,
                const Eigen::MatrixXd& /*coeffs*/,
                Spin /*s*/) = 0;

            /**
             * @brief Whether the occupation numbers follow the orbital
             * energies, which must ascend then
             *
             * Otherwise they depend on the coefficients or on the order of
             * the orbitals only. An SCF with a level shift has to pass the
             * energies without the shift if this is true.
             */
            virtual bool follow_energies() const { return false; }
        };

/**
 * @brief Occupation numbers based on Aufbau Prinzip 
 *
 * Only the lowest energy levels are occupied (integer occupation
 * numbers).  Quasi-degenerated HOMO orbitals may be handled in a
 * special way (optional parameter `tresh'), thus obtaining fractional
 * occupation numbers.
 */
        class AufbauOccupations: public Occupations {
        public:
            AufbauOccupations(unsigned /*no_orbitals*/,
                              unsigned /*no_electrons*/,
                              unsigned /*multiplicity*/,
                              std::optional<double> /*tresh*/);

            const Eigen::VectorXd& occupation_numbers(
                const Eigen::VectorXd& /*epsilons*/,
                const Eigen::MatrixXd& /*coeffs*/,
                Spin /*s*/);

            bool follow_energies() const { return m_tresh.has_value(); }

        protected:
            std::optional<double> m_tresh;
            Eigen::VectorXd m_occ[NO_SPINS];
            unsigned m_n[NO_SPINS]; 
        };

/**
 * @brief Fractional occupation numbers based on Fermi-Dirac distribution
 */
        class FermiOccupations: public Occupations {
        public:
            FermiOccupations(unsigned /*no_orbitals*/,
                             unsigned /*no_electrons*/,
                             unsigned /*multiplicity*/,
                             double /*smear*/);

            const Eigen::VectorXd& occupation_numbers(
                const Eigen::VectorXd& /*epsilons*/,
                const Eigen::MatrixXd& /*coeffs*/,
                Spin /*s*/);

            bool follow_energies() const { return true; }

        private:
            double m_beta;
            Eigen::VectorXd m_occ[NO_SPINS];
            unsigned m_n[NO_SPINS]; 
        };

/**
 * @brief Average occupation numbers
 *
 * Useful e.g., for easy generation of spherically-symmetric atoms.
 */
        class AverageOccupations: public Occupations {
        public:
            AverageOccupations(unsigned /*no_basis_functions*/, 
                               unsigned /*no_electrons*/,
                               unsigned /*no_deg_states*/,
                               unsigned /*no_deg_electrons*/);

            const Eigen::VectorXd& occupation_numbers(
                const Eigen::VectorXd& /*epsilons*/,
                const Eigen::MatrixXd& /*coeffs*/,
                Spin s) { return m_occupations[s]; }

        private:
            Eigen::VectorXd m_occupations[NO_SPINS];
        };

/**
 * @brief Occupation numbers based on similarity to reference orbitals
 *
 * This employs maximum overlap method (MOM) described in details in,
 * e.g., [Besley, Gilbert, Gill (2009): J. Chem. Phys. 130, 124308].
 *
 * The reference orbitals of a spin are the lowest ones of the first call
 * for this spin, i.e. of the first diagonalization in the SCF: the occupied
 * orbitals of the initial guess.  They stay the same in the later calls,
 * so an object serves one SCF only.
 */
        class MaximumOverlapOccupations: public AufbauOccupations {
        public:
            MaximumOverlapOccupations(
                unsigned /*no_orbitals*/,
                unsigned /*no_electrons*/,
                unsigned /*multiplicity*/,
                const Eigen::MatrixXd& /*overlap_matrix*/);

            const Eigen::VectorXd& occupation_numbers(
                const Eigen::VectorXd& /*epsilons*/,
                const Eigen::MatrixXd& /*coeffs*/,
                Spin /*s*/);

        private:
            Eigen::MatrixXd m_S;
            // the reference orbitals, not set before the first call
            std::optional<Eigen::MatrixXd> m_C0[NO_SPINS];
        };
    }
}

#endif
