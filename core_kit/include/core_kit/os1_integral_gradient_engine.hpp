/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef OS1_INTEGRAL_GRADIENT_ENGINE_HPP
#define	OS1_INTEGRAL_GRADIENT_ENGINE_HPP

#include "core_kit/system.hpp"
#include "core_kit/two_electron_operator.hpp"

namespace niedoida {
  namespace core {
      class OS1OneElectronIntegralGradientEngine {
      public:
	OS1OneElectronIntegralGradientEngine(std::shared_ptr<const System> system);

	  void overlap_gradient(std::size_t atom, Eigen::MatrixXd& sx, Eigen::MatrixXd& sy, Eigen::MatrixXd& sz) const;
	  void kinetic_gradient(std::size_t atom, Eigen::MatrixXd& kx, Eigen::MatrixXd& ky, Eigen::MatrixXd& kz) const;
	  void ne_gradient(std::size_t atom, Eigen::MatrixXd& nx, Eigen::MatrixXd& ny, Eigen::MatrixXd& nz) const;


     private:
	 void clear_matrices(Eigen::MatrixXd& sx, Eigen::MatrixXd& sy, Eigen::MatrixXd& sz) const;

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

     class OS1OneElectronIntegralGradientEngineHerm {
     public:
       OS1OneElectronIntegralGradientEngineHerm(std::shared_ptr<const System> system);

	 void overlap_gradient(std::size_t atom, Eigen::MatrixXd& sx, Eigen::MatrixXd& sy, Eigen::MatrixXd& sz) const;
	 void kinetic_gradient(std::size_t atom, Eigen::MatrixXd& kx, Eigen::MatrixXd& ky, Eigen::MatrixXd& kz) const;
	 void ne_gradient(std::size_t atom, Eigen::MatrixXd& nx, Eigen::MatrixXd& ny, Eigen::MatrixXd& nz) const;


     private:
	 void clear_matrices(Eigen::MatrixXd& sx, Eigen::MatrixXd& sy, Eigen::MatrixXd& sz) const;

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


     // The first derivatives of the electron-repulsion integrals over
     // quartets of shells, with respect to the coordinates of the atoms,
     // or of the integrals of another operator, if it is given.
     class OS1TwoElectronIntegralGradientEngine {
     public:
       OS1TwoElectronIntegralGradientEngine(std::shared_ptr<const System> system,
                                            const TwoElectronOperator& op = {});

         // The derivatives of the integrals (IJ|KL) with respect to the
         // coordinates of the atoms of the four shells: g[(centre * 3 + x)
         // * n + index], centre 0 to 3 for the atoms of I to L, x for x, y,
         // z, n the product of the numbers of functions of the shells and
         // index = ((i * nJ + j) * nK + k) * nL + l.  If two shells are on
         // one atom, the derivatives with respect to that atom are the sum
         // of their centres' (see atom_gradient).  Writes all 12 n
         // elements; all are zero if the four shells are on one atom.
         void calc(std::size_t I, std::size_t J, std::size_t K, std::size_t L, double* g) const;

         // Adds to gx, gy, gz the derivatives with respect to atom, from
         // the result g of calc(I, J, K, L, g).
         void atom_gradient(std::size_t atom, std::size_t I, std::size_t J, std::size_t K, std::size_t L,
                            const double* g, double* gx, double* gy, double* gz) const;

         // Adds to gx, gy, gz the derivatives with respect to atom, as
         // calc(I, J, K, L, g) followed by atom_gradient: for more than one
         // atom of a quartet, use those.
         void calc(std::size_t atom, std::size_t I, std::size_t J, std::size_t K, std::size_t L,
                   double* gx, double* gy, double* gz) const;

         // the atom of shell I
         std::size_t shell_atom(std::size_t I) const { return _shell_atom[I]; }

     private:
         // the derivatives over subshells I to L (indices into _subshells),
         // as in calc
         void calc_subshell(std::size_t I, std::size_t J, std::size_t K, std::size_t L, double* g) const;

         TwoElectronOperator _operator;

	 Eigen::MatrixXd _r;

	 std::vector<std::size_t> _first_contraction_on_atom;

	 struct Subshell {
	     unsigned int l;
	     Eigen::VectorXd exps;
	     Eigen::VectorXd coeffs;
	     std::size_t atom;
	 };

	 std::vector<std::size_t> _first_subshell_on_atom;
	 std::vector<std::size_t> _no_subshells_on_atom;
	 std::vector<Subshell> _subshells;

	 std::vector<std::size_t> _first_subshell_in_shell;
	 std::vector<std::size_t> _no_subshells_in_shell;
	 std::vector<std::size_t> _no_contractions_in_shell;
	 std::vector<std::size_t> _shell_atom;
     };
  }
}
#endif

