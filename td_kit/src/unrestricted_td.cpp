/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/unrestricted_td.hpp"

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "gto_kit/os1_integral_engine.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"
#include "misc_kit/linear_algebra.hpp"
#include "scf_kit/scf_utils.hpp"
#include "td_kit/excitation_irreps.hpp"

#include <cassert>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

namespace la = niedoida::la;

namespace niedoida {
    namespace td {
        namespace {
            typedef Eigen::Matrix<double,
                                  Eigen::Dynamic,
                                  Eigen::Dynamic,
                                  Eigen::RowMajor>
                RowMajorMatrix;

            /*
             * Products of the unrestricted response matrices with trial
             * vectors.  For the pseudo-densities P_s = C_o,s B_s C_v,s^T of
             * the spin blocks B_s of a vector b,
             *
             *   (A b)_s       = de_s b_s + C_o,s^T (J + dV_s + c_x K_s) C_v,s
             *   ((A + B) b)_s = de_s b_s
             *                   + C_o,s^T (2 J + 2 dV_s + c_x (K_s + K_s^T)) C_v,s
             *   ((A - B) b)_s = de_s b_s + c_x C_o,s^T (K_s - K_s^T) C_v,s
             *
             * with J = J[P_a + P_b], K_s = -K[P_s] and dV_s the XC response
             * potential of the symmetrized pseudo-densities (zero for HF).
             */
            class Builder {
            public:
                Builder(const std::array<Eigen::MatrixXd, 2>& C,
                        const std::array<Eigen::VectorXd, 2>& eps,
                        unsigned first_occ,
                        const std::array<unsigned, 2>& no_occ_total,
                        const std::array<unsigned, 2>& no_occ,
                        const std::array<unsigned, 2>& no_virt,
                        core::PseudoFockMultiMatrixGenerator& fock_generator,
                        std::shared_ptr<XCMultiKernelGenerator> kernel,
                        double hf_exchange_contribution) :
                    m_no_occ(no_occ),
                    m_no_virt(no_virt),
                    m_fock_generator(&fock_generator),
                    m_kernel(std::move(kernel)),
                    m_hf_x_contrib(hf_exchange_contribution)
                {
                    m_offset[0] = 0;
                    m_offset[1] = Eigen::Index(no_occ[0]) * no_virt[0];
                    m_delta_eps.resize(m_offset[1] +
                                       Eigen::Index(no_occ[1]) * no_virt[1]);

                    for (int s = 0; s < 2; ++s) {
                        m_C_occ[s] = C[s].middleCols(first_occ, no_occ[s]);
                        m_C_virt[s] =
                            C[s].middleCols(no_occ_total[s], no_virt[s]);

                        for (unsigned i = 0; i < no_occ[s]; ++i)
                            for (unsigned a = 0; a < no_virt[s]; ++a)
                                m_delta_eps(m_offset[s] + i * no_virt[s] + a) =
                                    eps[s](no_occ_total[s] + a) -
                                    eps[s](first_occ + i);

                        if (m_kernel)
                            m_ground_state_density[s] =
                                scf::density_matrix(C[s], no_occ_total[s]);
                    }
                }

                const Eigen::VectorXd& delta_eps() const { return m_delta_eps; }

                Eigen::MatrixXd a(const Eigen::MatrixXd& b) const
                {
                    const std::vector<Terms> t = terms(b, false);

                    Eigen::MatrixXd ab = m_delta_eps.asDiagonal() * b;
                    for (Eigen::Index k = 0; k < b.cols(); ++k)
                        for (int s = 0; s < 2; ++s) {
                            Eigen::MatrixXd m = t[k].coulomb_xc[s];
                            if (m_hf_x_contrib != 0)
                                m += m_hf_x_contrib * t[k].exchange[s];
                            add(ab, k, s, m);
                        }

                    return ab;
                }

                void apb_amb(const Eigen::MatrixXd& b,
                             Eigen::MatrixXd& apb,
                             Eigen::MatrixXd& amb) const
                {
                    const std::vector<Terms> t = terms(b, true);

                    apb = m_delta_eps.asDiagonal() * b;
                    amb = apb;
                    for (Eigen::Index k = 0; k < b.cols(); ++k)
                        for (int s = 0; s < 2; ++s) {
                            Eigen::MatrixXd p = 2 * t[k].coulomb_xc[s];
                            if (m_hf_x_contrib != 0) {
                                p += m_hf_x_contrib * (t[k].exchange[s] +
                                                       t[k].exchange_transposed[s]);
                                add(amb,
                                    k,
                                    s,
                                    m_hf_x_contrib *
                                        (t[k].exchange[s] -
                                         t[k].exchange_transposed[s]));
                            }
                            add(apb, k, s, p);
                        }
                }

            private:
                struct Terms {
                    std::array<Eigen::MatrixXd, 2> coulomb_xc;
                    std::array<Eigen::MatrixXd, 2> exchange;
                    std::array<Eigen::MatrixXd, 2> exchange_transposed;
                };

                std::vector<Terms> terms(const Eigen::MatrixXd& b,
                                         bool transposed_exchange) const
                {
                    const Eigen::Index no_vectors = b.cols();
                    const Eigen::Index n = m_C_occ[0].rows();

                    std::vector<la::Tensor3> P(2), symmetrized_P(2);
                    for (int s = 0; s < 2; ++s) {
                        P[s].resize(n, n, no_vectors);
                        if (m_kernel)
                            symmetrized_P[s].resize(n, n, no_vectors);
                    }

                    for (Eigen::Index k = 0; k < no_vectors; ++k)
                        for (int s = 0; s < 2; ++s) {
                            const Eigen::MatrixXd fP = m_C_occ[s] *
                                                       block(b, k, s) *
                                                       m_C_virt[s].transpose();
                            la::slice(P[s], k) = fP;
                            if (m_kernel)
                                la::slice(symmetrized_P[s], k) =
                                    0.5 * (fP + fP.transpose());
                        }

                    m_fock_generator->set_density_matrix(P);

                    if (m_kernel)
                        m_kernel->set_density_matrix(
                            m_ground_state_density[0],
                            m_ground_state_density[1],
                            symmetrized_P,
                            XCMultiKernelGenerator::Perturbation::SPIN_RESOLVED);

                    std::vector<Terms> t(static_cast<std::size_t>(no_vectors));

                    for (Eigen::Index k = 0; k < no_vectors; ++k) {
                        const Eigen::MatrixXd J =
                            m_fock_generator->coulomb_matrix(std::size_t(k));

                        for (int s = 0; s < 2; ++s) {
                            const core::Spin spin = core::Spin(s);
                            Terms& tk = t[std::size_t(k)];

                            Eigen::MatrixXd F = J;
                            if (m_kernel)
                                F += m_kernel->response_potential(
                                    std::size_t(k), spin);

                            tk.coulomb_xc[s] =
                                m_C_occ[s].transpose() * F * m_C_virt[s];

                            if (m_hf_x_contrib != 0) {
                                const Eigen::MatrixXd K =
                                    m_fock_generator->exchange_matrix(
                                        std::size_t(k), spin);

                                tk.exchange[s] =
                                    m_C_occ[s].transpose() * K * m_C_virt[s];

                                if (transposed_exchange)
                                    tk.exchange_transposed[s] =
                                        (m_C_virt[s].transpose() * K *
                                         m_C_occ[s])
                                            .transpose();
                            }
                        }
                    }

                    return t;
                }

                Eigen::MatrixXd
                block(const Eigen::MatrixXd& b, Eigen::Index k, int s) const
                {
                    const Eigen::VectorXd c = b.col(k);
                    return Eigen::Map<const RowMajorMatrix>(
                        c.data() + m_offset[s], m_no_occ[s], m_no_virt[s]);
                }

                void add(Eigen::MatrixXd& out,
                         Eigen::Index k,
                         int s,
                         const Eigen::MatrixXd& m) const
                {
                    const Eigen::Index size =
                        Eigen::Index(m_no_occ[s]) * m_no_virt[s];
                    const RowMajorMatrix r = m;
                    out.col(k).segment(m_offset[s], size) +=
                        Eigen::Map<const Eigen::VectorXd>(r.data(), size);
                }

                std::array<unsigned, 2> m_no_occ;
                std::array<unsigned, 2> m_no_virt;
                std::array<Eigen::Index, 2> m_offset;
                std::array<Eigen::MatrixXd, 2> m_C_occ;
                std::array<Eigen::MatrixXd, 2> m_C_virt;
                std::array<Eigen::MatrixXd, 2> m_ground_state_density;
                Eigen::VectorXd m_delta_eps;
                core::PseudoFockMultiMatrixGenerator* m_fock_generator;
                std::shared_ptr<XCMultiKernelGenerator> m_kernel;
                double m_hf_x_contrib;
            };
        }

        UnrestrictedTD::UnrestrictedTD(
            std::shared_ptr<const core::System> system,
            const std::array<Eigen::MatrixXd, 2>& mo_coeffs,
            const std::array<Eigen::VectorXd, 2>& eps,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            unsigned no_frozen,
            unsigned no_deleted,
            unsigned no_states,
            unsigned no_roots,
            unsigned no_iterations,
            double diagonalization_threshold,
            double integral_threshold,
            std::shared_ptr<XCMultiKernelGenerator> kernel_generator,
            const core::TwoElectronOperator& hf_exchange,
            bool rpa) :
            m_rpa(rpa),
            m_no_frozen(no_frozen)
        {
            assert(no_iterations >= 1);

            io::Log::Section section(
                kernel_generator
                    ? (rpa ? "unrestricted tdks rpa" : "unrestricted tdks tda")
                    : (rpa ? "unrestricted tdhf" : "unrestricted cis"));

            for (int s = 0; s < 2; ++s) {
                const unsigned no_mo = unsigned(mo_coeffs[s].cols());
                m_no_occ_total[s] = system->no_electrons(core::Spin(s));

                if (no_frozen > m_no_occ_total[s] ||
                    m_no_occ_total[s] + no_deleted > no_mo)
                    throw std::runtime_error(
                        "td: no_frozen or no_deleted leaves no orbitals");

                m_no_occ[s] = m_no_occ_total[s] - no_frozen;
                m_no_virt[s] = no_mo - m_no_occ_total[s] - no_deleted;
            }

            const Eigen::Index n = size();
            if (no_roots > n)
                no_roots = unsigned(n);
            if (no_states > no_roots)
                no_states = no_roots;

            core::PseudoFockMultiMatrixGenerator fm_gen(
                system,
                ie_factory,
                integral_threshold,
                hf_exchange.integral_operator());

            const Builder builder(mo_coeffs,
                                  eps,
                                  no_frozen,
                                  m_no_occ_total,
                                  m_no_occ,
                                  m_no_virt,
                                  fm_gen,
                                  kernel_generator,
                                  hf_exchange.factor());

            // of the excitations of both spins; nothing if those of one spin
            // are not known
            std::vector<std::size_t> irreps;
            for (int s = 0; s < 2; ++s) {
                const std::vector<std::size_t> spin_irreps = excitation_irreps(
                    *system,
                    mo_coeffs[s].middleCols(no_frozen, m_no_occ[s]),
                    mo_coeffs[s].middleCols(m_no_occ_total[s], m_no_virt[s]));
                irreps.insert(irreps.end(), spin_irreps.begin(), spin_irreps.end());
            }
            if (Eigen::Index(irreps.size()) != n)
                irreps.clear();
            log_excitation_irreps(*system, irreps);

            const Eigen::MatrixXd v_0 =
                starting_vectors(builder.delta_eps(), no_roots, irreps);

            Eigen::VectorXd omega;
            Eigen::MatrixXd X, Y;
            unsigned no_converged = 0;

            {
                io::Log::Section main_section(
                    "full hamiltonian diagonalization");

                if (rpa) {
                    const std::function<void(const Eigen::MatrixXd&,
                                             Eigen::MatrixXd&,
                                             Eigen::MatrixXd&)>
                        products = [&builder](const Eigen::MatrixXd& b,
                                              Eigen::MatrixXd& apb,
                                              Eigen::MatrixXd& amb) {
                            builder.apb_amb(b, apb, amb);
                        };

                    try {
                        no_converged =
                            misc::davidson_rpa(products,
                                               builder.delta_eps(),
                                               v_0,
                                               no_states,
                                               no_roots,
                                               omega,
                                               X,
                                               Y,
                                               no_iterations,
                                               diagonalization_threshold,
                                               irreps);
                    } catch (const misc::RPAInstability& e) {
                        throw std::runtime_error(
                            std::string("td rpa, unrestricted reference: ") +
                            e.what() +
                            ", the reference is unstable and the RPA "
                            "excitation energies are not real");
                    }
                } else {
                    const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)>
                        a = [&builder](const Eigen::MatrixXd& b) {
                            return builder.a(b);
                        };

                    no_converged =
                        misc::davidson_liu_diagonalize(a,
                                                       builder.delta_eps(),
                                                       v_0,
                                                       no_states,
                                                       no_roots,
                                                       omega,
                                                       X,
                                                       no_iterations,
                                                       diagonalization_threshold,
                                                       irreps);
                }
            }

            m_energies = omega.head(no_converged);
            m_x = X.leftCols(no_converged);
            m_y = rpa ? Eigen::MatrixXd(Y.leftCols(no_converged))
                      : Eigen::MatrixXd(Eigen::MatrixXd::Zero(n, no_converged));

            // transition dipoles from the transition density X + Y
            {
                gto::OS1MultipoleIntegralEngine mie(*system);
                const Eigen::MatrixXd d[3] = {mie.dipole_matrices()[0],
                                              mie.dipole_matrices()[1],
                                              mie.dipole_matrices()[2]};

                const Eigen::MatrixXd t = m_x + m_y;
                m_transition_dipoles = Eigen::MatrixXd::Zero(no_converged, 3);

                for (Eigen::Index k = 0; k < Eigen::Index(no_converged); ++k) {
                    Eigen::MatrixXd T = Eigen::MatrixXd::Zero(
                        mo_coeffs[0].rows(), mo_coeffs[0].rows());
                    for (int s = 0; s < 2; ++s)
                        T += mo_coeffs[s].middleCols(no_frozen, m_no_occ[s]) *
                             block(t, k, core::Spin(s)) *
                             mo_coeffs[s]
                                 .middleCols(m_no_occ_total[s], m_no_virt[s])
                                 .transpose();

                    for (int l = 0; l < 3; ++l)
                        m_transition_dipoles(k, l) = T.cwiseProduct(d[l]).sum();
                }
            }

            // <S^2>; S_pq = <alpha MO p|beta MO q>.  For a reference with
            // N_a and N_b electrons, <S^2>_0 = S_z^2 + (N_a + N_b) / 2 -
            // |S_oo|^2, and a configuration interaction vector (X_a, X_b)
            // (over all occupied and virtual orbitals, |X| = 1) adds
            //   |S_vv X_b^T - X_a^T S_oo|^2 - |X_a S_vo|^2 - |S_vo X_b|^2
            // (o, v: occupied and virtual orbitals; the first index alpha,
            // the second beta), the norm of S_+ |X> less that of S_+ |0>.
            {
                const Eigen::MatrixXd S = mo_coeffs[0].transpose() *
                                          *system->basis_set.overlap_matrix *
                                          mo_coeffs[1];

                const Eigen::Index na = m_no_occ_total[0];
                const Eigen::Index nb = m_no_occ_total[1];
                const Eigen::Index va = S.rows() - na;
                const Eigen::Index vb = S.cols() - nb;

                const Eigen::MatrixXd S_oo = S.topLeftCorner(na, nb);
                const Eigen::MatrixXd S_vo = S.bottomLeftCorner(va, nb);
                const Eigen::MatrixXd S_vv = S.bottomRightCorner(va, vb);

                const double sz = 0.5 * double(na - nb);
                m_ground_state_s2 =
                    sz * sz + 0.5 * double(na + nb) - S_oo.squaredNorm();

                m_s2.resize(no_converged);
                for (Eigen::Index k = 0; k < Eigen::Index(no_converged); ++k) {
                    const double norm = m_x.col(k).norm();

                    Eigen::MatrixXd xa = Eigen::MatrixXd::Zero(na, va);
                    Eigen::MatrixXd xb = Eigen::MatrixXd::Zero(nb, vb);
                    xa.block(no_frozen, 0, m_no_occ[0], m_no_virt[0]) =
                        block(m_x, k, core::SPIN_ALPHA) / norm;
                    xb.block(no_frozen, 0, m_no_occ[1], m_no_virt[1]) =
                        block(m_x, k, core::SPIN_BETA) / norm;

                    m_s2(k) = m_ground_state_s2 +
                              (S_vv * xb.transpose() - xa.transpose() * S_oo)
                                  .squaredNorm() -
                              (xa * S_vo).squaredNorm() -
                              (S_vo * xb).squaredNorm();
                }
            }
        }

        Eigen::Index UnrestrictedTD::size() const
        {
            return Eigen::Index(m_no_occ[0]) * m_no_virt[0] +
                   Eigen::Index(m_no_occ[1]) * m_no_virt[1];
        }

        Eigen::MatrixXd UnrestrictedTD::block(const Eigen::MatrixXd& t,
                                              Eigen::Index n,
                                              core::Spin s) const
        {
            const Eigen::Index offset =
                s == core::SPIN_ALPHA
                    ? 0
                    : Eigen::Index(m_no_occ[0]) * m_no_virt[0];
            const Eigen::VectorXd c = t.col(n);
            return Eigen::Map<const RowMajorMatrix>(
                c.data() + offset, m_no_occ[s], m_no_virt[s]);
        }
    }
}
