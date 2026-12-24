/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_FITTED_COULOMB_GRADIENT_HPP
#define NIEDOIDA_CORE_KIT_FITTED_COULOMB_GRADIENT_HPP

#include <memory>
#include <vector>

#include <Eigen/Core>

#include "core_kit/system.hpp"

namespace niedoida {
    namespace core {
        /**
         * @brief The gradient of the Coulomb energy of density fitting.
         *
         * The derivatives with respect to the coordinates of the atoms
         * (atoms.size() x 3, hartree/bohr) of
         *
         *   E = sum_A d_A sum_ij (A|ij) P_ij - 1/2 sum_AB d_A (A|B) d_B
         *
         * at a fixed, symmetric density matrix P and fixed coefficients d
         * of the auxiliary basis set of the system, i.e. those of the
         * integrals.  E is stationary with respect to d for the fitting
         * coefficients, sum_B (A|B) d_B = sum_ij (A|ij) P_ij, and is then
         * the Coulomb energy 1/2 sum_ij P_ij J_ij of the fitted J.
         *
         * The shells may have any angular momenta (auxiliary basis sets go
         * beyond the d functions, where the kernels of
         * OS1TwoElectronIntegralGradientEngine end), as long as those of a
         * pair of regular shells and an auxiliary one add up to less than
         * 20.
         *
         * Runs on the threads of the global thread pool.  All the MPI
         * processes have to call it, and all get the same gradient.
         *
         * @param charge_bound a bound of sum_A |d_A| (A|A)^1/2, for the
         * Schwarz estimates of the pairs of shells
         */
        Eigen::MatrixXd
        fitted_coulomb_gradient(std::shared_ptr<const System> system,
                                const Eigen::MatrixXd& P,
                                const Eigen::VectorXd& d,
                                double charge_bound,
                                const std::vector<unsigned>& atoms);
    }
}

#endif
