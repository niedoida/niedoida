/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_RESTRICTED_TD
#define NIEDOIDA_TD_KIT_RESTRICTED_TD

#include "core_kit/system.hpp"
#include "core_kit/fock_matrix_generator_factory.hpp"

namespace niedoida {
    namespace td {
        class RestrictedTD {
        public:

            enum Multiplicity {
                SINGLET,
                TRIPLET
            };

            RestrictedTD(
                std::shared_ptr<const core::System> system,
                const Eigen::VectorXd eps,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_roots);

            virtual ~RestrictedTD() {}


            Eigen::VectorXd energies(bool all = false) const;
            Eigen::MatrixXd coefficients(bool all = false) const;
            const unsigned& no_states_converged() const;
            Eigen::MatrixXd transition_dipoles(bool all = false) const;

            virtual Eigen::MatrixXd gradient(const std::vector<unsigned>&, unsigned state) = 0;
            
        protected:
            unsigned m_no_frozen;
            unsigned m_no_deleted;
            unsigned m_no_occ;
            unsigned m_no_virt;
            unsigned m_n;
            unsigned m_ig_no_frozen;
            unsigned m_ig_no_deleted;
            Eigen::VectorXd m_ig_delta_eps;
            Eigen::MatrixXd m_ig_v_0;
            unsigned m_small_part_occ;
            unsigned m_small_part_virt;
            Eigen::VectorXd m_energies;
            Eigen::MatrixXd m_coefficients;
            unsigned m_no_states_converged;
            Eigen::MatrixXd m_transition_dipoles;


            class Sigma {
            public:
                virtual ~Sigma() {}

                Sigma(
                    std::shared_ptr<const core::System> system,
                    const Eigen::MatrixXd& mo_coeffs,
                    const Eigen::VectorXd& eps,
                    std::size_t no_frozen,
                    std::size_t no_deleted,
                    RestrictedTD::Multiplicity mult,
                    double hf_exchange_contribution);

                Eigen::VectorXd operator()(const Eigen::VectorXd& cv) const;
            protected:
                virtual Eigen::MatrixXd calc(const Eigen::MatrixXd&) const = 0;

                std::size_t m_no_frozen;
                std::size_t m_no_deleted;
                std::size_t m_no_occ;
                std::size_t m_no_virt;
                Eigen::MatrixXd m_delta_eps;
                Eigen::MatrixXd m_full_mo_coeffs;
                Eigen::MatrixXd m_mo_coeffs;
                Eigen::MatrixXd m_mo_coeffs_occ;
                Eigen::MatrixXd m_mo_coeffs_virt;
                RestrictedTD::Multiplicity m_mult;
                const double m_hf_x_contrib;
            };

            class MultiSigma {
            public:
                virtual ~MultiSigma() {}

                MultiSigma(
                    std::shared_ptr<const core::System> system,
                    const Eigen::MatrixXd& mo_coeffs,
                    const Eigen::VectorXd& eps,
                    std::size_t no_frozen,
                    std::size_t no_deleted,
                    RestrictedTD::Multiplicity mult,
                    double hf_exchange_contribution);

                Eigen::MatrixXd operator()(const Eigen::MatrixXd& cv) const;
            protected:
                virtual std::vector<Eigen::MatrixXd > calc(const std::vector<Eigen::MatrixXd >&) const = 0;

                std::size_t m_no_frozen;
                std::size_t m_no_deleted;
                std::size_t m_no_occ;
                std::size_t m_no_virt;
                Eigen::MatrixXd m_delta_eps;
                Eigen::MatrixXd m_full_mo_coeffs;
                Eigen::MatrixXd m_mo_coeffs;
                Eigen::MatrixXd m_mo_coeffs_occ;
                Eigen::MatrixXd m_mo_coeffs_virt;
                RestrictedTD::Multiplicity m_mult;
                const double m_hf_x_contrib;
            };

        };

        inline
        Eigen::VectorXd RestrictedTD::energies(bool all) const
        {
            if (all == true)
                return m_energies;

            return m_energies.head(m_no_states_converged);

        }


        inline
        Eigen::MatrixXd RestrictedTD::coefficients(bool all) const
        {
            if (all == true)
                return m_coefficients;

            return m_coefficients.leftCols(m_no_states_converged);
        }

        inline
        Eigen::MatrixXd RestrictedTD::transition_dipoles(bool all) const
        {
            if (all == true)
                return m_transition_dipoles;

            return m_transition_dipoles.topRows(m_no_states_converged);
        }
    }
}

#endif
