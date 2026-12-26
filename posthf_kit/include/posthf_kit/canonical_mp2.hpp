/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CANONICAL_MP2_HPP
#define NIEDOIDA_POSTHF_KIT_CANONICAL_MP2_HPP

#include "posthf_kit/mp2_base.hpp"

#include "core_kit/system.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/integral_engine_factory.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "core_kit/spin.hpp"
#include "core_kit/basis_set_info.hpp"
#include <utility>

#include <boost/multi_array.hpp>

namespace niedoida {

    namespace posthf {

/**
 * testowa implementacja MP2
 */
        class NaiveMP2: public MP2, public niedoida::core::BasisSetInfo {
        public:
            NaiveMP2(const std::shared_ptr<const niedoida::core::System> system,
                     std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> two_e_int_eng,
                     const std::vector<double>& e,
                     const Eigen::MatrixXd& C);

            double energy_correction() const;
        private:
            const Eigen::MatrixXd m_C;
            const std::vector<double> m_e;
            unsigned m_no_elect_alpha;
            unsigned m_no_elect_beta;
            unsigned m_n;
            std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> m_2ei;
            std::vector<bool> m_occ_alpha;
            std::vector<bool> m_occ_beta;
            std::vector<niedoida::core::Request> m_requests;
            boost::multi_array<double, 2> m_buf;
            Eigen::VectorXd m_gmo;
            double m_energy;
    
            void integral_transform();
            void partial_int_transform(unsigned);
            double transform_coeff(
                unsigned, unsigned, unsigned, unsigned,
                unsigned, unsigned, unsigned, unsigned,
                unsigned, unsigned, unsigned, unsigned);
            void compute_energy_correction();
        };

        inline 
        double NaiveMP2::energy_correction() const { 
            return m_energy; 
        }

/**
 * testowa implementacja Unrestricted MP2
 */
        class NaiveUMP2: public MP2, public niedoida::core::BasisSetInfo {
        public:
            NaiveUMP2(const std::shared_ptr<const niedoida::core::System> system,
                      std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> two_e_int_eng,
                      const Eigen::VectorXd& e_alpha,
                      const Eigen::VectorXd& e_beta,
                      const Eigen::MatrixXd& C_alpha,
                      const Eigen::MatrixXd& C_beta);

            double energy_correction() const;
        private:
            const Eigen::MatrixXd m_C_alpha;
            const Eigen::MatrixXd m_C_beta;
            const Eigen::VectorXd m_e_alpha;
            const Eigen::VectorXd m_e_beta;

            unsigned m_no_elect_alpha;
            unsigned m_no_elect_beta;
            unsigned m_n;
            std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> m_2ei;
            std::vector<bool> m_occ_alpha;
            std::vector<bool> m_occ_beta;
            std::vector<niedoida::core::Request> m_requests;
            boost::multi_array<double, 2> m_buf;
            Eigen::VectorXd m_gmo;
            double m_energy;
    
            void integral_transform_AAAA();
            void partial_int_transform_AAAA(unsigned);
            double transform_coeff_AAAA(
                unsigned, unsigned, unsigned, unsigned,
                unsigned, unsigned, unsigned, unsigned,
                unsigned, unsigned, unsigned, unsigned);
            void compute_energy_correction_AAAA();

            void integral_transform_BBBB();
            void partial_int_transform_BBBB(unsigned);
            double transform_coeff_BBBB(
                unsigned, unsigned, unsigned, unsigned,
                unsigned, unsigned, unsigned, unsigned,
                unsigned, unsigned, unsigned, unsigned);
            void compute_energy_correction_BBBB();

            void integral_transform_ABAB();
            void partial_int_transform_ABAB(unsigned);
            double transform_coeff_ABAB(
                unsigned, unsigned, unsigned, unsigned,
                unsigned, unsigned, unsigned, unsigned,
                unsigned, unsigned, unsigned, unsigned);
            void compute_energy_correction_ABAB();
        };

        inline 
        double NaiveUMP2::energy_correction() const { 
            return m_energy; 
        }

/*
 * new restricted mp2
 */

        class RHF_MP2: public MP2, public niedoida::core::BasisSetInfo {
        public:
            RHF_MP2(
                std::shared_ptr<const niedoida::core::System> system,
                std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> two_e_int_eng,
                const Eigen::VectorXd& e,
                const Eigen::MatrixXd& C,
                unsigned long memory_pool,
                unsigned no_frozen,
                unsigned no_deleted,
                double threshold,
                const bool dc);

            double energy_correction() const;

        private:
            const bool m_dc;
            Eigen::VectorXd m_e;
            unsigned m_n;
            unsigned m_no_frozen;
            unsigned m_no_deleted;
            unsigned long m_memory_pool;
            std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> m_2ei;
            double m_int_tresh;
            unsigned m_no_occ;
            unsigned m_no_virt;
            unsigned m_max_no_requests;
            std::vector<niedoida::core::Request> m_requests;
  
            Eigen::MatrixXd m_C_occ, m_C_virt, m_C_T_virt, m_C_T_occ;
            Eigen::MatrixXd m_TT_1, m_TT_2, m_TT_3, m_TT_4, m_TT_5;
  
            boost::multi_array<double, 1> m_buf;
            boost::multi_array<double, 3> m_T1;
  
            bool fill_int_buff(unsigned P, unsigned Q, unsigned R,
                               unsigned S1, unsigned& S2);
            std::size_t trans1(double *buf_ptr, unsigned P, unsigned Q, 
                               unsigned R, unsigned S, unsigned j_begin, unsigned j_scope);
            void trans23(unsigned j_scope);
            void trans4(unsigned j_scope);

            void alloc_mem();
            void update_e2(unsigned j_begin, unsigned j_end);
            double m_e2;

            unsigned m_no_full_passes;
            unsigned m_no_occ_in_full_pass;
            unsigned m_overflow;
            void determine_passes();

            niedoida::core::SchwartzEstimator m_schwartz;
            boost::mpi::communicator m_comm;
        };

        inline
        double RHF_MP2::energy_correction() const { 
            return m_e2; 
        }

        class RHF_MP2_IMP: public MP2, public niedoida::core::BasisSetInfo {
        public:
            RHF_MP2_IMP(
                std::shared_ptr<const niedoida::core::System> system,
                std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> two_e_int_eng,
                const Eigen::VectorXd& e,
                const Eigen::MatrixXd& C,
                unsigned long memory_pool,
                unsigned no_frozen,
                unsigned no_deleted,
                double threshold,
                const bool dc);

            double energy_correction() const;

        private:
            const bool m_dc;
            Eigen::VectorXd m_e;
            unsigned m_n;
            unsigned m_no_frozen;
            unsigned m_no_deleted;
            unsigned long m_memory_pool;
            std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> m_2ei;
            double m_int_tresh;
            unsigned m_no_occ;
            unsigned m_no_virt;
            unsigned m_max_no_requests;
            std::vector<niedoida::core::Request> m_requests;
            double m_e2;
            niedoida::core::SchwartzEstimator m_schwartz;
            unsigned m_no_full_passes;
            unsigned m_no_occ_in_full_pass;
            unsigned m_overflow;
  
            Eigen::MatrixXd m_C_occ, m_C_virt, m_C_T_virt, m_C_T_occ;
            Eigen::MatrixXd m_Ci_occ, m_TT_1, m_TT_2, m_TT_2a, m_TT_3, m_TT_4;
            Eigen::VectorXd m_C_sprs;
  
            boost::multi_array<double, 1> m_buf;
            boost::multi_array<double, 4> m_T_1;
            boost::multi_array<double, 4> m_T_1a;
            boost::multi_array<double, 4> m_T_2;

            boost::mpi::communicator m_comm;
  
            bool fill_int_buff(unsigned P, unsigned Q, unsigned R,
                               unsigned S1, unsigned& S2);
            void first_half(unsigned i_begin, unsigned i_scope);
            void second_half(unsigned i_begin, unsigned i_scope);

            void alloc_mem();

            void determine_passes();

        };

        inline
        double RHF_MP2_IMP::energy_correction() const { 
            return m_e2; 
        }

        class RHF_MP2_MINMEM: public MP2, public niedoida::core::BasisSetInfo {
        public:
            RHF_MP2_MINMEM(
                std::shared_ptr<const niedoida::core::System> system,
                std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> two_e_int_eng,
                const Eigen::VectorXd& e,
                const Eigen::MatrixXd& C,
                unsigned long memory_pool,
                unsigned no_frozen,
                unsigned no_deleted,
                double threshold,
                const bool dc);

            double energy_correction() const;

        private:
            const bool m_dc;
            Eigen::VectorXd m_e;
            unsigned m_n;
            unsigned m_no_frozen;
            unsigned m_no_deleted;
            unsigned long m_memory_pool;
            std::unique_ptr<niedoida::core::TwoElectronIntegralEngine> m_2ei;
            double m_int_tresh;
            unsigned m_no_occ;
            unsigned m_no_virt;
            unsigned m_max_no_requests;
            std::vector<niedoida::core::Request> m_requests;
            double m_e2;
            niedoida::core::SchwartzEstimator m_schwartz;
            unsigned m_no_pairs_in_full_pass;
            unsigned m_no_pairs;
            unsigned m_no_passes;
            double m_max_C_virt;
  
            Eigen::MatrixXd m_C_occ, m_C_virt, m_C_T_virt, m_C_T_occ;
            Eigen::MatrixXd m_I2_ij, m_I3_ij, m_I4_ij, m_P_prs, m_P_pr;
  
            std::vector<std::pair<unsigned, unsigned> > m_ij;
            std::vector<std::pair<unsigned, unsigned> > m_ij_indices;

            boost::multi_array<double, 1> m_buf;
            boost::multi_array<double, 3> m_I;
            boost::multi_array<double, 3> m_P;

            boost::mpi::communicator m_comm;
    
            void trans(const unsigned ij_begin, const unsigned ij_end);
            void contract_integrals(const niedoida::core::Request& request,
                                    const unsigned ij_size);
            void contract_integral(const unsigned alpha, const unsigned beta,
                                   const unsigned gamma, const unsigned delta,
                                   const double g, const unsigned ij_size);
            void calc_P();
            void calc_P_prs();
            void second_half_ij(const unsigned i, const unsigned j);
            void alloc_mem();
            void determine_passes();
        };

        inline
        double RHF_MP2_MINMEM::energy_correction() const { 
            return m_e2; 
        }

        /// Integral-direct MP2 with a closed-shell reference: the integrals
        /// are computed anew in each pass over some of the occupied orbitals,
        /// as many as memory_pool (in bytes) allows, and the MPI processes
        /// share the passes. If the SCF used symmetry, only the
        /// transformed integrals that are not zero by symmetry under its
        /// abelian group are stored, made from the distinct shell pairs, and
        /// the pairs of occupied orbitals are those that are distinct under
        /// the point group, if the SCF used all of it.
        /// threshold is that of the contributions to the transformed
        /// integrals; dc selects the energy expression of DCPT2.
        class RHF_MP2_IMP_2: public MP2 {
        public:
            RHF_MP2_IMP_2(
                std::shared_ptr<const niedoida::core::System> system,
                std::shared_ptr<const niedoida::core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                const Eigen::VectorXd& e,
                const Eigen::MatrixXd& C,
                unsigned long memory_pool,
                unsigned no_frozen,
                unsigned no_deleted,
                double threshold,
                std::size_t cache_size,
                const bool dc);

            double energy_correction() const { return m_e2; }

        private:
            double m_e2;
        };

        /// The same with an unrestricted reference; e, C, no_frozen and
        /// no_deleted are those of the alpha and beta orbitals
        class UHF_MP2_IMP_2: public MP2 {
        public:
            UHF_MP2_IMP_2(
                std::shared_ptr<const niedoida::core::System> system,
                std::shared_ptr<const niedoida::core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                const Eigen::VectorXd e[2],
                const Eigen::MatrixXd C[2],
                unsigned long memory_pool,
                const unsigned no_frozen[2],
                const unsigned no_deleted[2],
                double threshold,
                std::size_t cache_size);

            double energy_correction() const { return m_e2; }

        private:
            double m_e2;
        };

        /// Density-fitted MP2 with a closed-shell reference, in the system's
        /// posthf_aux_basis_set. If the SCF used symmetry, only the fitted
        /// integrals that are not zero by symmetry under its abelian group
        /// are stored, made from the distinct auxiliary shells, and the
        /// energy is that of the pairs of occupied orbitals that are distinct
        /// under the point group, if the SCF used all of it. Every MPI
        /// process does all of the work.
        class DF_RHF_MP2: public MP2 {
        public:
            DF_RHF_MP2(
                std::shared_ptr<const niedoida::core::System> system,
                std::shared_ptr<const niedoida::core::PostHFQuasiTwoElectronIntegralEngineFactory> quasi_two_e_ie_factory,
                const Eigen::VectorXd& e,
                const Eigen::MatrixXd& C,
                unsigned no_frozen,
                unsigned no_deleted,
                double threshold,
                const bool dc);

            double energy_correction() const { return m_e2; }

        private:
            double m_e2;
        };
    }

}
#endif
