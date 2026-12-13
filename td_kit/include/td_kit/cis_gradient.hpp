/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_CIS_GRADIENT_HPP
#define NIEDOIDA_TD_KIT_CIS_GRADIENT_HPP

#include <Eigen/Dense>
#include "core_kit/system.hpp"
#include "core_kit/promolecule.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"

namespace niedoida {
    namespace td {
		
		class CIS_gradient{
			public:

				enum Multiplicity {
				SINGLET,
				TRIPLET
			};
			CIS_gradient( 
				Multiplicity multiplicity,
				std::shared_ptr<const core::System> system,
				const Eigen::MatrixXd C,
				const Eigen::VectorXd eps,
				std::shared_ptr<const core::TwoElectronIntegralEngineFactory> fm_gen,
				unsigned no_frozen,
				unsigned no_deleted,
				unsigned no_states,
				unsigned no_roots,
				std::size_t state_ind,
				const std::vector<unsigned> &unique_atoms);

			Eigen::MatrixXd calc_cis_gradient(
				std::shared_ptr<const core::System> system,
				const Eigen::MatrixXd C,
				const Eigen::VectorXd eps,
				const Eigen::MatrixXd coeffs,
				std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory,
				std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen);
		private:
			Eigen::MatrixXd calc_sigma_gradient(
				const Eigen::MatrixXd &ci_coeffs ,
				const Eigen::MatrixXd &u_virt_occ ,
				const Eigen::MatrixXd &dS_virt_virt, const Eigen::MatrixXd &dS_occ_occ,
				const Eigen::MatrixXd &F_mo_ov, const Eigen::MatrixXd &F_mo_oo, const Eigen::MatrixXd &F_mo_vv) ;

		   void calc_sigma_gradient_core( const std::vector<Eigen::MatrixXd >& ci_coeffs,
				core::PseudoFockMultiMatrixGenerator &m_fock_matrix_generator,
				const Eigen::VectorXd &eps,
				std::shared_ptr<const core::System> system,
				std::size_t atom_ind,
				Eigen::MatrixXd  & core_grad_dx,
				Eigen::MatrixXd  & core_grad_dy,
				Eigen::MatrixXd  & core_grad_dz);

			void calc_pseudo_fock( const std::vector<Eigen::MatrixXd >& ci_coeffs,
				core::PseudoFockMultiMatrixGenerator &m_fock_matrix_generator,
				Eigen::MatrixXd &F_mo_ov, Eigen::MatrixXd &F_mo_oo, Eigen::MatrixXd &F_mo_vv );

			std::vector< Eigen::MatrixXd > calc_Z_vector( const Eigen::MatrixXd &F_mo_oo, const Eigen::MatrixXd &F_mo_vv, const Eigen::MatrixXd &ci_coeffs,  std::shared_ptr<const core::System> system,
				const Eigen::MatrixXd &C,
				const Eigen::VectorXd &eps,
				std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory,
				std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen);

			void calc_d_Fock_oo_vv( 
				const std::vector< Eigen::MatrixXd > &u_x_virt_occ,
				const std::vector< Eigen::MatrixXd > &u_y_virt_occ,
				const std::vector< Eigen::MatrixXd > &u_z_virt_occ,
				std::unique_ptr<core::FockMatrixGenerator> &m_fock_matrix_generator,
				const std::vector< Eigen::MatrixXd > &dFock_x_occ_occ,
				const std::vector< Eigen::MatrixXd > &dFock_y_occ_occ,
				const std::vector< Eigen::MatrixXd > &dFock_z_occ_occ,
				const std::vector< Eigen::MatrixXd > &dS_x_occ_occ,
				const std::vector< Eigen::MatrixXd > &dS_y_occ_occ,
				const std::vector< Eigen::MatrixXd > &dS_z_occ_occ,
				const std::vector< Eigen::MatrixXd > &dFock_x_virt_virt,
				const std::vector< Eigen::MatrixXd > &dFock_y_virt_virt,
				const std::vector< Eigen::MatrixXd > &dFock_z_virt_virt,
				const std::vector< Eigen::MatrixXd > &dS_x_virt_virt,
				const std::vector< Eigen::MatrixXd > &dS_y_virt_virt,
				const std::vector< Eigen::MatrixXd > &dS_z_virt_virt,
				const std::vector< Eigen::MatrixXd > &psFx,
				const std::vector< Eigen::MatrixXd > &psFy,
				const std::vector< Eigen::MatrixXd > &psFz,
				const Eigen::VectorXd &eps,
				const Eigen::VectorXd &eps_virt,
				const Eigen::MatrixXd & ci_coeffs);
			protected:
				unsigned _no_frozen;
				unsigned _no_deleted;
				unsigned _no_states;
				unsigned _no_roots;
				unsigned _no_orbitals;
				unsigned _no_occ;
				unsigned _no_virt;
				unsigned _no_atoms;

				std::size_t _state_ind;
				Multiplicity _mult;

				Eigen::MatrixXd _C;
				Eigen::MatrixXd _C_occ;
				Eigen::MatrixXd _C_virt;

				std::vector< double > _d_delta_eps_accu_dx, _d_delta_eps_accu_dy, _d_delta_eps_accu_dz;

				std::vector<unsigned> _unique_atoms;
		};

		Eigen::MatrixXd energy_gradient_cis(
				std::shared_ptr<const core::System> system,
				const Eigen::MatrixXd C,
				const Eigen::VectorXd eps,
				const Eigen::MatrixXd coefs,
				std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory,
				std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen,
				unsigned no_frozen,
				unsigned no_deleted,
				unsigned no_states,
				unsigned no_roots,
				const std::vector<unsigned> &unique_atoms,
				std::size_t state_ind,
				bool singlet );

		Eigen::MatrixXd gradient_from_z_vector(
			std::shared_ptr<const core::System> system,
			const Eigen::MatrixXd &C,
			const Eigen::VectorXd &eps,
			const std::vector<unsigned>& atoms,
			std::vector< Eigen::MatrixXd > & dS_x_occ_occ,
			std::vector< Eigen::MatrixXd > & dS_y_occ_occ,
			std::vector< Eigen::MatrixXd > & dS_z_occ_occ,
			std::vector< Eigen::MatrixXd > & dS_x_occ_virt,
			std::vector< Eigen::MatrixXd > & dS_y_occ_virt,
			std::vector< Eigen::MatrixXd > & dS_z_occ_virt,
			std::vector< Eigen::MatrixXd > & dFock_x_occ_virt,
			std::vector< Eigen::MatrixXd > & dFock_y_occ_virt,
			std::vector< Eigen::MatrixXd > & dFock_z_occ_virt,
			const std::vector< Eigen::MatrixXd > & z_vec,
			std::vector< Eigen::MatrixXd > & psFx,
			std::vector< Eigen::MatrixXd > & psFy,
			std::vector< Eigen::MatrixXd > & psFz,
			std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory,
			std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen);

		std::vector< Eigen::MatrixXd > transform_ci_coeffs( Eigen::MatrixXd ci_coeffs_v, unsigned m_no_occ, unsigned m_no_virt, unsigned m_no_frozen, unsigned m_no_deleted );


		void calc_psF(  	std::shared_ptr<const core::System> system,
							std::vector< Eigen::MatrixXd > & psFx,
							std::vector< Eigen::MatrixXd > & psFy,
							std::vector< Eigen::MatrixXd > & psFz,
							const Eigen::MatrixXd &C,
							const Eigen::VectorXd &eps,
							const std::vector<unsigned>& atoms,
							std::vector< Eigen::MatrixXd > & dS_x_occ_occ,
							std::vector< Eigen::MatrixXd > & dS_y_occ_occ,
							std::vector< Eigen::MatrixXd > & dS_z_occ_occ, std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen
					  );
	}
}
#endif
