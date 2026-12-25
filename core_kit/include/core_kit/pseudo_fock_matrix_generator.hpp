/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_PSEUDO_FOCK_MATRIX_GENERATOR_HPP
#define NIEDOIDA_CORE_KIT_PSEUDO_FOCK_MATRIX_GENERATOR_HPP

#include "core_kit/system.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/fock_matrix_generator_factory.hpp"
#include "core_kit/integral_cache.hpp"
#include "core_kit/symmetric_shell_pairs.hpp"
#include "core_kit/symmetry_data.hpp"
#include <deque>
#include <optional>
#include <vector>
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {

    namespace core {

        Eigen::MatrixXd pseudo_density_matrix(
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::MatrixXd& ci_coeffs);

        class PseudoFockMatrixGenerator {
        public:
            PseudoFockMatrixGenerator(
                std::shared_ptr<const System>,
                std::unique_ptr<TwoElectronIntegralEngine>,
                double treshold);

            void set_density_matrix(const Eigen::MatrixXd&,
                                    const Eigen::MatrixXd&);

            const Eigen::MatrixXd& coulomb_matrix() const;
            const Eigen::MatrixXd& exchange_matrix(Spin) const;

        private:
            void update();

            void update_task(
                const Eigen::MatrixXd P[2],
                unsigned long begin, 
                unsigned long end,
                ShellQuartetIndexGenerator& i);

            void partial_update(
                const Eigen::MatrixXd P[2],
                const Request& request,
                double max_P);

            void contract_integral(
                const Eigen::MatrixXd P[2],
                unsigned i, 
                unsigned j, 
                unsigned k, 
                unsigned l, 
                double g);

            double max_P(const ShellQuartetIndex&) const;

            void reduce();

            void set_max_P_shells(
                const Eigen::MatrixXd P[2]);

            std::shared_ptr<const System> m_system;
            BasisSetInfo m_bs_info;
            std::unique_ptr<TwoElectronIntegralEngine> m_2ie;
            const double m_treshold;

            SchwartzEstimator m_schwartz;

            const std::size_t m_max_no_requests;
            std::vector<Request> m_requests;
            Eigen::MatrixXd m_buf;
            std::unique_ptr<double[]> m_max_P;

            unsigned long m_no_shell_quartets;
    
            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_J;
            Eigen::MatrixXd m_K[2];

            Eigen::MatrixXd m_max_P_shells;
        };

        /**
         * @brief J and K matrices of several densities at a time, which
         * need not be symmetric.
         *
         * If each of the densities belongs to one irrep of the subgroup H
         * of the symmetry of the SCF (System::scf_symmetry), the same for
         * both spins, only the distinct shell quartets of H are used. The
         * contributions of the images of a quartet under H are those of
         * the quartet times the characters of the irrep, so the sum over
         * the distinct quartets, with their weights, is projected onto the
         * irrep. The irreps of the densities may be different.
         */
        class PseudoFockMultiMatrixGenerator {
        public:
            /// The Coulomb matrix is that of the electron repulsion 1 / r, the
            /// exchange matrix that of the operator exchange, with its
            /// coefficients.  The integrals are common to both unless the
            /// two operators differ.
            PseudoFockMultiMatrixGenerator(
                std::shared_ptr<const System>,
                std::shared_ptr<const TwoElectronIntegralEngineFactory> two_e_ie_factory,
                double treshold,
                const TwoElectronOperator& exchange = {});

            void set_density_matrix(const std::vector<la::Tensor3>&);

            Eigen::MatrixXd coulomb_matrix(std::size_t) const;
            Eigen::MatrixXd exchange_matrix(std::size_t, Spin) const;

            /// whether the last build used the distinct quartets of H only
            bool used_distinct_quartets() const { return !m_irreps.empty(); }

        private:
            void update();
            void reduce();
            void project();
            void set_max_P_shells();
            // the irreps of H of the densities, if they all have one
            std::vector<std::size_t> density_irreps() const;

            std::shared_ptr<const System> m_system;
            BasisSetInfo m_bs_info;

            struct Prescreening {
                Prescreening(double t, const System& s, const TwoElectronIntegralEngine& ie):
                    threshold(t), schwartz(s, ie) {}

                const double threshold;
                const SchwartzEstimator schwartz;
            };

            Prescreening m_prescreening;

            SymmetricShellPairs m_pairs;
            // of the densities; empty if all the quartets are used
            std::vector<std::size_t> m_irreps;

            // of the integrals of the exchange operator, if it is not 1 / r
            // (those of 1 / r are in the cache of the system)
            std::shared_ptr<IntegralCache> m_exchange_cache;

            struct Batch {
                explicit Batch(const SymmetricShellPairs& pairs):
                    sq(pairs, false), begin(0), end(sq.count()) {}

                std::mutex mutex;

                DistinctShellQuartetIndexGenerator sq;
                unsigned long begin;
                unsigned long end;
            };

            Batch m_batch;

            class WorkHorse {
            public:
                WorkHorse(
                    std::shared_ptr<const System> system,
                    std::unique_ptr<TwoElectronIntegralEngine> ie,
                    IntegralCache* cache,
                    // null if exchange has the integrals in common with
                    // the Coulomb matrix
                    std::unique_ptr<TwoElectronIntegralEngine> exchange_ie,
                    IntegralCache* exchange_cache,
                    const Prescreening& prescreening,
                    const la::Tensor3* const P,
                    const Eigen::MatrixXd& max_P_shells,
                    Batch& batch,
                    const BasisSetInfo& bs_info);

                void reset(bool polarized);
                void run();

                la::Tensor3 m_J;
                la::Tensor3 m_K[2];

            private:
                double max_P(const ShellQuartetIndex&) const;

                void calc(const TwoElectronIntegralEngine& ie,
                          IntegralCache* cache);

                // the contributions of a shell quartet to the Coulomb or
                // the exchange matrices, or to both
                template <bool coulomb, bool exchange>
                void partial_update(
                    const Request& request,
                    double max_P,
                    double weight);
    
                template <bool coulomb, bool exchange>
                void contract_integral(
                    const unsigned i, 
                    const unsigned j, 
                    const unsigned k, 
                    const unsigned l, 
                    const double g);

                BasisSetInfo m_bs_info;

                std::unique_ptr<TwoElectronIntegralEngine> m_2ie;
                std::unique_ptr<TwoElectronIntegralEngine> m_exchange_2ie;
                std::size_t m_max_no_requests;

                IntegralCache* m_cache;
                IntegralCache* m_exchange_cache;

                bool m_polarized;
                bool m_incremental;
                const Prescreening& m_prescreening;
                const la::Tensor3* m_P;
                std::vector<Request> m_requests;
                Eigen::MatrixXd m_buf;
                std::unique_ptr<double[]> m_max_P;
                std::unique_ptr<double[]> m_weight;
                const Eigen::MatrixXd& m_max_P_shells;
                Batch& m_batch;
                std::size_t m_no_matrices;
            };

            std::size_t m_no_matrices;
            la::Tensor3 m_P[2];
            la::Tensor3 m_J;
            la::Tensor3 m_K[2];
    
            mutable Eigen::MatrixXd m_current_J;
            mutable Eigen::MatrixXd m_current_K[2];
    
            Eigen::MatrixXd m_max_P_shells;

            bool m_polarized;

            std::mutex m_state_mutex;
            std::condition_variable m_state_change;
            
            std::deque<WorkHorse> m_workhorses;
        };

        inline
        const Eigen::MatrixXd&
        PseudoFockMatrixGenerator::coulomb_matrix() const
        {
            return m_J;
        }

        inline
        const Eigen::MatrixXd&
        PseudoFockMatrixGenerator::exchange_matrix(Spin s) const
        {
            return m_K[s];
        }

        inline
        void PseudoFockMatrixGenerator::contract_integral(
            const Eigen::MatrixXd P[2],
            unsigned i, 
            unsigned j, 
            unsigned k, 
            unsigned l, 
            double g)
        {
            m_J(i, j) += 
                g * (P[SPIN_ALPHA](k, l) + P[SPIN_BETA](k, l) +
                     P[SPIN_ALPHA](l, k) + P[SPIN_BETA](l, k));
        
            m_J(j, i) += 
                g * (P[SPIN_ALPHA](k, l) + P[SPIN_BETA](k, l) +
                     P[SPIN_ALPHA](l, k) + P[SPIN_BETA](l, k));

            m_J(k, l) += 
                g * (P[SPIN_ALPHA](i, j) + P[SPIN_BETA](i, j) +
                     P[SPIN_ALPHA](j, i) + P[SPIN_BETA](j, i));

            m_J(l, k) += 
                g * (P[SPIN_ALPHA](i, j) + P[SPIN_BETA](i, j) +
                     P[SPIN_ALPHA](j, i) + P[SPIN_BETA](j, i));

            for (int s = SPIN_ALPHA; s <= SPIN_BETA; ++s) {
                m_K[s](i, k) -= P[s](j, l) * g;
                m_K[s](k, i) -= P[s](l, j) * g;
                m_K[s](i, l) -= P[s](j, k) * g;
                m_K[s](l, i) -= P[s](k, j) * g;
                m_K[s](j, k) -= P[s](i, l) * g;
                m_K[s](k, j) -= P[s](l, i) * g;
                m_K[s](j, l) -= P[s](i, k) * g;
                m_K[s](l, j) -= P[s](k, i) * g;
            }
        }

        inline
        Eigen::MatrixXd
        PseudoFockMultiMatrixGenerator::coulomb_matrix(std::size_t i) const
        {
            m_current_J = la::slice(m_J, i);
            
            return m_current_J;
        }

        inline
        Eigen::MatrixXd
        PseudoFockMultiMatrixGenerator::exchange_matrix(std::size_t i, Spin s) const
        {
            Spin t = (m_polarized ? s : SPIN_ALPHA);

            m_current_K[t] = la::slice(m_K[t], i);
            
            return m_current_K[t];
        }

        template <bool coulomb, bool exchange>
        inline
        void PseudoFockMultiMatrixGenerator::WorkHorse::contract_integral(
            unsigned i, 
            unsigned j, 
            unsigned k, 
            unsigned l, 
            double g)
        {
            if(!m_polarized) {
                if constexpr (coulomb) {
                    la::tube(m_J, i, j) += 2 * g * la::tube(m_P[SPIN_ALPHA], k, l);
                    la::tube(m_J, j, i) += 2 * g * la::tube(m_P[SPIN_ALPHA], k, l);
                    la::tube(m_J, i, j) += 2 * g * la::tube(m_P[SPIN_ALPHA], l, k);
                    la::tube(m_J, j, i) += 2 * g * la::tube(m_P[SPIN_ALPHA], l, k);
                    la::tube(m_J, k, l) += 2 * g * la::tube(m_P[SPIN_ALPHA], i, j);
                    la::tube(m_J, l, k) += 2 * g * la::tube(m_P[SPIN_ALPHA], i, j);
                    la::tube(m_J, k, l) += 2 * g * la::tube(m_P[SPIN_ALPHA], j, i);
                    la::tube(m_J, l, k) += 2 * g * la::tube(m_P[SPIN_ALPHA], j, i);
                }
                if constexpr (exchange) {
                    la::tube(m_K[SPIN_ALPHA], i, k) -= g * la::tube(m_P[SPIN_ALPHA], j, l);
                    la::tube(m_K[SPIN_ALPHA], k, i) -= g * la::tube(m_P[SPIN_ALPHA], l, j);
                    la::tube(m_K[SPIN_ALPHA], i, l) -= g * la::tube(m_P[SPIN_ALPHA], j, k);
                    la::tube(m_K[SPIN_ALPHA], l, i) -= g * la::tube(m_P[SPIN_ALPHA], k, j);
                    la::tube(m_K[SPIN_ALPHA], j, k) -= g * la::tube(m_P[SPIN_ALPHA], i, l);
                    la::tube(m_K[SPIN_ALPHA], k, j) -= g * la::tube(m_P[SPIN_ALPHA], l, i);
                    la::tube(m_K[SPIN_ALPHA], j, l) -= g * la::tube(m_P[SPIN_ALPHA], i, k);
                    la::tube(m_K[SPIN_ALPHA], l, j) -= g * la::tube(m_P[SPIN_ALPHA], k, i);
                }
            } else {
                if constexpr (coulomb) {
                    la::tube(m_J, i, j) += g * la::tube(m_P[SPIN_ALPHA], k, l);
                    la::tube(m_J, j, i) += g * la::tube(m_P[SPIN_ALPHA], k, l);
                    la::tube(m_J, i, j) += g * la::tube(m_P[SPIN_ALPHA], l, k);
                    la::tube(m_J, j, i) += g * la::tube(m_P[SPIN_ALPHA], l, k);
                    la::tube(m_J, k, l) += g * la::tube(m_P[SPIN_ALPHA], i, j);
                    la::tube(m_J, l, k) += g * la::tube(m_P[SPIN_ALPHA], i, j);
                    la::tube(m_J, k, l) += g * la::tube(m_P[SPIN_ALPHA], j, i);
                    la::tube(m_J, l, k) += g * la::tube(m_P[SPIN_ALPHA], j, i);

                    la::tube(m_J, i, j) += g * la::tube(m_P[SPIN_BETA], k, l);
                    la::tube(m_J, j, i) += g * la::tube(m_P[SPIN_BETA], k, l);
                    la::tube(m_J, i, j) += g * la::tube(m_P[SPIN_BETA], l, k);
                    la::tube(m_J, j, i) += g * la::tube(m_P[SPIN_BETA], l, k);
                    la::tube(m_J, k, l) += g * la::tube(m_P[SPIN_BETA], i, j);
                    la::tube(m_J, l, k) += g * la::tube(m_P[SPIN_BETA], i, j);
                    la::tube(m_J, k, l) += g * la::tube(m_P[SPIN_BETA], j, i);
                    la::tube(m_J, l, k) += g * la::tube(m_P[SPIN_BETA], j, i);
                }
                if constexpr (exchange) {
                    la::tube(m_K[SPIN_ALPHA], i, k) -= g * la::tube(m_P[SPIN_ALPHA], j, l);
                    la::tube(m_K[SPIN_ALPHA], k, i) -= g * la::tube(m_P[SPIN_ALPHA], l, j);
                    la::tube(m_K[SPIN_ALPHA], i, l) -= g * la::tube(m_P[SPIN_ALPHA], j, k);
                    la::tube(m_K[SPIN_ALPHA], l, i) -= g * la::tube(m_P[SPIN_ALPHA], k, j);
                    la::tube(m_K[SPIN_ALPHA], j, k) -= g * la::tube(m_P[SPIN_ALPHA], i, l);
                    la::tube(m_K[SPIN_ALPHA], k, j) -= g * la::tube(m_P[SPIN_ALPHA], l, i);
                    la::tube(m_K[SPIN_ALPHA], j, l) -= g * la::tube(m_P[SPIN_ALPHA], i, k);
                    la::tube(m_K[SPIN_ALPHA], l, j) -= g * la::tube(m_P[SPIN_ALPHA], k, i);
        
                    la::tube(m_K[SPIN_BETA], i, k) -= g * la::tube(m_P[SPIN_BETA], j, l);
                    la::tube(m_K[SPIN_BETA], k, i) -= g * la::tube(m_P[SPIN_BETA], l, j);
                    la::tube(m_K[SPIN_BETA], i, l) -= g * la::tube(m_P[SPIN_BETA], j, k);
                    la::tube(m_K[SPIN_BETA], l, i) -= g * la::tube(m_P[SPIN_BETA], k, j);
                    la::tube(m_K[SPIN_BETA], j, k) -= g * la::tube(m_P[SPIN_BETA], i, l);
                    la::tube(m_K[SPIN_BETA], k, j) -= g * la::tube(m_P[SPIN_BETA], l, i);
                    la::tube(m_K[SPIN_BETA], j, l) -= g * la::tube(m_P[SPIN_BETA], i, k);
                    la::tube(m_K[SPIN_BETA], l, j) -= g * la::tube(m_P[SPIN_BETA], k, i);
                }
            }
        }

    }
}

#endif
