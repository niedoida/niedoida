/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <cassert>

#include "misc_kit/blackbox.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace misc {
        unsigned
        davidson_liu_diagonalize(std::function<Eigen::VectorXd(const Eigen::VectorXd&)> ax,
                                 const Eigen::VectorXd& a_diagonal,
                                 const Eigen::MatrixXd& v_0,
                                 unsigned k_min,
                                 unsigned k_max,
                                 Eigen::VectorXd& lambda,
                                 Eigen::MatrixXd& X,
                                 unsigned iter_max,
                                 double eps)
        {
            io::Log::Section dld_section("davidson-liu diagonalization");
            // FIXME: this should be parametrized somehow
            unsigned l_min = 2 * k_max;
            unsigned l_max = 4 * k_max;

            const std::size_t n = v_0.rows();
            std::size_t l = v_0.cols();

            assert(k_max <= n);
            assert(k_max <= l);

            Eigen::MatrixXd V = v_0;

            Eigen::MatrixXd W = Eigen::MatrixXd::Zero(n, l);

            Eigen::MatrixXd M;
            Eigen::VectorXd theta;
            Eigen::MatrixXd S;

            unsigned l_old = 0;
            unsigned k_actual = 0;
            unsigned iter = 0;

            while (iter < iter_max) {

                io::Log::instance().write(
                    io::Logger::NORMAL, "iteration", iter);

                for (unsigned i = l_old; i < l; ++i)
                    W.col(i) = ax(V.col(i));

                M.conservativeResizeLike(Eigen::MatrixXd::Zero(l, l));

                for (unsigned i = l_old; i < l; ++i)
                    for (unsigned j = 0; j <= i; ++j) {
                        M(j, i) = V.col(j).dot(W.col(i));
                        M(i, j) = M(j, i);
                    }

                // FIXME: solve only k_max lowest eigenpair
                la::eig_sym(theta, S, M);

                Eigen::MatrixXd u = Eigen::MatrixXd::Zero(n, k_max);
                Eigen::MatrixXd uA = Eigen::MatrixXd::Zero(n, k_max);
                Eigen::MatrixXd r = Eigen::MatrixXd::Zero(n, k_max);

                for (unsigned k = 0; k < k_max; ++k) {
                    u.col(k) = V * S.col(k);
                    uA.col(k) = W * S.col(k);
                    r.col(k) = uA.col(k) - theta(k) * u.col(k);
                }

                Eigen::VectorXd r2 = Eigen::VectorXd::Zero(k_max);
                for (unsigned k = 0; k < k_max; ++k)
                    r2(k) = r.col(k).norm();

                io::Log::instance().write(io::Logger::NORMAL,
                                          "eigenvalues",
                                          Eigen::VectorXd(theta.head(k_max)));
                io::Log::instance().write(
                    io::Logger::NORMAL, "residuum_norms", r2);

                k_actual = 0;
                for (unsigned k = 0; k < k_max; ++k)
                    if (r.col(k).norm() < eps)
                        ++k_actual;
                    else
                        break;

                if ((k_actual >= k_min) /*|| (l == n)*/)
                    break;

                if (l >= l_max) {

                    M = Eigen::MatrixXd::Zero(l_min, l_min);

                    for (unsigned i = 0; i < l_min; ++i)
                        M(i, i) = theta(i);

                    Eigen::MatrixXd new_V = Eigen::MatrixXd::Zero(n, l_min);
                    Eigen::MatrixXd new_W = Eigen::MatrixXd::Zero(n, l_min);

                    for (unsigned i = 0; i < k_max; ++i) {
                        new_V.col(i) = u.col(i);
                        new_W.col(i) = uA.col(i);
                    }
                    for (unsigned i = k_max; i < l_min; ++i) {
                        new_V.col(i) = V * S.col(i);
                        new_W.col(i) = W * S.col(i);
                    }

                    std::swap(new_V, V);
                    std::swap(new_W, W);

                    l = l_min;
                }

                l_old = l;

                Eigen::MatrixXd delta = Eigen::MatrixXd::Zero(n, k_max);
                // FIXME: this should be parametrized somehow
                double cutof = std::numeric_limits<double>::epsilon();
                for (unsigned i = 0; i < n; ++i)
                    for (unsigned k = 0; k < k_max; ++k) {
                        double denominator = a_diagonal(i) - theta(k);
                        if (std::abs(denominator) > cutof)
                            delta(i, k) = -r(i, k) / denominator;
                        else
                            delta(i, k) = 0;
                    }

                for (unsigned k = 0; k < k_max; ++k) {
                    double delta_norm = delta.col(k).norm();
                    if (delta_norm > std::numeric_limits<double>::epsilon())
                        delta.col(k) /= delta_norm;
                    else
                        delta.col(k) = Eigen::VectorXd::Zero(n);
                }

                if (iter != iter_max - 1) {

                    bool sth_is_added = false;
                    for (unsigned k = 0; k < k_max; ++k) {

                        double delta_norm = delta.col(k).norm();
                        double delta_norm_old;

                        do {

                            delta_norm_old = delta_norm;
                            for (unsigned i = 0; i < l; ++i)
                                delta.col(k) -=
                                    V.col(i).dot(delta.col(k)) * V.col(i);

                            delta_norm = delta.col(k).norm();

                            // FIXME: this should be parametrized somehow
                        } while (delta_norm_old > 3 * delta_norm);

                        // FIXME: this should be parametrized somehow
                        if ((delta_norm > 1e-3) ||
                            ((!sth_is_added) &&
                             (delta_norm >
                              std::numeric_limits<double>::epsilon()))) {

                            sth_is_added = true;

                            V.conservativeResizeLike(Eigen::MatrixXd::Zero(n, l + 1));
                            W.conservativeResizeLike(Eigen::MatrixXd::Zero(n, l + 1));

                            V.col(l) = delta.col(k) / delta_norm;
                            l += 1;
                        }

                        if (!sth_is_added)
                            break;
                    }
                }
                ++iter;
            }

            lambda = theta.head(k_max);

            // coefficients for all roots
            X = Eigen::MatrixXd::Zero(n, k_max);
            for (unsigned k = 0; k < k_max; ++k)
                for (unsigned i = 0; i < l; ++i)
                    X.col(k) += S(i, k) * V.col(i);

            return k_actual < k_min ? k_actual : k_min;
        }

        unsigned
        davidson_liu_diagonalize(std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)> ax,
                                 const Eigen::VectorXd& a_diagonal,
                                 const Eigen::MatrixXd& v_0,
                                 unsigned k_min,
                                 unsigned k_max,
                                 Eigen::VectorXd& lambda,
                                 Eigen::MatrixXd& X,
                                 unsigned iter_max,
                                 double eps)
        {
            io::Log::Section dld_section("davidson-liu diagonalization");
            // FIXME: this should be parametrized somehow
            unsigned l_min = 2 * k_max;
            unsigned l_max = 4 * k_max;

            const std::size_t n = v_0.rows();
            std::size_t l = v_0.cols();

            assert(k_max <= n);
            assert(k_max <= l);

            Eigen::MatrixXd V = v_0;

            Eigen::MatrixXd W = Eigen::MatrixXd::Zero(n, l);

            Eigen::MatrixXd M;
            Eigen::VectorXd theta;
            Eigen::MatrixXd S;

            unsigned l_old = 0;
            unsigned k_actual = 0;
            unsigned iter = 0;

            while (iter < iter_max) {

                io::Log::instance().write(
                    io::Logger::NORMAL, "iteration", iter);

                W.middleCols(l_old, (l - 1) - l_old + 1) = ax(V.middleCols(l_old, (l - 1) - l_old + 1));

                M.conservativeResizeLike(Eigen::MatrixXd::Zero(l, l));

                for (unsigned i = l_old; i < l; ++i)
                    for (unsigned j = 0; j <= i; ++j) {
                        M(j, i) = V.col(j).dot(W.col(i));
                        M(i, j) = M(j, i);
                    }

                // FIXME: solve only k_max lowest eigenpair
                la::eig_sym(theta, S, M);

                Eigen::MatrixXd u = Eigen::MatrixXd::Zero(n, k_max);
                Eigen::MatrixXd uA = Eigen::MatrixXd::Zero(n, k_max);
                Eigen::MatrixXd r = Eigen::MatrixXd::Zero(n, k_max);

                for (unsigned k = 0; k < k_max; ++k) {
                    u.col(k) = V * S.col(k);
                    uA.col(k) = W * S.col(k);
                    r.col(k) = uA.col(k) - theta(k) * u.col(k);
                }

                Eigen::VectorXd r2 = Eigen::VectorXd::Zero(k_max);
                for (unsigned k = 0; k < k_max; ++k)
                    r2(k) = r.col(k).norm();

                io::Log::instance().write(io::Logger::NORMAL,
                                          "eigenvalues",
                                          Eigen::VectorXd(theta.head(k_max)));
                io::Log::instance().write(
                    io::Logger::NORMAL, "residuum_norms", r2);

                k_actual = 0;
                for (unsigned k = 0; k < k_max; ++k)
                    if (r.col(k).norm() < eps)
                        ++k_actual;
                    else
                        break;
                if ((k_actual >= k_min) /*|| (l == n)*/)
                    break;

                if (l >= l_max) {

                    M = Eigen::MatrixXd::Zero(l_min, l_min);

                    for (unsigned i = 0; i < l_min; ++i)
                        M(i, i) = theta(i);

                    Eigen::MatrixXd new_V = Eigen::MatrixXd::Zero(n, l_min);
                    Eigen::MatrixXd new_W = Eigen::MatrixXd::Zero(n, l_min);

                    for (unsigned i = 0; i < k_max; ++i) {
                        new_V.col(i) = u.col(i);
                        new_W.col(i) = uA.col(i);
                    }
                    for (unsigned i = k_max; i < l_min; ++i) {
                        new_V.col(i) = V * S.col(i);
                        new_W.col(i) = W * S.col(i);
                    }

                    std::swap(new_V, V);
                    std::swap(new_W, W);

                    l = l_min;
                }

                l_old = l;

                Eigen::MatrixXd delta = Eigen::MatrixXd::Zero(n, k_max);
                // FIXME: this should be parametrized somehow
                double cutof = std::numeric_limits<double>::epsilon();
                for (unsigned i = 0; i < n; ++i)
                    for (unsigned k = 0; k < k_max; ++k) {
                        double denominator = a_diagonal(i) - theta(k);
                        if (std::abs(denominator) > cutof)
                            delta(i, k) = -r(i, k) / denominator;
                        else
                            delta(i, k) = 0;
                    }

                for (unsigned k = 0; k < k_max; ++k) {
                    double delta_norm = delta.col(k).norm();
                    if (delta_norm > std::numeric_limits<double>::epsilon())
                        delta.col(k) /= delta_norm;
                    else
                        delta.col(k) = Eigen::VectorXd::Zero(n);
                }

                if (iter != iter_max - 1) {

                    bool sth_is_added = false;
                    for (unsigned k = 0; k < k_max; ++k) {

                        double delta_norm = delta.col(k).norm();
                        double delta_norm_old;

                        do {

                            delta_norm_old = delta_norm;
                            for (unsigned i = 0; i < l; ++i)
                                delta.col(k) -=
                                    V.col(i).dot(delta.col(k)) * V.col(i);

                            delta_norm = delta.col(k).norm();

                            // FIXME: this should be parametrized somehow
                        } while (delta_norm_old > 3 * delta_norm);

                        // FIXME: this should be parametrized somehow
                        if ((delta_norm > 1e-3) ||
                            ((!sth_is_added) &&
                             (delta_norm >
                              std::numeric_limits<double>::epsilon()))) {

                            sth_is_added = true;

                            V.conservativeResizeLike(Eigen::MatrixXd::Zero(n, l + 1));
                            W.conservativeResizeLike(Eigen::MatrixXd::Zero(n, l + 1));

                            V.col(l) = delta.col(k) / delta_norm;
                            l += 1;
                        }

                        if (!sth_is_added)
                            break;
                    }
                }
                ++iter;
            }

            lambda = theta.head(k_max);

            // coefficients for all roots
            X = Eigen::MatrixXd::Zero(n, k_max);
            for (unsigned k = 0; k < k_max; ++k)
                for (unsigned i = 0; i < l; ++i)
                    X.col(k) += S(i, k) * V.col(i);

            return k_actual < k_min ? k_actual : k_min;
        }
    }
}
