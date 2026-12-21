/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_NIEDOIDA_HPP
#define NIEDOIDA_NIEDOIDA_HPP

#include <exception>
#include <optional>
#include <memory>

#include <Eigen/Dense>


#include "compat_kit/molden_file_builder.hpp"
#include "core_kit/ao_value_engine_factory.hpp"
#include "core_kit/integral_engine_factory.hpp"
#include "core_kit/initial_guess_factory.hpp"
#include "core_kit/occupations_factory.hpp"
#include "core_kit/system.hpp"
#include "grid_kit/grid_factory.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/xc_integral_engine_factory.hpp"
#include "io_kit/logger.hpp"
#include "scf_kit/convergence_accelerator_factory.hpp"
#include "scf_kit/scf_factory.hpp"
#include "td_kit/xc_kernel_generator.hpp"

#include "config.hpp"
#include "input_data.hpp"


namespace niedoida {
    bool check_input( const InputData& id, const Config& cfg );
    unsigned storage_unit_factor(const InputData& input_data);
    std::shared_ptr<const core::OneElectronIntegralEngineFactory> create_one_e_ie_factory(
        const Config&,
        const InputData& );
    std::shared_ptr<const core::TwoElectronIntegralEngineFactory> create_two_e_ie_factory(
        const Config&,
        const InputData& );
    std::shared_ptr<const core::QuasiTwoElectronIntegralEngineFactory> create_quasi_two_e_ie_factory(
        const Config&,
        const InputData& );
    std::shared_ptr<const core::PoissonTwoElectronIntegralEngineFactory> create_poisson_two_e_ie_factory(
        const Config&,
        const InputData& );
    std::shared_ptr<const core::PostHFQuasiTwoElectronIntegralEngineFactory> create_posthf_quasi_two_e_ie_factory(
        const Config&,
        const InputData& );

    struct DFTMethod {
        DFTMethod(
            xc::XCFunctional a_xc_functional,
            double a_fock_exchange_contrib,
            double a_mp2_correlation_contrib ):
            xc_functional( a_xc_functional ),
            fock_exchange_contrib( a_fock_exchange_contrib ),
            mp2_correlation_contrib( a_mp2_correlation_contrib ) {}

        const xc::XCFunctional xc_functional;
        const double fock_exchange_contrib;
        const double mp2_correlation_contrib;
    };

    std::shared_ptr<DFTMethod> create_dft_method( const InputData& input_data );

    std::shared_ptr<const grid::GridFactory> create_grid_factory(
        const InputData& input_data,
        std::variant<xc::NoneXCFunctional, xc::LocalXCFunctional, xc::GGAXCFunctional> xc_functional,
        std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory );

    std::shared_ptr<const core::QuasiOneElectronIntegralEngineFactory>
    create_xc_ie_factory(
        const InputData& input_data,
        std::variant<xc::NoneXCFunctional, xc::LocalXCFunctional, xc::GGAXCFunctional> xc_functional,
        std::shared_ptr<const grid::GridFactory> grid_factory,
        std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory );

    std::shared_ptr<const core::InitialGuessFactory> create_initial_guess_factory(
        const Config&,
        const InputData& );
    std::shared_ptr<const scf::ConvergenceAcceleratorFactory> create_convergence_accelerator_factory(
        const Config&,
        const InputData& );
    std::shared_ptr<const core::OccupationsFactory> create_occupations_factory(
        const Config& /*config*/,
        const InputData& input_data,
        const std::shared_ptr<const core::InitialGuessFactory> initial_guess_factory );

    std::shared_ptr<const core::FockMatrixGeneratorFactory> create_fm_gen_factory(
        const Config&,
        const InputData&,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
        std::shared_ptr<const core::QuasiOneElectronIntegralEngineFactory> xc_ie_factory,
        std::shared_ptr<const core::QuasiTwoElectronIntegralEngineFactory> quasi_two_e_ie_factory,
        double dft_fock_exchange_contrib );

    std::shared_ptr<const scf::SCFFactory> create_scf_factory(
        const Config&,
        const InputData&,
        std::shared_ptr<const core::OccupationsFactory>,
        std::shared_ptr<const core::FockMatrixGeneratorFactory>,
        std::shared_ptr<const scf::ConvergenceAcceleratorFactory> );

    enum GeometryOptimizationType {
        NonTimeDependent, TimeDependent
    };


    struct GeometryOptimizationData {
        // the X amplitudes of the state followed, at the last geometry
        Eigen::MatrixXd last_coeffs;
        bool rpa;
        unsigned multiplicity;
        unsigned no_frozen;
        unsigned no_deleted;
        unsigned state_of_interest;
        unsigned no_roots;
        unsigned no_states;
        unsigned no_iterations;
        double diagonalization_threshold;
        double integral_threshold;
    };



    void do_td( const InputData& input_data,
                std::shared_ptr<const core::System> system,
                std::unique_ptr<scf::SCF> scf,
                std::shared_ptr<const core::OneElectronIntegralEngineFactory> one_e_ie_factory,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                std::shared_ptr<const grid::GridFactory> grid_factory,
                std::shared_ptr<const DFTMethod> dft_method,
                std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen,
                const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy,
                const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
                const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& mo_symmetry);

    void do_posthf(
        const InputData& input_data,
        std::shared_ptr<const core::System> system,
        const scf::SCF& scf,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
        std::shared_ptr<const core::PostHFQuasiTwoElectronIntegralEngineFactory> posthf_quasi_two_e_ie_factory,
        std::shared_ptr<const DFTMethod> dft_method);

    void do_coupled_cluster(
        const InputData& input_data,
        std::shared_ptr<const core::System> system,
        const scf::SCF& scf,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory);
    
    struct GeometryOptimizationContext {
        GeometryOptimizationType gType;
        GeometryOptimizationData* gData;
        std::shared_ptr<const core::FockMatrixGeneratorFactory> fmg_factory;
        std::shared_ptr<const core::OneElectronIntegralEngineFactory> one_e_ie_factory;
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory;
        std::shared_ptr<const scf::SCFFactory> scf_factory;
        std::shared_ptr<const td::XCMultiKernelGeneratorFactory> xcmkfg_factory;
        double fock_exchange_contrib;
        std::shared_ptr<const core::System> system;
        Eigen::MatrixXd P[2];
        InputData::SCFParams scf_params;
        double energy_unit;
    };


    struct GeometryOptimizationMonitorContext {
        std::shared_ptr<const core::System> system;
    };

    // Logs a point of the geometry optimization: its number, energy,
    // gradient norm, coordinates and gradient (in the standard frame).
    // coords and gradient are as in evaluate_gradient.
    void monitor( std::size_t step,
                  const Eigen::VectorXd& coords,
                  double energy,
                  const Eigen::VectorXd& gradient,
                  const GeometryOptimizationMonitorContext& ctx );

    // Returns the energy (hartree) at coords, the Cartesian coordinates of
    // all atoms (bohr, input frame, x1 y1 z1 x2 ...), and stores its gradient
    // (hartree/bohr, same layout) in gradient.
    double evaluate_gradient( const Eigen::VectorXd& coords,
                              Eigen::VectorXd& gradient,
                              GeometryOptimizationContext& ctx );


    // the factor converting energies in hartree to the energy unit of the
    // output
    double output_energy_unit( const InputData& input_data );

    void write_scf_targets( const InputData::SCFParams& scf_params,
                            double energy_unit,
                            io::Logger::VerbosityLevel verbosity );

    void do_scf( scf::SCF& scf,
                 double energy_unit,
                 unsigned max_no_iterations,
                 std::optional<compat::MoldenFileBuilder> molden_file_builder,
                 io::Logger::VerbosityLevel verbosity = io::Logger::TERSE );



    void single_point( const InputData& input_data,
                       const Config& config,
                       boost::mpi::communicator& comm,
                       std::shared_ptr<const core::System> system,
                       std::shared_ptr<const core::OneElectronIntegralEngineFactory> one_e_ie_factory,
                       std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                       std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                       std::shared_ptr<const grid::GridFactory> grid_factory,
                       std::shared_ptr<const DFTMethod> dft_method,
                       std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen_factory,
                       std::shared_ptr<const core::InitialGuessFactory> initial_guess_factory,
                       std::shared_ptr<const scf::SCFFactory> scf_factory );

    void geometry_optimization( const InputData& input_data,
                                const Config& config,
                                boost::mpi::communicator& comm,
                                std::shared_ptr<const core::System> system,
                                std::shared_ptr<const core::InitialGuessFactory> initial_guess_factory,
                                std::shared_ptr<const scf::SCFFactory> scf_factory,
                                std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                                std::shared_ptr<const core::OneElectronIntegralEngineFactory> one_e_ie_factory,
                                std::shared_ptr<const core::FockMatrixGeneratorFactory> fmg_factory,
                              std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory, 
                              std::shared_ptr<const grid::GridFactory> grid_factory,
                              std::shared_ptr<const DFTMethod> dft_method );

    void do_el_stat_prop( const Config& config,
                          const InputData& input_data,
                          const std::shared_ptr<const core::System> system,
                          const std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                          const scf::SCF& scf );

    Eigen::MatrixXd orthonormalize_basis( const Eigen::MatrixXd&, double threshold );
    void print_job_info( const Config& config, const InputData& input_data );
    void print_basis_set( io::Logger& log, const core::BasisSet& bs );
    void print_population_analysis(
        const InputData& input_data,
        std::shared_ptr<const core::System> system, 
        const Eigen::MatrixXd& P_alpha,
        const Eigen::MatrixXd& P_beta,
        std::shared_ptr<const grid::GridFactory> grid_factory);
    void print_bond_order_analysis(
        const InputData& input_data,
        std::shared_ptr<const core::System> system, 
        const Eigen::MatrixXd& P_alpha,
        const Eigen::MatrixXd& P_beta);


    std::shared_ptr<core::System> create_system( const Config& config,
            const InputData& input_data );
    // requested: the symmetry group to use, a subgroup of that of the
    // molecule, or nullptr for that of the molecule
    void update_symmetry_info( core::System& system, double eps,
                               const symmetry::SymmetryGroup* requested = nullptr );
    void update_symmetry_info( core::System& system,
                               const symmetry::SymmetryTolerances& tol,
                               const symmetry::SymmetryGroup* requested = nullptr );
    // use_input_coords: C1, the atoms stay where they are
    void set_input_frame_symmetry_info( core::System& system );
    void update_coords( core::System& system, const Eigen::VectorXd& coords );
    void update_center_of_mass( core::System& system );
    std::shared_ptr<core::System> deep_copy( const core::System& old_system );
}

#endif

