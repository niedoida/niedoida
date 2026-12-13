/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef TAO_UTILS_HPP
#define TAO_UTILS_HPP

#include <petsctao.h>

#include <string>

#include <Eigen/Dense>
namespace niedoida {
	namespace misc{
	std::string tao_solver_status_string(TaoConvergedReason reason);

	Eigen::VectorXd petsc2arma(Vec v);

	void arma2petsc(const Eigen::VectorXd& u, Vec v);

	// PETSc 3.17 renamed several TAO functions; these wrappers call
	// whichever spelling the installed PETSc provides.
	inline PetscErrorCode tao_set_solution(Tao tao, Vec x)
	{
#if PETSC_VERSION_GE(3, 17, 0)
	    return TaoSetSolution(tao, x);
#else
	    return TaoSetInitialVector(tao, x);
#endif
	}

	inline PetscErrorCode tao_get_solution(Tao tao, Vec* x)
	{
#if PETSC_VERSION_GE(3, 17, 0)
	    return TaoGetSolution(tao, x);
#else
	    return TaoGetSolutionVector(tao, x);
#endif
	}

	inline PetscErrorCode tao_get_gradient(Tao tao, Vec* g)
	{
#if PETSC_VERSION_GE(3, 17, 0)
	    return TaoGetGradient(tao, g, nullptr, nullptr);
#else
	    return TaoGetGradientVector(tao, g);
#endif
	}

	inline PetscErrorCode tao_set_objective_and_gradient(
	    Tao tao,
	    PetscErrorCode (*func)(Tao, Vec, PetscReal*, Vec, void*),
	    void* ctx)
	{
#if PETSC_VERSION_GE(3, 17, 0)
	    return TaoSetObjectiveAndGradient(tao, nullptr, func, ctx);
#else
	    return TaoSetObjectiveAndGradientRoutine(tao, func, ctx);
#endif
	}
	}
}

#endif
