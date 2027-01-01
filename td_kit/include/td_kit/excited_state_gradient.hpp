/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_EXCITED_STATE_GRADIENT_HPP
#define NIEDOIDA_TD_KIT_EXCITED_STATE_GRADIENT_HPP

#include "core_kit/fock_matrix_generator_factory.hpp"
#include "core_kit/system.hpp"
#include "td_kit/double_excitations.hpp"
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
         *
         * With a group only one shell quartet of each of its orbits is
         * calculated (core::GradientQuartets). Each of its operations has to
         * leave every product of a and b as it is: either both matrices, or
         * the negatives of both.
         */
        Eigen::MatrixXd
        two_electron_gradient(std::shared_ptr<const core::System> system,
                              const std::vector<unsigned>& atoms,
                              const std::vector<DensityProduct>& terms,
                              double threshold,
                              const core::TwoElectronOperator& op = {},
                              const core::AOGroupAction* group = nullptr);

        /**
         * An excitation energy of a closed-shell molecule as a function of
         * the integrals and of the orbitals, with the amplitudes fixed:
         *
         *     sum_n c_n G[X_n, Y_n] + sum_D sum_kc V^D_kc <S(k -> c)|H|D>
         *         + sum_p t_p eps_p,
         *
         * where
         *
         *     G[X, Y] = [(X + Y)^T (A + B) (X + Y) +
         *                (X - Y)^T (A - B) (X - Y)] / 2.
         *
         * As the energy is stationary in the (normalized) amplitudes, its
         * derivatives are those of this function.
         *
         * A state of CIS, TDA, TDHF or TDDFT is the first term with n = 1
         * and c = 1. For a state dressed with doubly excited configurations
         * D, an eigenvector of the bordered matrix of DoublesBorder, V^D are
         * its derivatives with respect to the couplings, and the derivatives
         * with respect to the energies of the configurations multiply those
         * of what these are made of: orbital energies or energies of
         * undressed states.
         */
        struct ExcitationEnergyTerms {
            // Y is zero for CIS and TDA; the amplitudes n_occ x n_virt
            struct State {
                double weight;
                Eigen::MatrixXd X;
                Eigen::MatrixXd Y;
            };

            // the singlet D of the configuration, see DoubleExcitation, and
            // V^D, n_occ x n_virt
            struct Coupling {
                DoubleCouplings::Configuration configuration;
                bool triplet_pair;
                Eigen::MatrixXd V;
            };

            // at least one, and the weight of the first one is not zero
            std::vector<State> states;
            std::vector<Coupling> couplings;
            // t, for all the orbitals; empty if zero
            Eigen::VectorXd orbital_weights;
        };

        /**
         * The gradient of the excitation energy of one closed-shell
         * excited state (CIS, TDA, TDHF or TDDFT; singlet or triplet; or a
         * singlet dressed with doubly excited configurations),
         * from the Lagrangian of Furche and Ahlrichs (J. Chem. Phys. 117,
         * 7433 (2002)), with the orbital response from a Z-vector
         * equation.  The total excited-state gradient is this plus the
         * ground-state SCF gradient.  One row per atom, the columns x, y, z.
         *
         * The amplitudes are those of a calculation with all orbitals
         * active (no frozen or deleted orbitals), normalized so that
         * (X + Y)^T (X - Y) = 1 (|X| = 1 for CIS and TDA), with those of the
         * configurations included in the products.
         *
         * The energy of a dressed state changes in rotations of the orbitals
         * of its configurations among the occupied or the virtual ones, so
         * the Lagrangian also has the conditions that these are canonical,
         * F_pq = 0.  Their multipliers contain 1 / (eps_p - eps_q).
         *
         * The XC terms (singlets only; see
         * XCMultiKernelGenerator::excitation_gradient) lack the
         * derivatives of the grid weights, which the ground-state DFT
         * gradient includes unless grid: weights_gradient is false.
         *
         * @param terms the excitation energy
         * @param multiplicity that of the states of terms
         * @param kernel_generator the XC kernel; null for Hartree-Fock
         * @param hf_exchange the operator of the exact exchange, or its
         *        fraction c_x, 1 for Hartree-Fock
         * @param integral_threshold the screening of the two-electron
         *        integrals, tightened to at most 1e-12
         * @param z_vector_threshold the residual norm at which the Z-vector
         *        iterations stop, at least 1e3 times the screening
         * @throws std::runtime_error if the Z-vector iterations do not
         *         converge, or if the energy depends on the choice of the
         *         orbitals of a degenerate level
         */
        Eigen::MatrixXd excitation_energy_gradient(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
            const ExcitationEnergyTerms& terms,
            RestrictedTD::Multiplicity multiplicity,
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
