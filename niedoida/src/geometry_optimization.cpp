/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"
#include "niedoida/geometry_minimizer.hpp"

#include <exception>
#include <stdexcept>
#include <string>

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/communicator.hpp>

#include "core_kit/dispersion.hpp"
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
        std::shared_ptr<const grid::GridFactory> grid_factory,
        std::shared_ptr<const DFTMethod> dft_method)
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

        std::unique_ptr<core::InitialGuess> ig =
            initial_guess_factory->make(system);

        GeometryOptimizationMonitorContext mctx = {system};

        GeometryOptimizationContext ctx;

        // evaluate_gradient reads and updates it through ctx.gData during
        // the minimization, so it must outlive the branches that set up ctx
        GeometryOptimizationData gOptData;

        const double energy_unit = output_energy_unit(input_data);

        if (input_data.td_params.type == InputData::TDParams::TD_NONE) {

            ctx = {
                NonTimeDependent,
                &gOptData,
                fmg_factory,
                one_e_ie_factory,
                two_e_ie_factory,
                scf_factory,
                nullptr,
                0,
                system,
                {ig->density_matrix(core::SPIN_ALPHA),
                 ig->density_matrix(core::SPIN_BETA)},
                input_data.scf_params,
                energy_unit,
            };

        } else {

            gOptData = {
                Eigen::MatrixXd(0, 0),
                input_data.td_params.type == InputData::TDParams::RPA,
                input_data.td_params.multiplicity,
                input_data.td_params.no_frozen,
                input_data.td_params.no_deleted,
                input_data.td_params.state_of_interest,
                input_data.td_params.no_roots,
                input_data.td_params.no_states,
                input_data.td_params.no_iterations,
                input_data.td_params.diagonalization_threshold,
                input_data.td_params.integral_threshold};

            std::shared_ptr<td::XCMultiKernelGeneratorFactory> xcmkg_factory;

            if (input_data.theory != InputData::THEORY_HF)
                xcmkg_factory.reset(new td::XCMultiKernelGeneratorFactory(
                    grid_factory,
                    ao_value_engine_factory,
                    dft_method->xc_functional,
                    1024,
                    input_data.grid_params.weights_gradient));

            ctx = {TimeDependent,
                   &gOptData,
                   fmg_factory,
                   one_e_ie_factory,
                   two_e_ie_factory,
                   scf_factory,
                   xcmkg_factory,
                   dft_method->fock_exchange_contrib,
                   system,
                   {ig->density_matrix(core::SPIN_ALPHA),
                    ig->density_matrix(core::SPIN_BETA)},
                   input_data.scf_params,
                   energy_unit};
        }

        const InputData::GeometryOptimizationParams& params =
            input_data.geometry_optimization_params;

        geometry_minimizer::Options options;
        options.coordinates =
            params.coords ==
                    InputData::GeometryOptimizationParams::DELOCALIZED_INTERNAL_COORDS
                ? geometry_minimizer::Coordinates::DELOCALIZED_INTERNAL
                : geometry_minimizer::Coordinates::CARTESIAN;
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
                monitor(step++, x, energy, g, mctx);
                return energy;
            },
            options);
        from_process_0(coords);

        io::Log::instance().write(
            niedoida::io::Logger::NORMAL,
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
        update_coords(*new_system, coords);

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

            io::Log::instance().write(
                io::Logger::TERSE, "optimized coordinates", coords, fi);
        }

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

        const double threshold = 0;

        Eigen::MatrixXd fS(one_e_ie->overlap_matrix());

        const std::size_t n = fS.rows();
        Eigen::VectorXd lambda = Eigen::VectorXd::Zero(n);
        Eigen::MatrixXd beta;
        la::eig_sym(lambda, beta, fS);
        fS = beta;

        std::size_t granica = 0;
        while (lambda(granica) < threshold && granica < n - 1)
            granica++;

        fS = fS.middleCols(granica, (n - 1) - granica + 1).eval();

        for (std::size_t i = 0; i < n - granica; i++)
            fS.col(i) /= std::sqrt(lambda(i + granica));

        new_system->basis_set.the_basis.reset(new Eigen::MatrixXd(fS));

        new_system->basis_set.schwartz_estimator.reset(
            new core::SchwartzEstimator(*new_system,
                                        *two_e_ie_factory->make(new_system)));

        single_point(input_data,
                     config,
                     comm,
                     new_system,
                     one_e_ie_factory,
                     two_e_ie_factory,
                     ao_value_engine_factory,
                     grid_factory,
                     dft_method,
                     fmg_factory,
                     initial_guess_factory,
                     scf_factory);
    }
}
