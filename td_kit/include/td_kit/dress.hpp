/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TDK_KIT_DRESS_HPP
#define NIEDOIDA_TDK_KIT_DRESS_HPP

#include <map>
#include <optional>
#include <utility>
#include <vector>

#include "td_kit/mo_integral.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace td {
        /**
         * The frequency-dependent term which one doubly excited
         * configuration D adds to the singlet A matrix of CIS or TDA,
         *
         *     h h^T / (omega - E_D),    h_ia = <S(i -> a)|H|D>,
         *
         * S(i -> a) being the singlet configuration state function
         * (|i_alpha -> a_alpha> + |i_beta -> a_beta>) / sqrt(2). An
         * eigenvalue of A + h h^T / (omega - E_D) equal to omega is an
         * eigenvalue of A bordered with h and E_D.
         *
         * Vectors are indexed as in ResponseBuilder: i * n_v + a, i and a
         * counted within the active windows.
         */
        class Dress_matrix {
        public:
            Dress_matrix(const Eigen::VectorXd& couplings, double denominator);

            // the product with each column of b
            Eigen::MatrixXd operator() (const Eigen::MatrixXd& b) const;

            // The weight of the single excitations in the state with the
            // (normalized) amplitudes c, 1 / (1 + (h c / (omega - E_D))^2);
            // the rest of the state is D.
            double singles_weight(const Eigen::VectorXd& c) const;

            void set_denominator(double new_denominator);

        private:
            Eigen::VectorXd m_couplings;
            double m_denominator;
        };


        /**
         * Chooses the state to dress and the doubly excited configuration
         * j,j -> b,b it is dressed with, and follows the state through the
         * dressing iterations.
         *
         * The states are taken in the order of their energies; a state counts
         * if it couples with a configuration whose energy (DoubleEnergies) is
         * within delta of its own, and the state-th one which counts is
         * dressed with the nearest such configuration. All the single
         * excitations are coupled with it.
         */
        class Dress {
        public:
            // the energy of the doubly excited configuration j,j -> b,b
            enum DoubleEnergies {
                ORBITAL,   // 2 (eps_b - eps_j)
                EXCITATION // 2 Omega_jb, Omega_jb being the energy of the
                           // calculated state in which j -> b has its largest
                           // weight; configurations whose j -> b is not in
                           // the calculated states are left out
            };

            /**
             * @param tddft_coeffs amplitudes of the calculated states, in
             *        the active windows given by no_frozen and no_deleted
             * @param state number of the state to dress, from 1, counting
             *        only the states which couple
             */
            Dress(
                const std::shared_ptr<const core::System>& system,
                const Eigen::MatrixXd& tddft_coeffs,
                const Eigen::VectorXd& calculated_tddft_energies,
                const Eigen::MatrixXd& mo_coeffs,
                const Eigen::VectorXd& eps,
                unsigned no_frozen,
                unsigned no_deleted,
                const MOOneEIntGenerator& mo_one_e_int_gen,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory,
                double integral_threshold,
                const double delta,
                unsigned state,
                DoubleEnergies double_energies = ORBITAL);

            // whether there is a state to dress
            bool is_active() const { return m_dress_matrix.has_value(); }

            // valid only if is_active()
            const Dress_matrix& dress_matrix() const { return *m_dress_matrix; }

            // energy of the dressed state
            double omega() const { return m_omega; }

            // the column of new_coeffs which is the dressed state: the one
            // with the largest overlap with the undressed state. (Not with
            // the state of the previous iteration: near a degeneracy with D
            // the first steps are large, and it could end on another state.)
            Eigen::Index find_state(const Eigen::MatrixXd& new_coeffs) const;

            // take the energy of the dressed state from the results of a
            // dressing iteration (all the roots, as the dressing can move the
            // state)
            void update_dress(const Eigen::VectorXd& new_tddft_energies,
                              const Eigen::MatrixXd& new_coeffs);

        private:
            typedef std::pair<std::pair<std::size_t, std::size_t>, double> Double;

            void getHdd(std::vector<Double>& H_dd_vector,
                        const double double_excitation_min_energy,
                        const double double_excitation_max_energy,
                        const Eigen::VectorXd& eps,
                        const Eigen::MatrixXd& tddft_coeffs,
                        const Eigen::VectorXd& tddft_energies,
                        DoubleEnergies double_energies);

            void makePseudoDensityMatrix(const std::vector<Double>& H_dd_vector,
                                         std::vector<la::Tensor3>& fakeP);

            // <S(i -> a)|H|j,j -> b,b> for all the active i, a
            Eigen::VectorXd couplings(
                std::size_t j,
                std::size_t b,
                const core::PseudoFockMultiMatrixGenerator& fm_gen,
                const MOOneEIntGenerator& mo_one_e_int_gen) const;

            const std::size_t no_occ;
            const std::size_t no_frozen;
            const std::size_t no_virt; // active ones
            const Eigen::MatrixXd m_mo_coeffs;

            std::map<std::size_t, std::size_t> m_ia2fakePind;
            std::size_t m_ground_state_fakePind;

            std::optional<Dress_matrix> m_dress_matrix;
            double m_H_dd;
            double m_omega;
            Eigen::VectorXd m_state; // the undressed amplitudes
        };
    }
}


#endif
