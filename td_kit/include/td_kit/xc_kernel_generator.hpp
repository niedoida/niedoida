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
#include "xc_kit/xc_functional.hpp"

#include <condition_variable>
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

        class XCMultiKernelGenerator: 
            private grid::GridIntegralImplementation {
        public:
            XCMultiKernelGenerator(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<core::Grid> grid,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                xc::XCFunctional xc_functional,
                std::size_t max_cache_size,
                bool grid_response = true);

            // How the densities of the two spins change.
            enum class Perturbation {
                SINGLET,       // both by the same density
                TRIPLET,       // alpha by a density and beta by its negative
                SPIN_RESOLVED  // each by its own density
            };

            /*
             * Integrates the XC kernel of the ground-state spin densities
             * P_alpha, P_beta (per-spin density matrices) with the
             * perturbation densities fake_P[spin] (n slices each), which
             * gives the first-order XC potentials of perturbation n,
             *
             *   dV_s = f_s,alpha d(rho_alpha) + f_s,beta d(rho_beta).
             *
             * SINGLET and TRIPLET need a closed shell (P_alpha equal to
             * P_beta) and use only fake_P[SPIN_ALPHA], the change of the
             * alpha density.  dV_alpha is then f_aa + f_ab or f_aa - f_ab
             * applied to it.
             */
            void set_density_matrix(
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& P_beta,
                const std::vector<la::Tensor3>& fake_P,
                Perturbation perturbation);

            // dV_s of perturbation n (valid while *this lives); dV_beta only
            // of SPIN_RESOLVED ones, as it is dV_alpha for SINGLET and
            // -dV_alpha for TRIPLET
            Eigen::Map<const Eigen::MatrixXd> response_potential(std::size_t, core::Spin) const;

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
             * Both are integrated point by point on the grid.  The third
             * derivatives of the functional are central differences of its
             * analytic second derivatives in the ground-state density and
             * its gradient, with steps relative to their values at each
             * point; points with a ground-state density below 1e-10 are
             * skipped.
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
            void update();
            void reduce();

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
            std::unique_ptr<core::Grid> m_grid;
            std::shared_ptr<const core::AOValueEngineFactory> m_ao_value_engine_factory;
            xc::XCFunctional m_xc_functional;
            bool m_grid_response;

            // the potential (P null) or the gradient of excitation_*
            void excitation_terms(const Eigen::MatrixXd& D,
                                  const Eigen::MatrixXd* P,
                                  const Eigen::MatrixXd& X,
                                  const std::vector<unsigned>& atoms,
                                  Eigen::MatrixXd& result) const;

            Perturbation m_perturbation;
            Cache m_cache;
            Queue m_queue;

            std::size_t m_no_matrices;

            la::Tensor3 m_P;
            std::vector<la::Tensor3> m_fake_P;

            // What the potentials need of the ground state at the points of
            // a block (a row per point): 1, 7 or 10 numbers per point for a
            // closed shell with an LDA, GGA or meta-GGA functional, and 3,
            // 24 or 37 spin resolved.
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
                // xc_multi_kernel_generator.cpp).  Of the symmetric
                // matrices, the lower triangles row by row.
                Eigen::MatrixXd first;
                Eigen::MatrixXd second;
            };

            // The ground state in each block of the grid, or null where this
            // process has not needed it yet.  The iterations of the solvers
            // differ in the perturbation densities only, so it is kept until
            // m_P or m_perturbation change.
            std::vector<std::unique_ptr<const BlockGroundState>>
                m_ground_states;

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
                    std::shared_ptr<const core::System> system, 
                    const core::Grid& grid,
                    xc::XCFunctional xc_functional,
                    std::unique_ptr<core::AOValueEngine> ao_value_engine,
                    const la::Tensor3& P,
                    const std::vector<la::Tensor3>& fake_P,
                    std::vector<std::unique_ptr<const BlockGroundState>>&
                        ground_states,
                    Cache& cache,
                    Queue& queue,
                    Result& result):
                    grid::GridIntegralImplementation(system, std::move(ao_value_engine)),
                    _grid(grid),
                    _xc_functional(xc_functional),
                    _block_data(m_bs_info.m_no_contractions),
                    _cache(cache),
                    _queue(queue),
                    _result(result),
                    _P(P),
                    _fake_P(fake_P),
                    _ground_states(ground_states),
                    _cycle(0) {}

                void reset(Perturbation perturbation);
                void run();
                
            private:
                void update_block(std::size_t b);

                // from the density matrix in _block_data
                std::unique_ptr<const BlockGroundState> make_ground_state(
                    const core::Grid::Block& block,
                    const BlockAOData& data) const;

                void integrate_block(
                    const BlockAOData& data,
                    const BlockGroundState& ground_state);

                std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData> get_block_data(
                    std::size_t block_idx,
                    std::shared_ptr<const core::Grid::Block> block);

                const core::Grid& _grid;
                xc::XCFunctional _xc_functional;
                BlockData _block_data;
                Cache& _cache;
                Queue& _queue;
                Result& _result;

                const la::Tensor3& _P;
                const std::vector<la::Tensor3>& _fake_P;
                std::vector<std::unique_ptr<const BlockGroundState>>&
                    _ground_states;
                Perturbation _perturbation;
                std::size_t _no_spins; // with a density of their own
                unsigned _cycle;
                std::size_t _no_matrices;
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
