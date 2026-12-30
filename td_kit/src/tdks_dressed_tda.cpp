/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/tdks_dressed_tda.hpp"
#include "td_kit/response_builder.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"

#include <cassert>
#include <cmath>
#include <functional>

namespace niedoida {
    namespace td {

        TDKS_DressedTDA::TDKS_DressedTDA(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd mo_coeffs,
            const Eigen::VectorXd eps,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            unsigned no_frozen,
            unsigned no_deleted,
            unsigned no_states,
            unsigned no_iterations,
            double diagonalization_threshold,
            double integral_threshold,
            std::shared_ptr<XCMultiKernelGenerator> generator,
            const Dress& dress,
            Eigen::MatrixXd v_0,
            const core::TwoElectronOperator& hf_exchange) :
            RestrictedTD(system, mo_coeffs, no_frozen, no_deleted)
        {
            assert(no_iterations >= 1);
            assert(system->no_electrons(core::SPIN_ALPHA) ==
                   system->no_electrons(core::SPIN_BETA));
            io::Log::Section dressed_tda_section(
                generator ? "restricted tdks dressed tda"
                          : "restricted dressed cis");

            core::PseudoFockMultiMatrixGenerator fm_gen(
                system,
                ie_factory,
                integral_threshold,
                hf_exchange.integral_operator());

            io::Log::Section main_section("full hamiltonian diagonalization");

            const ResponseBuilder builder(system,
                                          mo_coeffs,
                                          eps,
                                          no_frozen,
                                          no_deleted,
                                          SINGLET,
                                          fm_gen,
                                          generator,
                                          hf_exchange.factor());

            const Dress_matrix& dress_matrix = dress.dress_matrix();

            const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)> a =
                [&builder, &dress_matrix](const Eigen::MatrixXd& b) {
                    return Eigen::MatrixXd(builder.a(b) + dress_matrix(b));
                };

            m_no_states_converged =
                misc::davidson_liu_diagonalize(a,
                                               builder.delta_eps(),
                                               v_0,
                                               no_states,
                                               v_0.cols(),
                                               m_energies,
                                               m_coefficients,
                                               no_iterations,
                                               diagonalization_threshold,
                                               m_irreps);

            m_transition_dipoles =
                transition_dipoles(*system,
                                   mo_coeffs,
                                   no_frozen,
                                   no_deleted,
                                   m_coefficients.leftCols(no_states));

            const Eigen::Index n = dress.find_state(m_coefficients);
            const double singles_weight =
                dress_matrix.singles_weight(m_coefficients.col(n));

            if (n < m_transition_dipoles.rows())
                m_transition_dipoles.row(n) *= std::sqrt(singles_weight);

            io::Log::instance().write(
                io::Logger::NORMAL, "dressed state", std::size_t(n + 1));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "weight of the double excitation",
                                      1 - singles_weight);
        }
    }
}
