/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/ao_symmetry.hpp"
#include "core_kit/gradient_symmetry.hpp"
#include "core_kit/integral_cache.hpp"
#include "gto_kit/default_integral_engines.hpp"
#include "io_kit/log.hpp"
#include "niedoida/niedoida.hpp"
#include "scf_kit/scf_utils.hpp"
#include "td_kit/excited_state_gradient.hpp"
#include "misc_kit/linear_algebra.hpp"

#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace la = niedoida::la;

namespace niedoida {

    double evaluate_gradient(const Eigen::VectorXd& coords,
                             Eigen::VectorXd& gradient,
                             GeometryOptimizationContext& context)
    {
        GeometryOptimizationContext* ctx = &context;

        io::Log::Section section("energy gradient");

        // copy system
        std::shared_ptr<const core::System> old_system = ctx->system;
        std::shared_ptr<core::System> new_system = deep_copy(*old_system);

        // The grid factory keeps the systems of the last few geometries. Their
        // integrals are not needed again; they are freed last, after all that
        // uses them below.
        const struct IntegralCacheRelease {
            const core::System& system;

            ~IntegralCacheRelease()
            {
                system.integral_cache.reset();
                system.exchange_integral_cache.reset();
                system.acd_integral_cache.reset();
            }
        } integral_cache_release{*new_system};

        const std::size_t no_atoms = old_system->atoms.size();

        // change coords
        ctx->symmetry.next(*old_system, coords);
        update_coords(*new_system, coords, ctx->symmetry.tolerance);

        // update
        std::shared_ptr<core::TotalEFieldPotentialFactory> ef_potential_factory(
            new core::TotalEFieldPotentialFactory);
        std::shared_ptr<core::TotalEFieldEnergyFactory> ef_energy_factory(
            new core::TotalEFieldEnergyFactory);

        ef_potential_factory->contributions.push_back(
            std::shared_ptr<core::EFieldPotentialFactory>(
                new gto::DefaultNucPotentialFactory));
        ef_potential_factory->contributions.push_back(
            std::shared_ptr<core::EFieldPotentialFactory>(
                new gto::DefaultUEFPotentialFactory));

        ef_energy_factory->contributions.push_back(
            std::shared_ptr<core::EFieldEnergyFactory>(
                new core::Nuc2EnergyFactory));
        ef_energy_factory->contributions.push_back(
            std::shared_ptr<core::EFieldEnergyFactory>(
                new core::UEF2EnergyFactory));
        ef_energy_factory->contributions.push_back(
            std::shared_ptr<core::EFieldEnergyFactory>(
                new core::NucUEFEnergyFactory));

        std::unique_ptr<core::OneElectronIntegralEngine> one_e_ie =
            ctx->one_e_ie_factory->make(new_system);

        std::unique_ptr<core::EFieldPotential> ef_potential =
            ef_potential_factory->make(new_system);
        std::unique_ptr<core::EFieldEnergy> ef_energy =
            ef_energy_factory->make(new_system);

        new_system->external_potential_matrix.reset(
            new Eigen::MatrixXd(ef_potential->potential_matrix()));
        new_system->efield_energy.reset(new double(ef_energy->energy()));
        new_system->basis_set.overlap_matrix.reset(
            new Eigen::MatrixXd(one_e_ie->overlap_matrix()));
        new_system->basis_set.kinetic_matrix.reset(
            new Eigen::MatrixXd(one_e_ie->kinetic_matrix()));

        // no basis functions dropped, as always here
        prepare_scf_basis(*new_system, 0, ctx->scf_params.symmetry_level);

        new_system->basis_set.schwartz_estimator.reset(
            new core::SchwartzEstimator(
                *new_system, *ctx->two_e_ie_factory->make(new_system)));

        // The density and the excited state of the last geometry, turned to
        // the frame of this one. The standard frame turns by a large angle
        // when the axes change their roles, e.g. when a molecule in Td is
        // distorted along x, which makes that the main axis, z, of D2d; a
        // state with a degenerate level partly filled would then go on with
        // the hole along another axis.
        {
            const Eigen::Matrix3d frame =
                new_system->symmetry_info->rotation_to_std_frame();
            const Eigen::MatrixXd D =
                core::ao_rotation(*new_system, frame * ctx->P_frame.transpose());
            for (core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA})
                ctx->P[s] = D * ctx->P[s] * D.transpose();
            if (ctx->excited_state)
                ctx->excited_state->rotate(D);
            ctx->P_frame = frame;
        }

        // eval energy, logging the SCF as a single point does

        std::unique_ptr<scf::SCF> scf0 = ctx->scf_factory->make(new_system);
        scf0->set_initial_density_matrix(ctx->P[core::SPIN_ALPHA],
                                         ctx->P[core::SPIN_BETA]);
        if (ctx->occupations_held)
            scf0->hold_occupations();

        {
            io::Log::Section scf_section("scf");

            write_scf_targets(
                ctx->scf_params, ctx->energy_unit, io::Logger::NORMAL);

            do_scf(*scf0,
                   ctx->energy_unit,
                   ctx->scf_params.max_no_iterations,
                   nullptr,
                   io::Logger::NORMAL);

            io::Log::instance().write(
                io::Logger::NORMAL, "scf converged", scf0->is_converged());
        }

        if (!scf0->is_converged())
            throw std::runtime_error(
                "SCF did not converge in " +
                std::to_string(ctx->scf_params.max_no_iterations) +
                " iterations during the geometry optimization");

        const double Enn = scf::nuclear_repulsion(new_system->atoms);

        ctx->P[core::SPIN_ALPHA] = scf0->density_matrix(core::SPIN_ALPHA);
        ctx->P[core::SPIN_BETA] = scf0->density_matrix(core::SPIN_BETA);
        ctx->occupations_held = scf0->occupations_held();

        double energy = scf0->electronic_energy() + Enn;

        // the excited state followed and the TD setup
        std::optional<FollowedState> excited_state;
        std::shared_ptr<td::XCMultiKernelGenerator> td_kernel;
        const core::TwoElectronOperator td_exchange = ctx->fock_exchange;

        if (ctx->gType == TimeDependent) {
            if (ctx->xcmkfg_factory)
                td_kernel = ctx->xcmkfg_factory->make(new_system);

            const ClosedShellTD td(new_system,
                                   scf0->mo_coefficients(core::SPIN_ALPHA),
                                   scf0->mo_energies(core::SPIN_ALPHA),
                                   ctx->excited_state->params(),
                                   ctx->two_e_ie_factory,
                                   td_kernel,
                                   td_exchange);

            excited_state = ctx->excited_state->next(
                td, *new_system->basis_set.overlap_matrix);

            energy += excited_state->energy;
        }

        Eigen::MatrixXd dispersion_gradient;
        if (ctx->d3) {
            const double dispersion_energy =
                d3_energy(*ctx->d3, *new_system, &dispersion_gradient);
            io::Log::instance().write(
                io::Logger::NORMAL, "dispersion_energy", dispersion_energy);

            energy += dispersion_energy;
        }

        // the atoms that the symmetry of the state does not relate; that of
        // one component of a degenerate state is lower than the molecule's
        std::vector<const Eigen::MatrixXd*> densities = {
            &ctx->P[core::SPIN_ALPHA], &ctx->P[core::SPIN_BETA]};
        std::vector<std::vector<const Eigen::MatrixXd*>> transition_densities;
        if (excited_state) {
            for (const Eigen::MatrixXd& m : excited_state->densities)
                densities.push_back(&m);
            for (const auto& state : excited_state->transition_densities) {
                transition_densities.emplace_back();
                for (const Eigen::MatrixXd& m : state)
                    transition_densities.back().push_back(&m);
            }
        }
        const core::GradientSymmetry gradient_symmetry(
            *new_system, densities, transition_densities);
        const std::vector<unsigned>& unique_atoms =
            gradient_symmetry.unique_atoms();

        // Such a state distorts the molecule, unless the input asks to keep
        // the group: then the gradient is averaged over it
        const auto* symmetry_info = dynamic_cast<const symmetry::SymmetryInfo*>(
            new_system->symmetry_info.get());
        const bool keep_group = symmetry_info && symmetry_info->requested_group();

        if (!gradient_symmetry.is_complete()) {
            const std::string group =
                new_system->symmetry_info->symmetry_group().name();
            io::Log::instance().write(
                io::Logger::TERSE,
                "warning",
                "the electron density has a lower symmetry than the molecule, " +
                    group + " (a degenerate state?); " +
                    (keep_group
                         ? "the gradient is averaged over the group, to keep "
                           "the symmetry_group of the input"
                         : "the gradient may distort the molecule, use "
                           "symmetry_group to keep its symmetry"));
        }

        Eigen::MatrixXd unique_atoms_gradient;
        {
            // the energy-weighted density matrix of the canonical orbitals
            // of each spin (RHF and UHF; ROHF is rejected by check_input)
            Eigen::MatrixXd W =
                Eigen::MatrixXd::Zero(ctx->P[core::SPIN_ALPHA].rows(),
                                      ctx->P[core::SPIN_ALPHA].cols());
            for (core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA})
                W += scf::density_matrix(
                    scf0->mo_coefficients(s),
                    scf0->mo_occupations(s).cwiseProduct(scf0->mo_energies(s)));

            std::unique_ptr<core::FockMatrixGenerator> FMG =
                ctx->fmg_factory->make(new_system);
            unique_atoms_gradient =
                FMG->energy_gradient(new_system,
                                     ctx->P[core::SPIN_ALPHA],
                                     ctx->P[core::SPIN_BETA],
                                     W,
                                     unique_atoms);
        }

        if (excited_state)
            unique_atoms_gradient += td::excitation_energy_gradient(
                new_system,
                scf0->mo_coefficients(core::SPIN_ALPHA),
                scf0->mo_energies(core::SPIN_ALPHA),
                excited_state->terms,
                excited_state->multiplicity,
                ctx->two_e_ie_factory,
                td_kernel,
                td_exchange,
                unique_atoms,
                ctx->excited_state->params().integral_threshold);

        Eigen::MatrixXd all_atoms_gradient =
            gradient_symmetry.all_atoms(unique_atoms_gradient);
        if (keep_group && !gradient_symmetry.is_complete())
            all_atoms_gradient = gradient_symmetry.average(all_atoms_gradient);

        if (ctx->d3)
            all_atoms_gradient += dispersion_gradient;

        // transform gradient to input coordinates
        Eigen::MatrixXd A = Eigen::MatrixXd::Zero(3, 3);

        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                A(i, j) =
                    new_system->symmetry_info->rotation_to_std_frame()(i, j);

        A = A.inverse();

        all_atoms_gradient = (A * all_atoms_gradient.transpose()).transpose();

        gradient.resize(3 * no_atoms);
        for (std::size_t a = 0; a < no_atoms; ++a)
            for (int k = 0; k < 3; ++k)
                gradient(3 * a + k) = all_atoms_gradient(a, k);

        return energy;
    }
}
