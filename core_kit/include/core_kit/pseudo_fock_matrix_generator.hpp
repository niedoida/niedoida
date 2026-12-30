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
            std::vector<std::size_t>
            density_irreps(const std::vector<la::Tensor3>& P) const;

            std::shared_ptr<const System> m_system;
            BasisSetInfo m_bs_info;

            // The densities as the contraction with the integrals needs them.
            // The index of the density is the first one: an integral
            // multiplies the same element of all of them, which so are next
            // to each other in the memory.
            struct Densities {
                // of the spins; that of beta only if polarized
                la::Tensor3 P[2];
                // P_alpha + P_beta and its transpose
                la::Tensor3 total;
                bool polarized = false;
                // for each density 1 if it is symmetric, -1 if it is
                // antisymmetric; empty unless all are one or the other
                std::vector<int> parities;
            };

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
                    const Densities& densities,
                    const Eigen::MatrixXd& max_P_shells,
                    Batch& batch,
                    const BasisSetInfo& bs_info);

                void reset();
                void run();

                // The index of the density is the first one, as in Densities.
                // The Coulomb matrices are m_J + m_J^T. The exchange
                // matrices are m_K, or, for densities with parities,
                // m_K + parity * m_K^T.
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

                template <bool coulomb, bool exchange, bool parities>
                void partial_update(
                    const Request& request,
                    double max_P,
                    double weight);
    
                template <bool coulomb, bool exchange, bool parities>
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

                const Prescreening& m_prescreening;
                const Densities& m_densities;
                std::vector<Request> m_requests;
                Eigen::MatrixXd m_buf;
                std::unique_ptr<double[]> m_max_P;
                std::unique_ptr<double[]> m_weight;
                const Eigen::MatrixXd& m_max_P_shells;
                Batch& m_batch;
            };

            std::size_t m_no_matrices;
            Densities m_densities;
            la::Tensor3 m_J;
            la::Tensor3 m_K[2];
    
            mutable Eigen::MatrixXd m_current_J;
            mutable Eigen::MatrixXd m_current_K[2];
    
            Eigen::MatrixXd m_max_P_shells;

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
            Spin t = (m_densities.polarized ? s : SPIN_ALPHA);

            m_current_K[t] = la::slice(m_K[t], i);
            
            return m_current_K[t];
        }

        template <bool coulomb, bool exchange, bool parities>
        inline
        void PseudoFockMultiMatrixGenerator::WorkHorse::contract_integral(
            unsigned i, 
            unsigned j, 
            unsigned k, 
            unsigned l, 
            double g)
        {
            // y(., p, q) += c * x(., r, s)
            const auto add = [](la::Tensor3& y, unsigned p, unsigned q,
                                double c,
                                const la::Tensor3& x, unsigned r, unsigned s) {
                const Eigen::Index n = y.dimension(0), nb = y.dimension(1);
                Eigen::Map<Eigen::VectorXd>(y.data() + n * (p + nb * q), n)
                    .noalias() += c * Eigen::Map<const Eigen::VectorXd>(
                                          x.data() + n * (r + nb * s), n);
            };

            if constexpr (coulomb) {
                add(m_J, i, j, g, m_densities.total, k, l);
                add(m_J, k, l, g, m_densities.total, i, j);
            }

            if constexpr (exchange)
                for (int s = SPIN_ALPHA;
                     s <= (m_densities.polarized ? SPIN_BETA : SPIN_ALPHA);
                     ++s) {
                    const la::Tensor3& P = m_densities.P[s];
                    la::Tensor3& K = m_K[s];

                    add(K, i, k, -g, P, j, l);
                    add(K, i, l, -g, P, j, k);
                    add(K, j, k, -g, P, i, l);
                    add(K, j, l, -g, P, i, k);

                    if constexpr (!parities) {
                        add(K, k, i, -g, P, l, j);
                        add(K, l, i, -g, P, k, j);
                        add(K, k, j, -g, P, l, i);
                        add(K, l, j, -g, P, k, i);
                    }
                }
        }

    }
}

#endif
