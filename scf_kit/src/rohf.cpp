/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/rohf.hpp"

#include <algorithm>
#include "core_kit/symmetry_data.hpp"
#include "scf_kit/scf_utils.hpp"
#include <boost/mpi/communicator.hpp>
#include <optional>

namespace niedoida {
    namespace scf {
        ROHF::ROHF(
            std::shared_ptr<const core::System> s,
            std::unique_ptr<core::Occupations> occupations,
            std::unique_ptr<core::FockMatrixGenerator> fock_matrix_generator,
            std::unique_ptr<const DiagonalizeFockMatrix>
                diagonalize_fock_matrix,
            std::unique_ptr<ConvergenceAccelerator> convergence_accelerator,
            bool incremental,
            std::optional<double> shift_1,
            std::optional<double> shift_2,
            double energy_threshold,
            double density_threshold,
            bool hold_occupations) :
            m_incremental_builds(incremental, density_threshold),
            m_occupation_hold(hold_occupations),
            m_free_rotations(*s),
            m_S(*(s->basis_set.overlap_matrix)),
            m_B(*(s->basis_set.the_basis)),
            m_h(*(s->basis_set.kinetic_matrix) +
                *(s->external_potential_matrix)),
            m_occ(std::move(occupations)),
            m_E(0),
            // hack to let converged() work before the first iteration
            m_prev_E(energy_threshold + 1),
            m_energy_threshold(energy_threshold),
            m_density_threshold(density_threshold),
            m_epsilons(Eigen::VectorXd::Zero(s->basis_set.real_size())),
            m_system(s),
            m_fock_matrix_generator(std::move(fock_matrix_generator)),
            m_diagonalize_fock_matrix(std::move(diagonalize_fock_matrix)),
            m_convergence_accelerator(std::move(convergence_accelerator)),
            m_shift_1(shift_1),
            m_shift_2(shift_2),
            m_first_iteration(true)
        {
            m_P[core::SPIN_ALPHA] = Eigen::MatrixXd::Zero(s->basis_set.real_size(), s->basis_set.real_size());
            m_P[core::SPIN_BETA] = Eigen::MatrixXd::Zero(s->basis_set.real_size(), s->basis_set.real_size());

            m_prev_P[core::SPIN_ALPHA] = Eigen::MatrixXd::Zero(s->basis_set.real_size(), s->basis_set.real_size());
            m_prev_P[core::SPIN_BETA] = Eigen::MatrixXd::Zero(s->basis_set.real_size(), s->basis_set.real_size());

            m_J = m_fock_matrix_generator->coulomb_matrix();
            m_K[core::SPIN_ALPHA] =
                m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
            m_K[core::SPIN_BETA] =
                m_fock_matrix_generator->exchange_matrix(core::SPIN_BETA);
            m_g = m_J + 0.5 * (m_K[core::SPIN_ALPHA] + m_K[core::SPIN_BETA]);
            m_F = m_h + m_g;
        }

        void ROHF::set_initial_density_matrix(const Eigen::MatrixXd& P_alpha,
                                              const Eigen::MatrixXd& P_beta)
        {
            assert(m_first_iteration);

            m_fock_matrix_generator->set_density_matrix(P_alpha, P_beta);

            m_prev_P[core::SPIN_ALPHA] = m_P[core::SPIN_ALPHA];
            m_prev_P[core::SPIN_BETA] = m_P[core::SPIN_BETA];

            m_P[core::SPIN_ALPHA] = P_alpha;
            m_P[core::SPIN_BETA] = P_beta;

            m_J = m_fock_matrix_generator->coulomb_matrix();
            m_K[core::SPIN_ALPHA] =
                m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
            m_K[core::SPIN_BETA] =
                m_fock_matrix_generator->exchange_matrix(core::SPIN_BETA);
            m_g = m_J + 0.5 * (m_K[core::SPIN_ALPHA] + m_K[core::SPIN_BETA]);
            const Eigen::MatrixXd P =
                m_P[core::SPIN_ALPHA] + m_P[core::SPIN_BETA];
            m_free_rotations.remove_torque({{m_g, P}});
            m_F = m_h + m_g;
        }

        void ROHF::hold_occupations()
        {
            m_occupation_hold.hold();
        }

        bool ROHF::occupations_held() const
        {
            return m_occupation_hold.held();
        }

        bool ROHF::next_iteration()
        {
            bool converged = do_next_iteration(!m_first_iteration);

            m_first_iteration = false;

            // the energy of an incremental build is not accurate enough to
            // stop at
            if (converged && m_last_build_incremental)
                converged = do_next_iteration(false);

            // the energies of the singly occupied and the virtual orbitals
            // contain the level shifts; m_F, the Fock matrix of the converged
            // density, does not
            if (converged && m_shift_1)
                unshift_orbitals(*m_diagonalize_fock_matrix,
                                 m_F,
                                 m_S,
                                 {m_n[core::SPIN_ALPHA], m_n[core::SPIN_BETA]},
                                 m_C,
                                 m_epsilons,
                                 m_mo_irreps);

            return converged;
        }

        bool ROHF::do_next_iteration(bool allow_incremental)
        {
            m_prev_E = m_E;
            m_prev_P[core::SPIN_ALPHA] = m_P[core::SPIN_ALPHA];
            m_prev_P[core::SPIN_BETA] = m_P[core::SPIN_BETA];

            // the Fock matrix without the shifts, if the occupation numbers
            // need the orbital energies without them
            std::optional<Eigen::MatrixXd> unshifted_F;

            if (!m_first_iteration) {
                if (m_shift_1) {
                    if (m_occ->follow_energies())
                        unshifted_F = m_F;

                    shift_fock_matrix(m_F,
                                      m_S,
                                      m_C,
                                      *m_shift_1,
                                      m_system->no_electrons(core::SPIN_BETA));

                    if (m_shift_2)
                        shift_fock_matrix(
                            m_F,
                            m_S,
                            m_C,
                            *m_shift_2 - *m_shift_1,
                            m_system->no_electrons(core::SPIN_ALPHA));
                }
            }

            const std::vector<OccupationHold::Occupied> occupied = {
                {m_prev_P[core::SPIN_ALPHA],
                 m_system->no_electrons(core::SPIN_ALPHA)},
                {m_prev_P[core::SPIN_BETA],
                 m_system->no_electrons(core::SPIN_BETA)}};
            m_F += m_occupation_hold.shift(m_S, occupied);
            (*m_diagonalize_fock_matrix)(m_F, m_C, m_epsilons);
            m_mo_irreps = m_diagonalize_fock_matrix->mo_blocks();
            if (m_occupation_hold.next(m_S, occupied, m_C, m_epsilons))
                m_convergence_accelerator->reset();

            if (unshifted_F)
                sort_by_unshifted_energies(
                    *unshifted_F, m_C, m_epsilons, m_mo_irreps);

            m_n[core::SPIN_ALPHA] =
                m_occ->occupation_numbers(m_epsilons, m_C, core::SPIN_ALPHA);
            m_n[core::SPIN_BETA] =
                m_occ->occupation_numbers(m_epsilons, m_C, core::SPIN_BETA);
            // the doubly occupied orbitals, the singly occupied, the empty
            sort_by_occupation(m_n[core::SPIN_ALPHA] + m_n[core::SPIN_BETA],
                               m_C,
                               m_epsilons,
                               m_mo_irreps,
                               {&m_n[core::SPIN_ALPHA], &m_n[core::SPIN_BETA]});
            m_P[core::SPIN_ALPHA] =
                scf::density_matrix(m_C, m_n[core::SPIN_ALPHA]);
            m_P[core::SPIN_BETA] =
                scf::density_matrix(m_C, m_n[core::SPIN_BETA]);

            core::restore_symmetry(
                m_system->scf_symmetry.get(),
                {&m_P[core::SPIN_ALPHA], &m_P[core::SPIN_BETA]},
                boost::mpi::communicator());

            const Eigen::MatrixXd dP_alpha =
                m_P[core::SPIN_ALPHA] - m_prev_P[core::SPIN_ALPHA];
            const Eigen::MatrixXd dP_beta =
                m_P[core::SPIN_BETA] - m_prev_P[core::SPIN_BETA];
            const bool incremental = m_incremental_builds.next(
                allow_incremental,
                std::max(dP_alpha.cwiseAbs().maxCoeff(),
                         dP_beta.cwiseAbs().maxCoeff()),
                std::max(dP_alpha.norm(), dP_beta.norm()));
            m_last_build_incremental = incremental;

            m_fock_matrix_generator->set_density_matrix(
                m_P[core::SPIN_ALPHA], m_P[core::SPIN_BETA], incremental);
            m_J = m_fock_matrix_generator->coulomb_matrix();
            m_K[core::SPIN_ALPHA] =
                m_fock_matrix_generator->exchange_matrix(core::SPIN_ALPHA);
            m_K[core::SPIN_BETA] =
                m_fock_matrix_generator->exchange_matrix(core::SPIN_BETA);
            m_g = m_J + 0.5 * (m_K[core::SPIN_ALPHA] + m_K[core::SPIN_BETA]);
            const Eigen::MatrixXd P =
                m_P[core::SPIN_ALPHA] + m_P[core::SPIN_BETA];
            m_free_rotations.remove_torque({{m_g, P}});
            m_F = m_h + m_g;

            m_E = m_fock_matrix_generator->energy();

            if (!is_converged()) {
                // the next iteration adds this shift again
                const Eigen::MatrixXd shift = m_occupation_hold.shift(
                    m_S,
                    {{m_P[core::SPIN_ALPHA],
                      m_system->no_electrons(core::SPIN_ALPHA)},
                     {m_P[core::SPIN_BETA],
                      m_system->no_electrons(core::SPIN_BETA)}});
                const Eigen::MatrixXd g = m_g + shift;
                m_F = m_convergence_accelerator
                          ->apply(m_S, m_h, g, P, g, P, m_E)
                          .first -
                      shift;
            }

            return is_converged();
        }

        bool ROHF::is_converged() const
        {
            bool energy_converged =
                std::abs(m_E - m_prev_E) < m_energy_threshold;

            const std::size_t n = m_P[core::SPIN_ALPHA].rows();

            const double norm_f_P = std::max(
                (m_P[core::SPIN_ALPHA] - m_prev_P[core::SPIN_ALPHA]).norm(),
                (m_P[core::SPIN_BETA] - m_prev_P[core::SPIN_BETA]).norm());
            const double norm_rms_P = norm_f_P / (n * n);

            double norm_max_P = 0;
            for (std::size_t ia = 0; ia < n; ++ia)
                for (std::size_t ib = 0; ib <= ia; ++ib) {
                    const double dP_ia_ib =
                        std::max(std::abs(m_P[core::SPIN_ALPHA](ia, ib) -
                                          m_prev_P[core::SPIN_ALPHA](ia, ib)),
                                 std::abs(m_P[core::SPIN_BETA](ia, ib) -
                                          m_prev_P[core::SPIN_BETA](ia, ib)));
                    if (dP_ia_ib > norm_max_P)
                        norm_max_P = dP_ia_ib;
                }

            bool density_converged_1 = norm_rms_P < m_density_threshold / 100;
            bool density_converged_2 = norm_max_P < m_density_threshold;

            return energy_converged && density_converged_1 &&
                   density_converged_2;
        }
    }
}
