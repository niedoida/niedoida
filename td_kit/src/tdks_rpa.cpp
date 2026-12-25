/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/tdks_rpa.hpp"

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"
#include "td_kit/excitation_irreps.hpp"
#include "td_kit/response_builder.hpp"

#include <cassert>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

namespace niedoida {
    namespace td {
        TDKS_RPA::TDKS_RPA(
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
            TDKS_RPA(multiplicity,
                     system,
                     mo_coeffs,
                     eps,
                     ie_factory,
                     no_frozen,
                     no_deleted,
                     no_states,
                     no_roots,
                     no_iterations,
                     diagonalization_threshold,
                     integral_threshold,
                     generator,
                     hf_exchange,
                     nullptr,
                     Eigen::MatrixXd())
        {
        }

        TDKS_RPA::TDKS_RPA(
            Multiplicity multiplicity,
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
            const core::TwoElectronOperator& hf_exchange,
            const DoublesBorder* border,
            const Eigen::MatrixXd& v_0) :
            RestrictedTD(system, mo_coeffs, no_frozen, no_deleted)
        {
            assert(no_iterations >= 1);
            assert(system->no_electrons(core::SPIN_ALPHA) ==
                   system->no_electrons(core::SPIN_BETA));
            io::Log::Section section(
                border
                    ? (generator ? "restricted tdks dressed rpa"
                                 : "restricted dressed tdhf")
                    : (generator ? "restricted tdks rpa" : "restricted tdhf"));

            if (no_roots > m_n)
                no_roots = m_n;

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
                                          multiplicity,
                                          fm_gen,
                                          generator,
                                          hf_exchange.factor());

            // the unit vectors of the lowest orbital energy differences; the
            // first subspace diagonalization makes them the best
            // combinations, so a TDA guess in their span gains nothing
            Eigen::MatrixXd start =
                v_0.size()
                    ? v_0
                    : starting_vectors(builder.delta_eps(), no_roots, m_irreps);
            Eigen::VectorXd diagonal = builder.delta_eps();
            std::vector<std::size_t> irreps = m_irreps;

            if (border) {
                start = border->starting_vectors(start);
                diagonal = border->diagonal(diagonal);
                irreps = border->irreps(irreps);
                no_roots += unsigned(border->doubles().size());
            }

            io::Log::Section main_section("full hamiltonian diagonalization");

            const std::function<void(
                const Eigen::MatrixXd&, Eigen::MatrixXd&, Eigen::MatrixXd&)>
                products = [&builder, border](const Eigen::MatrixXd& b,
                                              Eigen::MatrixXd& apb,
                                              Eigen::MatrixXd& amb) {
                    if (!border) {
                        builder.apb_amb(b, apb, amb);
                        return;
                    }

                    builder.apb_amb(border->singles_part(b), apb, amb);
                    apb = border->product(apb, b);
                    amb = border->product(amb, b);
                };

            try {
                m_no_states_converged =
                    misc::davidson_rpa(products,
                                       diagonal,
                                       start,
                                       no_states,
                                       no_roots,
                                       m_energies,
                                       m_coefficients,
                                       m_y_coefficients,
                                       no_iterations,
                                       diagonalization_threshold,
                                       irreps);
            } catch (const misc::RPAInstability& e) {
                const std::string states =
                    multiplicity == SINGLET ? "singlet" : "triplet";
                throw std::runtime_error(
                    "td rpa, " + states + " states: " + e.what() +
                    (border && !border->subtraction()
                         ? ", the closed-shell reference is unstable or the "
                           "energy of the double excitation is too low for its "
                           "couplings, and the RPA excitation energies are not "
                           "real; dress_subtraction removes the latter cause"
                         : ", the closed-shell reference is unstable and the "
                           "RPA excitation energies are not real"));
            }

            if (border) {
                m_double_x_coefficients = border->doubles_part(m_coefficients);
                m_double_y_coefficients =
                    border->doubles_part(m_y_coefficients);
                m_coefficients = border->singles_part(m_coefficients);
                m_y_coefficients = border->singles_part(m_y_coefficients);
            }

            m_transition_dipoles = Eigen::MatrixXd::Zero(no_states, 3);

            if (multiplicity == SINGLET)
                m_transition_dipoles = transition_dipoles(
                    *system,
                    mo_coeffs,
                    no_frozen,
                    no_deleted,
                    (m_coefficients + m_y_coefficients).leftCols(no_states));
        }

        RTDHF::RTDHF(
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
            double integral_threshold) :
            TDKS_RPA(multiplicity,
                     system,
                     mo_coeffs,
                     eps,
                     ie_factory,
                     no_frozen,
                     no_deleted,
                     no_states,
                     no_roots,
                     no_iterations,
                     diagonalization_threshold,
                     integral_threshold,
                     nullptr,
                     1.0)
        {
        }
    }
}
