/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_FOCK_MATRIX_GENERATOR_HPP
#define NIEDOIDA_CORE_KIT_FOCK_MATRIX_GENERATOR_HPP

#include <memory>

#include <boost/mpi.hpp>

#include <deque>

#include "core_kit/system.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/spin.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/integral_engine_factory.hpp"
#include "core_kit/integral_cache.hpp"
#include "core_kit/efield.hpp"
#include "core_kit/shell_quartet_index_generator.hpp"
#include "core_kit/significant_shell_quartet_index_generator.hpp"
#include "core_kit/symmetric_shell_pairs.hpp"
#include "core_kit/shell_ACD_index_generator.hpp"
#include "core_kit/shell_quartet_petite_list.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "core_kit/os1_integral_gradient_engine.hpp"
#include "core_kit/shell_quartet_blocks.hpp"
#include "core_kit/two_electron_operator.hpp"

#include "misc_kit/threadpool.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {

    namespace core {

        class MatrixGenerator {
        public:

            virtual ~MatrixGenerator()
            {
            };

            virtual void set_density_matrix( const Eigen::MatrixXd&,
                                             const Eigen::MatrixXd&,
                                             bool incremental = false ) = 0;

        };

        class MatrixCoreGradientGenerator {
        public:

            virtual ~MatrixCoreGradientGenerator()
            {
            };


            virtual void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P )  = 0;
        };

        class JMatrixGenerator: virtual public MatrixGenerator {
        public:
            virtual const Eigen::MatrixXd& coulomb_matrix() const = 0;

            // The part of FockMatrixGenerator::energy_gradient due to the
            // repulsion of the electrons: the derivatives, at fixed density
            // matrices, of the Coulomb energy that belongs to the Coulomb
            // matrices of this generator and of the exchange energy with the
            // operator exchange.  Unless overridden, those of
            // core::two_electron_energy_gradient, all from exact integrals.
            virtual Eigen::MatrixXd two_electron_energy_gradient(
                std::shared_ptr<const System> system,
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& P_beta,
                const TwoElectronOperator& exchange,
                const std::vector<unsigned>& atoms );
        };

        class JMatrixCoreGradientGenerator: virtual public MatrixCoreGradientGenerator {
        public:
            virtual const std::vector<la::Tensor3>& coulomb_matrix_core_gradient() const = 0;
        };

        class KMatrixGenerator: virtual public MatrixGenerator {
        public:
            virtual const Eigen::MatrixXd& exchange_matrix( Spin ) const = 0;
        };

        class KMatrixCoreGradientGenerator: virtual public MatrixCoreGradientGenerator {
        public:
            virtual const std::vector<la::Tensor3>& exchange_matrix_core_gradient( ) const = 0;
        };

        class JKMatrixGenerator:
            virtual public JMatrixGenerator,
            virtual public KMatrixGenerator {
        };

        class JKMatrixCoreGradientGenerator:
            virtual public JMatrixCoreGradientGenerator,
            virtual public KMatrixCoreGradientGenerator {
        };

        class AggregateJKMatrixGenerator: public JKMatrixGenerator {
        public:

            AggregateJKMatrixGenerator(
                std::unique_ptr<JMatrixGenerator> j,
                std::unique_ptr<KMatrixGenerator> k ):
                _j( std::move( j ) ), _k( std::move( k ) )
            {
            }

            void set_density_matrix( const Eigen::MatrixXd& P_alpha,
                                     const Eigen::MatrixXd& P_beta,
                                     bool incremental = false )
            {
                _j->set_density_matrix( P_alpha, P_beta, incremental );
                _k->set_density_matrix( P_alpha, P_beta, incremental );
            }

            const Eigen::MatrixXd& coulomb_matrix() const
            {
                return _j->coulomb_matrix();
            }

            const Eigen::MatrixXd& exchange_matrix( Spin s ) const
            {
                return _k->exchange_matrix( s );
            }

            Eigen::MatrixXd two_electron_energy_gradient(
                std::shared_ptr<const System> system,
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& P_beta,
                const TwoElectronOperator& exchange,
                const std::vector<unsigned>& atoms ) override
            {
                return _j->two_electron_energy_gradient(
                    system, P_alpha, P_beta, exchange, atoms );
            }

        private:
            std::unique_ptr<JMatrixGenerator> _j;
            std::unique_ptr<KMatrixGenerator> _k;
        };

        class AggregateJKMatrixCoreGradientGenerator: public JKMatrixCoreGradientGenerator {
        public:

            AggregateJKMatrixCoreGradientGenerator(
                std::unique_ptr<JMatrixCoreGradientGenerator> dj,
                std::unique_ptr<KMatrixCoreGradientGenerator> dk ):
                _dj( std::move( dj ) ), _dk( std::move( dk ) )
            {
            }

            void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P ) {
                _dj->calc_matrix_core_gradient( atoms, P );
                _dk->calc_matrix_core_gradient( atoms, P );
            }

            const std::vector<la::Tensor3>& coulomb_matrix_core_gradient() const
            {
                return _dj->coulomb_matrix_core_gradient();
            }

            const std::vector<la::Tensor3>& exchange_matrix_core_gradient( ) const
            {
                return _dk->exchange_matrix_core_gradient( );
            }

        private:
            std::unique_ptr<JMatrixCoreGradientGenerator> _dj;
            std::unique_ptr<KMatrixCoreGradientGenerator> _dk;
        };

        class StandardJMatrixGenerator: public JMatrixGenerator {
        public:
            StandardJMatrixGenerator( std::shared_ptr<const System>,
                                      std::shared_ptr<const TwoElectronIntegralEngineFactory> two_e_ie_factory,
                                      double threshold,
                                      std::size_t cache_size,
                                      std::unique_ptr<ShellQuartetPetiteList> );

            void set_density_matrix( const Eigen::MatrixXd&,
                                     const Eigen::MatrixXd&,
                                     bool incremental = false );

            const Eigen::MatrixXd& coulomb_matrix() const;

            /// whether the last density matrix used the distinct shell
            /// quartets of a group of the symmetry of the SCF
            bool used_distinct_quartets() const { return m_pairs.distinct(); }

            /// the group the last density matrix was reduced with
            Reduction reduction() const { return m_pairs.reduction(); }

        private:
            void update( bool incremental );
            void set_max_P_shells( const std::size_t no_shells,
                                   const Eigen::MatrixXd& P );

            std::shared_ptr<const System> m_system;

            BasisSetInfo m_bs_info;

            struct Prescreening {

                Prescreening( double t, const System& s ):
                    threshold( t ), schwartz( *s.basis_set.schwartz_estimator )
                {
                }

                const double threshold;
                const SchwartzEstimator& schwartz;
            };

            Prescreening m_prescreening;

            Eigen::MatrixXd m_prev_P;
            Eigen::MatrixXd m_P;
            Eigen::MatrixXd m_delta_P;

            Eigen::MatrixXd m_J;

            Eigen::MatrixXd m_max_P_shells;

            std::unique_ptr<ShellQuartetPetiteList> m_sq_petite_list;

            // the significant shell pairs, in orbits of the groups of the
            // symmetry of the SCF, and the group of the current build
            ReducedShellPairs m_pairs;

            struct Batch {

                explicit Batch( const SymmetricShellPairs& pairs ):
                    sq( pairs, false ), begin( 0 ), end( sq.count() )
                {
                }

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
                    IntegralCache& cache,
                    const Prescreening& prescreening,
                    const Eigen::MatrixXd& P,
                    const Eigen::MatrixXd& delta_P,
                    const Eigen::MatrixXd& max_P_shells,
                    Batch& batch,
                    const BasisSetInfo& bs_info );

                void reset( bool incremental );
                void run();

                Eigen::MatrixXd m_J;
                std::vector<la::Tensor3> m_dJ;
            private:
                double max_P( const ShellQuartetIndex& ) const;

                void update_task( const Eigen::MatrixXd& P );

                void partial_update(
                    const Eigen::MatrixXd& P,
                    const Request& request,
                    double max_P,
                    double weight );

                void contract_integral(
                    const Eigen::MatrixXd& P,
                    const unsigned i,
                    const unsigned j,
                    const unsigned k,
                    const unsigned l,
                    const double g );

                BasisSetInfo m_bs_info;

                std::unique_ptr<TwoElectronIntegralEngine> m_2ie;

                IntegralCache& m_cache;

                bool m_incremental;
                const Prescreening& m_prescreening;
                const Eigen::MatrixXd& m_P;
                const Eigen::MatrixXd& m_delta_P;
                std::size_t m_max_no_requests;
                std::vector<Request> m_requests;
                boost::multi_array<double, 2> m_buf;
                std::unique_ptr<double[] > m_max_P;
                // the weights of the quartets of m_requests
                std::unique_ptr<double[] > m_weight;
                const Eigen::MatrixXd& m_max_P_shells;
                Batch& m_batch;
            };

            std::deque<WorkHorse> m_workhorses;
            boost::mpi::communicator m_comm;
        };

        inline
        const Eigen::MatrixXd&
        StandardJMatrixGenerator::coulomb_matrix() const
        {
            return m_J;
        }

        inline
        void StandardJMatrixGenerator::WorkHorse::contract_integral(
            const Eigen::MatrixXd& P,
            const unsigned i,
            const unsigned j,
            const unsigned k,
            const unsigned l,
            const double g )
        {
            const double g2 = 2 * g;

            m_J( i, j ) += g2 * P( k, l );
            m_J( k, l ) += g2 * P( i, j );
        }

        class StandardJMatrixCoreGradientGenerator: public JMatrixCoreGradientGenerator {
        public:
            StandardJMatrixCoreGradientGenerator( std::shared_ptr<const System>,
                                                  double threshold,
                                                  std::size_t cache_size );

            void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P );

            const std::vector<la::Tensor3>& coulomb_matrix_core_gradient() const;

        private:
            void set_max_P_shells( const std::size_t no_shells,
                                   const Eigen::MatrixXd& P );

            // adds the contributions of dg, the derivative of (ij|kl) with respect
            // to coordinate coord_ind of an atom, to dJ (ShellQuartetBlocks or
            // DerivativeTensors)
            template <typename Target>
            static void contract_d_integral( Target& dJ,
                                             double dg, const Eigen::MatrixXd &P,
                                             std::size_t i, std::size_t j, std::size_t k, std::size_t l,
                                             std::size_t coord_ind );

            double max_P2( const niedoida::core::ShellQuartetIndex& sq, const Eigen::MatrixXd& max_P_shells );

            std::shared_ptr<const System> m_system;

            BasisSetInfo m_bs_info;
            OS1TwoElectronIntegralGradientEngine m_gradient_engine2;

            struct Prescreening {

                Prescreening( double t, const System& s ):
                    threshold( t ), schwartz( *s.basis_set.schwartz_estimator )
                {
                }

                const double threshold;
                const SchwartzEstimator& schwartz;
            };

            Prescreening m_prescreening;

            unsigned long m_no_shell_quartets;

            Eigen::MatrixXd m_prev_P;
            Eigen::MatrixXd m_P;
            Eigen::MatrixXd m_delta_P;

            std::vector<la::Tensor3> m_dJ;

            Eigen::MatrixXd m_max_P_shells;

            //std::unique_ptr<ShellQuartetPetiteList> m_sq_petite_list;

            SignificantShellPairsGenerator m_sspg;

            struct Batch {

                Batch( SignificantShellPairsGenerator sspg ):
                    sq( sspg ), begin( 0 ), end( std::distance( sq, sq.make_end() ) )
                {
                }

                std::mutex mutex;

                SignificantShellQuartetIndexGenerator sq;
                unsigned long begin;
                unsigned long end;
            };

            Batch m_batch;


        };

        inline
        const std::vector<la::Tensor3>&
        StandardJMatrixCoreGradientGenerator::coulomb_matrix_core_gradient() const
        {
            return m_dJ;
        }


        template <typename Target>
        inline
        void StandardJMatrixCoreGradientGenerator::contract_d_integral( Target& dJ,
                double dg, const Eigen::MatrixXd &P,
                std::size_t i, std::size_t j, std::size_t k, std::size_t l,
                std::size_t coord_ind ) {

            dJ( 0, 1, i, j, coord_ind ) += 2* dg * ( P( k, l ) + P( l, k ) );
            dJ( 1, 0, j, i, coord_ind ) += 2*dg * ( P( k, l ) + P( l, k ) );
            dJ( 2, 3, k, l, coord_ind ) += 2*dg * ( P( i, j ) + P( j, i ) );
            dJ( 3, 2, l, k, coord_ind ) += 2*dg * ( P( i, j ) +P( j, i ) );

        }

        class StandardKMatrixGenerator: public KMatrixGenerator {
        public:
            /// The exchange matrix of the electron repulsion 1 / r, or of
            /// op, if it is given, with the coefficients of op in it.  The
            /// Schwarz estimates of the system, those of 1 / r, have to
            /// bound the integrals of op, see TwoElectronOperator.
            StandardKMatrixGenerator( std::shared_ptr<const System>,
                                      std::shared_ptr<const TwoElectronIntegralEngineFactory> two_e_ie_factory,
                                      double threshold,
                                      std::size_t cache_size,
                                      std::unique_ptr<ShellQuartetPetiteList>,
                                      const TwoElectronOperator& op = {} );

            void set_density_matrix( const Eigen::MatrixXd&,
                                     const Eigen::MatrixXd&,
                                     bool incremental = false );


            const Eigen::MatrixXd& exchange_matrix( Spin ) const;

            /// whether the last density matrix used the distinct shell
            /// quartets of a group of the symmetry of the SCF
            bool used_distinct_quartets() const { return m_pairs.distinct(); }

            /// the group the last density matrix was reduced with
            Reduction reduction() const { return m_pairs.reduction(); }

        private:
            void update( bool incremental, bool polarized );
            void set_max_P_shells( const std::size_t no_shells,
                                   const Eigen::MatrixXd P[2],
                                   bool polarized );

            std::shared_ptr<const System> m_system;

            BasisSetInfo m_bs_info;

            struct Prescreening {

                Prescreening( double t, const System& s ):
                    threshold( t ), schwartz( *s.basis_set.schwartz_estimator )
                {
                }

                const double threshold;
                const SchwartzEstimator& schwartz;
            };

            Prescreening m_prescreening;

            // that of the system for the operator
            std::shared_ptr<IntegralCache> m_cache;

            Eigen::MatrixXd m_prev_P[2];
            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_delta_P[2];

            Eigen::MatrixXd m_K[2];
            std::vector<la::Tensor3> m_dK;

            Eigen::MatrixXd m_max_P_shells;

            std::unique_ptr<ShellQuartetPetiteList> m_sq_petite_list;

            // the significant shell pairs, in orbits of the groups of the
            // symmetry of the SCF, and the group of the current build
            ReducedShellPairs m_pairs;

            struct Batch {

                explicit Batch( const SymmetricShellPairs& pairs ):
                    sq( pairs, false ), begin( 0 ), end( sq.count() )
                {
                }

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
                    IntegralCache& cache,
                    const Prescreening& prescreening,
                    const Eigen::MatrixXd * const P,
                    const Eigen::MatrixXd * const delta_P,
                    const Eigen::MatrixXd& max_P_shells,
                    Batch& batch,
                    const BasisSetInfo & bs_info );

                void reset( bool incremental, bool unpolarized );
                void run();


                Eigen::MatrixXd m_J;
                Eigen::MatrixXd m_K[2];

            private:
                double max_P( const ShellQuartetIndex& ) const;

                void update_task( const Eigen::MatrixXd * const P );

                void partial_update_polarized(
                    const Eigen::MatrixXd P[2],
                    const Request& request,
                    double max_P,
                    double weight );

                void partial_update_unpolarized(
                    const Eigen::MatrixXd& P,
                    const Request& request,
                    double max_P,
                    double weight );

                void contract_integral_polarized(
                    const Eigen::MatrixXd P[2],
                    unsigned i,
                    unsigned j,
                    unsigned k,
                    unsigned l,
                    double g );

                void contract_integral_unpolarized(
                    const Eigen::MatrixXd& P,
                    const unsigned i,
                    const unsigned j,
                    const unsigned k,
                    const unsigned l,
                    const double g );

                BasisSetInfo m_bs_info;

                std::unique_ptr<TwoElectronIntegralEngine> m_2ie;

                IntegralCache& m_cache;

                bool m_polarized;
                bool m_incremental;
                const Prescreening& m_prescreening;
                const Eigen::MatrixXd * const m_P;
                const Eigen::MatrixXd * const m_delta_P;
                std::size_t m_max_no_requests;
                std::vector<Request> m_requests;
                boost::multi_array<double, 2> m_buf;
                std::unique_ptr<double[] > m_max_P;
                // the weights of the quartets of m_requests
                std::unique_ptr<double[] > m_weight;
                const Eigen::MatrixXd& m_max_P_shells;
                Batch& m_batch;
            };
            std::deque<WorkHorse> m_workhorses;
            boost::mpi::communicator m_comm;
        };

        inline
        const Eigen::MatrixXd&
        StandardKMatrixGenerator::exchange_matrix( Spin s ) const
        {
            return m_K[s];
        }

        inline
        void StandardKMatrixGenerator::WorkHorse::contract_integral_polarized(
            const Eigen::MatrixXd P[2],
            unsigned i,
            unsigned j,
            unsigned k,
            unsigned l,
            double g )
        {
            for( int s = SPIN_ALPHA; s <= SPIN_BETA; ++s ) {
                m_K[s]( i, k ) -= P[s]( j, l ) * g;
                m_K[s]( i, l ) -= P[s]( j, k ) * g;
                m_K[s]( j, k ) -= P[s]( i, l ) * g;
                m_K[s]( j, l ) -= P[s]( i, k ) * g;

                m_K[s]( k, i ) -= P[s]( j, l ) * g;
                m_K[s]( l, i ) -= P[s]( j, k ) * g;
                m_K[s]( k, j ) -= P[s]( i, l ) * g;
                m_K[s]( l, j ) -= P[s]( i, k ) * g;
            }
        }

        inline
        void StandardKMatrixGenerator::WorkHorse::contract_integral_unpolarized(
            const Eigen::MatrixXd& P,
            const unsigned i,
            const unsigned j,
            const unsigned k,
            const unsigned l,
            const double g )
        {
            Eigen::MatrixXd& K = m_K[SPIN_ALPHA];

            K( i, k ) -= P( j, l ) * g;
            K( i, l ) -= P( j, k ) * g;
            K( j, k ) -= P( i, l ) * g;
            K( j, l ) -= P( i, k ) * g;

            K( k, i ) -= P( j, l ) * g;
            K( l, i ) -= P( j, k ) * g;
            K( k, j ) -= P( i, l ) * g;
            K( l, j ) -= P( i, k ) * g;
        }

        class StandardKMatrixCoreGradientGenerator: public KMatrixCoreGradientGenerator {
        public:
            StandardKMatrixCoreGradientGenerator( std::shared_ptr<const System>,
                                                  double threshold,
                                                  std::size_t cache_size );

            void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P );

            const std::vector<la::Tensor3>& exchange_matrix_core_gradient() const;

        private:
            void set_max_P_shells( const std::size_t no_shells,
                                   const Eigen::MatrixXd& P );

            // adds the contributions of dg, the derivative of (ij|kl) with respect
            // to coordinate coord_ind of an atom, to dK (ShellQuartetBlocks or
            // DerivativeTensors)
            template <typename Target>
            static void contract_d_integral( Target& dK,
                                             double dg, const Eigen::MatrixXd &P,
                                             std::size_t i, std::size_t j, std::size_t k, std::size_t l,
                                             std::size_t coord_ind );

            double max_P2( const niedoida::core::ShellQuartetIndex& sq, const Eigen::MatrixXd& max_P_shells );

            std::shared_ptr<const System> m_system;

            BasisSetInfo m_bs_info;
            OS1TwoElectronIntegralGradientEngine m_gradient_engine2;

            struct Prescreening {

                Prescreening( double t, const System& s ):
                    threshold( t ), schwartz( *s.basis_set.schwartz_estimator )
                {
                }

                const double threshold;
                const SchwartzEstimator& schwartz;
            };

            Prescreening m_prescreening;

            unsigned long m_no_shell_quartets;

            Eigen::MatrixXd m_prev_P;
            Eigen::MatrixXd m_P;
            Eigen::MatrixXd m_delta_P;

            std::vector<la::Tensor3> m_dK;

            Eigen::MatrixXd m_max_P_shells;

            SignificantShellPairsGenerator m_sspg;

            struct Batch {

                Batch( SignificantShellPairsGenerator sspg ):
                    sq( sspg ), begin( 0 ), end( std::distance( sq, sq.make_end() ) )
                {
                }

                std::mutex mutex;

                SignificantShellQuartetIndexGenerator sq;
                unsigned long begin;
                unsigned long end;
            };

            Batch m_batch;


        };

        inline
        const std::vector<la::Tensor3>&
        StandardKMatrixCoreGradientGenerator::exchange_matrix_core_gradient() const
        {
            return m_dK;
        }


        template <typename Target>
        inline
        void StandardKMatrixCoreGradientGenerator::contract_d_integral( Target& dK,
                double dg, const Eigen::MatrixXd &P,
                std::size_t i, std::size_t j, std::size_t k, std::size_t l,
                std::size_t coord_ind ) {

            dK( 0, 2, i, k, coord_ind ) -= P( j, l ) * dg;
            dK( 2, 0, k, i, coord_ind ) -= P( l, j ) * dg;
            dK( 0, 3, i, l, coord_ind ) -= P( j, k ) * dg;
            dK( 3, 0, l, i, coord_ind ) -= P( k, j ) * dg;
            dK( 1, 2, j, k, coord_ind ) -= P( i, l ) * dg;
            dK( 2, 1, k, j, coord_ind ) -= P( l, i ) * dg;
            dK( 1, 3, j, l, coord_ind ) -= P( i, k ) * dg;
            dK( 3, 1, l, j, coord_ind ) -= P( k, i ) * dg;

        }
        class DenFitJMatrixGenerator: public JMatrixGenerator {
        public:
            DenFitJMatrixGenerator(
                std::shared_ptr<const System>,
                std::shared_ptr<const QuasiTwoElectronIntegralEngineFactory> quasi_two_e_ie_factory,
                double threshold,
                std::size_t aux_cache_size );

            void set_density_matrix( const Eigen::MatrixXd& P_alpha,
                                     const Eigen::MatrixXd& P_beta,
                                     bool incremental );

            const Eigen::MatrixXd& coulomb_matrix() const;

            const Eigen::VectorXd& d_alpha() const;

            const Eigen::VectorXd& d_beta() const;

            // with the fitted Coulomb energy
            Eigen::MatrixXd two_electron_energy_gradient(
                std::shared_ptr<const System> system,
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& P_beta,
                const TwoElectronOperator& exchange,
                const std::vector<unsigned>& atoms ) override;

        private:

            // sets d_alpha() and d_beta()
            void fit_density_matrix( const Eigen::MatrixXd& P_alpha,
                                     const Eigen::MatrixXd& P_beta );

            void set_max_P_shells( const Eigen::MatrixXd P[2] );

            void calc_W();

            void set_max_W_shells();

            void set_max_d_shells( const Eigen::VectorXd& d );

            void invert_W();

            void build_c_vector();

            void calc_d_vector();

            void update();

            std::shared_ptr<const System> m_system;
            BasisSetInfo m_bs_info;
            BasisSetInfo m_aux_bs_info;
            std::shared_ptr<const QuasiTwoElectronIntegralEngineFactory> m_q_2ie_factory;
            double m_threshold;
            Eigen::MatrixXd m_J;
            Eigen::MatrixXd m_W;
            Eigen::VectorXd m_max_W_shells;
            Eigen::MatrixXd m_inverted_W;
            Eigen::VectorXd m_d[2];
            Eigen::VectorXd m_max_d_shells;
            Eigen::VectorXd m_c[2];
            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_max_P_shells;
            bool m_unpolarized;
            double m_perturbation;

            unsigned long m_no_shell_pairs;
            unsigned long m_no_shell_ACDs;

            ShellPairIndexGenerator m_spig;
            ShellACDIndexGenerator m_saig;

            struct Prescreening {

                Prescreening( double t, const System& s ):
                    threshold( t ), schwartz( *s.basis_set.schwartz_estimator )
                {
                }

                const double threshold;
                const SchwartzEstimator& schwartz;
            };

            Prescreening m_prescreening;

            struct W_Batch {

                W_Batch( ShellPairIndexGenerator spig ):
                    sp( spig ), begin( 0 ), end( std::distance( sp, sp.make_end() ) )
                {
                }

                std::mutex mutex;

                ShellPairIndexGenerator sp;
                unsigned long begin;
                unsigned long end;
            };

            W_Batch m_W_batch;

            class W_WorkHorse {
            public:
                W_WorkHorse(
                    std::unique_ptr<QuasiTwoElectronIntegralEngine> q_ie,
                    W_Batch& batch,
                    const BasisSetInfo& aux_bs_info,
                    Eigen::MatrixXd& W );

                void run();

            private:
                void calc_W_task();

                std::unique_ptr<QuasiTwoElectronIntegralEngine> m_q_2ie;
                W_Batch& m_batch;
                BasisSetInfo m_aux_bs_info;
                Eigen::MatrixXd& m_W;

                std::vector<PairRequest> m_pair_requests;
                std::size_t m_max_no_pair_requests;
                boost::multi_array<double, 2> m_buf_pair;
            };

            struct c_Batch {

                c_Batch( ShellACDIndexGenerator ssa ):
                    sa( ssa ), begin( 0 ), end( std::distance( sa, sa.make_end() ) )
                {
                }

                std::mutex mutex;

                ShellACDIndexGenerator sa;
                unsigned long begin;
                unsigned long end;
            };

            c_Batch m_c_batch;

            class c_WorkHorse {
            public:
                c_WorkHorse(
                    std::shared_ptr<const System> system,
                    std::unique_ptr<QuasiTwoElectronIntegralEngine> q_ie,
                    ACDIntegralCache& aux_cache,
                    const Prescreening& prescreening,
                    const Eigen::MatrixXd * const P,
                    const Eigen::MatrixXd& max_P_shells,
                    const Eigen::VectorXd& max_W_shells,
                    c_Batch& batch,
                    const BasisSetInfo& bs_info,
                    const BasisSetInfo& aux_bs_info,
                    const bool unpolarized );

                void run();

                Eigen::VectorXd m_c[2];

            private:
                void build_c_vector_task();

                void partial_build_c_vector( const Eigen::MatrixXd P[2],
                                             const ACDRequest& request );

                void partial_build_c_vector_unpolarized( const Eigen::MatrixXd& P,
                        const ACDRequest& request );

                BasisSetInfo m_bs_info;
                BasisSetInfo m_aux_bs_info;

                std::unique_ptr<QuasiTwoElectronIntegralEngine> m_q_2ie;

                ACDIntegralCache& m_aux_cache;

                bool m_unpolarized;
                const Prescreening& m_prescreening;
                const Eigen::MatrixXd * const m_P;
                std::size_t m_max_no_ACD_requests;
                std::vector<ACDRequest> m_ACD_requests;
                boost::multi_array<double, 2> m_buf_ACD;
                const Eigen::MatrixXd& m_max_P_shells;
                const Eigen::VectorXd& m_max_W_shells;
                c_Batch& m_batch;
            };

            c_Batch m_d_batch;

            class d_WorkHorse {
            public:
                d_WorkHorse(
                    std::shared_ptr<const System> system,
                    std::unique_ptr<QuasiTwoElectronIntegralEngine> q_ie,
                    ACDIntegralCache& aux_cache,
                    const Prescreening& prescreening,
                    const Eigen::VectorXd& d,
                    const Eigen::VectorXd& max_d_shells,
                    const Eigen::VectorXd& max_W_shells,
                    c_Batch& batch,
                    const BasisSetInfo& bs_info,
                    const BasisSetInfo& aux_bs_info );

                void run();

                Eigen::MatrixXd m_J;

            private:
                void update_task();

                void partial_update(
                    const Eigen::VectorXd& d,
                    const ACDRequest& request );

                BasisSetInfo m_bs_info;
                BasisSetInfo m_aux_bs_info;

                std::unique_ptr<QuasiTwoElectronIntegralEngine> m_q_2ie;

                ACDIntegralCache& m_aux_cache;

                const Prescreening& m_prescreening;
                std::size_t m_max_no_ACD_requests;
                std::vector<ACDRequest> m_ACD_requests;
                boost::multi_array<double, 2> m_buf_ACD;
                const Eigen::VectorXd& m_d;
                const Eigen::VectorXd& m_max_d_shells;
                const Eigen::VectorXd& m_max_W_shells;
                c_Batch& m_batch;
            };

            boost::mpi::communicator m_comm;
        };

        class CombinedJKMatrixGenerator: public JKMatrixGenerator {
        public:
            CombinedJKMatrixGenerator( std::shared_ptr<const System>,
                                       std::shared_ptr<const TwoElectronIntegralEngineFactory> two_e_ie_factory,
                                       double threshold,
                                       std::size_t cache_size,
                                       std::unique_ptr<ShellQuartetPetiteList> );

            void set_density_matrix( const Eigen::MatrixXd&,
                                     const Eigen::MatrixXd&,
                                     bool incremental = false );


            const Eigen::MatrixXd& coulomb_matrix() const;
            const Eigen::MatrixXd& exchange_matrix( Spin ) const;

            /// whether the last density matrix used the distinct shell
            /// quartets of a group of the symmetry of the SCF
            bool used_distinct_quartets() const { return m_pairs.distinct(); }

            /// the group the last density matrix was reduced with
            Reduction reduction() const { return m_pairs.reduction(); }

        private:
            void update( bool incremental, bool polarized );
            void reduce( bool polarized );
            void set_max_P_shells( const std::size_t no_shells,
                                   const Eigen::MatrixXd P[2],
                                   bool polarized );

            std::shared_ptr<const System> m_system;

            BasisSetInfo m_bs_info;

            struct Prescreening {

                Prescreening( double t, const System& s ):
                    threshold( t ), schwartz( *s.basis_set.schwartz_estimator )
                {
                }

                const double threshold;
                const SchwartzEstimator& schwartz;
            };

            Prescreening m_prescreening;

            Eigen::MatrixXd m_prev_P[2];
            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_delta_P[2];

            Eigen::MatrixXd m_J;
            Eigen::MatrixXd m_K[2];
            Eigen::MatrixXd m_mu[2][3];

            Eigen::MatrixXd m_max_P_shells;

            std::unique_ptr<ShellQuartetPetiteList> m_sq_petite_list;

            // the significant shell pairs, in orbits of the groups of the
            // symmetry of the SCF, and the group of the current build
            ReducedShellPairs m_pairs;

            struct Batch {

                explicit Batch( const SymmetricShellPairs& pairs ):
                    sq( pairs, false ), begin( 0 ), end( sq.count() )
                {
                }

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
                    IntegralCache& cache,
                    const Prescreening& prescreening,
                    const Eigen::MatrixXd * const P,
                    const Eigen::MatrixXd * const delta_P,
                    const Eigen::MatrixXd& max_P_shells,
                    Batch& batch,
                    const BasisSetInfo& bs_info );

                void reset( bool incremental, bool unpolarized );
                void run();

                Eigen::MatrixXd m_J;
                Eigen::MatrixXd m_K[2];

            private:
                double max_P( const ShellQuartetIndex& ) const;

                void update_task( const Eigen::MatrixXd * const P );

                void partial_update_polarized(
                    const Eigen::MatrixXd P[2],
                    const Request& request,
                    double max_P,
                    double weight );

                void partial_update_unpolarized(
                    const Eigen::MatrixXd& P,
                    const Request& request,
                    double max_P,
                    double weight );

                void contract_integral_polarized(
                    const Eigen::MatrixXd P[2],
                    unsigned i,
                    unsigned j,
                    unsigned k,
                    unsigned l,
                    double g );

                void contract_integral_unpolarized(
                    const Eigen::MatrixXd& P,
                    const unsigned i,
                    const unsigned j,
                    const unsigned k,
                    const unsigned l,
                    const double g );

                BasisSetInfo m_bs_info;

                std::unique_ptr<TwoElectronIntegralEngine> m_2ie;

                IntegralCache& m_cache;

                bool m_polarized;
                bool m_incremental;
                const Prescreening& m_prescreening;
                const Eigen::MatrixXd * const m_P;
                const Eigen::MatrixXd * const m_delta_P;
                std::size_t m_max_no_requests;
                std::vector<Request> m_requests;
                boost::multi_array<double, 2> m_buf;
                std::unique_ptr<double[] > m_max_P;
                // the weights of the quartets of m_requests
                std::unique_ptr<double[] > m_weight;
                const Eigen::MatrixXd& m_max_P_shells;
                Batch& m_batch;
            };

            std::deque<WorkHorse> m_workhorses;
            boost::mpi::communicator m_comm;
        };

        inline
        const Eigen::MatrixXd&
        CombinedJKMatrixGenerator::coulomb_matrix() const
        {
            return m_J;
        }

        inline
        const Eigen::MatrixXd&
        CombinedJKMatrixGenerator::exchange_matrix( Spin s ) const
        {
            return m_K[s];
        }

        inline
        void CombinedJKMatrixGenerator::WorkHorse::contract_integral_polarized(
            const Eigen::MatrixXd P[2],
            unsigned i,
            unsigned j,
            unsigned k,
            unsigned l,
            double g )
        {
            const double g2 = 2 * g;

            m_J( i, j ) +=
                g2 * ( P[SPIN_ALPHA]( k, l ) + P[SPIN_BETA]( k, l ) );

            m_J( k, l ) +=
                g2 * ( P[SPIN_ALPHA]( i, j ) + P[SPIN_BETA]( i, j ) );

            for( int s = SPIN_ALPHA; s <= SPIN_BETA; ++s ) {
                if( i <= k )
                    m_K[s]( i, k ) -= P[s]( j, l ) * g;
                else
                    m_K[s]( k, i ) -= P[s]( j, l ) * g;

                if( i <= l )
                    m_K[s]( i, l ) -= P[s]( j, k ) * g;
                else
                    m_K[s]( l, i ) -= P[s]( j, k ) * g;

                if( j <= k )
                    m_K[s]( j, k ) -= P[s]( i, l ) * g;
                else
                    m_K[s]( k, j ) -= P[s]( i, l ) * g;

                if( j <= l )
                    m_K[s]( j, l ) -= P[s]( i, k ) * g;
                else
                    m_K[s]( l, j ) -= P[s]( i, k ) * g;
            }
        }

        inline
        void CombinedJKMatrixGenerator::WorkHorse::contract_integral_unpolarized(
            const Eigen::MatrixXd& P,
            const unsigned i,
            const unsigned j,
            const unsigned k,
            const unsigned l,
            const double g )
        {
            const double g4 = 4 * g;

            Eigen::MatrixXd& _K = m_K[SPIN_ALPHA];

            m_J( i, j ) += g4 * P( k, l );
            m_J( k, l ) += g4 * P( i, j );

            if( i <= k )
                _K( i, k ) -= P( j, l ) * g;
            else
                _K( k, i ) -= P( j, l ) * g;

            if( i <= l )
                _K( i, l ) -= P( j, k ) * g;
            else
                _K( l, i ) -= P( j, k ) * g;

            if( j <= k )
                _K( j, k ) -= P( i, l ) * g;
            else
                _K( k, j ) -= P( i, l ) * g;

            if( j <= l )
                _K( j, l ) -= P( i, k ) * g;
            else
                _K( l, j ) -= P( i, k ) * g;
        }

        class CombinedJKMatrixCoreGradientGenerator: public JKMatrixCoreGradientGenerator {
        public:
            CombinedJKMatrixCoreGradientGenerator( std::shared_ptr<const System>,
                                                   double threshold,
                                                   std::size_t cache_size );

            void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P );

            const std::vector<la::Tensor3>& coulomb_matrix_core_gradient() const;
            const std::vector<la::Tensor3>& exchange_matrix_core_gradient() const;

        private:
            void set_max_P_shells( const std::size_t no_shells,
                                   const Eigen::MatrixXd& P );

            // adds the contributions of dg, the derivative of (ij|kl) with respect
            // to coordinate coord_ind of an atom, to dJK (ShellQuartetBlocks or
            // DerivativeTensors): to dJ in its slices 0, 1 and 2, to dK in 3, 4
            // and 5
            template <typename Target>
            static void contract_d_integral( Target& dJK,
                                             double dg, const Eigen::MatrixXd &P,
                                             std::size_t i, std::size_t j, std::size_t k, std::size_t l,
                                             std::size_t coord_ind );

            double max_P2( const niedoida::core::ShellQuartetIndex& sq, const Eigen::MatrixXd& max_P_shells );

            std::shared_ptr<const System> m_system;

            BasisSetInfo m_bs_info;
            OS1TwoElectronIntegralGradientEngine m_gradient_engine2;

            struct Prescreening {

                Prescreening( double t, const System& s ):
                    threshold( t ), schwartz( *s.basis_set.schwartz_estimator )
                {
                }

                const double threshold;
                const SchwartzEstimator& schwartz;
            };

            Prescreening m_prescreening;

            unsigned long m_no_shell_quartets;

            Eigen::MatrixXd m_prev_P;
            Eigen::MatrixXd m_P;
            Eigen::MatrixXd m_delta_P;

            std::vector<la::Tensor3> m_dJ;
            std::vector<la::Tensor3> m_dK;

            Eigen::MatrixXd m_max_P_shells;


            SignificantShellPairsGenerator m_sspg;

            struct Batch {

                Batch( SignificantShellPairsGenerator sspg ):
                    sq( sspg ), begin( 0 ), end( std::distance( sq, sq.make_end() ) )
                {
                }

                std::mutex mutex;

                SignificantShellQuartetIndexGenerator sq;
                unsigned long begin;
                unsigned long end;
            };

            Batch m_batch;


        };

        inline
        const std::vector<la::Tensor3>&
        CombinedJKMatrixCoreGradientGenerator::coulomb_matrix_core_gradient() const
        {
            return m_dJ;
        }

        inline
        const std::vector<la::Tensor3>&
        CombinedJKMatrixCoreGradientGenerator::exchange_matrix_core_gradient() const
        {
            return m_dK;
        }


        template <typename Target>
        inline
        void CombinedJKMatrixCoreGradientGenerator::contract_d_integral( Target& dJK,
                double dg, const Eigen::MatrixXd &P,
                std::size_t i, std::size_t j, std::size_t k, std::size_t l,
                std::size_t coord_ind ) {

            dJK( 0, 1, i, j, coord_ind ) += 2* dg * ( P( k, l ) + P( l, k ) );
            dJK( 1, 0, j, i, coord_ind ) += 2*dg * ( P( k, l ) + P( l, k ) );
            dJK( 2, 3, k, l, coord_ind ) += 2*dg * ( P( i, j ) + P( j, i ) );
            dJK( 3, 2, l, k, coord_ind ) += 2*dg * ( P( i, j ) +P( j, i ) );

            dJK( 0, 2, i, k, 3 + coord_ind ) -= P( j, l ) * dg;
            dJK( 2, 0, k, i, 3 + coord_ind ) -= P( l, j ) * dg;
            dJK( 0, 3, i, l, 3 + coord_ind ) -= P( j, k ) * dg;
            dJK( 3, 0, l, i, 3 + coord_ind ) -= P( k, j ) * dg;
            dJK( 1, 2, j, k, 3 + coord_ind ) -= P( i, l ) * dg;
            dJK( 2, 1, k, j, 3 + coord_ind ) -= P( l, i ) * dg;
            dJK( 1, 3, j, l, 3 + coord_ind ) -= P( i, k ) * dg;
            dJK( 3, 1, l, j, 3 + coord_ind ) -= P( k, i ) * dg;

        }
        /**
        *  @ingroup core_kit
        *
        *  @brief An interface for Fock matrix generators.
        *
        *  The class defines an interface for Fock matrix generators. As such, it
        *  is an abstract class, not implementing any specific algorithm.
        *  Implementations of specific algorithms of calculating the Fock matrix
        *  should derive from this class.
        *
        */
        class FockMatrixGenerator:
            virtual public JMatrixGenerator,
            virtual public JMatrixCoreGradientGenerator,
            virtual public KMatrixGenerator,
            virtual public KMatrixCoreGradientGenerator {
        public:
            virtual double energy() const = 0;
            virtual double electronic_energy() const = 0;
            virtual const Eigen::MatrixXd& exchange_matrix_deriv_C( Spin s ) const = 0;
            virtual void set_density_matrix_for_CPHF( const Eigen::MatrixXd&,
                    const Eigen::MatrixXd&,
                    const Eigen::MatrixXd&,
                    const Eigen::MatrixXd& ) = 0;
            virtual void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P ) = 0;

            virtual std::vector<la::Tensor3> matrix_core_gradient(
                const std::vector<unsigned>& atoms ) const = 0;

            // Frees the values of the basis functions kept to integrate
            // the next density matrix; a matrix made later computes them
            // again.
            virtual void release_grid_cache() {}

            // Derivatives of the SCF energy with respect to the coordinates
            // of the atoms (atoms.size() x 3, hartree/bohr), nuclear
            // repulsion included, for the converged alpha and beta density
            // matrices P_alpha and P_beta and the energy-weighted density
            // matrix W = sum_s P_s F_s P_s, which for canonical RHF and UHF
            // orbitals is sum_s sum_i n_si eps_si C_si C_si^T.  The energy
            // must be stationary with respect to the orbitals, which holds
            // for RHF, UHF, RKS and UKS.
            virtual Eigen::MatrixXd energy_gradient( std::shared_ptr<const System> system,
                                               const Eigen::MatrixXd& P_alpha,
                                               const Eigen::MatrixXd& P_beta,
                                               const Eigen::MatrixXd& W,
                                               const std::vector<unsigned>& atoms ) const = 0;

            // The same for a closed shell: the first
            // system->no_electrons(SPIN_ALPHA) orbitals of C, with the
            // orbital energies eps, doubly occupied.
            Eigen::MatrixXd energy_gradient( std::shared_ptr<const System> system,
                                       const Eigen::MatrixXd& C,
                                       const Eigen::VectorXd& eps,
                                       const std::vector<unsigned>& atoms ) const;

            virtual Eigen::MatrixXd energy_hessian( std::shared_ptr<const System> system,
                                              const Eigen::MatrixXd& C,
                                              const Eigen::VectorXd& eps,
                                              const std::vector<unsigned>& atoms,
                                              std::shared_ptr<const TwoElectronIntegralEngineFactory> ie_factory,
                                              std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen ) const = 0;

        };

        // The parts of FockMatrixGenerator::energy_gradient (atoms.size() x
        // 3) common to Hartree-Fock and Kohn-Sham: the nuclear repulsion,
        // the one-electron term of the total density matrix P and the
        // Pulay term -tr(W dS) ...
        Eigen::MatrixXd one_electron_energy_gradient(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& P,
            const Eigen::MatrixXd& W,
            const std::vector<unsigned>& atoms);

        // ... and the Coulomb energy of P_alpha + P_beta plus the
        // exchange energy of P_alpha and P_beta with the given operator in
        // place of the electron repulsion 1 / r (a number is a fraction of
        // the Hartree-Fock exchange energy).
        Eigen::MatrixXd two_electron_energy_gradient(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const TwoElectronOperator& exchange,
            const std::vector<unsigned>& atoms);

        // the exchange energy alone
        Eigen::MatrixXd exchange_energy_gradient(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const TwoElectronOperator& exchange,
            const std::vector<unsigned>& atoms);

        /**
        *  @ingroup core_kit
        *
        *  @brief Hybrid DFT Fock matrix generator.
        *
        */
        class HybridKSFockMatrixGenerator: public FockMatrixGenerator {
        public:
            /// fock_exchange is the operator of the exact exchange;
            /// JKMatrixGenerator has to provide the exchange matrix of
            /// fock_exchange.integral_operator().
            HybridKSFockMatrixGenerator( std::shared_ptr<const System>,
                                         std::unique_ptr<JKMatrixGenerator>,
                                         std::unique_ptr<QuasiOneElectronIntegralEngine>,
                                         const TwoElectronOperator& fock_exchange,
                                         double xc_contrib );

            void set_density_matrix( const Eigen::MatrixXd&,
                                     const Eigen::MatrixXd&,
                                     bool incremental = false );

            void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P );

            void set_density_matrix_for_CPHF( const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd& );

            const Eigen::MatrixXd& coulomb_matrix() const;
            const std::vector<la::Tensor3>& coulomb_matrix_core_gradient() const;
            const Eigen::MatrixXd& exchange_matrix( Spin ) const;
            const std::vector<la::Tensor3>& exchange_matrix_core_gradient() const;

            double energy() const;
            double electronic_energy() const;
            const Eigen::MatrixXd& exchange_matrix_deriv_C( Spin s ) const;
            void release_grid_cache() override
            {
                m_xc_integral_engine->release_cache();
            }

            using FockMatrixGenerator::energy_gradient;
            Eigen::MatrixXd energy_gradient( std::shared_ptr<const System> system,
                                       const Eigen::MatrixXd& P_alpha,
                                       const Eigen::MatrixXd& P_beta,
                                       const Eigen::MatrixXd& W,
                                       const std::vector<unsigned>& atoms ) const override;

            std::vector<la::Tensor3> matrix_core_gradient(
                const std::vector<unsigned>& atoms ) const;

            Eigen::MatrixXd energy_hessian( std::shared_ptr<const System> system,
                                      const Eigen::MatrixXd& C,
                                      const Eigen::VectorXd& eps,
                                      const std::vector<unsigned>& atoms,
                                      std::shared_ptr<const TwoElectronIntegralEngineFactory> ie_factory,
                                      std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen ) const;

        private:
            std::shared_ptr<const System> m_system;
            std::unique_ptr<JKMatrixGenerator> m_jk_matrix_generator;
            std::unique_ptr<JKMatrixCoreGradientGenerator>  m_JK_matrix_core_gradient_generator;
            std::unique_ptr<QuasiOneElectronIntegralEngine> m_xc_integral_engine;
            const TwoElectronOperator m_fock_exchange;
            const double m_xc_contrib;

            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_K[2];
        };

        inline
        const Eigen::MatrixXd&
        HybridKSFockMatrixGenerator::coulomb_matrix() const
        {
            return m_jk_matrix_generator->coulomb_matrix();
        }

        inline
        const std::vector<la::Tensor3>&
        HybridKSFockMatrixGenerator::coulomb_matrix_core_gradient() const
        {
            return m_JK_matrix_core_gradient_generator->coulomb_matrix_core_gradient();
        }


        inline
        const Eigen::MatrixXd&
        HybridKSFockMatrixGenerator::exchange_matrix( Spin s ) const
        {
            return m_K[s];
        }

        inline
        const std::vector<la::Tensor3>&
        HybridKSFockMatrixGenerator::exchange_matrix_core_gradient() const
        {
            return m_JK_matrix_core_gradient_generator->exchange_matrix_core_gradient();
        }

        inline
        const Eigen::MatrixXd&
        HybridKSFockMatrixGenerator::exchange_matrix_deriv_C( Spin s ) const
        {
            return m_K[s];
        }

        inline
        double HybridKSFockMatrixGenerator::energy() const
        {
            return electronic_energy() + *( m_system->efield_energy );
        }

        inline
        void HybridKSFockMatrixGenerator::set_density_matrix_for_CPHF( const Eigen::MatrixXd&,
                const Eigen::MatrixXd&, const Eigen::MatrixXd&,
                const Eigen::MatrixXd& ) {

        }

        inline
        double HybridKSFockMatrixGenerator::electronic_energy() const
        {
            const Eigen::MatrixXd Pa = m_P[SPIN_ALPHA];
            const Eigen::MatrixXd Ha =
                *m_system->basis_set.kinetic_matrix +
                *m_system->external_potential_matrix +
                0.5 * ( m_jk_matrix_generator->coulomb_matrix() +
                        m_fock_exchange.factor() * m_jk_matrix_generator->exchange_matrix( SPIN_ALPHA ) );

            const Eigen::MatrixXd Pb = m_P[SPIN_BETA];
            const Eigen::MatrixXd Hb =
                *m_system->basis_set.kinetic_matrix +
                *m_system->external_potential_matrix +
                0.5 * ( m_jk_matrix_generator->coulomb_matrix() +
                        m_fock_exchange.factor() * m_jk_matrix_generator->exchange_matrix( SPIN_BETA ) );

            return (Pa * Ha + Pb * Hb).trace() + m_xc_contrib * m_xc_integral_engine->energy();
        }

        inline
        Eigen::MatrixXd HybridKSFockMatrixGenerator::energy_hessian( std::shared_ptr<const System> system,
                const Eigen::MatrixXd& C,
                const Eigen::VectorXd& eps,
                const std::vector<unsigned>& atoms,
                std::shared_ptr<const TwoElectronIntegralEngineFactory> ie_factory,
                std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen ) const
        {
            return Eigen::MatrixXd::Zero(3, 3);
        }

        inline
        std::vector<la::Tensor3> HybridKSFockMatrixGenerator::matrix_core_gradient(
            const std::vector<unsigned>& atoms ) const
        {
            return std::vector<la::Tensor3> ( 1, la::zeros(1, 1, 3) );
        }

        /**
         *  @ingroup core_kit
         *
         *  @brief Pure DFT Fock matrix generator.
         *
         */

        class PureKSFockMatrixGenerator: public FockMatrixGenerator {
        public:
            PureKSFockMatrixGenerator( std::shared_ptr<const System>,
                                       std::unique_ptr<JMatrixGenerator>,
                                       std::unique_ptr<QuasiOneElectronIntegralEngine> );

            void set_density_matrix( const Eigen::MatrixXd&,
                                     const Eigen::MatrixXd&,
                                     bool incremental = false );

            void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P );

            void set_density_matrix_for_CPHF( const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd& );

            const Eigen::MatrixXd& coulomb_matrix() const;
            const std::vector<la::Tensor3>& coulomb_matrix_core_gradient() const;
            const Eigen::MatrixXd& exchange_matrix( Spin ) const;
            const std::vector<la::Tensor3>& exchange_matrix_core_gradient() const;

            double energy() const;
            double electronic_energy() const;
            const Eigen::MatrixXd& exchange_matrix_deriv_C( Spin s ) const;
            void release_grid_cache() override
            {
                m_xc_integral_engine->release_cache();
            }

            using FockMatrixGenerator::energy_gradient;
            Eigen::MatrixXd energy_gradient( std::shared_ptr<const System> system,
                                       const Eigen::MatrixXd& P_alpha,
                                       const Eigen::MatrixXd& P_beta,
                                       const Eigen::MatrixXd& W,
                                       const std::vector<unsigned>& atoms ) const override;

            std::vector<la::Tensor3> matrix_core_gradient(
                const std::vector<unsigned>& atoms ) const;

            Eigen::MatrixXd energy_hessian( std::shared_ptr<const System> system,
                                      const Eigen::MatrixXd& C,
                                      const Eigen::VectorXd& eps,
                                      const std::vector<unsigned>& atoms,
                                      std::shared_ptr<const TwoElectronIntegralEngineFactory> ie_factory,
                                      std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen ) const;
        private:
            std::shared_ptr<const System> m_system;
            std::unique_ptr<JMatrixGenerator> m_J_matrix_generator;
            std::unique_ptr<JMatrixCoreGradientGenerator> m_J_matrix_core_gradient_generator;
            std::unique_ptr<QuasiOneElectronIntegralEngine> m_xc_integral_engine;

            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_K[2];
            Eigen::MatrixXd m_K_dC[2];
            Eigen::MatrixXd m_P_for_CPHF[2];
            std::vector<la::Tensor3> m_dK;
        };

        inline
        const Eigen::MatrixXd&
        PureKSFockMatrixGenerator::coulomb_matrix() const
        {
            return m_J_matrix_generator->coulomb_matrix();
        }

        inline
        const std::vector<la::Tensor3>&
        PureKSFockMatrixGenerator::coulomb_matrix_core_gradient() const
        {
            return m_J_matrix_core_gradient_generator->coulomb_matrix_core_gradient();
        }

        inline
        const Eigen::MatrixXd&
        PureKSFockMatrixGenerator::exchange_matrix( Spin s ) const
        {
            return m_K[s];
        }

        inline
        const std::vector<la::Tensor3>&
        PureKSFockMatrixGenerator::exchange_matrix_core_gradient() const
        {
            return m_xc_integral_engine->matrix_core_gradient();
        }

        inline
        const Eigen::MatrixXd&
        PureKSFockMatrixGenerator::exchange_matrix_deriv_C( Spin s ) const
        {
            return m_K_dC[s];
        }

        inline
        double PureKSFockMatrixGenerator::energy() const
        {
            return electronic_energy() + *( m_system->efield_energy );
        }

        inline
        double PureKSFockMatrixGenerator::electronic_energy() const
        {
            const Eigen::MatrixXd P = m_P[SPIN_ALPHA] + m_P[SPIN_BETA];
            const Eigen::MatrixXd H =
                *m_system->basis_set.kinetic_matrix +
                *m_system->external_potential_matrix +
                0.5 * coulomb_matrix();

            return (P * H).trace() + m_xc_integral_engine->energy();
        }

        inline
        Eigen::MatrixXd PureKSFockMatrixGenerator::energy_hessian( std::shared_ptr<const System> system,
                const Eigen::MatrixXd& C,
                const Eigen::VectorXd& eps,
                const std::vector<unsigned>& atoms,
                std::shared_ptr<const TwoElectronIntegralEngineFactory> ie_factory,
                std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen ) const
        {
            return Eigen::MatrixXd::Zero(3, 3);
        }

        class HFFockMatrixGenerator: public FockMatrixGenerator {
        public:
            HFFockMatrixGenerator( std::shared_ptr<const System>,
                                   std::unique_ptr<JKMatrixGenerator> );

            void set_density_matrix( const Eigen::MatrixXd&,
                                     const Eigen::MatrixXd&,
                                     bool incremental = false );

            void calc_matrix_core_gradient( std::vector<unsigned> &atoms, const Eigen::MatrixXd& P );

            void set_density_matrix_for_CPHF( const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd&,
                                              const Eigen::MatrixXd& );

            const Eigen::MatrixXd& coulomb_matrix() const;
            const std::vector<la::Tensor3>& coulomb_matrix_core_gradient() const;
            const Eigen::MatrixXd& exchange_matrix( Spin ) const;
            const std::vector<la::Tensor3>& exchange_matrix_core_gradient() const;

            double energy() const;
            double electronic_energy() const;
            const Eigen::MatrixXd& exchange_matrix_deriv_C( Spin s ) const;
            using FockMatrixGenerator::energy_gradient;
            Eigen::MatrixXd energy_gradient( std::shared_ptr<const System> system,
                                       const Eigen::MatrixXd& P_alpha,
                                       const Eigen::MatrixXd& P_beta,
                                       const Eigen::MatrixXd& W,
                                       const std::vector<unsigned>& atoms ) const override;

            std::vector<la::Tensor3> matrix_core_gradient(
                const std::vector<unsigned>& atoms ) const;

            Eigen::MatrixXd energy_hessian( std::shared_ptr<const System> system,
                                      const Eigen::MatrixXd& C,
                                      const Eigen::VectorXd& eps,
                                      const std::vector<unsigned>& atoms,
                                      std::shared_ptr<const TwoElectronIntegralEngineFactory> ie_factory,
                                      std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen ) const;

        private:
            std::shared_ptr<const System> m_system;
            std::unique_ptr<JKMatrixGenerator> m_JK_matrix_generator;
            std::unique_ptr<JKMatrixCoreGradientGenerator> m_JK_matrix_core_gradient_generator;

            Eigen::MatrixXd m_P[2];
        };

        inline
        const Eigen::MatrixXd&
        HFFockMatrixGenerator::coulomb_matrix() const
        {
            return m_JK_matrix_generator->coulomb_matrix();
        }

        inline
        const std::vector<la::Tensor3>&
        HFFockMatrixGenerator::coulomb_matrix_core_gradient() const
        {
            return m_JK_matrix_core_gradient_generator->coulomb_matrix_core_gradient();
        }

        inline
        const Eigen::MatrixXd&
        HFFockMatrixGenerator::exchange_matrix( Spin s ) const
        {
            return m_JK_matrix_generator->exchange_matrix( s );
        }

        inline
        const std::vector<la::Tensor3>&
        HFFockMatrixGenerator::exchange_matrix_core_gradient() const
        {
            return m_JK_matrix_core_gradient_generator->exchange_matrix_core_gradient();
        }

        inline
        const Eigen::MatrixXd&
        HFFockMatrixGenerator::exchange_matrix_deriv_C( Spin s ) const
        {
            return m_JK_matrix_generator->exchange_matrix( s );
        }

        inline
        double HFFockMatrixGenerator::energy() const
        {
            return electronic_energy() + *( m_system->efield_energy );
        }

        inline
        double HFFockMatrixGenerator::electronic_energy() const
        {
            const Eigen::MatrixXd Pa = m_P[SPIN_ALPHA];
            const Eigen::MatrixXd Ha =
                *m_system->basis_set.kinetic_matrix +
                *m_system->external_potential_matrix +
                0.5 * ( coulomb_matrix() +
                        exchange_matrix( SPIN_ALPHA ) );

            const Eigen::MatrixXd Pb = m_P[SPIN_BETA];
            const Eigen::MatrixXd Hb =
                *m_system->basis_set.kinetic_matrix +
                *m_system->external_potential_matrix +
                0.5 * ( coulomb_matrix() +
                        exchange_matrix( SPIN_BETA ) );

            return (Pa * Ha + Pb * Hb).trace();
        }

    }
}

#endif
