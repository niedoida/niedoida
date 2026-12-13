/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_TDKS_DRESSED_TDA_HPP
#define NIEDOIDA_TD_KIT_TDKS_DRESSED_TDA_HPP

#include <memory>
#include <map>

#include "core_kit/system.hpp"
#include "td_kit/xc_kernel_generator.hpp"
#include "core_kit/fock_matrix_generator_factory.hpp"
#include "scf_kit/scf_utils.hpp"
#include "td_kit/restricted_td.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "td_kit/dress.hpp"

namespace niedoida {
    namespace td {
        class TDKS_DressedTDA: public RestrictedTD {

        typedef RestrictedTD Base;

        public:
            TDKS_DressedTDA(
                Multiplicity multiplicity,
                std::shared_ptr<const core::System> system,
                const Eigen::MatrixXd C,
                const Eigen::VectorXd eps,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>,
                unsigned no_frozen,
                unsigned no_deleted,
                unsigned no_states,
                unsigned no_iterations,
                double diagonalization_threshold,
                std::shared_ptr<XCMultiKernelGenerator> generator,
                const std::vector <Dress_matrix>& dress,
                Eigen::MatrixXd v_0,
                double hf_exchange_contribution = 0.0);

            Eigen::MatrixXd gradient(const std::vector<unsigned>&, unsigned) override;

        private:
            class MultiSigma: public Base::MultiSigma {
            public:
                MultiSigma(
                    std::shared_ptr<const core::System> system,
                    const Eigen::MatrixXd& mo_coeffs,
                    const Eigen::VectorXd& eps,
                    std::size_t no_frozen,
                    std::size_t no_deleted,
                    Multiplicity mult,
                    core::PseudoFockMultiMatrixGenerator& fm,
                    std::shared_ptr<XCMultiKernelGenerator> generator,
                    const std::vector <Dress_matrix>& dress,
                    double hf_exchange_contribution);

            protected:
                std::vector<Eigen::MatrixXd > calc(const std::vector<Eigen::MatrixXd >&) const;
                core::PseudoFockMultiMatrixGenerator* m_fock_matrix_generator;
                std::shared_ptr<XCMultiKernelGenerator> m_xc_kernel_generator;
                const std::vector <Dress_matrix> m_dress;
            };

        };
    }
}

#endif
