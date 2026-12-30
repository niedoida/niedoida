/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/blackbox.hpp"

#include "davidson_blocks.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/linear_algebra.hpp"

#include <cmath>
#include <limits>
#include <vector>

namespace la = niedoida::la;

namespace niedoida {
    namespace misc {
        namespace {
            using davidson::Index;
            using davidson::Matrices;

            // the subspace of a block of a symmetric matrix A
            class Subspace {
            public:
                Subspace(const Eigen::VectorXd& diagonal,
                         const Eigen::MatrixXd& start,
                         Index k_max) :
                    m_diagonal(diagonal),
                    m_min_size(2 * k_max),
                    m_max_size(4 * k_max),
                    m_basis(start),
                    m_W(start.rows(), 0),
                    m_M(0, 0)
                {
                }

                Index dimension() const { return m_basis.dimension(); }
                Index size() const { return m_basis.size(); }

                Eigen::MatrixXd new_vectors() const
                {
                    return m_basis.vectors().rightCols(size() - m_W.cols());
                }

                void set_products(const Matrices& W)
                {
                    const Index done = m_W.cols();
                    const Index l = size();
                    m_W.conservativeResize(dimension(), l);
                    m_W.rightCols(l - done) = W[0];

                    m_M.conservativeResize(l, l);
                    m_M.rightCols(l - done) =
                        m_basis.vectors().transpose() * W[0];
                    for (Index i = done; i < l; ++i)
                        for (Index j = 0; j < i; ++j)
                            m_M(i, j) = m_M(j, i);

                    la::eig_sym(m_theta, m_S, m_M);
                    m_residual_norms.assign(std::size_t(l), -1);
                }

                double value(Index k) const { return m_theta(k); }

                double residual_norm(Index k)
                {
                    double& r = m_residual_norms[std::size_t(k)];
                    if (r < 0)
                        r = residual(k).norm();
                    return r;
                }

                bool expand(const std::vector<Index>& roots)
                {
                    Eigen::MatrixXd delta(dimension(), Index(roots.size()));
                    for (std::size_t j = 0; j < roots.size(); ++j) {
                        const Eigen::VectorXd r = residual(roots[j]);
                        for (Index i = 0; i < r.size(); ++i) {
                            const double d = m_diagonal(i) - value(roots[j]);
                            delta(i, Index(j)) =
                                std::abs(d) > std::numeric_limits<double>::epsilon()
                                    ? -r(i) / d
                                    : 0;
                        }
                    }
                    return append(m_basis.new_directions(delta));
                }

                bool expand_by_unit_vector()
                {
                    return append(davidson::new_unit_vector(m_basis, m_diagonal));
                }

                // eigenvector k
                Eigen::VectorXd vector(Index k) const
                {
                    return m_basis.vectors() * m_S.col(k);
                }

            private:
                Eigen::VectorXd residual(Index k) const
                {
                    return m_W * m_S.col(k) - m_theta(k) * vector(k);
                }

                bool append(const Eigen::MatrixXd& directions)
                {
                    if (directions.cols() == 0)
                        return false;

                    // the lowest eigenvectors stand for a subspace that has
                    // grown too large; the directions are orthogonal to it
                    if (size() >= m_max_size && size() == m_W.cols()) {
                        const Eigen::MatrixXd C = m_S.leftCols(m_min_size);
                        m_basis.collapse(C);
                        m_W = m_W * C;
                        m_M = m_theta.head(m_min_size).asDiagonal();
                    }

                    m_basis.append(directions);
                    return true;
                }

                Eigen::VectorXd m_diagonal;
                Index m_min_size;
                Index m_max_size;
                davidson::Basis m_basis;
                // A V and V^T A V for the first vectors V of the basis, its
                // eigenvalues and eigenvectors, and the norms of the
                // residuals calculated so far (the others are -1)
                Eigen::MatrixXd m_W;
                Eigen::MatrixXd m_M;
                Eigen::VectorXd m_theta;
                Eigen::MatrixXd m_S;
                std::vector<double> m_residual_norms;
            };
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
                                 double eps,
                                 const std::vector<std::size_t>& blocks)
        {
            io::Log::Section dld_section("davidson-liu diagonalization");

            davidson::Iterations<Subspace> iterations(
                [&ax](const Eigen::MatrixXd& V) { return Matrices{ax(V)}; },
                a_diagonal,
                v_0,
                blocks,
                k_min,
                k_max);
            const unsigned no_converged = iterations.run(iter_max, eps);

            lambda.resize(k_max);
            X.resize(v_0.rows(), k_max);
            for (unsigned k = 0; k < k_max; ++k) {
                const davidson::Root& r = iterations.roots()[k];
                lambda(k) = r.value;
                X.col(k) =
                    iterations.embed(r, iterations.subspace(r).vector(r.k));
            }

            return no_converged;
        }
    }
}
