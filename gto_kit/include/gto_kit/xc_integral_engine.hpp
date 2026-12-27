/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GTO_KIT_XC_INTEGRAL_ENGINE_HPP
#define NIEDOIDA_GTO_KIT_XC_INTEGRAL_ENGINE_HPP

#include "core_kit/integral_engine.hpp"
#include "core_kit/ao_value_engine_factory.hpp"

#include "grid_kit/grid_integral_implementation.hpp"
#include "grid_kit/vv10.hpp"
#include "core_kit/system.hpp"
#include "core_kit/grid.hpp"
#include "xc_kit/xc_functional.hpp"

#include <functional>
#include <memory>
#include <map>
#include <atomic>
#include <mutex>
#include <optional>
#include <queue>

#include <deque>
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace gto {
        class XCIntegralEngine: 
            public core::QuasiOneElectronIntegralEngine {
        public:
            // The values of the basis functions are kept for the next
            // density matrix as long as they take no more than
            // max_cache_size bytes; without it see default_cache_limit().
            // other_caches is what the caches of the other integrals may
            // take, which are not full yet when this one is.
            //
            // The energies and matrices of non_local, a VV10IntegralEngine,
            // are added to those of the functional.
            XCIntegralEngine(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<core::Grid> grid,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                const xc::XCFunctional& xc_functional,
                std::optional<std::size_t> max_cache_size,
                bool grid_response = true,
                std::unique_ptr<core::QuasiOneElectronIntegralEngine> non_local = nullptr,
                std::size_t other_caches = 0);

            void set_density_matrix(
                const Eigen::MatrixXd&,
                const Eigen::MatrixXd&);
                
            void set_density_matrix_for_CPHF(
                const Eigen::MatrixXd&,
                const Eigen::MatrixXd&,
                const Eigen::MatrixXd&,
                const Eigen::MatrixXd&);
                
            void calc_matrix_core_gradient( const Eigen::MatrixXd& P, const std::vector<unsigned>& atoms);

            const Eigen::MatrixXd& integrals(core::Spin) const;
            const Eigen::MatrixXd& integrals_dC(core::Spin) const;
            double energy() const;

            // Derivatives of the exchange-correlation energy with respect to
            // the coordinates of atoms (3 x atoms.size()) at fixed density
            // matrices (set by set_density_matrix(), spin polarized or
            // not).  With grid_response, the grid points move with their
            // atoms and the derivatives of their weights are included,
            // which makes the gradient consistent with the energy computed
            // on the grid; otherwise the grid is fixed in space.
            Eigen::MatrixXd energy_gradient(const std::vector<unsigned>& atoms) ;
            const std::vector<la::Tensor3>& matrix_core_gradient() const;

            void release_cache() override;

            // The default limit of the cache that holds held bytes, when
            // available bytes can still be taken: half of the two together
            // less reserve, no more than max_default_cache_limit, and 64 MB
            // if it is not known what is available.  The cache looks again
            // as it grows, and before every pass over the grid, when it
            // gives back what is above the limit.  So k programs that share
            // the memory end with 1 / (k + 1) of it each, whichever was the
            // first, and as much is left.
            static std::size_t
            default_cache_limit(std::optional<std::size_t> available,
                                std::size_t held,
                                std::size_t reserve);

            static constexpr std::size_t max_default_cache_limit =
                std::size_t(4) << 30;

            // The reserve for a basis set of no_functions.  The cache is
            // filled in the first cycle of the SCF, when the threads have
            // their matrices.  To come are 9 cycles of DIIS, 4 matrices
            // each, and copies: 64 matrices.  Every thread has 16 MB for
            // the block it works on.  The caches of the other integrals go
            // on growing with the later Fock matrices, how much is not
            // known: they count in full.
            static std::size_t cache_reserve(std::size_t no_functions,
                                             std::size_t no_threads,
                                             std::size_t other_caches)
            {
                return 64 * no_functions * no_functions * sizeof(double) +
                       (no_threads << 24) + other_caches;
            }

        protected:
            typedef std::map<
                std::size_t, 
                std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData> > BlockAODataCache;

            struct Cache {
                Cache(std::optional<std::size_t> max_size, std::size_t other_caches):
                    by_default(!max_size),
                    other_caches(other_caches),
                    limit(max_size.value_or(0)),
                    size(0),
                    no_hits(0),
                    no_misses(0) {}

                // Whether a block of n bytes fits; the caller holds mutex.
                bool has_room(std::size_t n);

                // Finds the default limit and drops the blocks above it.
                void shrink();

                std::mutex mutex;

                // whether the limit is the default one, for which
                // run_integrators() sets the share of the memory of the
                // machine that falls to this process and the reserve
                const bool by_default;
                const std::size_t other_caches;
                double share = 0;
                std::size_t reserve = 0;
                // the size up to which limit holds
                std::size_t checked_size = 0;

                std::size_t limit;
                std::size_t size;

                BlockAODataCache data;

                // the blocks found in the cache and those computed, by this
                // process, and of all the processes (set by reduce())
                std::atomic<unsigned long> no_hits;
                std::atomic<unsigned long> no_misses;
                unsigned long total_no_hits = 0;
                unsigned long total_no_misses = 0;

                std::optional<std::size_t> logged_size;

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

            // The density at the points of the grid, and the energy and its
            // derivatives there, of a functional that is not a function of
            // the density at the point: VV10.
            struct PointData {
                // the first point of each block
                std::vector<Eigen::Index> first_point;
                // the density of all electrons and the square of its
                // gradient, 2 x the number of points
                Eigen::MatrixXd density;
                // grid::VV10::NO_VALUES x the number of points
                Eigen::MatrixXd values;
            };

            struct Result {
                std::mutex mutex;
                Eigen::MatrixXd xc_ints[2];
                Eigen::MatrixXd xc_ints_dC[2];
                double energy;
                double density_integral;
                // 3 x the number of atoms of the system
                Eigen::MatrixXd energy_gradient;
                std::vector<la::Tensor3> ks_matrix_core_gradient;
            };

            Result m_result;

            // The engine of a functional given by point_data, which the
            // derived class fills in.  The closed-shell code reads it.
            XCIntegralEngine(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<core::Grid> grid,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                std::unique_ptr<PointData> point_data,
                std::optional<std::size_t> max_cache_size,
                bool grid_response,
                std::size_t other_caches);

            class Integrator;

            void make_integrators(const core::AOValueEngineFactory&);

            // writes the limit and the size when they are new
            void log_cache_size();

            // Has all threads run work, which takes the numbers of the blocks
            // from m_queue until it is empty, for those of the no_blocks
            // blocks that fall to this process.
            void run_integrators(
                std::size_t no_blocks,
                const std::function<void(Integrator&)>& work);

            void update();
            void reduce();
                
            void update_dC();
            void reduce_dC();

            std::shared_ptr<const core::System> m_system;
            core::BasisSetInfo m_bs_info;
            std::unique_ptr<core::Grid> m_grid;
            const xc::XCFunctional m_xc_functional;

            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_P_for_CPHF[2];
            bool m_polarized;
            bool m_grid_response;

            // null unless the functional is given by it
            std::unique_ptr<PointData> m_point_data;

            std::unique_ptr<core::QuasiOneElectronIntegralEngine> m_non_local;

            struct BlockData {
                BlockData(std::size_t no_contractions):
                    b2g_map(new std::size_t [no_contractions]),
                    indices(new std::size_t [no_contractions]) {}

                std::unique_ptr<std::size_t[]> b2g_map;
                std::unique_ptr<std::size_t[]> indices;
                Eigen::MatrixXd P[2];
                Eigen::MatrixXd P_for_CPHF[2];
                Eigen::MatrixXd xc_ints[2];
                Eigen::MatrixXd xc_ints_dC[2];
            };

            class Integrator: private grid::GridIntegralImplementation {
            public:
                Integrator(
                    std::shared_ptr<const core::System> system, 
                    const core::Grid& grid,
                    const xc::XCFunctional& functional,
                    std::unique_ptr<core::AOValueEngine> ao_value_engine,
                    Cache& cache,
                    Queue& queue,
                    Result& result,
                    const core::BasisSetInfo& bs_info,
                    bool grid_response,
                    PointData* point_data):
                    grid::GridIntegralImplementation(system, std::move(ao_value_engine)),
                    _grid(grid),
                    _functional(functional),
                    _block_data(bs_info.m_no_contractions),
                    _cache(cache),
                    _queue(queue),
                    _result(result),
                    _bs_info(bs_info),
                    _contraction_atoms(bs_info.m_no_contractions),
                    _grid_response(grid_response),
                    _point_data(point_data),
                    _cycle(0)
                {
                    for (std::size_t a = 0; a < bs_info.m_no_atoms; ++a)
                        std::fill_n(
                            _contraction_atoms.begin() +
                                bs_info.m_first_contraction_in_atom[a],
                            bs_info.m_no_contractions_in_atom[a],
                            a);
                }

                void reset(const Eigen::MatrixXd* const P, bool polarized);
                void reset(const Eigen::MatrixXd* const P, const Eigen::MatrixXd* const P_for_CPHF, bool polarized);
                void run();
                void density();
                void run_dC();
                void energy_gradient();
                void matrix_core_gradient(const std::vector<unsigned>& atoms);

            private:
                // The energy density and its first derivatives at point p of
                // block b, x the variables of the functional there.
                xc::XCFunctionalData evaluate(std::size_t b,
                                              Eigen::Index p,
                                              const xc::XCVariables& x) const;

                bool needs_gradient() const
                {
                    return _point_data || _functional.needs_gradient();
                }

                void density_block(std::size_t b);

                void update_block_polarized(std::size_t b);
                void update_block_unpolarized(std::size_t b);
                
                void update_block_unpolarized_dC(std::size_t b);

                void gradient_update_block_unpolarized(std::size_t b);
                void gradient_update_block_polarized(std::size_t b);
                void add_block_gradient(const core::Grid::Block& block,
                                        const Eigen::MatrixXd& dc,
                                        const Eigen::VectorXd& e,
                                        const Eigen::Vector3d& dr = Eigen::Vector3d::Zero());
                
                void ks_matrix_core_gradient_update_block_polarized(const std::vector<unsigned>& atoms, std::size_t b);
                void ks_matrix_core_gradient_update_block_unpolarized(const std::vector<unsigned>& atoms, std::size_t b);
                void ks_matrix_core_gradient_update_block_unpolarized_gga(const std::vector<unsigned>& atoms, std::size_t b);

                std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData> get_block_data(
                    std::size_t block_idx,
                    std::shared_ptr<const core::Grid::Block> block,
                    unsigned deriv_order);

                const core::Grid& _grid;
                const xc::XCFunctional _functional;
                BlockData _block_data;
                Cache& _cache;
                Queue& _queue;
                Result& _result;
                core::BasisSetInfo _bs_info;
                // the atom of each contraction
                std::vector<std::size_t> _contraction_atoms;
                bool _grid_response;
                PointData* const _point_data;

                const Eigen::MatrixXd* _P;
                const Eigen::MatrixXd* _P_for_CPHF;
                bool _polarized;
                unsigned _cycle;
            };

            std::deque<Integrator> m_integrators;

            Cache m_cache;
            Queue m_queue;
        };

        inline
        const Eigen::MatrixXd& XCIntegralEngine::integrals(core::Spin s) const
        {
            return m_result.xc_ints[s];
        }
        
        inline
        const Eigen::MatrixXd& XCIntegralEngine::integrals_dC(core::Spin s) const
        {
            return m_result.xc_ints_dC[s];
        }

        inline
        double XCIntegralEngine::energy() const
        {
            return m_result.energy;
        }
        
        inline 
        const std::vector<la::Tensor3>& XCIntegralEngine::matrix_core_gradient() const
        {
           return m_result.ks_matrix_core_gradient;   
        }
    }
}

#endif
