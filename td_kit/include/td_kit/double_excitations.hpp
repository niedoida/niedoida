/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_DOUBLE_EXCITATIONS_HPP
#define NIEDOIDA_TD_KIT_DOUBLE_EXCITATIONS_HPP

#include <cstddef>
#include <map>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "core_kit/system.hpp"
#include "td_kit/mo_integral.hpp"

namespace niedoida {
    namespace td {
        /**
         * The calculated state in which a single excitation has its largest
         * weight, and that weight; nothing if the states hold less than half
         * of the excitation.
         *
         * @param weights those of the excitation in all the states, X^2 - Y^2
         */
        std::optional<std::pair<Eigen::Index, double>>
        main_state(const Eigen::VectorXd& weights);

        /**
         * The couplings <S(i -> a)|H|D> of doubly excited configurations
         * D = j,j -> b,b with the singlet configuration state functions
         * S(i -> a) = (|i_alpha -> a_alpha> + |i_beta -> a_beta>) / sqrt(2).
         */
        class DoubleCouplings {
        public:
            // j and b; j is counted from the first MO, b from the first
            // virtual one, both from 0
            typedef std::pair<std::size_t, std::size_t> Configuration;

            DoubleCouplings(
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd& mo_coeffs,
                unsigned no_frozen,
                unsigned no_deleted,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                    two_e_ie_factory,
                double integral_threshold,
                const std::vector<Configuration>& configurations);

            // The couplings of one of the configurations with all the active
            // i -> a, indexed as in ResponseBuilder: i * n_v + a, i and a
            // counted within the active windows.
            Eigen::VectorXd operator()(const Configuration& d) const;

        private:
            const std::size_t m_no_occ;
            const std::size_t m_no_frozen;
            const std::size_t m_no_virt; // active ones
            const Eigen::MatrixXd m_mo_coeffs;
            const MOOneEIntGenerator m_mo_one_e_int_gen;

            // J and K of the pseudo-densities of the MOs j and b, and of the
            // ground state
            core::PseudoFockMultiMatrixGenerator m_fm_gen;
            std::map<std::size_t, std::size_t> m_density_of_mo;
            std::size_t m_ground_state_density;
        };

        // a doubly excited configuration, its energy and its couplings with
        // the single excitations, see DoubleCouplings
        struct DoubleExcitation {
            DoubleCouplings::Configuration configuration;
            double energy;
            Eigen::VectorXd couplings;
        };

        /**
         * Borders a matrix S of the space of single excitations, such as A,
         * with doubly excited configurations D:
         *
         *     ( S    H )
         *     ( H^T  E ),
         *
         * where the columns of H are the couplings of the configurations and
         * E is the diagonal matrix of their energies. The vectors hold the
         * amplitudes of the single excitations followed by those of the
         * configurations.
         *
         * Elimination of the latter from the eigenproblem gives
         * S + H (omega - E)^-1 H^T, see Dress_matrix: the self-consistent
         * states of the frequency-dependent matrix are the eigenvectors of
         * the bordered one.
         *
         * In full linear response S is A + B or A - B, see
         * TDKS_LinearDressedRPA.
         *
         * With subtraction S is replaced by S + H E^-1 H^T, so that the
         * configurations change nothing at zero frequency: elimination
         * gives S + H [(omega - E)^-1 + E^-1] H^T. As
         *
         *     (s^T d^T) ( S + H E^-1 H^T   H ) (s) = s^T S s +
         *               ( H^T              E ) (d)
         *         (H^T s + E d)^T E^-1 (H^T s + E d)
         *
         * the bordered matrix is positive definite if S and E are.
         */
        class DoublesBorder {
        public:
            // at least one configuration; subtraction needs positive energies
            explicit DoublesBorder(const std::vector<DoubleExcitation>& doubles,
                                   bool subtraction = false);

            const std::vector<DoubleExcitation>& doubles() const
            {
                return m_doubles;
            }

            bool subtraction() const { return m_subtraction; }

            // the parts of the vectors b
            Eigen::MatrixXd singles_part(const Eigen::MatrixXd& b) const;
            Eigen::MatrixXd doubles_part(const Eigen::MatrixXd& b) const;

            // the product of the bordered matrix with each column of b;
            // sb: the product of S with singles_part(b)
            Eigen::MatrixXd product(const Eigen::MatrixXd& sb,
                                    const Eigen::MatrixXd& b) const;

            Eigen::VectorXd diagonal(const Eigen::VectorXd& s_diagonal) const;

            // the irreps of the rows of the bordered matrix from those of
            // S, see excitation_irreps: j,j -> b,b is totally symmetric,
            // irrep 0
            std::vector<std::size_t>
            irreps(const std::vector<std::size_t>& s_irreps) const;

            // the vectors v of single excitations, and one unit vector for
            // each configuration
            Eigen::MatrixXd starting_vectors(const Eigen::MatrixXd& v) const;

        private:
            std::vector<DoubleExcitation> m_doubles;
            bool m_subtraction;
            Eigen::MatrixXd m_couplings;
            Eigen::VectorXd m_energies;
        };

        // The doubly excited configurations in the states of the linear
        // dressing methods, TDKS_LinearDressedTDA and TDKS_LinearDressedRPA
        class LinearDressing {
        public:
            virtual ~LinearDressing() = default;

            const std::vector<DoubleExcitation>& doubles() const
            {
                return m_doubles;
            }

            // the X amplitudes of the configurations (rows) in the converged
            // states (columns)
            const Eigen::MatrixXd& double_amplitudes() const
            {
                return m_amplitudes;
            }

            // their weights, X^2 - Y^2; those of the configurations and of
            // the single excitations add up to 1 in each state, but either
            // can be negative if Y is not 0
            const Eigen::MatrixXd& double_weights() const { return m_weights; }

        protected:
            explicit LinearDressing(
                const std::vector<DoubleExcitation>& doubles) :
                m_doubles(doubles)
            {
            }

            void set_double_amplitudes(const Eigen::MatrixXd& x,
                                       const Eigen::MatrixXd& y)
            {
                m_amplitudes = x;
                m_weights = x.cwiseAbs2() - y.cwiseAbs2();
            }

        private:
            std::vector<DoubleExcitation> m_doubles;
            Eigen::MatrixXd m_amplitudes;
            Eigen::MatrixXd m_weights;
        };
    }
}

#endif
