/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

namespace {
    using namespace niedoida;

    // adds the shells of old_basis_set to new_basis_set, on the atoms of
    // new_system
    void copy_shells(const core::BasisSet& old_basis_set,
                     core::BasisSet& new_basis_set,
                     core::System& new_system)
    {
        for (std::size_t a = 0; a < new_system.atoms.size(); ++a) {
            core::AtomicBasisSet& new_abs =
                new_basis_set.add_atomic_basis_set(*new_system.atoms[a]);

            for (const core::Shell* old_shell :
                 old_basis_set.atomic_basis_sets()[a]->valence_shells())
                new_abs.add_valence_shell().fill(
                    old_shell->l(),
                    old_shell->primitive_exps(),
                    old_shell->contraction_coeffs());
        }
    }

    std::unique_ptr<core::BasisSet>
    copy(const std::unique_ptr<core::BasisSet>& old_basis_set,
         core::System& new_system)
    {
        if (!old_basis_set)
            return nullptr;

        auto new_basis_set = std::make_unique<core::BasisSet>();
        copy_shells(*old_basis_set, *new_basis_set, new_system);
        return new_basis_set;
    }
}

namespace niedoida {
    std::shared_ptr<core::System> deep_copy(const core::System& old_system)
    {
        std::shared_ptr<core::System> new_system(new core::System);

        const std::size_t no_atoms = old_system.atoms.size();

        for (std::size_t a = 0; a < no_atoms; ++a) {
            const core::Atom& old_atom = *old_system.atoms[a];
            new_system->atoms.push_back(new core::Atom(
                *old_atom.isotope, old_atom.coords, old_atom.label));
        }

        copy_shells(old_system.basis_set, new_system->basis_set, *new_system);
        new_system->aux_basis_set =
            copy(old_system.aux_basis_set, *new_system);
        new_system->posthf_aux_basis_set =
            copy(old_system.posthf_aux_basis_set, *new_system);
        new_system->poisson_basis_set =
            copy(old_system.poisson_basis_set, *new_system);

        // update_coords() keeps the input frame of use_input_coords, and a
        // symmetry lowered with symmetry_group
        if (old_system.symmetry_info)
            new_system->symmetry_info = old_system.symmetry_info->clone();

        new_system->promolecule = old_system.promolecule;
        new_system->multiplicity = old_system.multiplicity;
        new_system->charge = old_system.charge;
        new_system->no_core_electrons = old_system.no_core_electrons;

        return new_system;
    }
}
