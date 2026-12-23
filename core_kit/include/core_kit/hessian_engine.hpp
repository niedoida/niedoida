/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef HESSIAN_ENGINE_HPP
#define	HESSIAN_ENGINE_HPP

#include <array>
#include <cstddef>
#include <memory>
#include <vector>

#include "core_kit/system.hpp"
#include "core_kit/dFock.hpp"
#include "gto_d2_kit/eri_hessian.hpp"

namespace niedoida{
  namespace core {
    class OneElectronD2IntegralEngine {
    public:
      OneElectronD2IntegralEngine(std::shared_ptr<const System> system);
    
      void d2_overlap(std::size_t A, 
		      std::size_t B, 
		      Eigen::MatrixXd &d2sxx,
		      Eigen::MatrixXd &d2sxy,
		      Eigen::MatrixXd &d2sxz,
		      Eigen::MatrixXd &d2syy,
		      Eigen::MatrixXd &d2syz,
		      Eigen::MatrixXd &d2szz) const;
    
      void d2_kinetic(std::size_t A, 
		      std::size_t B, 
		      Eigen::MatrixXd &d2kxx,
		      Eigen::MatrixXd &d2kxy,
		      Eigen::MatrixXd &d2kxz,
		      Eigen::MatrixXd &d2kyy,
		      Eigen::MatrixXd &d2kyz,
		      Eigen::MatrixXd &d2kzz) const;
    
      void d2_ne(std::size_t D,
		 std::size_t E, 
		 Eigen::MatrixXd &d2nexx,
		 Eigen::MatrixXd &d2nexy,
		 Eigen::MatrixXd &d2nexz,
		 Eigen::MatrixXd &d2neyx,
		 Eigen::MatrixXd &d2neyy,
		 Eigen::MatrixXd &d2neyz,
		 Eigen::MatrixXd &d2nezx,
		 Eigen::MatrixXd &d2nezy,
		 Eigen::MatrixXd &d2nezz) const;
    
    
    private:
      void clear_overlap_kinetic_matrices(
					  Eigen::MatrixXd &d2sxx,
					  Eigen::MatrixXd &d2sxy,
					  Eigen::MatrixXd &d2sxz,
					  Eigen::MatrixXd &d2syy,
					  Eigen::MatrixXd &d2syz,
					  Eigen::MatrixXd &d2szz) const;
    
      void clear_coulomb_matrices(
				  Eigen::MatrixXd &d2nexx,
				  Eigen::MatrixXd &d2nexy,
				  Eigen::MatrixXd &d2nexz,
				  Eigen::MatrixXd &d2neyx,
				  Eigen::MatrixXd &d2neyy,
				  Eigen::MatrixXd &d2neyz,
				  Eigen::MatrixXd &d2nezx,
				  Eigen::MatrixXd &d2nezy,
				  Eigen::MatrixXd &d2nezz) const;
    
      std::size_t _no_atoms;
      Eigen::MatrixXd _xAB;
      Eigen::MatrixXd _yAB;
      Eigen::MatrixXd _zAB;
      Eigen::MatrixXd _r;
    
      std::size_t _no_contractions;
      std::vector<std::size_t> _first_contraction_on_atom;
    
      std::vector<unsigned int> _charge;
    
      struct Shell {
        std::vector<unsigned> l;
        Eigen::VectorXd exps;
        Eigen::MatrixXd coeffs;
      };

      std::vector<std::size_t> _first_shell_on_atom;
      std::vector<std::size_t> _no_shells_on_atom;
      std::vector<Shell> _shells;
    };

    void energy_hessian_from_cphf(
				       std::shared_ptr<const System> system,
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
				       std::vector< Eigen::MatrixXd > & u_x,
				       std::vector< Eigen::MatrixXd > & u_y,
				       std::vector< Eigen::MatrixXd > & u_z,
				       std::shared_ptr<const TwoElectronIntegralEngineFactory> ie_factory,
				       std::shared_ptr<const FockMatrixGeneratorFactory> fm_gen);

    /// Second derivatives of the electron repulsion integrals over quartets of
    /// contracted shells.
    class OS1TwoElectronD2IntegralEngine {
    public:
      OS1TwoElectronD2IntegralEngine(std::shared_ptr<const System> system);

      /// The products of the functions of two shells (of every pair of the
      /// subshells of SP shells).
      struct ShellPair {
        struct Subshells {
          std::size_t offset1;
          std::size_t offset2;
          gto_d2::ShellPair functions;
        };
        std::size_t size1;
        std::size_t size2;
        std::vector<Subshells> subshells;
      };

      ShellPair pair(std::size_t I, std::size_t J) const;

      /// Adds to h the derivatives of the integrals (IJ|KL) with respect to
      /// all pairs of the centers of the shells: d^2 / (dR_a,k dR_b,l) for the
      /// centers a <= b (0, ..., 3 for I, ..., L) goes to
      /// h[(9 * gto_d2::eri_hessian_block(a, b) + 3 * k + l) * N + e], where N
      /// is the number of integrals in the quartet and e the index of the
      /// integral (row-major); see gto_d2_kit/eri_hessian.hpp.  Centers are
      /// treated as independent also when they are on the same atom.
      ///
      /// The pairs do not change from quartet to quartet, so in a loop over
      /// quartets they should be calculated once.
      void calc(const ShellPair& IJ, const ShellPair& KL, double* h) const;

      void calc(std::size_t I, std::size_t J, std::size_t K, std::size_t L,
		double* h) const
      {
        calc(pair(I, J), pair(K, L), h);
      }

      /// Adds the derivatives d^2 / (dR_atom1 dR_atom2) of the integrals
      /// (IJ|KL).  When more than one pair of atoms is needed, it is cheaper
      /// to call the function above once.
      void calc(std::size_t atom1, std::size_t atom2, std::size_t I, std::size_t J, std::size_t K, std::size_t L,
		double* const d2eexx,
		double* const d2eexy,
		double* const d2eexz,
		double* const d2eeyx,
		double* const d2eeyy,
		double* const d2eeyz,
		double* const d2eezx,
		double* const d2eezy,
		double* const d2eezz) const;

    private:
      struct Subshell {
        unsigned int l;
        Eigen::VectorXd exps;
        Eigen::VectorXd coeffs;
      };

      struct Shell {
        std::size_t atom;
        std::array<double, 3> r;
        std::size_t size;
        std::vector<Subshell> subshells;
      };

      std::vector<Shell> _shells;
    };
  }
}
#endif
