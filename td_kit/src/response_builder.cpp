/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/response_builder.hpp"

#include "misc_kit/linear_algebra.hpp"
#include "scf_kit/scf_utils.hpp"

#include <cassert>

namespace la = niedoida::la;

namespace niedoida {
    namespace td {
        namespace {
            typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic,
                                  Eigen::RowMajor> RowMajorMatrix;
        }

        ResponseBuilder::ResponseBuilder(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
            std::size_t no_frozen,
            std::size_t no_deleted,
            RestrictedTD::Multiplicity multiplicity,
            core::PseudoFockMultiMatrixGenerator& fock_generator,
            std::shared_ptr<XCMultiKernelGenerator> kernel_generator,
            double hf_exchange_contribution) :
            m_multiplicity(multiplicity),
            m_fock_generator(&fock_generator),
            m_kernel_generator(std::move(kernel_generator)),
            m_hf_x_contrib(hf_exchange_contribution)
        {
            const std::size_t no_occ = system->no_electrons(core::SPIN_ALPHA);
            const std::size_t no_virt = system->basis_set.real_size() - no_occ;

            assert(no_frozen <= no_occ);
            assert(no_deleted <= no_virt);

            m_no_occ = no_occ - no_frozen;
            m_no_virt = no_virt - no_deleted;

            m_mo_coeffs_occ = mo_coeffs.middleCols(
                Eigen::Index(no_frozen), Eigen::Index(m_no_occ));
            m_mo_coeffs_virt = mo_coeffs.middleCols(
                Eigen::Index(no_occ), Eigen::Index(m_no_virt));

            // the kernel is evaluated at the ground-state density, the same
            // for both spins
            if (m_kernel_generator)
                m_ground_state_density =
                    scf::density_matrix(mo_coeffs, unsigned(no_occ));

            m_delta_eps.resize(Eigen::Index(size()));
            for (std::size_t i = 0; i < m_no_occ; ++i)
                for (std::size_t a = 0; a < m_no_virt; ++a)
                    m_delta_eps(Eigen::Index(i * m_no_virt + a)) =
                        eps(Eigen::Index(no_occ + a)) -
                        eps(Eigen::Index(no_frozen + i));
        }

        Eigen::MatrixXd ResponseBuilder::unflatten(const Eigen::VectorXd& b) const
        {
            assert(std::size_t(b.size()) == size());

            return Eigen::Map<const RowMajorMatrix>(
                b.data(), Eigen::Index(m_no_occ), Eigen::Index(m_no_virt));
        }

        Eigen::VectorXd ResponseBuilder::flatten(const Eigen::MatrixXd& m) const
        {
            const RowMajorMatrix rm = m;

            return Eigen::Map<const Eigen::VectorXd>(rm.data(), rm.size());
        }

        std::vector<ResponseBuilder::Terms>
        ResponseBuilder::terms(const Eigen::MatrixXd& b,
                               bool transposed_exchange) const
        {
            assert(std::size_t(b.rows()) == size());

            const Eigen::Index no_vectors = b.cols();
            const Eigen::Index n = m_mo_coeffs_occ.rows();

            std::vector<la::Tensor3> P(2);
            P[core::SPIN_ALPHA].resize(n, n, no_vectors);

            std::vector<la::Tensor3> symmetrized_P;
            if (m_kernel_generator) {
                symmetrized_P.resize(2);
                symmetrized_P[core::SPIN_ALPHA].resize(n, n, no_vectors);
            }

            for (Eigen::Index k = 0; k < no_vectors; ++k) {
                const Eigen::MatrixXd fP = m_mo_coeffs_occ *
                                           unflatten(b.col(k)) *
                                           m_mo_coeffs_virt.transpose();

                la::slice(P[core::SPIN_ALPHA], k) = fP;

                if (m_kernel_generator)
                    la::slice(symmetrized_P[core::SPIN_ALPHA], k) =
                        0.5 * (fP + fP.transpose());
            }

            P[core::SPIN_BETA] = P[core::SPIN_ALPHA];
            m_fock_generator->set_density_matrix(P);

            if (m_kernel_generator) {
                symmetrized_P[core::SPIN_BETA] =
                    symmetrized_P[core::SPIN_ALPHA];
                m_kernel_generator->set_density_matrix(m_ground_state_density,
                                                       m_ground_state_density,
                                                       symmetrized_P);
            }

            const bool singlet = m_multiplicity == RestrictedTD::SINGLET;

            std::vector<Terms> t(static_cast<std::size_t>(no_vectors));

            for (Eigen::Index k = 0; k < no_vectors; ++k) {
                Eigen::MatrixXd F = singlet
                    ? m_fock_generator->coulomb_matrix(std::size_t(k))
                    : Eigen::MatrixXd(Eigen::MatrixXd::Zero(n, n));

                if (m_kernel_generator) {
                    const auto faa = m_kernel_generator->integrals(
                        std::size_t(k), core::SPIN_ALPHA, core::SPIN_ALPHA);
                    const auto fab = m_kernel_generator->integrals(
                        std::size_t(k), core::SPIN_ALPHA, core::SPIN_BETA);

                    if (singlet)
                        F += faa + fab;
                    else
                        F += faa - fab;
                }

                Terms& tk = t[std::size_t(k)];

                tk.coulomb_xc =
                    m_mo_coeffs_occ.transpose() * F * m_mo_coeffs_virt;

                if (m_hf_x_contrib != 0) {
                    const Eigen::MatrixXd K = m_fock_generator->exchange_matrix(
                        std::size_t(k), core::SPIN_ALPHA);

                    tk.exchange =
                        m_mo_coeffs_occ.transpose() * K * m_mo_coeffs_virt;

                    if (transposed_exchange)
                        tk.exchange_transposed =
                            (m_mo_coeffs_virt.transpose() * K *
                             m_mo_coeffs_occ).transpose();
                }
            }

            return t;
        }

        Eigen::MatrixXd ResponseBuilder::a(const Eigen::MatrixXd& b) const
        {
            const std::vector<Terms> t = terms(b, false);

            Eigen::MatrixXd ab = m_delta_eps.asDiagonal() * b;

            for (Eigen::Index k = 0; k < b.cols(); ++k) {
                const Terms& tk = t[std::size_t(k)];

                Eigen::MatrixXd m = tk.coulomb_xc;
                if (m_hf_x_contrib != 0)
                    m += m_hf_x_contrib * tk.exchange;

                ab.col(k) += flatten(m);
            }

            return ab;
        }

        void ResponseBuilder::apb_amb(const Eigen::MatrixXd& b,
                                      Eigen::MatrixXd& apb,
                                      Eigen::MatrixXd& amb) const
        {
            const std::vector<Terms> t = terms(b, true);

            apb = m_delta_eps.asDiagonal() * b;
            amb = apb;

            for (Eigen::Index k = 0; k < b.cols(); ++k) {
                const Terms& tk = t[std::size_t(k)];

                Eigen::MatrixXd p = 2 * tk.coulomb_xc;

                if (m_hf_x_contrib != 0) {
                    p += m_hf_x_contrib *
                         (tk.exchange + tk.exchange_transposed);
                    amb.col(k) += flatten(
                        m_hf_x_contrib *
                        (tk.exchange - tk.exchange_transposed));
                }

                apb.col(k) += flatten(p);
            }
        }
    }
}
