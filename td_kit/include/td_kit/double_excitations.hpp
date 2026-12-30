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
         * The couplings <S(k -> c)|H|D> of the singlets D of doubly excited
         * configurations i -> a, j -> b with the singlet configuration state
         * functions S(k -> c) = (|k_alpha -> c_alpha> +
         * |k_beta -> c_beta>) / sqrt(2).
         *
         * A configuration has one singlet if i = j or a = b, and two if all
         * four orbitals are different: the product of the singlet
         * excitations S(i -> a) and S(j -> b), and the singlet made of the
         * triplet excitations i -> a and j -> b. The other pairing, i -> b
         * and j -> a, gives other two orthonormal combinations of the same
         * singlets.
         */
        class DoubleCouplings {
        public:
            // i and a; i is counted from the first MO, a from the first
            // virtual one, both from 0
            typedef std::pair<std::size_t, std::size_t> Single;
            typedef std::pair<Single, Single> Configuration;

            // coefficient times the matrix elements x(first, second), where
            //
            //     x(ia,jb)_kc = delta_ki (ca|jb) - delta_ca (ki|jb)
            //                   + delta_ki delta_ca F_jb
            //
            // are those of |k_alpha -> c_alpha> with |i_alpha -> a_alpha,
            // j_beta -> b_beta>, and F is the Fock matrix of the Hartree-Fock
            // theory made of the ground-state orbitals
            struct Term {
                double coefficient;
                Single first;
                Single second;
            };

            // the couplings of each of the singlets of the configuration as a
            // sum of such terms
            static std::vector<std::vector<Term>>
            expansion(const Configuration& d);

            DoubleCouplings(
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd& mo_coeffs,
                unsigned no_frozen,
                unsigned no_deleted,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                    two_e_ie_factory,
                double integral_threshold,
                const std::vector<Configuration>& configurations);

            // The couplings of the singlets of one of the configurations, in
            // the order given above, with all the active k -> c, indexed as
            // in ResponseBuilder: k * n_v + c, k and c counted within the
            // active windows.
            std::vector<Eigen::VectorXd>
            operator()(const Configuration& d) const;

            // The irrep of the configuration under the subgroup H of the
            // symmetry of the SCF, see excitation_irreps; 0 without that
            // symmetry, or if one of the orbitals has parts in several
            // irreps.
            std::size_t irrep(const Configuration& d) const;

        private:
            Eigen::VectorXd half(const Single& s1, const Single& s2) const;

            const std::shared_ptr<const core::System> m_system;
            const std::size_t m_no_occ;
            const std::size_t m_no_frozen;
            const std::size_t m_no_virt; // active ones
            const Eigen::MatrixXd m_mo_coeffs;
            const MOOneEIntGenerator m_mo_one_e_int_gen;

            // J of the transition densities of the single excitations, J and
            // K of the density of the ground state
            core::PseudoFockMultiMatrixGenerator m_fm_gen;
            std::map<Single, std::size_t> m_density_of_single;
            std::size_t m_ground_state_density;
        };

        // a singlet of a doubly excited configuration, its energy and its
        // couplings with the single excitations, see DoubleCouplings
        struct DoubleExcitation {
            DoubleCouplings::Configuration configuration;
            double energy;
            Eigen::VectorXd couplings;
            std::size_t irrep = 0;
            // the second singlet of a configuration with four different
            // orbitals, made of two triplet excitations
            bool triplet_pair = false;
        };

        /**
         * Borders a matrix S of the space of single excitations, such as A,
         * with singlets D of doubly excited configurations:
         *
         *     ( S    H )
         *     ( H^T  E ),
         *
         * where the columns of H are the couplings of the configurations and
         * E is the diagonal matrix of their energies; the configurations are
         * not coupled with one another. The vectors hold the amplitudes of
         * the single excitations followed by those of the configurations.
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

            // those of b^T M b, where M is the bordered matrix, with respect
            // to the couplings (as they are, a column for each configuration)
            // and to the energies
            struct Derivatives {
                Eigen::MatrixXd couplings;
                Eigen::VectorXd energies;
            };

            Derivatives derivatives(const Eigen::VectorXd& b) const;

            // the irreps of the rows of the bordered matrix from those of
            // S, see excitation_irreps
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

            // the Y amplitudes, zero for CIS and TDA
            const Eigen::MatrixXd& double_y_amplitudes() const
            {
                return m_y_amplitudes;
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
                m_y_amplitudes = y;
                m_weights = x.cwiseAbs2() - y.cwiseAbs2();
            }

        private:
            std::vector<DoubleExcitation> m_doubles;
            Eigen::MatrixXd m_amplitudes;
            Eigen::MatrixXd m_y_amplitudes;
            Eigen::MatrixXd m_weights;
        };
    }
}

#endif
