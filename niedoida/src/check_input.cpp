/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include "io_kit/log.hpp"
#include "semi_empirical_kit/eht.hpp"

#include <set>
#include <utility>
#include <vector>

namespace {
    struct ErrorInfo {
        bool fatal;
        std::string message;
    };

    const ErrorInfo* check_fragments(const niedoida::InputData& id,
                                     const niedoida::Config&)
    {
        // their atoms have no isotopes and no coordinates
        static const ErrorInfo wrong = {
            true,
            "the section fragments is not available, give all the atoms in "
            "the section atoms"};

        return id.fragments.empty() ? 0 : &wrong;
    }

    const ErrorInfo* check_atoms(const niedoida::InputData& id,
                                 const niedoida::Config&)
    {
        static const ErrorInfo wrong = {true, "no atoms"};

        return id.atoms.empty() ? &wrong : 0;
    }

    // the electrons of the neutral molecule that the theory treats
    unsigned no_electrons(const niedoida::InputData& id)
    {
        unsigned n = 0;
        for (const auto& atom : id.atoms) {
            const unsigned z = atom.isotope->element->atomic_number;
            n += z;
            if (id.theory.is_extended_hueckel())
                n -= niedoida::semi_empirical::eht_no_core_electrons(z);
        }
        return n;
    }

    const ErrorInfo* check_excessive_charge(const niedoida::InputData& id,
                                            const niedoida::Config&)
    {
        static const ErrorInfo wrong = {true, "wrong charge"};

        return static_cast<int>(no_electrons(id)) > id.charge ? 0 : &wrong;
    }

    const ErrorInfo* check_multiplicity(const niedoida::InputData& id,
                                        const niedoida::Config&)
    {
        static const ErrorInfo wrong = {true, "wrong multiplicity/charge"};

        const unsigned n = no_electrons(id) - id.charge;
        const unsigned u = id.multiplicity - 1;

        if (u > n)
            return &wrong;

        const unsigned p = n - u;

        return p % 2 == 0 ? 0 : &wrong;
    }

    const ErrorInfo* check_rhf(const niedoida::InputData& id,
                               const niedoida::Config&)
    {
        static const ErrorInfo wrong = {true, "can't use rhf for open shell"};

        if (id.scf_params.method != niedoida::InputData::SCFParams::METHOD_RHF)
            return 0;

        return id.multiplicity == 1 ? 0 : &wrong;
    }

    bool needs_tau(const niedoida::InputData& id)
    {
        return !id.theory.is_extended_hueckel() &&
               id.theory.method().functional.needs_tau();
    }

    bool is_range_separated(const niedoida::InputData& id)
    {
        return !id.theory.is_extended_hueckel() &&
               id.theory.method().long_range.exact_exchange != 0;
    }

    bool has_non_local_correlation(const niedoida::InputData& id)
    {
        return !id.theory.is_extended_hueckel() && id.theory.method().vv10;
    }

    const ErrorInfo* check_dispersion(const niedoida::InputData& id,
                                      const niedoida::Config&)
    {
        static const ErrorInfo no_parameters = {
            true,
            "no parameters of the d3 dispersion correction for this theory"};
        static const ErrorInfo optimization = {
            false,
            "the dispersion correction does not enter the forces of the "
            "geometry optimization"};

        if (id.dispersion_correction !=
            niedoida::InputData::DISPERSION_CORRECTION_GRIMME_D3)
            return 0;

        if (id.theory.is_extended_hueckel() || !id.theory.method().d3)
            return &no_parameters;

        if (id.run_type == niedoida::InputData::RUN_TYPE_GEOMETRY_OPTIMIZATION)
            return &optimization;

        return 0;
    }

    const ErrorInfo* check_td(const niedoida::InputData& id,
                              const niedoida::Config&)
    {
        static const ErrorInfo rpa_dress = {
            true,
            "dressing with iterations (max_no_dressing_iterations) needs td "
            "type tda, use dress_method linear"};
        static const ErrorInfo rohf = {
            true,
            "excited states need an rhf or uhf reference, not rohf"};
        static const ErrorInfo uhf_dress = {
            true,
            "dressing (max_no_dressing_iterations or dress_method linear) "
            "needs an rhf reference"};
        static const ErrorInfo dress_double_method = {
            true,
            "dress_double needs dress_method linear"};
        static const ErrorInfo dress_double_size = {
            true,
            "dress_double needs the numbers of two orbitals, "
            "[occupied, virtual], or of four, "
            "[occupied, virtual, occupied, virtual], or a list of these"};
        static const ErrorInfo dress_double_repeated = {
            true,
            "dress_double has the same double excitation twice "
            "(i->a, j->b and i->b, j->a are the same)"};
        static const ErrorInfo dress_subtraction_method = {
            true, "dress_subtraction needs dress_method linear"};
        // excited-state gradients (td_kit/excited_state_gradient) exist
        // for closed-shell states with all orbitals active: CIS and TDHF,
        // and TDA and TDDFT for singlets (the XC terms of triplets need
        // the spin-polarized XC energy gradient)
        static const ErrorInfo td_optimization_dft_triplet = {
            true,
            "excited-state geometry optimization with dft is available "
            "only for singlets (td multiplicity 1 or 3)"};
        static const ErrorInfo td_optimization_uhf = {
            true,
            "excited-state geometry optimization needs an rhf reference"};
        // the XC terms are those of LDA and GGA functionals only
        static const ErrorInfo td_optimization_mgga = {
            true,
            "excited-state geometry optimization is not available with "
            "meta-gga functionals"};
        // their gradient would need the kernel that is left out below
        static const ErrorInfo td_optimization_vv10 = {
            true,
            "excited-state geometry optimization is not available with "
            "functionals with non-local correlation (vv10)"};
        static const ErrorInfo td_optimization_window = {
            true,
            "excited-state geometry optimization needs no_frozen and "
            "no_deleted 0"};
        // the other states of the matrix are not consistent with their
        // own energies
        static const ErrorInfo td_optimization_state = {
            false,
            "state_of_interest has no effect: with max_no_dressing_iterations "
            "the geometry of the dressed state is optimized, chosen with "
            "dress_state"};
        // it takes the orbitals for those of the exact Coulomb matrix
        static const ErrorInfo td_optimization_density_fitting = {
            true,
            "excited-state geometry optimization is not available with "
            "density fitting (aux_basis_set)"};
        // the response of vv10 is a double integral over the grid for each
        // product of vectors, and small; PySCF leaves it out by default too
        static const ErrorInfo td_vv10 = {
            false,
            "the non-local correlation (vv10) enters the excitation energies "
            "only through the orbitals and their energies, its kernel is "
            "left out"};

        const niedoida::InputData::TDParams& td = id.td_params;

        if (td.type == niedoida::InputData::TDParams::TD_NONE)
            return 0;

        const bool linear_dressing =
            td.dress_method == niedoida::InputData::TDParams::LINEAR_DRESSING;
        const bool iterative_dressing =
            !linear_dressing && td.dress_no_iterations > 0;
        const bool dressing = linear_dressing || iterative_dressing;

        if (!td.dress_double.empty()) {
            if (!linear_dressing)
                return &dress_double_method;
            std::set<std::vector<unsigned>> configurations;
            for (std::vector<unsigned> d : td.dress_double) {
                if (d.size() == 2)
                    d.insert(d.end(), {d[0], d[1]});
                if (d.size() != 4)
                    return &dress_double_size;
                if (d[0] > d[2])
                    std::swap(d[0], d[2]);
                if (d[1] > d[3])
                    std::swap(d[1], d[3]);
                if (!configurations.insert(d).second)
                    return &dress_double_repeated;
            }
        }

        if (td.dress_subtraction && !linear_dressing)
            return &dress_subtraction_method;

        if (td.type == niedoida::InputData::TDParams::RPA && iterative_dressing)
            return &rpa_dress;

        // rhf with an open shell is rejected by check_rhf
        if (id.scf_params.method ==
            niedoida::InputData::SCFParams::METHOD_ROHF)
            return &rohf;

        if (id.scf_params.method ==
                niedoida::InputData::SCFParams::METHOD_UHF &&
            dressing)
            return &uhf_dress;

        if (id.run_type ==
            niedoida::InputData::RUN_TYPE_GEOMETRY_OPTIMIZATION) {
            if (id.scf_params.method ==
                niedoida::InputData::SCFParams::METHOD_UHF)
                return &td_optimization_uhf;
            if (!id.theory.is_hf() &&
                !(td.multiplicity & 1))
                return &td_optimization_dft_triplet;
            if (needs_tau(id))
                return &td_optimization_mgga;
            if (has_non_local_correlation(id))
                return &td_optimization_vv10;
            if (!id.aux_basis_set_name.empty())
                return &td_optimization_density_fitting;
            if (td.no_frozen != 0 || td.no_deleted != 0)
                return &td_optimization_window;
            if (iterative_dressing && (td.multiplicity & 1) &&
                td.state_of_interest != 0)
                return &td_optimization_state;
        }

        if (has_non_local_correlation(id))
            return &td_vv10;

        return 0;
    }

    const ErrorInfo* check_geometry_optimization(const niedoida::InputData& id,
                                                 const niedoida::Config&)
    {
        // the analytic gradient assumes an energy stationary with respect
        // to all orbital rotations; niedoida's rohf (the Longuet-Higgins
        // and Pople approximation) diagonalizes the average of the alpha
        // and beta Fock matrices, and its energy is not stationary in the
        // rotations of the singly occupied orbitals
        static const ErrorInfo rohf = {
            true,
            "geometry optimization needs an rhf or uhf reference, not rohf"};
        // the SCF of every step takes its reference orbitals from its own
        // first diagonalization, so the steps can be in different states
        static const ErrorInfo maximum_overlap = {
            true,
            "geometry optimization is not available with occupations "
            "maximum_overlap"};
        // neither the energies of the steps nor the gradient have them
        static const ErrorInfo external_field = {
            true,
            "geometry optimization is not available with external_charges "
            "or external_electric_field"};

        if (id.run_type != niedoida::InputData::RUN_TYPE_GEOMETRY_OPTIMIZATION)
            return 0;

        if (id.scf_params.method == niedoida::InputData::SCFParams::METHOD_ROHF)
            return &rohf;
        if (id.scf_params.occupations ==
            niedoida::InputData::SCFParams::OCCUPATIONS_MAXIMUM_OVERLAP)
            return &maximum_overlap;
        if (!id.ext_chrgs.empty() || !id.external_electric_field.isZero(0))
            return &external_field;

        return 0;
    }

    const ErrorInfo* check_properties(const niedoida::InputData& id,
                                      const niedoida::Config&)
    {
        static const ErrorInfo mgga = {
            true,
            "polarizabilities and atom_atom_10N with meta-gga functionals "
            "are available only in the sos approximation (only_sos)"};
        // the equations have the exchange of 1 / r only
        static const ErrorInfo range_separated = {
            true,
            "polarizabilities and atom_atom_10N with range-separated hybrid "
            "functionals are available only in the sos approximation "
            "(only_sos)"};
        static const ErrorInfo vv10 = {
            true,
            "polarizabilities and atom_atom_10N with non-local correlation "
            "(vv10) are available only in the sos approximation (only_sos)"};
        // its energy is not stationary with respect to the orbitals, see
        // check_geometry_optimization, and the equations are those of a
        // closed shell
        static const ErrorInfo rohf = {
            true,
            "polarizabilities and atom_atom_10N of open shells need a uhf "
            "reference, with rohf they are available only in the sos "
            "approximation (only_sos)"};

        const auto& p = id.properties.electric;

        // these solve the coupled-perturbed equations
        const bool response = p.polarizability || p.atom_atom_10N_mulliken ||
                              p.atom_atom_10N_lowdin;

        if (!response || p.only_sos)
            return 0;
        if (needs_tau(id))
            return &mgga;
        if (is_range_separated(id))
            return &range_separated;
        if (has_non_local_correlation(id))
            return &vv10;
        if (id.scf_params.method ==
                niedoida::InputData::SCFParams::METHOD_ROHF &&
            id.multiplicity != 1)
            return &rohf;

        return 0;
    }

    const ErrorInfo* check_mp2(const niedoida::InputData& id,
                               const niedoida::Config&)
    {
        // it has one set of orbitals for both spins, like an rhf reference,
        // so the unpaired electrons would be counted as pairs
        static const ErrorInfo rohf = {
            true,
            "mp2 and double hybrids of open shells need a uhf reference, "
            "not rohf"};

        // the only implementation is that for a closed shell
        static const ErrorInfo density_fitting = {
            true,
            "mp2 and double hybrids with density fitting "
            "(posthf_aux_basis_set) need a closed-shell rhf reference"};
        // no code makes these calculations
        static const ErrorInfo laplace = {
            true,
            "laplace-transformed mp2 is not available, use another type of "
            "moller_plesset"};

        if (id.theory.is_extended_hueckel())
            return 0;

        const niedoida::InputData::MollerPlessetParams& mp =
            id.moller_plesset_params;

        if (mp.order != 2 && id.theory.method().mp2_correlation == 0)
            return 0;

        const bool uhf = id.scf_params.method ==
                         niedoida::InputData::SCFParams::METHOD_UHF;
        const bool open_rohf =
            id.scf_params.method ==
                niedoida::InputData::SCFParams::METHOD_ROHF &&
            id.multiplicity != 1;

        // there is one implementation with density fitting, and one for uhf;
        // they ignore the type
        if (!id.posthf_aux_basis_set_name.empty())
            return uhf || open_rohf ? &density_fitting : 0;
        if (open_rohf)
            return &rohf;
        if (uhf)
            return 0;

        switch (mp.type) {
        case niedoida::InputData::MollerPlessetParams::LT_MO_MP2:
        case niedoida::InputData::MollerPlessetParams::LT_AO_MP2:
        case niedoida::InputData::MollerPlessetParams::LS_LT_AO_MP2:
        case niedoida::InputData::MollerPlessetParams::LT_CD_DF_MP2:
            return &laplace;
        default:
            return 0;
        }
    }

    const ErrorInfo* check_coupled_cluster(const niedoida::InputData& id,
                                           const niedoida::Config&)
    {
        static const ErrorInfo not_rhf = {
            true, "coupled cluster needs a closed-shell rhf reference"};
        static const ErrorInfo not_hf = {
            true, "coupled cluster needs a hartree-fock reference (theory hf)"};
        static const ErrorInfo density_fitting = {
            true,
            "coupled cluster needs a hartree-fock reference without density "
            "fitting (aux_basis_set)"};
        static const ErrorInfo optimization = {
            true,
            "coupled cluster is available only for single-point "
            "calculations"};

        if (id.coupled_cluster_params.method ==
            niedoida::InputData::CoupledClusterParams::CC_NONE)
            return 0;

        // the equations assume canonical closed-shell hf orbitals
        if (id.scf_params.method !=
                niedoida::InputData::SCFParams::METHOD_RHF ||
            id.multiplicity != 1)
            return &not_rhf;
        if (!id.theory.is_hf())
            return &not_hf;
        if (!id.aux_basis_set_name.empty())
            return &density_fitting;
        if (id.run_type != niedoida::InputData::RUN_TYPE_SINGLE_POINT)
            return &optimization;

        return 0;
    }

    const ErrorInfo* check_basis_set(const niedoida::InputData& id,
                                     const niedoida::Config& cfg)
    {
        static const ErrorInfo wrong = {true, "unknown basis set"};

        // FIXME: the way the check is done is a hack; we need a proper check
        // for existence of the basis set description in niedoida::Config
        if (cfg.basis_set_format(id.basis_set_name) == "")
            return &wrong;

        return 0;
    }

    const ErrorInfo* check_thresholds(const niedoida::InputData& id,
                                      const niedoida::Config&)
    {
        static const ErrorInfo wrong = {true, "inconsistent thresholds"};

        if (id.integration_params.threshold >= id.scf_params.energy_threshold ||
            id.integration_params.threshold >= id.scf_params.density_threshold)
            return &wrong;

        return 0;
    }

    //    const ErrorInfo* check_initial_guess(const niedoida::InputData& id,
    //    const niedoida::Config&)
    //    {
    //        static const ErrorInfo ignoring_igf = {
    //            false,
    //            "ignoring initial guess file"
    //        };
    //
    //        static const ErrorInfo missing_igf = {
    //            true,
    //            "initial guess is to be read from file, but filename is
    //            missing"
    //        };
    //
    //        const niedoida::InputData::SCFParams& p = id.scf_params;
    //
    //        if (p.initial_guess !=
    //        niedoida::InputData::SCFParams::INITIAL_GUESS_FROM_FILE &&
    //            p.initial_guess_fname != "")
    //            return &ignoring_igf;
    //
    //        if (p.initial_guess ==
    //        niedoida::InputData::SCFParams::INITIAL_GUESS_FROM_FILE &&
    //            p.initial_guess_fname == "")
    //            return &missing_igf;
    //
    //        return 0;
    //    }

    const ErrorInfo* (*_checks[])(const niedoida::InputData&,
                                  const niedoida::Config&) = {
        &check_fragments,
        &check_atoms,
        &check_excessive_charge,
        &check_multiplicity,
        &check_rhf,
        &check_dispersion,
        &check_td,
        &check_geometry_optimization,
        &check_properties,
        &check_mp2,
        &check_coupled_cluster,
        &check_basis_set,
        &check_thresholds,
        //&check_initial_guess,
        0};
}

namespace niedoida {
    bool check_input(const niedoida::InputData& id, const niedoida::Config& cfg)
    {
        for (const ErrorInfo* (**check)(const niedoida::InputData&,
                                        const niedoida::Config&) = _checks;
             *check != 0;
             ++check) {
            const ErrorInfo* e = (*check)(id, cfg);
            if (e) {
                io::Log::instance().write(io::Logger::TERSE,
                                          e->fatal ? "error" : "warning",
                                          e->message);
                if (e->fatal)
                    return false;
            }
        }

        return true;
        ;
    }
}
