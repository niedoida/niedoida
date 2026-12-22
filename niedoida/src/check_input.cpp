/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include "io_kit/log.hpp"

namespace {
    struct ErrorInfo {
        bool fatal;
        std::string message;
    };

    const ErrorInfo* check_atoms(const niedoida::InputData& id,
                                 const niedoida::Config&)
    {
        static const ErrorInfo wrong = {true, "no atoms"};

        return id.atoms.empty() ? &wrong : 0;
    }

    const ErrorInfo* check_excessive_charge(const niedoida::InputData& id,
                                            const niedoida::Config&)
    {
        static const ErrorInfo wrong = {true, "wrong charge"};

        unsigned n = 0;
        for (unsigned i = 0; i < id.atoms.size(); ++i)
            n += id.atoms[i].isotope->element->atomic_number;

        return static_cast<int>(n) > id.charge ? 0 : &wrong;
    }

    const ErrorInfo* check_multiplicity(const niedoida::InputData& id,
                                        const niedoida::Config&)
    {
        static const ErrorInfo wrong = {true, "wrong multiplicity/charge"};

        unsigned n = -id.charge;
        for (unsigned i = 0; i < id.atoms.size(); ++i)
            n += id.atoms[i].isotope->element->atomic_number;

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

    const ErrorInfo* check_td(const niedoida::InputData& id,
                              const niedoida::Config&)
    {
        static const ErrorInfo rpa_dress = {
            true,
            "dressing (max_no_dressing_iterations) needs td type tda"};
        static const ErrorInfo rohf = {
            true,
            "excited states need an rhf or uhf reference, not rohf"};
        static const ErrorInfo uhf_dress = {
            true,
            "dressing (max_no_dressing_iterations) needs an rhf reference"};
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
        static const ErrorInfo td_optimization_window = {
            true,
            "excited-state geometry optimization needs no_frozen and "
            "no_deleted 0"};
        static const ErrorInfo td_optimization_dress = {
            true,
            "excited-state geometry optimization is not available with "
            "dressing"};

        const niedoida::InputData::TDParams& td = id.td_params;

        if (td.type == niedoida::InputData::TDParams::TD_NONE)
            return 0;

        if (td.type == niedoida::InputData::TDParams::RPA &&
            td.dress_no_iterations > 0)
            return &rpa_dress;

        // rhf with an open shell is rejected by check_rhf
        if (id.scf_params.method ==
            niedoida::InputData::SCFParams::METHOD_ROHF)
            return &rohf;

        if (id.scf_params.method ==
                niedoida::InputData::SCFParams::METHOD_UHF &&
            td.dress_no_iterations > 0)
            return &uhf_dress;

        if (id.run_type ==
            niedoida::InputData::RUN_TYPE_GEOMETRY_OPTIMIZATION) {
            if (id.scf_params.method ==
                niedoida::InputData::SCFParams::METHOD_UHF)
                return &td_optimization_uhf;
            if (id.theory != niedoida::InputData::THEORY_HF &&
                !(td.multiplicity & 1))
                return &td_optimization_dft_triplet;
            if (td.no_frozen != 0 || td.no_deleted != 0)
                return &td_optimization_window;
            if (td.dress_no_iterations > 0)
                return &td_optimization_dress;
        }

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

        if (id.run_type != niedoida::InputData::RUN_TYPE_GEOMETRY_OPTIMIZATION)
            return 0;

        if (id.scf_params.method == niedoida::InputData::SCFParams::METHOD_ROHF)
            return &rohf;

        return 0;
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
        if (id.theory != niedoida::InputData::THEORY_HF)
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
        &check_atoms,
        &check_excessive_charge,
        &check_multiplicity,
        &check_rhf,
        &check_td,
        &check_geometry_optimization,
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
