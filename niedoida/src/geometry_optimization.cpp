/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"
#include "niedoida/geometry_minimizer.hpp"

#include <algorithm>
#include <exception>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/communicator.hpp>

#include "core_kit/schwartz_estimator.hpp"
#include "gto_kit/default_integral_engines.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/phys_consts.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {

    void geometry_optimization(
        const InputData& input_data,
        const Config& config,
        boost::mpi::communicator& comm,
        std::shared_ptr<const core::System> system,
        std::shared_ptr<const core::InitialGuessFactory> initial_guess_factory,
        std::shared_ptr<const scf::SCFFactory> scf_factory,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
            two_e_ie_factory,
        std::shared_ptr<const core::OneElectronIntegralEngineFactory>
            one_e_ie_factory,
        std::shared_ptr<const core::FockMatrixGeneratorFactory> fmg_factory,
        std::shared_ptr<const core::AOValueEngineFactory>
            ao_value_engine_factory,
        std::shared_ptr<const grid::GridFactory> grid_factory)
    {
        io::Log::Section geometry_optimization_section("Geometry optimization");

        unsigned max_l = 0;
        for (const core::AtomicBasisSet* const abs :
             system->basis_set.atomic_basis_sets())
            for (const core::Shell* const s : abs->valence_shells())
                max_l = std::max(max_l, s->l_max());

        if (max_l > 2)
            throw std::runtime_error(
                "geometry optimization for systems with orbitals f or higher "
                "not yet implemented");

        // Cartesian coordinates (bohr) of all atoms, x1 y1 z1 x2 ...
        Eigen::VectorXd coords(3 * system->atoms.size());
        std::vector<unsigned> atomic_numbers;

        for (std::size_t a = 0; a < system->atoms.size(); ++a) {
            coords.segment<3>(3 * a) = system->atoms[a]->coords;
            atomic_numbers.push_back(
                system->atoms[a]->isotope->element->atomic_number);
        }

        const std::array<Eigen::MatrixXd, 2> P0 = initial_density_matrices(
            *system, *initial_guess_factory->make(system));

        // The forces jump where a step gains symmetry, by about the distance
        // times the force constants, so the distance has to fall with the
        // forces at which the optimization ends.
        const StepSymmetry symmetry = {
            std::clamp(StepSymmetry::keep *
                           (input_data.geometry_optimization_params
                                .gradient_tolerance /
                            geometry_minimizer::Options().gradient_tolerance),
                       1e-6,
                       StepSymmetry::keep),
            system->symmetry_info->finite_symmetry_group().rank()};

        GeometryOptimizationMonitorContext mctx = {system};

        GeometryOptimizationContext ctx;

        // evaluate_gradient reads and updates it through ctx during the
        // minimization, so it must outlive the branches that set up ctx
        ExcitedStateFollower excited_state(input_data.td_params);

        const double energy_unit = output_energy_unit(input_data);

        if (input_data.td_params.type == InputData::TDParams::TD_NONE) {

            ctx = {
                NonTimeDependent,
                nullptr,
                fmg_factory,
                one_e_ie_factory,
                two_e_ie_factory,
                scf_factory,
                nullptr,
                0,
                system,
                {P0[0], P0[1]},
                input_data.scf_params,
                d3_parameters(input_data),
                energy_unit,
                symmetry,
            };

        } else {

            std::shared_ptr<td::XCMultiKernelGeneratorFactory> xcmkg_factory;

            if (input_data.theory.method().functional)
                xcmkg_factory.reset(new td::XCMultiKernelGeneratorFactory(
                    grid_factory,
                    ao_value_engine_factory,
                    input_data.theory.method().functional,
                    1024,
                    input_data.grid_params.weights_gradient));

            ctx = {TimeDependent,
                   &excited_state,
                   fmg_factory,
                   one_e_ie_factory,
                   two_e_ie_factory,
                   scf_factory,
                   xcmkg_factory,
                   exact_exchange_operator(input_data.theory.method()),
                   system,
                   {P0[0], P0[1]},
                   input_data.scf_params,
                   d3_parameters(input_data),
                   energy_unit,
                   symmetry};
        }

        const InputData::GeometryOptimizationParams& params =
            input_data.geometry_optimization_params;

        geometry_minimizer::Options options;
        options.coordinates =
            params.coords ==
                    InputData::GeometryOptimizationParams::DELOCALIZED_INTERNAL_COORDS
                ? geometry_minimizer::Coordinates::DELOCALIZED_INTERNAL
                : geometry_minimizer::Coordinates::CARTESIAN;
        options.gradient_tolerance = params.gradient_tolerance;
        options.max_evaluations = params.max_no_steps;

        io::Log::instance().write(
            io::Logger::TERSE,
            "coordinate_system",
            std::string(options.coordinates ==
                                geometry_minimizer::Coordinates::CARTESIAN
                            ? "cartesian"
                            : "delocalized internal"));
        io::Log::instance().write(io::Logger::TERSE,
                                  "gradient_tolerance",
                                  options.gradient_tolerance,
                                  "%e");
        io::Log::instance().write(io::Logger::TERSE,
                                  "max_no_steps",
                                  static_cast<int>(options.max_evaluations));

        // Every process runs the minimizer, and each adds its share of the
        // same integrals, so all have to work at one geometry, that of
        // process 0, to the last bit: the iterative solvers of excited
        // states magnify differences of the size of rounding, such as those
        // between two runs of the threaded gradient, until the shares no
        // longer belong to the same vectors.
        const auto from_process_0 = [&comm](Eigen::VectorXd& v) {
            boost::mpi::broadcast(comm, v.data(), int(v.size()), 0);
        };

        // each energy and gradient evaluation is logged as a step
        std::size_t step = 0;
        const geometry_minimizer::Result result = geometry_minimizer::minimize(
            atomic_numbers,
            coords,
            [&](const Eigen::VectorXd& x_of_process, Eigen::VectorXd& g) {
                Eigen::VectorXd x = x_of_process;
                from_process_0(x);
                double energy = evaluate_gradient(x, g, ctx);
                boost::mpi::broadcast(comm, energy, 0);
                from_process_0(g);
                monitor(step++, x, energy, g, ctx.symmetry.tolerance, mctx);
                return energy;
            },
            options);
        from_process_0(coords);

        io::Log::instance().write(
            niedoida::io::Logger::TERSE,
            "status",
            std::string(result.converged
                            ? "converged"
                            : "not converged: maximum number of steps reached"));

        Eigen::MatrixXd final_coords = Eigen::MatrixXd::Zero(system->atoms.size(), 3);

        for (std::size_t a = 0; a < system->atoms.size(); ++a)
            final_coords.row(a) = coords.segment<3>(3 * a).transpose();

        if (input_data.units.length_unit ==
            InputData::Units::LENGTH_UNIT_ANGSTROM)
            final_coords *= misc::bohr_to_angstrom;

        std::shared_ptr<core::System> new_system = deep_copy(*system);
        // zmien wspolrzedne
        update_coords(*new_system, coords, ctx.symmetry.tolerance);

        // coords are in the standard frame of the start; the properties in
        // the input frame need the transformation from that of the input
        {
            std::unique_ptr<symmetry::AbstractSymmetryInfo> info =
                new_system->symmetry_info->clone();
            info->continue_from(*system->symmetry_info);
            new_system->symmetry_info = std::move(info);
        }

        {
            Eigen::MatrixXd coords = Eigen::MatrixXd::Zero(new_system->atoms.size(), 3);

            for (std::size_t i = 0; i < new_system->atoms.size(); ++i)
                for (std::size_t j = 0; j < 3; ++j)
                    coords(i, j) = new_system->atoms[i]->coords[j];

            io::Logger::MatrixFormatInfo fi = io::Logger::DEFAULT_MATRIX_FORMAT;

            fi.column_labels = std::vector<std::string>();
            fi.column_labels->push_back("x");
            fi.column_labels->push_back("y");
            fi.column_labels->push_back("z");

            fi.row_labels = std::vector<std::string>();
            for (std::size_t i = 0; i < new_system->atoms.size(); ++i)
                fi.row_labels->push_back(new_system->atoms[i]->label);

            io::Log::instance().write(io::Logger::TERSE,
                                      result.converged ? "optimized coordinates"
                                                       : "last coordinates",
                                      coords,
                                      fi);
            io::Log::instance().write(
                io::Logger::TERSE,
                "rotation_to_std_frame",
                new_system->symmetry_info->rotation_to_std_frame());
            io::Log::instance().write(
                io::Logger::TERSE,
                "translation_to_std_frame",
                new_system->symmetry_info->translation_to_std_frame());
        }

        // The job fails, as when the SCF of a step does not converge: no
        // single point at a geometry that is not the minimum
        if (!result.converged)
            throw std::runtime_error(
                "geometry optimization did not converge in " +
                std::to_string(result.evaluations) + " steps");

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
            one_e_ie_factory->make(new_system);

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
        prepare_scf_basis(*new_system, 0, input_data.scf_params.symmetry_level);

        new_system->basis_set.schwartz_estimator.reset(
            new core::SchwartzEstimator(*new_system,
                                        *two_e_ie_factory->make(new_system)));

        // The states with the doubly excited configurations which have been
        // followed: their orbitals can have other numbers than at the first
        // geometry. After an optimization with dress_method iterative too:
        // its iterations could converge to another state here, with another
        // configuration.
        InputData final_input_data = input_data;
        if (!excited_state.configurations().empty()) {
            InputData::TDParams& td_params = final_input_data.td_params;
            const unsigned no_occ = new_system->no_electrons(core::SPIN_ALPHA);

            td_params.dress_double.clear();
            for (const auto& [ia, jb] : excited_state.configurations())
                td_params.dress_double.push_back(
                    {unsigned(ia.first) + 1,
                     unsigned(ia.second) + no_occ + 1,
                     unsigned(jb.first) + 1,
                     unsigned(jb.second) + no_occ + 1});

            if (td_params.dress_method ==
                InputData::TDParams::ITERATIVE_DRESSING) {
                td_params.dress_method = InputData::TDParams::LINEAR_DRESSING;

                const unsigned no_virt =
                    new_system->basis_set.real_size() - no_occ;
                td_params.no_states =
                    std::max(td_params.no_states,
                             std::min(excited_state.state() + 1,
                                      no_occ * no_virt));
                td_params.no_roots =
                    std::max(td_params.no_roots, td_params.no_states);
            }
        }

        single_point(final_input_data,
                     config,
                     comm,
                     new_system,
                     one_e_ie_factory,
                     two_e_ie_factory,
                     ao_value_engine_factory,
                     grid_factory,
                     fmg_factory,
                     initial_guess_factory,
                     scf_factory);
    }
}
