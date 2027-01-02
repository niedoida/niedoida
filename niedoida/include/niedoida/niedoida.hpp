/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_NIEDOIDA_HPP
#define NIEDOIDA_NIEDOIDA_HPP

#include <array>
#include <exception>
#include <memory>
#include <optional>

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
#include "xc_kit/xc_methods.hpp"

#include "config.hpp"
#include "excited_state_follower.hpp"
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

    std::shared_ptr<const grid::GridFactory> create_grid_factory(
        const InputData& input_data,
        const xc::XCFunctional& xc_functional,
        std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory );

    std::shared_ptr<const core::QuasiOneElectronIntegralEngineFactory>
    create_xc_ie_factory(
        const InputData& input_data,
        const xc::XCMethod& xc_method,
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
        const InputData& input_data );

    // the operator of the exact exchange of the method: that of its fraction at
    // short range and, for a range-separated hybrid, what is added at long range
    core::TwoElectronOperator exact_exchange_operator(const xc::XCMethod&);

    // The parameters of the D3 dispersion correction, if the input asks for
    // it
    std::optional<xc::D3Parameters> d3_parameters(const InputData&);

    // The energy of the D3 dispersion correction (hartree), and, with
    // gradient, its derivatives with respect to the coordinates of the atoms
    // (hartree/bohr, a row for each atom)
    double d3_energy(const xc::D3Parameters&,
                     const core::System&,
                     Eigen::MatrixXd* gradient = nullptr);

    std::shared_ptr<const core::FockMatrixGeneratorFactory> create_fm_gen_factory(
        const Config&,
        const InputData&,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
        std::shared_ptr<const core::QuasiOneElectronIntegralEngineFactory> xc_ie_factory,
        std::shared_ptr<const core::QuasiTwoElectronIntegralEngineFactory> quasi_two_e_ie_factory,
        const core::TwoElectronOperator& dft_fock_exchange );

    std::shared_ptr<const scf::SCFFactory> create_scf_factory(
        const Config&,
        const InputData&,
        std::shared_ptr<const core::OccupationsFactory>,
        std::shared_ptr<const core::FockMatrixGeneratorFactory>,
        std::shared_ptr<const scf::ConvergenceAcceleratorFactory> );

    enum GeometryOptimizationType {
        NonTimeDependent, TimeDependent
    };


    void do_td( const InputData& input_data,
                std::shared_ptr<const core::System> system,
                std::unique_ptr<scf::SCF> scf,
                std::shared_ptr<const core::OneElectronIntegralEngineFactory> one_e_ie_factory,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                std::shared_ptr<const grid::GridFactory> grid_factory,
                std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen,
                const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy,
                const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
                const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& mo_symmetry);

    // MP2: the correction to the Hartree-Fock energy, or the part of the
    // energy of a double hybrid, whose total includes the dispersion energy
    void do_posthf(
        const InputData& input_data,
        std::shared_ptr<const core::System> system,
        const scf::SCF& scf,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
        std::shared_ptr<const core::PostHFQuasiTwoElectronIntegralEngineFactory> posthf_quasi_two_e_ie_factory,
        double dispersion_energy);

    void do_coupled_cluster(
        const InputData& input_data,
        std::shared_ptr<const core::System> system,
        const scf::SCF& scf,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory);
    
    // The symmetry of the steps of a geometry optimization. A geometry close to
    // a more symmetric one is made symmetric, see update_coords(), and the
    // forces jump there. So as not to go in and out of a symmetry, a step gains
    // it only if it is closer than gain, but keeps that of the step before as
    // long as it is closer than keep.
    struct StepSymmetry {
        static constexpr double keep = 1e-3; // bohr

        double gain; // bohr
        // the order of the finite group of the last step, at first that of the
        // start
        std::size_t order;
        // what update_coords() needs at the last geometry
        double tolerance = keep;

        // sets order and tolerance for the next geometry of the system
        void next( const core::System& system, const Eigen::VectorXd& coords );
    };

    struct GeometryOptimizationContext {
        GeometryOptimizationType gType;
        // the excited state whose energy is minimized; null for the ground
        // state
        ExcitedStateFollower* excited_state;
        std::shared_ptr<const core::FockMatrixGeneratorFactory> fmg_factory;
        std::shared_ptr<const core::OneElectronIntegralEngineFactory> one_e_ie_factory;
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory;
        std::shared_ptr<const scf::SCFFactory> scf_factory;
        std::shared_ptr<const td::XCMultiKernelGeneratorFactory> xcmkfg_factory;
        core::TwoElectronOperator fock_exchange;
        std::shared_ptr<const core::System> system;
        Eigen::MatrixXd P[2];
        InputData::SCFParams scf_params;
        // of the dispersion correction, if there is one
        std::optional<xc::D3Parameters> d3;
        double energy_unit;
        StepSymmetry symmetry;
        // the rotation from the coordinates of the optimizer to the frame of
        // P: none for the initial guess, then the standard frame of the last
        // geometry
        Eigen::Matrix3d P_frame = Eigen::Matrix3d::Identity();
        // whether the SCF of P held the occupied orbitals; the next one then
        // does it from the start
        bool occupations_held = false;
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
                  double symmetry_tolerance,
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

    // Runs the SCF. Its iterations are added to molden_file_builder, unless
    // that is a null pointer.
    void do_scf( scf::SCF& scf,
                 double energy_unit,
                 unsigned max_no_iterations,
                 compat::MoldenFileBuilder* molden_file_builder,
                 io::Logger::VerbosityLevel verbosity = io::Logger::TERSE );



    void single_point( const InputData& input_data,
                       const Config& config,
                       boost::mpi::communicator& comm,
                       std::shared_ptr<const core::System> system,
                       std::shared_ptr<const core::OneElectronIntegralEngineFactory> one_e_ie_factory,
                       std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                       std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                       std::shared_ptr<const grid::GridFactory> grid_factory,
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
                              std::shared_ptr<const grid::GridFactory> grid_factory );

    void do_el_stat_prop( const Config& config,
                          const InputData& input_data,
                          const std::shared_ptr<const core::System> system,
                          const std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                          std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                          std::shared_ptr<const grid::GridFactory> grid_factory,
                          const scf::SCF& scf );

    Eigen::MatrixXd orthonormalize_basis( const Eigen::MatrixXd&, double threshold );
    /**
     * Sets the symmetry the SCF uses (system.scf_symmetry) and the
     * orthonormal basis it diagonalizes the Fock matrix in
     * (system.basis_set.the_basis, in symmetry blocks with symmetry), from
     * the overlap matrix already in system.basis_set.
     */
    void prepare_scf_basis( core::System& system,
                            double threshold_linear_independence,
                            InputData::SCFParams::SymmetryLevel level );
    /**
     * The densities of the initial guess, averaged over the symmetry the
     * SCF uses, if any. A guess from atomic fragments is invariant only as
     * far as their SCF converged, and the first J and K use the symmetry
     * only for invariant densities.
     */
    std::array<Eigen::MatrixXd, 2> initial_density_matrices(
        const core::System& system, const core::InitialGuess& guess );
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
    // The symmetry of the molecule and its standard frame; the atoms stay
    // where they are. requested: the symmetry group to use, a subgroup of
    // that of the molecule, or nullptr for that of the molecule; frame: which
    // standard orientation to take
    symmetry::SymmetryInfo detect_symmetry(
        const core::System& system, const symmetry::SymmetryTolerances& tol,
        const symmetry::SymmetryGroup* requested = nullptr,
        symmetry::SymmetryInfo::FrameChoice frame =
            symmetry::SymmetryInfo::CONVENTIONAL_FRAME );
    // detect_symmetry(), and moves the molecule to its standard frame
    void update_symmetry_info( core::System& system, double eps,
                               const symmetry::SymmetryGroup* requested = nullptr,
                               symmetry::SymmetryInfo::FrameChoice frame =
                                   symmetry::SymmetryInfo::CONVENTIONAL_FRAME );
    void update_symmetry_info( core::System& system,
                               const symmetry::SymmetryTolerances& tol,
                               const symmetry::SymmetryGroup* requested = nullptr,
                               symmetry::SymmetryInfo::FrameChoice frame =
                                   symmetry::SymmetryInfo::CONVENTIONAL_FRAME );
    // use_input_coords: C1, the atoms stay where they are
    void set_input_frame_symmetry_info( core::System& system );
    // moves the atoms to coords and on to the standard orientation nearest
    // to the frame of coords: the steps of a geometry optimization, whose
    // coordinates are in the standard orientation of the start, stay in it,
    // and the density of the step before suits as the guess. A molecule closer
    // than symmetry_tolerance (bohr) to a more symmetric geometry is moved
    // there.
    void update_coords( core::System& system, const Eigen::VectorXd& coords,
                        double symmetry_tolerance );
    void update_center_of_mass( core::System& system );
    std::shared_ptr<core::System> deep_copy( const core::System& old_system );
}

#endif

