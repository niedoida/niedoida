/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/blackbox.hpp"

#include "io_kit/log.hpp"

#include <Eigen/Cholesky>
#include <Eigen/Eigenvalues>
#include <Eigen/QR>

#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <string>

namespace niedoida {
    namespace misc {
        namespace {
            // a new direction is kept if this much of its norm is left after
            // orthogonalization against the subspace
            const double new_vector_threshold = 1e-3;

            // smallest |w -+ d| in the preconditioner
            const double min_denominator = 1e-8;

            // Orthogonalizes v against the columns of V (twice, for
            // stability) and returns the norm that is left.
            double orthogonalize(Eigen::VectorXd& v,
                                 const Eigen::MatrixXd& V,
                                 Eigen::Index l)
            {
                for (int pass = 0; pass < 2; ++pass)
                    for (Eigen::Index i = 0; i < l; ++i)
                        v -= V.col(i).dot(v) * V.col(i);

                return v.norm();
            }

            struct Ritz {
                Eigen::VectorXd omega;
                // coefficients of X + Y and X - Y in the subspace
                Eigen::MatrixXd t_plus;
                Eigen::MatrixXd t_minus;
            };

            // the subspace problem for the k lowest roots
            Ritz solve_subspace(const Eigen::MatrixXd& M_plus,
                                const Eigen::MatrixXd& M_minus,
                                Eigen::Index k)
            {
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

                Ritz r;
                r.omega = omega2.head(k).cwiseSqrt();
                r.t_plus.resize(M_plus.rows(), k);
                r.t_minus.resize(M_plus.rows(), k);

                for (Eigen::Index j = 0; j < k; ++j) {
                    const double w = r.omega(j);
                    // (X + Y)^T (X - Y) = t+^T M+ t+ / w = 1
                    r.t_plus.col(j) = L * es.eigenvectors().col(j) / std::sqrt(w);
                    r.t_minus.col(j) = M_plus * r.t_plus.col(j) / w;
                }

                return r;
            }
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
            double eps)
        {
            io::Log::Section section("rpa davidson diagonalization");

            const Eigen::Index n = v_0.rows();
            const Eigen::Index k = k_max;

            assert(a_diagonal.size() == n);
            assert(k_min <= k_max);
            assert(k <= n);

            // the subspace is collapsed to the 2 k_max vectors X + Y and
            // X - Y of the roots when it would grow beyond l_max
            const Eigen::Index l_max = std::min<Eigen::Index>(n, 6 * k);

            // orthonormal starting subspace
            Eigen::MatrixXd V(n, std::max<Eigen::Index>(v_0.cols(), l_max));
            Eigen::Index l = 0;
            for (Eigen::Index j = 0; j < v_0.cols() && l < n; ++j) {
                Eigen::VectorXd v = v_0.col(j);
                const double norm = v.norm();
                if (norm == 0)
                    continue;
                v /= norm;
                const double left = orthogonalize(v, V, l);
                if (left > new_vector_threshold)
                    V.col(l++) = v / left;
            }

            if (l < k)
                throw std::logic_error(
                    "davidson_rpa: fewer independent starting vectors "
                    "than roots");

            Eigen::MatrixXd W_plus(n, V.cols());
            Eigen::MatrixXd W_minus(n, V.cols());
            Eigen::Index l_done = 0;

            Ritz ritz;
            Eigen::MatrixXd P, M, R_plus, R_minus;
            Eigen::VectorXd residual_norms(k);
            unsigned no_converged = 0;

            for (unsigned iter = 0; iter < iter_max; ++iter) {
                io::Log::instance().write(io::Logger::NORMAL, "iteration", iter);
                io::Log::instance().write(
                    io::Logger::VERBOSE, "subspace size", std::size_t(l));

                if (l > l_done) {
                    Eigen::MatrixXd wp, wm;
                    apb_amb(V.middleCols(l_done, l - l_done), wp, wm);
                    W_plus.middleCols(l_done, l - l_done) = wp;
                    W_minus.middleCols(l_done, l - l_done) = wm;
                    l_done = l;
                }

                const auto Vl = V.leftCols(l);
                Eigen::MatrixXd M_plus = Vl.transpose() * W_plus.leftCols(l);
                Eigen::MatrixXd M_minus = Vl.transpose() * W_minus.leftCols(l);
                M_plus = 0.5 * (M_plus + M_plus.transpose()).eval();
                M_minus = 0.5 * (M_minus + M_minus.transpose()).eval();

                ritz = solve_subspace(M_plus, M_minus, k);

                P = Vl * ritz.t_plus;
                M = Vl * ritz.t_minus;
                R_plus = W_plus.leftCols(l) * ritz.t_plus -
                         M * ritz.omega.asDiagonal();
                R_minus = W_minus.leftCols(l) * ritz.t_minus -
                          P * ritz.omega.asDiagonal();

                for (Eigen::Index j = 0; j < k; ++j)
                    residual_norms(j) = std::sqrt(
                        0.5 * (R_plus.col(j).squaredNorm() +
                               R_minus.col(j).squaredNorm()));

                io::Log::instance().write(
                    io::Logger::NORMAL, "eigenvalues", ritz.omega);
                io::Log::instance().write(
                    io::Logger::NORMAL, "residuum_norms", residual_norms);

                no_converged = 0;
                while (no_converged < k_max &&
                       residual_norms(no_converged) < eps)
                    ++no_converged;

                if (no_converged >= k_min || iter + 1 == iter_max)
                    break;

                // preconditioned corrections of X + Y and X - Y, from the
                // diagonal approximation A + B = A - B = d:
                // dX = (R+ + R-) / 2 (w - d), dY = -(R+ - R-) / 2 (w + d)
                Eigen::MatrixXd accepted(n, 2 * k);
                Eigen::Index no_accepted = 0;
                double best_left = 0;
                Eigen::VectorXd best;

                for (Eigen::Index j = 0; j < k; ++j) {
                    if (residual_norms(j) < eps)
                        continue;

                    const double w = ritz.omega(j);
                    Eigen::VectorXd dX(n), dY(n);
                    for (Eigen::Index i = 0; i < n; ++i) {
                        double dm = w - a_diagonal(i);
                        if (std::abs(dm) < min_denominator)
                            dm = dm < 0 ? -min_denominator : min_denominator;
                        double dp = w + a_diagonal(i);
                        if (std::abs(dp) < min_denominator)
                            dp = dp < 0 ? -min_denominator : min_denominator;
                        dX(i) = (R_plus(i, j) + R_minus(i, j)) / (2 * dm);
                        dY(i) = -(R_plus(i, j) - R_minus(i, j)) / (2 * dp);
                    }

                    Eigen::VectorXd candidates[2] = {dX + dY, dX - dY};

                    for (Eigen::VectorXd& v : candidates) {
                        const double norm = v.norm();
                        if (norm == 0)
                            continue;
                        v /= norm;
                        orthogonalize(v, V, l);
                        const double left = orthogonalize(v, accepted, no_accepted);
                        if (left > new_vector_threshold) {
                            accepted.col(no_accepted++) = v / left;
                        } else if (left > best_left) {
                            best_left = left;
                            best = v / left;
                        }
                    }
                }

                // keep at least one direction while there is one
                if (no_accepted == 0 &&
                    best_left > 100 * std::numeric_limits<double>::epsilon())
                    accepted.col(no_accepted++) = best;

                if (no_accepted == 0) {
                    io::Log::instance().write(
                        io::Logger::NORMAL,
                        "warning",
                        std::string("no new directions, stopping"));
                    break;
                }

                if (l + no_accepted > l_max) {
                    // collapse to the span of X + Y and X - Y of the roots;
                    // the new vectors are orthogonal to the old subspace and
                    // so to the collapsed one
                    Eigen::MatrixXd T(l, 2 * k);
                    T << ritz.t_plus, ritz.t_minus;
                    const Eigen::ColPivHouseholderQR<Eigen::MatrixXd> qr(T);
                    const Eigen::Index r = qr.rank();
                    const Eigen::MatrixXd C =
                        Eigen::MatrixXd(qr.householderQ()).leftCols(r);

                    const Eigen::MatrixXd new_V = V.leftCols(l) * C;
                    const Eigen::MatrixXd new_W_plus = W_plus.leftCols(l) * C;
                    const Eigen::MatrixXd new_W_minus = W_minus.leftCols(l) * C;
                    V.leftCols(r) = new_V;
                    W_plus.leftCols(r) = new_W_plus;
                    W_minus.leftCols(r) = new_W_minus;
                    l = l_done = r;
                }

                if (l + no_accepted > V.cols()) {
                    V.conservativeResize(n, l + no_accepted);
                    W_plus.conservativeResize(n, l + no_accepted);
                    W_minus.conservativeResize(n, l + no_accepted);
                }

                V.middleCols(l, no_accepted) = accepted.leftCols(no_accepted);
                l += no_accepted;
            }

            omega = ritz.omega;
            X = 0.5 * (P + M);
            Y = 0.5 * (P - M);

            return std::min(no_converged, k_min);
        }
    }
}
