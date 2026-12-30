/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_RESPONSE_BUILDER_HPP
#define NIEDOIDA_TD_KIT_RESPONSE_BUILDER_HPP

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "core_kit/system.hpp"
#include "td_kit/restricted_td.hpp"
#include "td_kit/xc_kernel_generator.hpp"

#include <Eigen/Dense>

#include <memory>

namespace niedoida {
    namespace td {
        /**
         * Products of the closed-shell linear-response matrices with trial
         * vectors: A for CIS and TDA, A + B and A - B for TDHF and full
         * TDDFT.
         *
         * A trial vector is a column of length n_o * n_v, element (i, a) at
         * i * n_v + a, with i and a counted within the active occupied and
         * virtual windows.  For each vector b, one pseudo-density
         * P = C_o b C_v^T gives J[P], K[P] and f_xc[(P + P^T) / 2], and
         *
         *     A b       = de b + C_o^T (J' + c_x K' + f') C_v
         *     (A + B) b = de b + C_o^T (2 J' + c_x (K' + K'^T) + 2 f') C_v
         *     (A - B) b = de b + c_x C_o^T (K' - K'^T) C_v
         *
         * where de = e_a - e_i, J' is the Coulomb matrix of both spins (zero
         * for triplets), K' = -K[P] is the exchange matrix of one spin as
         * the pseudo-Fock generator returns it, and f' = (f_aa + f_ab)[P]
         * for singlets and (f_aa - f_ab)[P] for triplets.  K[P^T] = K[P]^T
         * and f_xc[P] = f_xc[P^T], so one build serves A + B and A - B.
         */
        class ResponseBuilder {
        public:
            /**
             * @param kernel_generator XC kernel; null for Hartree-Fock
             * @param hf_exchange_contribution c_x, the factor of the
             *        exchange matrices of fock_generator (1 for
             *        Hartree-Fock), core::TwoElectronOperator::factor()
             * @param ground_state (A + B) b as the response of the
             *        ground-state orbitals, not of an excitation, needs it
             *        (singlets), see
             *        XCMultiKernelGenerator::Perturbation::GROUND_STATE
             */
            ResponseBuilder(
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd& mo_coeffs,
                const Eigen::VectorXd& eps,
                std::size_t no_frozen,
                std::size_t no_deleted,
                RestrictedTD::Multiplicity multiplicity,
                core::PseudoFockMultiMatrixGenerator& fock_generator,
                std::shared_ptr<XCMultiKernelGenerator> kernel_generator,
                double hf_exchange_contribution,
                bool ground_state = false);

            std::size_t no_occ() const { return m_no_occ; }
            std::size_t no_virt() const { return m_no_virt; }
            std::size_t size() const { return m_no_occ * m_no_virt; }

            // orbital energy differences e_a - e_i, the diagonal of A and
            // of A +- B without the two-electron terms
            const Eigen::VectorXd& delta_eps() const { return m_delta_eps; }

            // A b for each column b
            Eigen::MatrixXd a(const Eigen::MatrixXd& b) const;

            // (A + B) b and (A - B) b for each column b
            void apb_amb(const Eigen::MatrixXd& b,
                         Eigen::MatrixXd& apb,
                         Eigen::MatrixXd& amb) const;

        private:
            // the two-electron and XC terms of one trial vector, in the
            // occupied-virtual block: C_o^T (J' + f') C_v, C_o^T K' C_v and
            // C_o^T K'^T C_v
            struct Terms {
                Eigen::MatrixXd coulomb_xc;
                Eigen::MatrixXd exchange;
                Eigen::MatrixXd exchange_transposed;
            };

            std::vector<Terms> terms(const Eigen::MatrixXd& b,
                                     bool transposed_exchange) const;

            Eigen::MatrixXd unflatten(const Eigen::VectorXd& b) const;
            Eigen::VectorXd flatten(const Eigen::MatrixXd& m) const;

            std::size_t m_no_occ;
            std::size_t m_no_virt;
            Eigen::MatrixXd m_mo_coeffs_occ;
            Eigen::MatrixXd m_mo_coeffs_virt;
            Eigen::MatrixXd m_ground_state_density;
            Eigen::VectorXd m_delta_eps;
            RestrictedTD::Multiplicity m_multiplicity;
            core::PseudoFockMultiMatrixGenerator* m_fock_generator;
            std::shared_ptr<XCMultiKernelGenerator> m_kernel_generator;
            double m_hf_x_contrib;
            bool m_ground_state;
        };
    }
}

#endif
