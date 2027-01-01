/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_XC_KERNEL_GENERATOR_HPP
#define NIEDOIDA_TD_KIT_XC_KERNEL_GENERATOR_HPP

#include "core_kit/system.hpp"
#include "core_kit/fock_matrix_generator_factory.hpp"
#include "scf_kit/scf_utils.hpp"
#include "core_kit/factory.hpp"
#include "core_kit/ao_value_engine_factory.hpp"
#include "grid_kit/grid_factory.hpp"

#include "core_kit/integral_engine.hpp"

#include "grid_kit/grid_integral_implementation.hpp"
#include "core_kit/system.hpp"
#include "core_kit/grid.hpp"
#include "td_kit/transition_densities.hpp"
#include "xc_kit/xc_functional.hpp"

#include <condition_variable>
#include <initializer_list>
#include <map>
#include <atomic>
#include <mutex>

#include <deque>
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace td {
        // What the kernel and the terms of the excited-state gradients may
        // drop of a basis function per atom, see grid::xc_ao_error.  It can
        // be larger than for the ground state, as the kernel is small near
        // the nuclei, where the density is large: with 2e5 to 4e6 points
        // the excitation energies of HCl, HBr and HI are within 1e-9
        // hartree of those with nothing dropped.  On the default grid the
        // threshold is about 7e-11.
        inline constexpr double xc_kernel_ao_error = 1e-6;

        // Where the density is low the second derivatives of a GGA
        // functional grow like 1/|grad rho|: with B88 exchange the kernel of
        // the transition density phi_i phi_a tends to |grad phi_a|^2 phi_i /
        // |grad phi_i|, over a logarithm, which does not decay with the
        // density of the ground state.  In the tail of a density made of
        // Gaussian functions, where phi_i has extrema and nodes that mean
        // nothing, this is singular, and one point of the grid that happens
        // to be near changes an excitation energy by up to 0.1 eV (LiH and
        // NaH with diffuse functions).  Those of the meta-GGA functionals
        // SCAN and B1B95 can be off by far more than the energy itself.  The
        // kernel of an excitation is therefore changed there:
        //
        //  - for GGA and meta-GGA functionals the terms of a spin with the
        //    density rho_s are multiplied by kernel_damping(functional,
        //    rho_s), which rises from 0 at half of xc_kernel_min_density
        //    (bohr^-3) to 1 at half of xc_kernel_full_density.  It is smooth,
        //    so that the energies are smooth functions of the geometry;
        //  - the derivatives of the functional are taken at
        //    kernel_variables(functional, x) instead of x: a spin below the
        //    lower limit is absent, and for GGA functionals |grad rho_s| is
        //    at least xc_kernel_min_gradient (bohr^-1) times rho_s, a limit
        //    that goes linearly to zero as rho_s goes to
        //    xc_kernel_normal_density, so that critical points between atoms
        //    are left alone.  Far from a molecule with the ionization energy
        //    I the ratio is 2 sqrt(2 I), 1 to 2 for most and above 0.5 down
        //    to I = 0.85 eV.  Not for meta-GGA functionals: the changes of
        //    tau and of |grad rho|^2 / (8 rho) cancel where one orbital is
        //    left, and no longer would.
        //
        // The lowest singlets of water (B3LYP/aug-cc-pVDZ) change by 5e-4 eV
        // at most, those of HCl by 4e-5 eV.
        inline constexpr double xc_kernel_min_density = 1e-9;
        inline constexpr double xc_kernel_full_density = 3e-9;
        inline constexpr double xc_kernel_normal_density = 1e-5;
        inline constexpr double xc_kernel_min_gradient = 0.5;

        double kernel_damping(const xc::XCFunctional& functional, double rho);

        xc::XCVariables kernel_variables(const xc::XCFunctional& functional,
                                         xc::XCVariables x);

        // The integrals over the exchange-correlation kernel.
        //
        // The potential of a density that belongs to an irrep of the
        // subgroup H of the symmetry of the SCF belongs to the same irrep, if
        // the ground state is invariant under H. The operations of H take the
        // grid into itself (grid::GridSymmetry), so the potentials of such
        // densities are integrated over the symmetry-unique points only: the
        // elements between functions of the right irreps are those of the
        // whole grid, and the others are zero. Where a density of a call
        // belongs to no irrep, or the ground state is not invariant, all of
        // them are integrated over the whole grid. excitation_potential and
        // excitation_gradient make the same choice.
        class XCMultiKernelGenerator: 
            private grid::GridIntegralImplementation {
        public:
            // the atoms must stay where they are as long as it is used
            XCMultiKernelGenerator(
                std::shared_ptr<const core::System> system,
                std::shared_ptr<const grid::GridFactory> grid_factory,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                xc::XCFunctional xc_functional,
                std::size_t max_cache_size,
                bool grid_response = true);

            // How the densities of the two spins change.  The two of the
            // ground state are for its response to a perturbation, as in the
            // Z-vector and the coupled-perturbed equations: the potential is
            // the derivative of the XC potential of the SCF, without the
            // changes that the others make where the density is low
            // (kernel_damping and kernel_variables).
            enum class Perturbation {
                SINGLET,       // both by the same density
                TRIPLET,       // alpha by a density and beta by its negative
                SPIN_RESOLVED, // each by its own density
                GROUND_STATE,  // both by the same density
                GROUND_STATE_SPIN_RESOLVED // each by its own density
            };

            static bool is_spin_resolved(Perturbation p)
            {
                return p == Perturbation::SPIN_RESOLVED ||
                       p == Perturbation::GROUND_STATE_SPIN_RESOLVED;
            }

            static bool is_of_ground_state(Perturbation p)
            {
                return p == Perturbation::GROUND_STATE ||
                       p == Perturbation::GROUND_STATE_SPIN_RESOLVED;
            }

            /*
             * Integrates the XC kernel of the ground-state spin densities
             * P_alpha, P_beta (per-spin density matrices) with the
             * perturbation densities fake_P[spin] (n slices each), which
             * gives the first-order XC potentials of perturbation n,
             *
             *   dV_s = f_s,alpha d(rho_alpha) + f_s,beta d(rho_beta).
             *
             * All but the spin-resolved ones need a closed shell (P_alpha
             * equal to P_beta) and use only fake_P[SPIN_ALPHA], the change of the
             * alpha density.  dV_alpha is then f_aa + f_ab or, for TRIPLET,
             * f_aa - f_ab applied to it.
             *
             * Only the lower triangles of the matrices, which are symmetric,
             * are used.
             */
            void set_density_matrix(
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& P_beta,
                const std::vector<la::Tensor3>& fake_P,
                Perturbation perturbation);

            // dV_s of perturbation n (valid while *this lives); dV_beta only
            // of spin-resolved ones, as it is -dV_alpha for TRIPLET and
            // dV_alpha for the others
            Eigen::Map<const Eigen::MatrixXd> response_potential(std::size_t, core::Spin) const;

            // whether the last potentials or gradient are from the
            // symmetry-unique points of the grid
            bool used_unique_points() const { return m_used_unique_points; }

            /*
             * The same for perturbation densities between occupied and
             * virtual orbitals,
             *
             *   dP_s = C_o,s X_s C_v,s^T + C_v,s X_s^T C_o,s^T,
             *
             * and only the matrix elements of the potentials between these
             * orbitals, C_o,s^T dV_s C_v,s: orbitals and X have an element
             * for the alpha spin and, for spin-resolved perturbations, one
             * for beta, and so has the result; X[s] and the result are
             * n_o x n_v x (number of perturbations).
             *
             * Faster than set_density_matrix in most cases, above all when each
             * perturbation belongs to an irrep of the symmetry of the SCF,
             * see TransitionDensities; the elements in other irreps are then
             * zero.
             */
            std::vector<la::Tensor3> response(
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& P_beta,
                const std::vector<OrbitalSpaces>& orbitals,
                const std::vector<la::Tensor3>& X,
                Perturbation perturbation);

            /*
             * The exchange-correlation terms of the gradient of the
             * excitation energy of a closed-shell singlet state, for a
             * closed-shell ground state with the total density matrix D.
             * With rho_M the density of a symmetric matrix M and E_xc[M]
             * the XC energy of the total density rho_M (spin densities
             * rho_M / 2), the kernel term of the excitation energy is
             *
             *     w = 2 d^2/de^2 E_xc[D + e X] at e = 0,
             *
             * X the symmetrized transition density C_o (X + Y) C_v^T.
             *
             * excitation_potential: dw/dD, the matrix of a third
             * functional derivative of E_xc.
             *
             * excitation_gradient: the derivative with respect to the
             * nuclear coordinates of the atoms, with the matrices fixed
             * (the functions move with their atoms), of
             *
             *     w + d/de E_xc[D + e P] at e = 0,
             *
             * P the relaxed difference density; one row per atom.
             *
             * Both are integrated point by point on the grid, on its
             * symmetry-unique points when D and P are invariant under the
             * subgroup of the symmetry of the SCF and X belongs to one of its
             * irreps.  The third
             * derivatives of the functional are central differences of its
             * analytic second derivatives in the ground-state density and
             * its gradient, with steps relative to their values at each
             * point; points with a ground-state density below 1e-10 are
             * skipped.  The terms of w take the derivatives where the
             * kernel does, see kernel_variables.
             *
             * Neither is available for meta-GGA functionals.
             *
             * With grid_response (and a grid whose weights can be
             * differentiated), excitation_gradient is the derivative of
             * the terms integrated on a grid whose points move with their
             * atoms and whose weights depend on the positions of all the
             * atoms, like the ground-state XC gradient; without it, on a
             * grid that stays in place.
             */
            Eigen::MatrixXd excitation_potential(const Eigen::MatrixXd& D,
                                                 const Eigen::MatrixXd& X) const;
            Eigen::MatrixXd excitation_gradient(const Eigen::MatrixXd& D,
                                                const Eigen::MatrixXd& P,
                                                const Eigen::MatrixXd& X,
                                                const std::vector<unsigned>& atoms) const;

        protected:
            struct IntegrationGrid;

            // the symmetry-unique points or the whole grid, made at the first
            // call for it
            IntegrationGrid& integration_grid(bool unique_points) const;

            // whether to integrate over the unique points: if there are any,
            // the ground state is invariant and the densities have irreps
            // on all the processes
            bool use_unique_points(bool densities_have_irreps) const;

            // keeps what is known of the ground state if it is the same
            void set_ground_state(const Eigen::MatrixXd& P_alpha,
                                  const Eigen::MatrixXd& P_beta,
                                  Perturbation perturbation);
            // the irreps of the perturbation densities m_fake_P; empty if one
            // of them has none, or without unique points
            std::vector<std::size_t> density_irreps() const;
            // zero potentials of the perturbation densities m_fake_P
            void reset_potentials();
            void update(IntegrationGrid& grid);
            void reduce();
            void reduce_statistics(IntegrationGrid& grid);
            void log_statistics(const IntegrationGrid& grid) const;
            // Gives the integrators the matrices of m_transitions, for the
            // blocks where these are faster; does nothing after the first
            // call for the same densities.
            void prepare_matrices();

            typedef std::map<std::size_t, 
                             std::shared_ptr<const BlockAOData> 
                             > BlockAODataCache;

            struct Cache {
                Cache(std::size_t n):
                    max_size(n), size(0), no_hits(0), no_misses(0) {}

                std::mutex mutex;

                const std::size_t max_size;
                std::size_t size;

                BlockAODataCache data;

                // the blocks found in the cache and those computed, by this
                // process, and of all the processes (set by reduce())
                std::atomic<unsigned long> no_hits;
                std::atomic<unsigned long> no_misses;
                unsigned long total_no_hits = 0;
                unsigned long total_no_misses = 0;

                double hit_ratio() const
                {
                    return double(total_no_hits) /
                           double(total_no_hits + total_no_misses);
                }
            };

            struct Queue {
                std::queue<std::size_t> blocks;
                std::mutex mutex;
            };

            std::shared_ptr<const core::System> m_system;
            std::shared_ptr<const grid::GridFactory> m_grid_factory;
            // of the unique points, null if there are none
            std::shared_ptr<const grid::GridSymmetry> m_grid_symmetry;
            std::shared_ptr<const core::AOValueEngineFactory> m_ao_value_engine_factory;
            xc::XCFunctional m_xc_functional;
            bool m_grid_response;

            // whether excitation_* can use the unique points, on all the
            // processes
            bool excitation_terms_are_invariant(
                std::initializer_list<const Eigen::MatrixXd*> densities,
                const Eigen::MatrixXd& X) const;

            // the potential (P null) or the gradient of excitation_*
            void excitation_terms(const Eigen::MatrixXd& D,
                                  const Eigen::MatrixXd* P,
                                  const Eigen::MatrixXd& X,
                                  const std::vector<unsigned>& atoms,
                                  bool unique_points,
                                  Eigen::MatrixXd& result) const;

            Perturbation m_perturbation;
            Queue m_queue;

            la::Tensor3 m_P;
            // whether m_P is invariant under H, on all the processes
            bool m_ground_state_is_invariant = false;
            std::vector<la::Tensor3> m_fake_P;

            // the perturbation densities of response(), null in
            // set_density_matrix()
            std::unique_ptr<const TransitionDensities> m_transitions;
            // whether m_fake_P and the potentials of m_result are used, too
            std::mutex m_matrices_mutex;
            bool m_matrices_ready = false;

            // What the potentials need of the ground state at the points of
            // a block (a row per point): 1, 7 or 10 numbers per point for a
            // closed shell with an LDA, GGA or meta-GGA functional, and 5,
            // 26 or 39 spin resolved.
            struct BlockGroundState {
                // the integral of the total density over the block
                double density_integral;

                // the gradient of the density of each spin, or of one spin
                // of a closed shell; none for LDA
                std::vector<Eigen::Matrix<double, Eigen::Dynamic, 3>> grad;

                // The derivatives of the functional times the weights of the
                // points.  Spin resolved, the first ones with respect to
                // g_aa, g_ab and g_bb and the matrix H of the second ones;
                // for a closed shell, c and J_a^T H J (see
                // xc_multi_kernel_generator.cpp) times kernel_damping.  Of
                // the symmetric matrices, the lower triangles row by row.
                Eigen::MatrixXd first;
                Eigen::MatrixXd second;

                // Spin resolved, the square root of kernel_damping of each
                // spin, by which its perturbation density and its potential
                // are multiplied.
                Eigen::MatrixXd damping;
            };

            // a grid and what is kept for its blocks
            struct IntegrationGrid {
                IntegrationGrid(std::unique_ptr<core::Grid> g,
                                std::size_t max_cache_size) :
                    grid(std::move(g)), cache(max_cache_size) {}

                std::unique_ptr<core::Grid> grid;
                Cache cache;

                // The ground state in each block, or null where this process
                // has not needed it yet; empty before the first pass.  The
                // iterations of the solvers differ in the perturbation
                // densities only, so it is kept until m_P or m_perturbation
                // change.
                std::vector<std::unique_ptr<const BlockGroundState>>
                    ground_states;

                // how many times it was integrated over; only the first pass
                // puts blocks into the cache
                unsigned no_passes = 0;
            };

            std::size_t m_max_cache_size;
            mutable std::unique_ptr<IntegrationGrid> m_unique_points;
            mutable std::unique_ptr<IntegrationGrid> m_whole_grid;
            mutable bool m_used_unique_points = false;

            struct BlockData {
                BlockData(std::size_t no_contractions):
                    b2g_map(new std::size_t [no_contractions]) {}

                std::unique_ptr<std::size_t[]> b2g_map;
                la::Tensor3 P;
                std::vector<la::Tensor3> fake_P;
                std::vector<la::Tensor3> potentials;
            };

            struct Result {
                std::mutex mutex;
                // dV_alpha and, spin resolved, dV_beta
                std::vector<la::Tensor3> potentials;
                double density_integral;
            };

            Result m_result;

            class Integrator: private GridIntegralImplementation {
            public:
                Integrator(
                    XCMultiKernelGenerator& generator,
                    std::shared_ptr<const core::System> system, 
                    xc::XCFunctional xc_functional,
                    std::unique_ptr<core::AOValueEngine> ao_value_engine,
                    const la::Tensor3& P,
                    const std::vector<la::Tensor3>& fake_P,
                    Queue& queue,
                    Result& result):
                    grid::GridIntegralImplementation(system, std::move(ao_value_engine)),
                    _generator(generator),
                    _xc_functional(xc_functional),
                    _block_data(m_bs_info.m_no_contractions),
                    _queue(queue),
                    _result(result),
                    _P(P),
                    _fake_P(fake_P) {}

                // for a pass over the grid
                void reset(Perturbation perturbation, IntegrationGrid& grid);
                void run();

                // of the transition densities, none if this integrator had
                // no blocks
                const TransitionDensityIntegrator* transitions() const
                {
                    return _transitions.get();
                }

            private:
                void update_block(std::size_t b);

                // the potentials of a perturbation from its densities, those
                // of each spin with a density of its own (which are changed),
                // at the points of the block from first_point on
                void potentials(const BlockGroundState& ground_state,
                                Eigen::Index first_point,
                                PointDensity* density,
                                PointPotential* potential) const;

                // with the perturbation densities in _block_data
                void integrate_matrices(const BlockAOData& data,
                                        const BlockGroundState& ground_state);
                // with the transition densities
                void integrate_transitions(
                    const BlockAOData& data,
                    const BlockGroundState& ground_state);

                // from the density matrix in _block_data
                std::unique_ptr<const BlockGroundState> make_ground_state(
                    const core::Grid::Block& block,
                    const BlockAOData& data) const;

                std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData> get_block_data(
                    std::size_t block_idx,
                    std::shared_ptr<const core::Grid::Block> block);

                XCMultiKernelGenerator& _generator;
                std::unique_ptr<TransitionDensityIntegrator> _transitions;
                IntegrationGrid* _grid = nullptr;
                xc::XCFunctional _xc_functional;
                BlockData _block_data;
                Queue& _queue;
                Result& _result;

                const la::Tensor3& _P;
                const std::vector<la::Tensor3>& _fake_P;
                Perturbation _perturbation;
                std::size_t _no_spins; // with a density of their own
            };

            std::deque<Integrator> m_integrators;
        };

        class XCMultiKernelGeneratorFactory: 
            public core::Factory<XCMultiKernelGenerator> {
        public:
            XCMultiKernelGeneratorFactory(
                std::shared_ptr<const grid::GridFactory>,
                std::shared_ptr<const core::AOValueEngineFactory>,
                xc::XCFunctional xc_functional,
                std::size_t max_cache_size,
                bool grid_response = true);

            Product make(std::shared_ptr<const core::System>) const;

        private:
            std::shared_ptr<const grid::GridFactory> _grid_factory;
            std::shared_ptr<const core::AOValueEngineFactory> _ao_value_engine_factory;
            xc::XCFunctional _xc_functional;
            std::size_t _max_cache_size;
            bool _grid_response;
        };
    }
}

#endif
