/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/tdks_linear_dressed_tda.hpp"

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"
#include "td_kit/excitation_irreps.hpp"
#include "td_kit/response_builder.hpp"

#include <cassert>
#include <functional>

namespace niedoida {
    namespace td {
        TDKS_LinearDressedTDA::TDKS_LinearDressedTDA(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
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
            const DoublesBorder& border,
            const Eigen::MatrixXd& v_0,
            const core::TwoElectronOperator& hf_exchange) :
            RestrictedTD(system, mo_coeffs, no_frozen, no_deleted),
            LinearDressing(border.doubles())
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

            const ResponseBuilder builder(system,
                                          mo_coeffs,
                                          eps,
                                          no_frozen,
                                          no_deleted,
                                          SINGLET,
                                          fm_gen,
                                          generator,
                                          hf_exchange.factor());

            // each configuration needs its own starting vector: the state
            // made of it can have small couplings with all the others
            const Eigen::MatrixXd start = border.starting_vectors(
                v_0.size()
                    ? v_0
                    : starting_vectors(builder.delta_eps(), no_roots, m_irreps));

            io::Log::Section main_section("full hamiltonian diagonalization");

            const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)>
                products = [&builder, &border](const Eigen::MatrixXd& b) {
                    return border.product(builder.a(border.singles_part(b)), b);
                };

            Eigen::MatrixXd vectors;
            m_no_states_converged = misc::davidson_liu_diagonalize(
                products,
                border.diagonal(builder.delta_eps()),
                start,
                no_states,
                no_roots + unsigned(border.doubles().size()),
                m_energies,
                vectors,
                no_iterations,
                diagonalization_threshold,
                border.irreps(m_irreps));

            m_coefficients = border.singles_part(vectors);

            const Eigen::MatrixXd d =
                border.doubles_part(vectors).leftCols(m_no_states_converged);
            set_double_amplitudes(d, Eigen::MatrixXd::Zero(d.rows(), d.cols()));

            m_transition_dipoles =
                transition_dipoles(*system,
                                   mo_coeffs,
                                   no_frozen,
                                   no_deleted,
                                   m_coefficients.leftCols(no_states));
        }
    }
}
