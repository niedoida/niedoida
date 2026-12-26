/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */


#include "niedoida/niedoida.hpp"

#include "misc_kit/phys_consts.hpp"

#include "compat_kit/g94_basis_set_builder.hpp"
#include "compat_kit/molcas_basis_set_builder.hpp"

#include "semi_empirical_kit/eht.hpp"

#include <fstream>

namespace {
    std::unique_ptr<niedoida::core::BasisSetBuilder>
    create_bs_builder(std::string format, std::istream& is)
    {
        std::unique_ptr<niedoida::core::BasisSetBuilder> basis_set_builder;

        if (format == "g94")
            basis_set_builder.reset(
                new niedoida::compat::G94BasisSetBuilder(is));
        else if (format == "molcas")
            basis_set_builder.reset(
                new niedoida::compat::MolcasBasisSetBuilder(is));
        else {
            throw std::runtime_error(
                std::string("unsupported basis set format: ") + format);
        }

        return basis_set_builder;
    }
}

namespace niedoida {
    std::shared_ptr<core::System> create_system(const Config& config,
                                                const InputData& input_data)
    {
        std::shared_ptr<core::System> system(new core::System);

        // Everything is converted to bohr on input, so that symmetry is
        // detected, and the transformation to the standard frame stored, in
        // atomic units.
        const double to_bohr = (input_data.units.length_unit ==
                                InputData::Units::LENGTH_UNIT_ANGSTROM)
                                   ? misc::angstrom_to_bohr
                                   : 1.0;

        // deal with atoms
        for (unsigned i = 0; i < input_data.atoms.size(); ++i)
            system->atoms.push_back(
                new core::Atom(*input_data.atoms[i].isotope,
                               to_bohr * input_data.atoms[i].coords,
                               input_data.atoms[i].label));

        // a symmetry lower than that of the molecule
        const symmetry::SymmetryGroup* requested =
            input_data.symmetry_group.empty()
                ? nullptr
                : &symmetry::SymmetryGroups::instance().find(
                      input_data.symmetry_group);

        if (!input_data.use_input_coords) {
            // tol_dist is given in the input's length unit
            update_symmetry_info(
                *system,
                symmetry::SymmetryTolerances::uniform(input_data.tol_dist)
                    .scaled(to_bohr),
                requested);
        } else {
            if (requested && requested->name() != "C1")
                throw std::runtime_error(
                    "symmetry_group: " + requested->name() +
                    " cannot be used with use_input_coords: true, which "
                    "keeps the molecule in C1");
            set_input_frame_symmetry_info(*system);
        }

        // deal with external_charges
        {
            const Eigen::MatrixXd R = system->symmetry_info->rotation_to_std_frame();
            const Eigen::VectorXd t = system->symmetry_info->translation_to_std_frame();
            for (unsigned i = 0; i < input_data.ext_chrgs.size(); ++i) {
                const Eigen::Vector3d inp_coords =
                    to_bohr * input_data.ext_chrgs[i].coords;
                const double charge_value =
                    input_data.ext_chrgs[i].charge_value;
                system->ext_chrgs.push_back(
                    new core::Charge(R * (inp_coords - t), charge_value));
            }
        }

        // deal with fragments
        for (unsigned i = 0; i < input_data.fragments.size(); ++i)
            for (unsigned j = 0; j < input_data.fragments[i].atoms.size(); ++j)
                system->atoms.push_back(
                    new core::Atom(*input_data.fragments[i].atoms[j].isotope,
                                   to_bohr * input_data.fragments[i].atoms[j].coords,
                                   input_data.fragments[i].atoms[j].label));

        const std::size_t n = system->atoms.size();

        Eigen::MatrixXd coords = Eigen::MatrixXd::Zero(n, 3);
        Eigen::VectorXd weights = Eigen::VectorXd::Zero(n);

        for (unsigned i = 0; i < n; ++i) {
            coords.row(i) = system->atoms[i]->coords.transpose();
            weights(i) = system->atoms[i]->isotope->element->atomic_number;
        }

        std::ifstream bs_is;

        // build basis set(s)
        bs_is.open(config.basis_set_path(input_data.basis_set_name).c_str());
        if (!bs_is)
            throw std::runtime_error(
                std::string("can't open basis set file: ") +
                config.basis_set_path(input_data.basis_set_name).string());

        std::unique_ptr<core::BasisSetBuilder> basis_set_builder =
            create_bs_builder(
                config.basis_set_format(input_data.basis_set_name), bs_is);

        for (unsigned a = 0; a < system->atoms.size(); ++a) {
            core::AtomicBasisSet& abs =
                system->basis_set.add_atomic_basis_set(*system->atoms[a]);

            basis_set_builder->build_atomic_basis_set(abs);
        }

        bs_is.close();

        if (!input_data.aux_basis_set_name.empty()) {
            bs_is.open(
                config.basis_set_path(input_data.aux_basis_set_name).c_str());
            if (!bs_is)
                throw std::runtime_error(
                    std::string("can't open auxilliary basis set file: ") +
                    config.basis_set_path(input_data.aux_basis_set_name)
                        .string());

            basis_set_builder = create_bs_builder(
                config.basis_set_format(input_data.aux_basis_set_name), bs_is);

            system->aux_basis_set.reset(new core::BasisSet);

            for (unsigned a = 0; a < system->atoms.size(); ++a) {
                core::AtomicBasisSet& abs =
                    system->aux_basis_set->add_atomic_basis_set(
                        *system->atoms[a]);

                basis_set_builder->build_atomic_basis_set(abs);
            }
            bs_is.close();
        }

        if (!input_data.posthf_aux_basis_set_name.empty()) {
            bs_is.open(
                config.basis_set_path(input_data.posthf_aux_basis_set_name)
                    .c_str());
            if (!bs_is)
                throw std::runtime_error(
                    std::string(
                        "can't open post-hf auxilliary basis set file: ") +
                    config.basis_set_path(input_data.posthf_aux_basis_set_name)
                        .string());

            basis_set_builder = create_bs_builder(
                config.basis_set_format(input_data.posthf_aux_basis_set_name),
                bs_is);

            system->posthf_aux_basis_set.reset(new core::BasisSet);

            for (unsigned a = 0; a < system->atoms.size(); ++a) {
                core::AtomicBasisSet& abs =
                    system->posthf_aux_basis_set->add_atomic_basis_set(
                        *system->atoms[a]);

                basis_set_builder->build_atomic_basis_set(abs);
            }
            bs_is.close();
        }

        if (!input_data.poisson_basis_set_name.empty()) {
            bs_is.open(config.basis_set_path(input_data.poisson_basis_set_name)
                           .c_str());
            if (!bs_is)
                throw std::runtime_error(
                    std::string("can't open poisson basis set file: ") +
                    config.basis_set_path(input_data.poisson_basis_set_name)
                        .string());

            basis_set_builder = create_bs_builder(
                config.basis_set_format(input_data.poisson_basis_set_name),
                bs_is);

            system->poisson_basis_set.reset(new core::BasisSet);

            for (unsigned a = 0; a < system->atoms.size(); ++a) {
                core::AtomicBasisSet& abs =
                    system->poisson_basis_set->add_atomic_basis_set(
                        *system->atoms[a]);

                basis_set_builder->build_atomic_basis_set(abs);
            }
            bs_is.close();
        }

        // and set up global info
        system->charge = input_data.charge;
        system->multiplicity = input_data.multiplicity;
        if (input_data.theory.is_extended_hueckel())
            for (const core::Atom* atom : system->atoms)
                system->no_core_electrons +=
                    semi_empirical::eht_no_core_electrons(
                        atom->isotope->element->atomic_number);
        // the field is given in the input frame, like the external charges
        system->uniform_electric_field =
            system->symmetry_info->rotation_to_std_frame() *
            input_data.external_electric_field;

        return system;
    }
}
