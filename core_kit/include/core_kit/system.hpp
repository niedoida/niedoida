/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_SYSTEM_HPP
#define NIEDOIDA_CORE_KIT_SYSTEM_HPP

#include <vector>


#include "core_kit/atom.hpp"
#include "core_kit/charge.hpp"
#include "core_kit/basis_set.hpp"
#include "core_kit/spin.hpp"
#include "core_kit/promolecule.hpp"
#include "symmetry_kit/symmetry_info.hpp"

namespace niedoida {

    namespace core {

        class SymmetryData;

/**
 * @ingroup core_kit
 * 
 * @brief Represents a system.
 *
 * The class represents a quantum-chemical system, like a molecule,
 * or a group of molecules. Provides access to all the atoms, and
 * to the basis set.
 *
 * @todo Find a better (safer) interface.
 * 
 */
        
        class IntegralCache;
        class ACDIntegralCache;

        class System {
        public:
            System(const System&) = delete;
            System& operator=(const System&) = delete;
            System();
            ~System();

            std::vector<Atom*> atoms;
            std::vector<Charge*> ext_chrgs;
            int charge;
            unsigned multiplicity;
            Eigen::VectorXd uniform_electric_field;
            BasisSet basis_set;

            /**
             * The electrons that the calculation leaves out, with the
             * functions of their shells: those of the cores in the extended
             * Hueckel method, 0 in the other ones.
             */
            unsigned no_core_electrons;
    
            std::unique_ptr<BasisSet> aux_basis_set;
            std::unique_ptr<BasisSet> posthf_aux_basis_set;
            std::unique_ptr<BasisSet> poisson_basis_set;
            std::unique_ptr<Eigen::MatrixXd> external_potential_matrix;
            std::unique_ptr<double> efield_energy;

            Eigen::VectorXd translation_to_input_frame;
            Eigen::MatrixXd rotation_to_input_frame;

	    std::unique_ptr<const symmetry::AbstractSymmetryInfo> symmetry_info;

            /**
             * The symmetry the SCF uses (see SymmetryData), or nullptr
             * when it uses none. It belongs to the geometry and the basis
             * set and is rebuilt with the_basis.
             */
            std::shared_ptr<const SymmetryData> scf_symmetry;

            /**
             * @brief Returns number of electrons of given spin in the system.
             *
             * Unpaired electrons are assigned alpha spin.
             * 
             */
            unsigned no_electrons(Spin) const;

            /**
             * @brief Returns number of electrons in the system, without
             * no_core_electrons.
             *
             */
            unsigned no_electrons() const;

            /**
             * @brief Returns vector of occupation numbers for given spin
             *
             * Throws std::runtime_error if there are more electrons than
             * basis functions.
             *
             */
            Eigen::VectorXd occupations(Spin) const;

            std::shared_ptr<const Promolecule> promolecule;

            // An atom of a promolecule, whose electrons are spread evenly
            // over its degenerate orbitals (AtomicFragment), so that the
            // density is spherical.  That of an atom which is itself the
            // subject of a calculation need not be.
            bool atomic_fragment = false;

            // The integrals of 1 / r, those of the exact exchange of a
            // range-separated hybrid and those of density fitting. They are
            // valid for these coordinates of the atoms.
            mutable std::shared_ptr<IntegralCache> integral_cache;
            mutable std::shared_ptr<IntegralCache> exchange_integral_cache;
            mutable std::shared_ptr<ACDIntegralCache> acd_integral_cache;
        };

    }
}

#endif
