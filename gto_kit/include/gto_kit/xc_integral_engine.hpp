/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GTO_KIT_XC_INTEGRAL_ENGINE_HPP
#define NIEDOIDA_GTO_KIT_XC_INTEGRAL_ENGINE_HPP

#include "core_kit/integral_engine.hpp"
#include "core_kit/ao_value_engine_factory.hpp"

#include "grid_kit/grid_integral_implementation.hpp"
#include "core_kit/system.hpp"
#include "core_kit/grid.hpp"
#include "xc_kit/xc_functional.hpp"

#include <memory>
#include <map>
#include <atomic>
#include <mutex>
#include <queue>

#include <deque>
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace gto {
        class XCIntegralEngine: 
            public core::QuasiOneElectronIntegralEngine {
        public:
            XCIntegralEngine(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<core::Grid> grid,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                xc::LocalXCFunctional xc_functional,
                std::size_t max_cache_size,
                bool grid_response = true);

            XCIntegralEngine(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<core::Grid> grid,
                std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory,
                xc::GGAXCFunctional xc_functional,
                std::size_t max_cache_size,
                bool grid_response = true);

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
             
            
        protected:
            typedef std::map<
                std::size_t, 
                std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData> > BlockAODataCache;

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

            void update();
            void reduce();
                
            void update_dC();
            void reduce_dC();

            std::shared_ptr<const core::System> m_system;
            core::BasisSetInfo m_bs_info;
            std::unique_ptr<core::Grid> m_grid;

            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_P_for_CPHF[2];
            bool m_polarized;
            bool m_grid_response;

            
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
                    xc::LocalXCFunctional lda_functional,
                    xc::GGAXCFunctional gga_functional,
                    std::unique_ptr<core::AOValueEngine> ao_value_engine,
                    Cache& cache,
                    Queue& queue,
                    Result& result,
                    const core::BasisSetInfo& bs_info,
                    bool grid_response):
                    grid::GridIntegralImplementation(system, std::move(ao_value_engine)),
                    _grid(grid),
                    _lda_functional(lda_functional),
                    _gga_functional(gga_functional),
                    _block_data(bs_info.m_no_contractions),
                    _cache(cache),
                    _queue(queue),
                    _result(result),
                    _bs_info(bs_info),
                    _contraction_atoms(bs_info.m_no_contractions),
                    _grid_response(grid_response),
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
                void run_dC();
                void energy_gradient();
                void matrix_core_gradient(const std::vector<unsigned>& atoms);

            private:
                void update_block_polarized(std::size_t b);
                void update_block_unpolarized(std::size_t b);
                
                void update_block_unpolarized_dC(std::size_t b);

                void gradient_update_block_unpolarized(std::size_t b);
                void gradient_update_block_polarized(std::size_t b);
                void add_block_gradient(const core::Grid::Block& block,
                                        const Eigen::MatrixXd& dc,
                                        const Eigen::VectorXd& e);
                
                void ks_matrix_core_gradient_update_block_polarized(const std::vector<unsigned>& atoms, std::size_t b);
                void ks_matrix_core_gradient_update_block_unpolarized(const std::vector<unsigned>& atoms, std::size_t b);
                void ks_matrix_core_gradient_update_block_unpolarized_gga(const std::vector<unsigned>& atoms, std::size_t b);

                std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData> get_block_data(
                    std::size_t block_idx,
                    std::shared_ptr<const core::Grid::Block> block,
                    unsigned deriv_order);

                const core::Grid& _grid;
                xc::LocalXCFunctional _lda_functional;
                xc::GGAXCFunctional _gga_functional;
                BlockData _block_data;
                Cache& _cache;
                Queue& _queue;
                Result& _result;
                core::BasisSetInfo _bs_info;
                // the atom of each contraction
                std::vector<std::size_t> _contraction_atoms;
                bool _grid_response;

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
