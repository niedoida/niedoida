/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/tdks_tda.hpp"
#include "td_kit/excitation_irreps.hpp"
#include "td_kit/response_builder.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"



#include "io_kit/logger.hpp"
#include "misc_kit/blackbox.hpp"

#include <cmath>

#include "gto_kit/os1_integral_engine.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/dispatcher.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace td {

        TDKS_TDA::TDKS_TDA(
            Multiplicity multiplicity,
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd mo_coeffs,
            const Eigen::VectorXd eps,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            unsigned no_frozen,
            unsigned no_deleted,
            unsigned no_states,
            unsigned no_roots,
            unsigned no_iterations,
            double diagonalization_threshold,
            double integral_threshold,
            std::shared_ptr<XCMultiKernelGenerator> generator,
            const core::TwoElectronOperator& hf_exchange) :
            RestrictedTD(system, mo_coeffs, no_frozen, no_deleted)
        {
            assert(no_iterations >= 1);
            assert(system->no_electrons(core::SPIN_ALPHA) ==
                   system->no_electrons(core::SPIN_BETA));
            io::Log::Section tdks_tda_section(generator ? "restricted tdks tda"
                                                        : "restricted cis");
            core::PseudoFockMultiMatrixGenerator fm_gen(
                system,
                ie_factory,
                integral_threshold,
                hf_exchange.integral_operator());

            if (no_roots > m_n)
                no_roots = m_n;

            io::Log::Section main_section("full hamiltonian diagonalization");

            const ResponseBuilder builder(system,
                                          mo_coeffs,
                                          eps,
                                          no_frozen,
                                          no_deleted,
                                          multiplicity,
                                          fm_gen,
                                          generator,
                                          hf_exchange.factor());

            const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)> a =
                [&builder](const Eigen::MatrixXd& b) { return builder.a(b); };

            m_no_states_converged =
                misc::davidson_liu_diagonalize(
                    a,
                    builder.delta_eps(),
                    starting_vectors(builder.delta_eps(), no_roots, m_irreps),
                    no_states,
                    no_roots,
                    m_energies,
                    m_coefficients,
                    no_iterations,
                    diagonalization_threshold,
                    m_irreps);

            m_transition_dipoles = Eigen::MatrixXd::Zero(no_states, 3);

            if (multiplicity == SINGLET)
                m_transition_dipoles =
                    transition_dipoles(*system,
                                       mo_coeffs,
                                       no_frozen,
                                       no_deleted,
                                       m_coefficients.leftCols(no_states));
        }
    }
}
