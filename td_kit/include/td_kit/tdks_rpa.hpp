/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef TDKS_TDKS_RPA_HPP
#define TDKS_TDKS_RPA_HPP

#include <memory>

#include "core_kit/system.hpp"
#include "td_kit/xc_kernel_generator.hpp"
#include "core_kit/fock_matrix_generator_factory.hpp"
#include "scf_kit/scf_utils.hpp"
#include "td_kit/restricted_td.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"

class TDKS_RPA: public RestrictedTD {

typedef RestrictedTD Base;

public:
    TDKS_RPA(
        Multiplicity multiplicity,
        std::shared_ptr<const System> system,
        const Eigen::MatrixXd C,
        const Eigen::VectorXd eps,
        std::shared_ptr<const TwoElectronIntegralEngineFactory>,
        unsigned no_frozen,
        unsigned no_deleted,
        unsigned no_states,
        unsigned no_roots,
        unsigned no_iterations,
        double diagonalization_threshold,
        std::shared_ptr<XCKernelGenerator> generator,
        double hf_exchange_contribution = 0.0);

private:
    class Sigma: public Base::Sigma {
    public:
        Sigma(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
            std::size_t no_frozen,
            std::size_t no_deleted,
            Multiplicity mult,
            PseudoFockMatrixGenerator& fm,
            std::shared_ptr<XCKernelGenerator> generator,
            double hf_exchange_contribution);
        
    protected:
        Eigen::MatrixXd calc(const Eigen::MatrixXd&) const;
        PseudoFockMatrixGenerator* m_fock_matrix_generator;
        std::shared_ptr<XCKernelGenerator> m_xc_kernel_generator;
        Eigen::MatrixXd m_delta_eps12;
    };
};

#endif

