/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "td_kit/cis.hpp"

#include "gto_kit/os1_integral_engine.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"
#include "misc_kit/dispatcher.hpp"

#include <cmath>

namespace niedoida {
    namespace td {
        RestrictedTD::RestrictedTD(std::shared_ptr<const core::System> system,
                                   const Eigen::VectorXd eps,
                                   unsigned no_frozen,
                                   unsigned no_deleted,
                                   unsigned no_roots) :
            m_no_frozen(no_frozen),
            m_no_deleted(no_deleted),
            m_no_occ(system->no_electrons(core::SPIN_ALPHA)),
            m_no_virt(system->basis_set.real_size() - m_no_occ),
            m_n((m_no_occ - no_frozen) * (m_no_virt - no_deleted)),
            m_no_states_converged(0)
        {
            if (no_roots > m_n)
                no_roots = m_n;

            io::Log::Section ig_section("initial guess");

            // make a simple initial guess for true CIS problem

            const double mini_n = 2.0 * no_roots > 16.0 ? 2.0 * no_roots : 16.0;
            m_small_part_occ = (int)ceil(sqrt(mini_n));
            m_small_part_virt = m_small_part_occ;

            io::Log::instance().write(io::Logger::VERBOSE, "mini_n", mini_n);
            io::Log::instance().write(
                io::Logger::VERBOSE, "mini_n_occ", m_small_part_occ);
            io::Log::instance().write(
                io::Logger::VERBOSE, "mini_n_virt", m_small_part_virt);

            if (m_small_part_occ > m_no_occ - no_frozen || m_small_part_virt > m_no_virt - no_deleted) {
                m_small_part_occ = m_no_occ - no_frozen;
                m_small_part_virt = m_no_virt - no_deleted;
            }

            const unsigned small_n = m_small_part_occ * m_small_part_virt;

            io::Log::instance().write(io::Logger::VERBOSE, "small_n", small_n);
            io::Log::instance().write(
                io::Logger::VERBOSE, "small_n_occ", m_small_part_occ);
            io::Log::instance().write(
                io::Logger::VERBOSE, "small_n_virt", m_small_part_virt);

            m_ig_no_frozen = m_no_occ - m_small_part_occ;
            m_ig_no_deleted = m_no_virt - m_small_part_virt;

            io::Log::instance().write(
                io::Logger::VERBOSE, "m_ig_no_frozen", m_ig_no_frozen);
            io::Log::instance().write(
                io::Logger::VERBOSE, "m_ig_no_deleted", m_ig_no_deleted);

            m_ig_delta_eps = Eigen::VectorXd(small_n);
            for (unsigned i = 0; i < m_small_part_occ; ++i)
                for (unsigned a = 0; a < m_small_part_virt; ++a)
                    m_ig_delta_eps(i * m_small_part_virt + a) =
                        eps(a + m_no_occ) - eps(i + m_ig_no_frozen);

            // Log::instance().write("m_ig_delta_eps", m_ig_delta_eps);

            m_ig_v_0 = Eigen::MatrixXd::Zero(small_n, no_roots);

            // versors coresponding to the smallest energy
            Eigen::VectorXd orig_delta_eps = Eigen::VectorXd::Zero(no_roots);
            std::vector<unsigned> excit(no_roots);

            for (unsigned i = 0; i < no_roots; ++i) {

                double min_delta_eps = 1.0e10;

                for (unsigned j = 0; j < small_n; ++j)
                    if (min_delta_eps > m_ig_delta_eps(j)) {
                        min_delta_eps = m_ig_delta_eps(j);
                        excit[i] = j;
                    }

                orig_delta_eps[i] = m_ig_delta_eps(excit[i]);
                m_ig_delta_eps(excit[i]) = 1.0e10;
                m_ig_v_0(excit[i], i) = 1.0;
            }

            for (unsigned i = 0; i < no_roots; ++i)
                m_ig_delta_eps(excit[i]) = orig_delta_eps(i);

            // Log::instance().write("m_ig_delta_eps", m_ig_delta_eps);
            // Log::instance().write("m_ig_v_0", m_ig_v_0);
        }

        RestrictedTD::Sigma::Sigma(std::shared_ptr<const core::System> system,
                                   const Eigen::MatrixXd& mo_coeffs,
                                   const Eigen::VectorXd& eps,
                                   std::size_t no_frozen,
                                   std::size_t no_deleted,
                                   Multiplicity mult,
                                   double hf_exchange_contribution) :
            m_no_frozen(no_frozen),
            m_no_deleted(no_deleted),
            m_no_occ(system->no_electrons(core::SPIN_ALPHA)),
            m_no_virt(system->basis_set.real_size() -
                      system->no_electrons(core::SPIN_ALPHA)),
            m_delta_eps(Eigen::MatrixXd::Zero(m_no_occ - m_no_frozen, m_no_virt - m_no_deleted)),
            m_full_mo_coeffs(mo_coeffs),
            m_mo_coeffs(mo_coeffs(Eigen::seq(0, m_no_occ + m_no_virt - 1), Eigen::seq(m_no_frozen, m_no_occ + m_no_virt - m_no_deleted - 1))),
            m_mo_coeffs_occ(
                mo_coeffs(Eigen::seq(0, m_no_occ + m_no_virt - 1), Eigen::seq(m_no_frozen, m_no_occ - 1))),
            m_mo_coeffs_virt(mo_coeffs(Eigen::seq(0, m_no_occ + m_no_virt - 1), Eigen::seq(m_no_occ, m_no_occ + m_no_virt - m_no_deleted - 1))),
            m_mult(mult),
            m_hf_x_contrib(hf_exchange_contribution)
        {
            for (unsigned i = 0; i < m_no_occ - m_no_frozen; ++i)
                for (unsigned a = m_no_occ;
                     a < m_no_occ + m_no_virt - m_no_deleted;
                     ++a)
                    m_delta_eps(i, a - m_no_occ) =
                        eps(a) - eps(i + m_no_frozen);
        }

        // FIXME: This function is as inneficient as only possible. It should
        // be fixed one day...
        Eigen::VectorXd RestrictedTD::Sigma::
        operator()(const Eigen::VectorXd& ci_coeffs_v) const
        {

            // sanity checks
            assert(ci_coeffs_v.size() ==
                   (m_no_occ - m_no_frozen) * (m_no_virt - m_no_deleted));

            // all the operations we gonna do are easier to express using
            // matrices, so transform the vector we've got to a matrix
            Eigen::MatrixXd ci_coeffs = Eigen::MatrixXd::Zero(m_no_occ - m_no_frozen, m_no_virt - m_no_deleted);

            std::copy(ci_coeffs_v.data(),
                      ci_coeffs_v.data() + ci_coeffs_v.size(),
                      ci_coeffs.data());

            const Eigen::MatrixXd sigma = calc(ci_coeffs);

            // and transform it back to a vector
            Eigen::VectorXd sigma_v = Eigen::VectorXd::Zero(sigma.size());
            std::copy(sigma.data(),
                      sigma.data() + sigma.size(),
                      sigma_v.data());

            return sigma_v;
        }

        RestrictedTD::MultiSigma::MultiSigma(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
            std::size_t no_frozen,
            std::size_t no_deleted,
            Multiplicity mult,
            double hf_exchange_contribution) :
            m_no_frozen(no_frozen),
            m_no_deleted(no_deleted),
            m_no_occ(system->no_electrons(core::SPIN_ALPHA)),
            m_no_virt(system->basis_set.real_size() -
                      system->no_electrons(core::SPIN_ALPHA)),
            m_delta_eps(Eigen::MatrixXd::Zero(m_no_occ - m_no_frozen, m_no_virt - m_no_deleted)),
            m_full_mo_coeffs(mo_coeffs),
            m_mo_coeffs(mo_coeffs(Eigen::seq(0, m_no_occ + m_no_virt - 1), Eigen::seq(m_no_frozen, m_no_occ + m_no_virt - m_no_deleted - 1))),
            m_mo_coeffs_occ(
                mo_coeffs(Eigen::seq(0, m_no_occ + m_no_virt - 1), Eigen::seq(m_no_frozen, m_no_occ - 1))),
            m_mo_coeffs_virt(mo_coeffs(Eigen::seq(0, m_no_occ + m_no_virt - 1), Eigen::seq(m_no_occ, m_no_occ + m_no_virt - no_deleted - 1))),
            m_mult(mult),
            m_hf_x_contrib(hf_exchange_contribution)
        {
            for (unsigned i = 0; i < m_no_occ - m_no_frozen; ++i)
                for (unsigned a = m_no_occ;
                     a < m_no_occ + m_no_virt - m_no_deleted;
                     ++a)
                    m_delta_eps(i, a - m_no_occ) =
                        eps(a) - eps(i + m_no_frozen);
        }

        // FIXME: This function is as inneficient as only possible. It should
        // be fixed one day...
        Eigen::MatrixXd RestrictedTD::MultiSigma::
        operator()(const Eigen::MatrixXd& ci_coeffs_v) const
        {
            const std::size_t no_rows = ci_coeffs_v.rows();
            const std::size_t no_cols = ci_coeffs_v.cols();

            const std::size_t eno = m_no_occ - m_no_frozen;
            const std::size_t env = m_no_virt - m_no_deleted;

            // sanity checks
            assert(no_rows == eno * env);

            std::vector<Eigen::MatrixXd> ci_coeffs(no_cols);

            // all the operations we gonna do are easier to express using
            // matrices, so transform the vectors we've got to matrices
            for (std::size_t n = 0; n < no_cols; ++n) {
                ci_coeffs[n].resize(eno, env);

                for (std::size_t i = 0; i < no_rows; ++i)
                    ci_coeffs[n](i / env, i % env) = ci_coeffs_v(i, n);
            }

            const std::vector<Eigen::MatrixXd> sigma = calc(ci_coeffs);

            Eigen::MatrixXd sigma_v = Eigen::MatrixXd::Zero(no_rows, no_cols);

            for (std::size_t n = 0; n < no_cols; ++n)
                for (std::size_t i = 0; i < no_rows; ++i)
                    sigma_v(i, n) = sigma[n](i / env, i % env);

            return sigma_v;
        }

        Eigen::MatrixXd RestrictedTD::initial_guess(
            std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)> a_small,
            unsigned no_frozen,
            unsigned no_deleted,
            unsigned no_roots) const
        {
            // one iteration: the lowest eigenvectors of A in the span of the
            // unit vectors of the lowest orbital energy differences
            Eigen::VectorXd energies;
            Eigen::MatrixXd coefficients;
            misc::davidson_liu_diagonalize(a_small,
                                           m_ig_delta_eps,
                                           m_ig_v_0,
                                           no_roots,
                                           no_roots,
                                           energies,
                                           coefficients,
                                           1,
                                           1000);

            return embed_initial_guess(coefficients, no_frozen, no_deleted);
        }

        Eigen::MatrixXd RestrictedTD::embed_initial_guess(
            const Eigen::MatrixXd& v,
            unsigned no_frozen,
            unsigned no_deleted) const
        {
            const unsigned eff_no_virt = m_no_virt - no_deleted;

            Eigen::MatrixXd v_0 = Eigen::MatrixXd::Zero(
                (m_no_occ - no_frozen) * eff_no_virt, v.cols());

            for (unsigned i = 0; i < m_small_part_occ; ++i)
                for (unsigned a = 0; a < m_small_part_virt; ++a)
                    v_0.row((i + m_ig_no_frozen - no_frozen) * eff_no_virt + a) =
                        v.row(i * m_small_part_virt + a);

            io::Log::instance().write(io::Logger::DEBUG, "v_0", v_0);

            return v_0;
        }

        Eigen::MatrixXd RestrictedTD::transition_dipoles(
            const core::System& system,
            const Eigen::MatrixXd& mo_coeffs,
            unsigned no_frozen,
            unsigned no_deleted,
            const Eigen::MatrixXd& amplitudes) const
        {
            const Eigen::Index eff_no_occ = m_no_occ - no_frozen;
            const Eigen::Index eff_no_virt = m_no_virt - no_deleted;

            const Eigen::MatrixXd C_occ =
                mo_coeffs.middleCols(no_frozen, eff_no_occ);
            const Eigen::MatrixXd C_virt =
                mo_coeffs.middleCols(m_no_occ, eff_no_virt);

            gto::OS1MultipoleIntegralEngine mie(system);
            const Eigen::MatrixXd d[3] = {mie.dipole_matrices()[0],
                                          mie.dipole_matrices()[1],
                                          mie.dipole_matrices()[2]};

            typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic,
                                  Eigen::RowMajor> RowMajorMatrix;

            Eigen::MatrixXd dipoles =
                Eigen::MatrixXd::Zero(amplitudes.cols(), 3);

            for (Eigen::Index k = 0; k < amplitudes.cols(); ++k) {
                const Eigen::VectorXd t = amplitudes.col(k);
                const Eigen::Map<const RowMajorMatrix> T_mo(
                    t.data(), eff_no_occ, eff_no_virt);
                const Eigen::MatrixXd T =
                    std::sqrt(2.0) * C_occ * T_mo * C_virt.transpose();

                for (unsigned l = 0; l < 3; ++l)
                    dipoles(k, l) = T.cwiseProduct(d[l]).sum();
            }

            return dipoles;
        }
    }
}
