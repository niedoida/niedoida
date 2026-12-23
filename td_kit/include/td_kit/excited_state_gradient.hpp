/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_EXCITED_STATE_GRADIENT_HPP
#define NIEDOIDA_TD_KIT_EXCITED_STATE_GRADIENT_HPP

#include "core_kit/fock_matrix_generator_factory.hpp"
#include "core_kit/system.hpp"
#include "td_kit/restricted_td.hpp"
#include "td_kit/xc_kernel_generator.hpp"

#include <Eigen/Dense>

#include <memory>
#include <vector>

namespace niedoida {
    namespace td {
        /**
         * One term of a two-electron derivative contraction: with the
         * electron repulsion integrals (mu nu|la si),
         *
         *     COULOMB:   coefficient sum (mu nu|la si)^x a_{mu nu} b_{la si}
         *     EXCHANGE:  coefficient sum (mu la|nu si)^x a_{mu nu} b_{la si}
         *
         * or the integrals of the operator given instead of the electron
         * repulsion, where ^x is the derivative with respect to a nuclear
         * coordinate.
         * a and b need not be symmetric.
         */
        struct DensityProduct {
            enum Kind { COULOMB, EXCHANGE };

            Kind kind;
            double coefficient;
            Eigen::MatrixXd a;
            Eigen::MatrixXd b;
        };

        /**
         * The sum of the terms, differentiated with respect to the
         * coordinates of each of the atoms (indices into system->atoms):
         * one row per atom, the columns x, y, z.
         */
        Eigen::MatrixXd
        two_electron_gradient(std::shared_ptr<const core::System> system,
                              const std::vector<unsigned>& atoms,
                              const std::vector<DensityProduct>& terms,
                              double threshold,
                              const core::TwoElectronOperator& op = {});

        /**
         * The gradient of the excitation energy of one closed-shell
         * excited state (CIS, TDA, TDHF or TDDFT; singlet or triplet),
         * from the Lagrangian of Furche and Ahlrichs (J. Chem. Phys. 117,
         * 7433 (2002)), with the orbital response from a Z-vector
         * equation.  The total excited-state gradient is this plus the
         * ground-state SCF gradient.
         *
         * X and Y (Y zero for CIS and TDA) are the n_occ x n_virt
         * amplitudes of the state, normalized so that (X + Y)^T (X - Y) = 1
         * (|X| = 1 for CIS and TDA), with all orbitals active (no frozen
         * or deleted orbitals).  One row per atom, the columns x, y, z.
         *
         * The XC terms (singlets only; see
         * XCMultiKernelGenerator::excitation_gradient) lack the
         * derivatives of the grid weights, which the ground-state DFT
         * gradient includes unless grid: weights_gradient is false.
         *
         * @param kernel_generator the XC kernel; null for Hartree-Fock
         * @param hf_exchange the operator of the exact exchange, or its
         *        fraction c_x, 1 for Hartree-Fock
         * @param integral_threshold the screening of the two-electron
         *        integrals, tightened to at most 1e-12
         * @param z_vector_threshold the residual norm at which the Z-vector
         *        iterations stop, at least 1e3 times the screening
         */
        Eigen::MatrixXd excitation_energy_gradient(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
            RestrictedTD::Multiplicity multiplicity,
            const Eigen::MatrixXd& X,
            const Eigen::MatrixXd& Y,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            std::shared_ptr<XCMultiKernelGenerator> kernel_generator,
            const core::TwoElectronOperator& hf_exchange,
            const std::vector<unsigned>& atoms,
            double integral_threshold,
            double z_vector_threshold = 1e-9,
            unsigned max_no_z_vector_iterations = 200);
    }
}

#endif
