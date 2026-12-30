/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/blackbox.hpp"

#include "davidson_blocks.hpp"

#include "io_kit/log.hpp"

#include <Eigen/Cholesky>
#include <Eigen/Eigenvalues>
#include <Eigen/QR>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace niedoida {
    namespace misc {
        namespace {
            using davidson::Index;
            using davidson::Matrices;

            // smallest |w -+ d| in the preconditioner
            const double min_denominator = 1e-8;

            double denominator(double d)
            {
                if (std::abs(d) >= min_denominator)
                    return d;
                return d < 0 ? -min_denominator : min_denominator;
            }

            // the subspace of a block of A + B and A - B, common to X + Y
            // and X - Y
            class Subspace {
            public:
                Subspace(const Eigen::VectorXd& diagonal,
                         const Eigen::MatrixXd& start,
                         Index k_max) :
                    m_diagonal(diagonal),
                    m_k_max(k_max),
                    m_basis(start),
                    m_W_plus(start.rows(), 0),
                    m_W_minus(start.rows(), 0)
                {
                }

                Index dimension() const { return m_basis.dimension(); }
                Index size() const { return m_basis.size(); }

                Eigen::MatrixXd new_vectors() const
                {
                    return m_basis.vectors().rightCols(size() - m_W_plus.cols());
                }

                void set_products(const Matrices& W)
                {
                    const Index l = size();
                    m_W_plus.conservativeResize(dimension(), l);
                    m_W_plus.rightCols(W[0].cols()) = W[0];
                    m_W_minus.conservativeResize(dimension(), l);
                    m_W_minus.rightCols(W[1].cols()) = W[1];

                    solve();
                }

                double value(Index k) const { return m_omega(k); }

                double residual_norm(Index k)
                {
                    double& r = m_residual_norms[std::size_t(k)];
                    if (r < 0) {
                        Eigen::VectorXd R_plus, R_minus;
                        residuals(k, R_plus, R_minus);
                        r = std::sqrt(
                            0.5 * (R_plus.squaredNorm() + R_minus.squaredNorm()));
                    }
                    return r;
                }

                bool expand(const std::vector<Index>& roots)
                {
                    // preconditioned corrections of X + Y and X - Y, from the
                    // diagonal approximation A + B = A - B = d:
                    // dX = (R+ + R-) / 2 (w - d), dY = -(R+ - R-) / 2 (w + d)
                    Eigen::MatrixXd delta(dimension(), 2 * Index(roots.size()));
                    for (std::size_t j = 0; j < roots.size(); ++j) {
                        const double w = value(roots[j]);
                        Eigen::VectorXd R_plus, R_minus;
                        residuals(roots[j], R_plus, R_minus);
                        for (Index i = 0; i < dimension(); ++i) {
                            const double dX = (R_plus(i) + R_minus(i)) /
                                              (2 * denominator(w - m_diagonal(i)));
                            const double dY = -(R_plus(i) - R_minus(i)) /
                                              (2 * denominator(w + m_diagonal(i)));
                            delta(i, 2 * Index(j)) = dX + dY;
                            delta(i, 2 * Index(j) + 1) = dX - dY;
                        }
                    }
                    return append(m_basis.new_directions(delta));
                }

                bool expand_by_unit_vector()
                {
                    return append(davidson::new_unit_vector(m_basis, m_diagonal));
                }

                // X + Y and X - Y of root k
                Eigen::VectorXd plus(Index k) const
                {
                    return m_basis.vectors() * m_t_plus.col(k);
                }

                Eigen::VectorXd minus(Index k) const
                {
                    return m_basis.vectors() * m_t_minus.col(k);
                }

            private:
                void residuals(Index k,
                               Eigen::VectorXd& R_plus,
                               Eigen::VectorXd& R_minus) const
                {
                    R_plus = m_W_plus * m_t_plus.col(k) - m_omega(k) * minus(k);
                    R_minus = m_W_minus * m_t_minus.col(k) - m_omega(k) * plus(k);
                }

                // the eigenproblem in the subspace
                void solve()
                {
                    const Eigen::MatrixXd& V = m_basis.vectors();
                    Eigen::MatrixXd M_plus = V.transpose() * m_W_plus;
                    Eigen::MatrixXd M_minus = V.transpose() * m_W_minus;
                    M_plus = 0.5 * (M_plus + M_plus.transpose()).eval();
                    M_minus = 0.5 * (M_minus + M_minus.transpose()).eval();

                    const Eigen::LLT<Eigen::MatrixXd> llt(M_minus);
                    if (llt.info() != Eigen::Success)
                        throw RPAInstability(
                            "A - B is not positive definite", false);

                    const Eigen::MatrixXd L = llt.matrixL();
                    Eigen::MatrixXd H = L.transpose() * M_plus * L;
                    H = 0.5 * (H + H.transpose()).eval();

                    const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(H);
                    if (es.info() != Eigen::Success)
                        throw std::runtime_error(
                            "davidson_rpa: the subspace eigenproblem failed");

                    const Eigen::VectorXd& omega2 = es.eigenvalues();
                    if (omega2(0) <= 0)
                        throw RPAInstability(
                            "A + B is not positive definite", true);

                    // (X + Y)^T (X - Y) = t+^T M+ t+ / w = 1
                    m_omega = omega2.cwiseSqrt();
                    m_t_plus = L * es.eigenvectors() *
                               m_omega.cwiseSqrt().cwiseInverse().asDiagonal();
                    m_t_minus =
                        M_plus * m_t_plus * m_omega.cwiseInverse().asDiagonal();
                    m_residual_norms.assign(std::size_t(size()), -1);
                }

                bool append(const Eigen::MatrixXd& directions)
                {
                    if (directions.cols() == 0)
                        return false;

                    // a subspace that would grow too large is replaced by the
                    // span of X + Y and X - Y of the lowest roots; the
                    // directions are orthogonal to it
                    if (size() == m_W_plus.cols() &&
                        size() + directions.cols() > 6 * m_k_max) {
                        const Index k = std::min(size(), m_k_max + 1);
                        Eigen::MatrixXd T(size(), 2 * k);
                        T << m_t_plus.leftCols(k), m_t_minus.leftCols(k);
                        const Eigen::ColPivHouseholderQR<Eigen::MatrixXd> qr(T);
                        const Eigen::MatrixXd C =
                            Eigen::MatrixXd(qr.householderQ()).leftCols(qr.rank());

                        m_basis.collapse(C);
                        m_W_plus = m_W_plus * C;
                        m_W_minus = m_W_minus * C;
                    }

                    m_basis.append(directions);
                    return true;
                }

                Eigen::VectorXd m_diagonal;
                Index m_k_max;
                davidson::Basis m_basis;
                // the products of A + B and A - B with the first vectors of
                // the basis
                Eigen::MatrixXd m_W_plus;
                Eigen::MatrixXd m_W_minus;
                // the roots, the coefficients of their X + Y and X - Y in the
                // subspace, and the norms of the residuals calculated so far
                // (the others are -1)
                Eigen::VectorXd m_omega;
                Eigen::MatrixXd m_t_plus;
                Eigen::MatrixXd m_t_minus;
                std::vector<double> m_residual_norms;
            };
        }

        unsigned davidson_rpa(
            std::function<void(const Eigen::MatrixXd&,
                               Eigen::MatrixXd&,
                               Eigen::MatrixXd&)> apb_amb,
            const Eigen::VectorXd& a_diagonal,
            const Eigen::MatrixXd& v_0,
            unsigned k_min,
            unsigned k_max,
            Eigen::VectorXd& omega,
            Eigen::MatrixXd& X,
            Eigen::MatrixXd& Y,
            unsigned iter_max,
            double eps,
            const std::vector<std::size_t>& blocks)
        {
            io::Log::Section section("rpa davidson diagonalization");

            davidson::Iterations<Subspace> iterations(
                [&apb_amb](const Eigen::MatrixXd& V) {
                    Matrices W(2);
                    apb_amb(V, W[0], W[1]);
                    return W;
                },
                a_diagonal,
                v_0,
                blocks,
                k_min,
                k_max);
            const unsigned no_converged = iterations.run(iter_max, eps);

            omega.resize(k_max);
            X.resize(v_0.rows(), k_max);
            Y.resize(v_0.rows(), k_max);
            for (unsigned k = 0; k < k_max; ++k) {
                const davidson::Root& r = iterations.roots()[k];
                const Subspace& s = iterations.subspace(r);
                const Eigen::VectorXd p = s.plus(r.k);
                const Eigen::VectorXd m = s.minus(r.k);
                omega(k) = r.value;
                X.col(k) = iterations.embed(r, 0.5 * (p + m));
                Y.col(k) = iterations.embed(r, 0.5 * (p - m));
            }

            return no_converged;
        }
    }
}
