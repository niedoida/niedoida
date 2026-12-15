/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "property_kit/nalewajski_analysis.hpp"

#include <algorithm>
#include <cassert>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace property {
        namespace {
            /*
             * Mean square deviation E[(A - Y)_ij^2] of A from the density
             * Y = D Q D^T of k electrons of one spin in an n-fold degenerate
             * shell, whose orbitals are the (orthonormal) columns of D.
             *
             * The average runs over the occupations of the degenerate
             * orbitals and over all orientations of these orbitals within
             * the degenerate subspace, which turns Q into a random rank-k
             * projector with
             *
             *   E[Q_ab] = k/n delta_ab,
             *   E[Q_ab Q_cd] = alpha delta_ab delta_cd
             *                  + beta (delta_ac delta_bd + delta_ad delta_bc),
             *   beta = k (n - k) / (n (n - 1) (n + 2)),
             *   alpha = (k/n)^2 - 2 beta / n,
             *
             * which follow from tr Q = k and Q^2 = Q.  With G = D D^T this
             * gives E[Y_ij] = k/n G_ij and
             * E[Y_ij^2] = (alpha + beta) G_ij^2 + beta G_ii G_jj.
             */
            Eigen::MatrixXd mean_square_deviation(const Eigen::MatrixXd& A,
                                                  const Eigen::MatrixXd& G,
                                                  unsigned n,
                                                  unsigned k)
            {
                assert(n > 0 && k <= n);

                const double f = static_cast<double>(k) / n;
                const double beta =
                    (k == 0 || k == n) ? 0.0
                                       : static_cast<double>(k) * (n - k) /
                                             (static_cast<double>(n) * (n - 1) *
                                              (n + 2));
                const double alpha = f * f - 2 * beta / n;
                const Eigen::VectorXd g = G.diagonal();

                return (A.array().square() - 2 * f * A.array() * G.array() +
                        (alpha + beta) * G.array().square() +
                        beta * (g * g.transpose()).array())
                    .matrix();
            }
        }

        NalewajskiAnalysis::NalewajskiAnalysis(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const Eigen::MatrixXd& S,
            const std::vector<std::size_t>& first_orbital_in_fragment,
            const std::vector<std::size_t>& no_orbitals_in_fragment,
            const std::vector<std::size_t>& no_core_states_in_fragment,
            const std::vector<std::size_t>& no_deg_states_in_fragment,
            const std::vector<std::size_t>& no_deg_electrons_in_fragment,
            const Eigen::MatrixXd& fo_coefficients)
        {
            assert(P_alpha.rows() == P_beta.rows());
            assert(P_alpha.rows() == S.rows());
            assert(fo_coefficients.rows() == fo_coefficients.cols());
            assert(fo_coefficients.rows() == P_alpha.rows());
            assert(first_orbital_in_fragment.size() ==
                   no_orbitals_in_fragment.size());
            assert(no_orbitals_in_fragment.size() ==
                   no_core_states_in_fragment.size());
            assert(no_core_states_in_fragment.size() ==
                   no_deg_states_in_fragment.size());
            assert(no_deg_states_in_fragment.size() ==
                   no_deg_electrons_in_fragment.size());

            // transform density matrices of molecule do orthogonalized AO basis
            const Eigen::MatrixXd S12 = la::sqrtmat_sympd(S);
            Eigen::MatrixXd P1_alpha = S12 * P_alpha * S12;
            Eigen::MatrixXd P1_beta = S12 * P_beta * S12;

            const std::size_t no_fragments = first_orbital_in_fragment.size();

            // *** Compute average intra-fragment contributions ***

            v_c_a = Eigen::VectorXd::Zero(no_fragments);
            v_i_a = Eigen::VectorXd::Zero(no_fragments);

            for (std::size_t a = 0; a < no_fragments; ++a) {
                const auto r = Eigen::seqN(first_orbital_in_fragment[a],
                                           no_orbitals_in_fragment[a]);

                const std::size_t no_core = no_core_states_in_fragment[a];
                const unsigned no_deg =
                    static_cast<unsigned>(no_deg_states_in_fragment[a]);
                const unsigned no_deg_electrons =
                    static_cast<unsigned>(no_deg_electrons_in_fragment[a]);

                // fragment orbitals in the Lowdin basis of the fragment
                const Eigen::MatrixXd C =
                    la::sqrtmat_sympd(S(r, r)) * fo_coefficients(r, r);
                const auto C_core = C.leftCols(no_core);
                const auto C_deg = C.middleCols(no_core, no_deg);
                const Eigen::MatrixXd P0_core = C_core * C_core.transpose();
                const Eigen::MatrixXd G = C_deg * C_deg.transpose();

                // high-spin free atom: the degenerate shell takes alpha
                // electrons first
                const unsigned k_alpha = std::min(no_deg_electrons, no_deg);
                const unsigned k_beta = no_deg_electrons - k_alpha;

                const Eigen::MatrixXd msd =
                    mean_square_deviation(
                        P1_alpha(r, r) - P0_core, G, no_deg, k_alpha) +
                    mean_square_deviation(
                        P1_beta(r, r) - P0_core, G, no_deg, k_beta);

                // ionic: diagonal elements; covalent: pairs of different
                // orbitals (msd is symmetric)
                v_i_a(a) = 0.5 * msd.trace();
                v_c_a(a) = 0.5 * (msd.sum() - msd.trace());
            }

            // *** compute inter-fragment contributions ***

            v_ab = Eigen::MatrixXd::Zero(no_fragments, no_fragments);
            for (std::size_t a = 0; a < no_fragments; ++a) {
                for (std::size_t b = 0; b < a; ++b) {
                    for (std::size_t i = first_orbital_in_fragment[a];
                         i < first_orbital_in_fragment[a] +
                                 no_orbitals_in_fragment[a];
                         ++i) {
                        for (std::size_t j = first_orbital_in_fragment[b];
                             j < first_orbital_in_fragment[b] +
                                     no_orbitals_in_fragment[b];
                             ++j) {
                            v_ab(a, b) +=
                                std::pow(
                                    P1_alpha(i, j),
                                    2) + // no contrib. from P0 since i and j
                                std::pow(P1_beta(i, j),
                                         2); //  are from different fragments
                        }
                    }
                }
            }
            v_ab = la::symmatl(v_ab);

            // total interatomic valence
            Eigen::VectorXd total_ab = Eigen::VectorXd::Zero(no_fragments);
            for (std::size_t a = 0; a < no_fragments; ++a) {
                for (std::size_t b = 0; b < no_fragments; ++b) {
                    if (a != b) {
                        total_ab(a) += v_ab(a, b);
                    }
                }
            }

            // bond orders
            m_bond_orders = Eigen::MatrixXd::Zero(no_fragments, no_fragments);
            for (std::size_t a = 0; a < no_fragments; ++a) {
                for (std::size_t b = 0; b < a; ++b) {
                    m_bond_orders(a, b) =
                        v_ab(a, b) * (1 + (v_i_a(a) + v_c_a(a)) / total_ab(a) +
                                      (v_i_a(b) + v_c_a(b)) / total_ab(b));
                    m_bond_orders(b, a) = m_bond_orders(a, b);
                }
            }
        }
    }
}
