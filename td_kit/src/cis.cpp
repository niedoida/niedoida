/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/cis.hpp"
#include "td_kit/response_builder.hpp"

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "gto_kit/os1_integral_engine.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"
#include "misc_kit/dispatcher.hpp"

#include <functional>

#include <cmath>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace td {

        RCIS::RCIS(Multiplicity multiplicity,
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
            RestrictedTD(system, eps, no_frozen, no_deleted, no_roots),
            m_fm_gen(system, ie_factory, integral_threshold)
        {
            assert(no_iterations >= 1);
            assert(system->no_electrons(core::SPIN_ALPHA) ==
                   system->no_electrons(core::SPIN_BETA));
            io::Log::Section cis_section("restricted cis");

            if (no_roots > m_n)
                no_roots = m_n;

            // starting vectors for the true CIS problem
            const ResponseBuilder ig_builder(system,
                                             mo_coeffs,
                                             eps,
                                             m_ig_no_frozen,
                                             m_ig_no_deleted,
                                             multiplicity,
                                             m_fm_gen,
                                             nullptr,
                                             1.0);

            const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)>
                ig_a = [&ig_builder](const Eigen::MatrixXd& b) {
                    return ig_builder.a(b);
                };

            const Eigen::MatrixXd v_0 =
                initial_guess(ig_a, no_frozen, no_deleted, no_roots);

            io::Log::Section main_section("full hamiltonian diagonalization");

            // solve true CIS problem
            core::PseudoFockMultiMatrixGenerator fmm_gen(
                system, ie_factory, integral_threshold);

            const ResponseBuilder builder(system,
                                          mo_coeffs,
                                          eps,
                                          no_frozen,
                                          no_deleted,
                                          multiplicity,
                                          fmm_gen,
                                          nullptr,
                                          1.0);

            const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)> a =
                [&builder](const Eigen::MatrixXd& b) { return builder.a(b); };

            m_no_states_converged =
                misc::davidson_liu_diagonalize(a,
                                               builder.delta_eps(),
                                               v_0,
                                               no_states,
                                               no_roots,
                                               m_energies,
                                               m_coefficients,
                                               no_iterations,
                                               diagonalization_threshold);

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
