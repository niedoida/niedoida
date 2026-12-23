/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_ATOMIC_FRAGMENT_HPP
#define NIEDOIDA_CORE_KIT_ATOMIC_FRAGMENT_HPP

#include "core_kit/fragment.hpp"

#include "core_kit/system.hpp"
#include "core_kit/fock_matrix_generator_factory.hpp"

#include "core_kit/efield.hpp"
#include "core_kit/integral_engine_factory.hpp"


namespace niedoida {

    namespace core {

        /**
         * @brief Implementation of fragment consisting of only one atom
         *
         * The electrons of the last subshell are spread evenly over its
         * orbitals, so the atom is spherical.  The constructor throws
         * std::runtime_error if its SCF calculation does not converge.
         */
        class AtomicFragment: public Fragment {
        public:
            AtomicFragment(
                const std::shared_ptr<const System>, 
                const std::size_t,        
                const std::shared_ptr<const OneElectronIntegralEngineFactory>,
                const std::shared_ptr<const TwoElectronIntegralEngineFactory>,
                const std::shared_ptr<const TotalEFieldPotentialFactory>,
                const std::shared_ptr<const TotalEFieldEnergyFactory>,
                const std::shared_ptr<const FockMatrixGeneratorFactory>);

            const Eigen::MatrixXd& fo_coefficients(Spin) const;
            unsigned no_core_states() const;
            unsigned no_deg_states() const;
            unsigned no_deg_electrons() const;
            const Eigen::MatrixXd& average_density_matrix(Spin) const;

            /**
             * @brief number of iterations of the SCF calculation
             */
            unsigned no_iterations() const;

            /**
             * @brief whether the atom is a Hartree-Fock one because that of
             * the given Fock matrix generator did not converge
             */
            bool hartree_fock() const;

            /**
             * @brief the thresholds of the SCF calculation: the largest
             * changes of the energy and of an element of the density matrix
             * of either spin in the last iterations
             */
            static constexpr double energy_threshold = 1e-8;
            static constexpr double density_threshold = 1e-6;

        private:
            unsigned m_no_core_states;
            unsigned m_no_deg_electrons; // no of electrons in degenerated valence shell
            unsigned m_no_deg_states;    // no of degenerated states (not incl. spin deg.)
            unsigned m_no_iterations;
            bool m_hartree_fock;

            Eigen::MatrixXd C;
            Eigen::MatrixXd P_avr[NO_SPINS];
        };

// inline functions

        inline 
        const Eigen::MatrixXd& AtomicFragment::fo_coefficients(Spin) const
        {
            return C;
        }

        inline 
        unsigned AtomicFragment::no_core_states() const 
        {
            return m_no_core_states;
        }

        inline
        unsigned AtomicFragment::no_deg_states() const
        {
            return m_no_deg_states;
        }

        inline
        unsigned AtomicFragment::no_deg_electrons() const
        {
            return m_no_deg_electrons;
        }

        inline unsigned AtomicFragment::no_iterations() const
        {
            return m_no_iterations;
        }

        inline bool AtomicFragment::hartree_fock() const
        {
            return m_hartree_fock;
        }

        inline 
        const Eigen::MatrixXd& AtomicFragment::average_density_matrix(Spin s) const
        {
            return P_avr[s];
        }

    }
}


#endif
