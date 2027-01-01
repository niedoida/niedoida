/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_DAVIDSON_BLOCKS_HPP
#define NIEDOIDA_MISC_KIT_DAVIDSON_BLOCKS_HPP

/*
 * What the Davidson solvers (davidson_diagonalize.cpp, davidson_rpa.cpp)
 * have in common: the iterations over a matrix that may consist of blocks.
 */

#include <Eigen/Dense>

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

#include "io_kit/log.hpp"

namespace niedoida {
    namespace misc {
        namespace davidson {
            using Index = Eigen::Index;
            using Matrices = std::vector<Eigen::MatrixXd>;

            // a new direction is kept if this much of its norm is left after
            // orthogonalization against the subspace
            const double new_vector_threshold = 1e-3;

            // energies closer than this are taken for a degenerate level
            // when the roots of the blocks are put in order
            const double level_width = 1e-6;

            // a root of a block is taken to stay above another value if it is
            // above it by this many norms of its residual, see Iterations
            const double guard_margin = 4;

            // An orthonormal set of vectors that spans the subspace of one
            // block.
            class Basis {
            public:
                explicit Basis(const Eigen::MatrixXd& candidates) :
                    m_V(candidates.rows(), 0)
                {
                    append(new_directions(candidates));
                }

                // the length of the vectors, and their number
                Index dimension() const { return m_V.rows(); }
                Index size() const { return m_V.cols(); }

                const Eigen::MatrixXd& vectors() const { return m_V; }

                // The orthonormal directions of the candidates that are new
                // to the subspace: those with more than new_vector_threshold
                // of their norm left; if there are none, the one with the
                // most left.
                Eigen::MatrixXd new_directions(const Eigen::MatrixXd& candidates) const
                {
                    Eigen::MatrixXd accepted(dimension(), candidates.cols());
                    Index n = 0;
                    double best_left = 0;
                    Eigen::VectorXd best;

                    for (Index j = 0; j < candidates.cols(); ++j) {
                        Eigen::VectorXd v = candidates.col(j);
                        const double norm = v.norm();
                        if (norm == 0)
                            continue;
                        v /= norm;
                        orthogonalize(v, m_V, size());
                        const double left = orthogonalize(v, accepted, n);
                        if (left > new_vector_threshold)
                            accepted.col(n++) = v / left;
                        else if (left > best_left) {
                            best_left = left;
                            best = v / left;
                        }
                    }

                    if (n == 0 &&
                        best_left > 100 * std::numeric_limits<double>::epsilon()) {
                        // what is left can be mostly rounding errors
                        orthogonalize(best, m_V, size());
                        accepted.col(n++) = best.normalized();
                    }

                    return accepted.leftCols(n);
                }

                void append(const Eigen::MatrixXd& directions)
                {
                    const Index l = size();
                    m_V.conservativeResize(dimension(), l + directions.cols());
                    m_V.rightCols(directions.cols()) = directions;
                }

                // the span of the combinations C (orthonormal columns)
                void collapse(const Eigen::MatrixXd& C) { m_V = m_V * C; }

            private:
                // orthogonalizes v against the first l columns of V (twice,
                // for stability) and returns the norm that is left
                static double orthogonalize(Eigen::VectorXd& v,
                                            const Eigen::MatrixXd& V,
                                            Index l)
                {
                    for (int pass = 0; pass < 2; ++pass)
                        for (Index i = 0; i < l; ++i)
                            v -= V.col(i).dot(v) * V.col(i);

                    return v.norm();
                }

                Eigen::MatrixXd m_V;
            };

            // the rows of each of the blocks, given the block of each row;
            // one block of all the rows if blocks is empty
            inline std::vector<std::vector<Index>>
            rows_of_blocks(const std::vector<std::size_t>& blocks, Index n)
            {
                std::vector<std::vector<Index>> rows;
                if (blocks.empty()) {
                    rows.emplace_back(n);
                    std::iota(rows[0].begin(), rows[0].end(), Index(0));
                    return rows;
                }

                if (Index(blocks.size()) != n)
                    throw std::logic_error("davidson: a block for each row is needed");

                std::map<std::size_t, std::vector<Index>> m;
                for (Index i = 0; i < n; ++i)
                    m[blocks[std::size_t(i)]].push_back(i);
                for (auto& [block, r] : m)
                    rows.push_back(std::move(r));
                return rows;
            }

            // one of the roots of a block
            struct Root {
                double value;
                std::size_t block;
                Index k;
            };

            /*
             * The Davidson iterations for the k_max lowest roots of a matrix
             * without elements between the rows of different blocks, until
             * the k_min lowest converge.
             *
             * Each block has its own subspace, but the products of the new
             * vectors of all the blocks are computed together. The roots of
             * the blocks are merged by their values.
             *
             * A block none of whose vectors has come down to the k_min
             * lowest values yet may still have a root there. So, with more
             * than one block, the next root of every block is followed too,
             * until it converges or its value is above the k_min-th lowest one
             * by guard_margin times the norm of its residual. A matrix has an
             * eigenvalue within one norm of the residual, but not always its
             * lowest one if strong couplings outside the subspace push that
             * down: with the margin 1 such roots were missed in about 1 % of
             * 600 random matrices, with 2 to 6 in none; 4 takes 4 to 15 %
             * more products than 1, and at most half an iteration more.
             *
             * Subspace is a subspace of one block:
             *
             *   Subspace(diagonal, start, k_max)
             *   Index dimension() const        rows of the block
             *   Index size() const             vectors, and roots
             *   MatrixXd new_vectors() const   those without products yet
             *   void set_products(Matrices)    of new_vectors()
             *   double value(k) const          root k of the subspace
             *   double residual_norm(k)
             *   bool expand(roots)             by the corrections of roots;
             *                                  false if nothing is new
             *   bool expand_by_unit_vector()
             */
            template <class Subspace>
            class Iterations {
            public:
                // products of the matrix (or matrices) with the columns of V
                using Products = std::function<Matrices(const Eigen::MatrixXd& V)>;

                Iterations(const Products& products,
                           const Eigen::VectorXd& diagonal,
                           const Eigen::MatrixXd& v_0,
                           const std::vector<std::size_t>& blocks,
                           unsigned k_min,
                           unsigned k_max) :
                    m_products(products),
                    m_k_min(k_min),
                    m_k_max(k_max),
                    m_n(v_0.rows()),
                    m_rows(rows_of_blocks(blocks, v_0.rows()))
                {
                    assert(diagonal.size() == m_n);
                    assert(k_min <= k_max);
                    assert(Index(k_max) <= m_n);

                    Index size = 0;
                    for (const std::vector<Index>& r : m_rows) {
                        // the parts of the starting vectors in the block that
                        // are more than rounding errors
                        Eigen::MatrixXd start = v_0(r, Eigen::all);
                        for (Index j = 0; j < start.cols(); ++j)
                            if (start.col(j).norm() <
                                new_vector_threshold * v_0.col(j).norm())
                                start.col(j).setZero();

                        m_subspaces.emplace_back(
                            Eigen::VectorXd(diagonal(r)), start, Index(k_max));
                        // every block takes part
                        if (m_subspaces.back().size() == 0)
                            m_subspaces.back().expand_by_unit_vector();
                        size += m_subspaces.back().size();
                    }

                    if (size < Index(k_max))
                        throw std::logic_error("davidson: fewer independent "
                                               "starting vectors than roots");
                }

                // returns the number of the lowest roots that converged, at
                // most k_min
                unsigned run(unsigned iter_max, double eps)
                {
                    for (unsigned iter = 0; iter < iter_max; ++iter) {
                        io::Log::instance().write(
                            io::Logger::NORMAL, "iteration", iter);

                        multiply();
                        merge();

                        Index size = 0;
                        for (const Subspace& s : m_subspaces)
                            size += s.size();
                        io::Log::instance().write(io::Logger::VERBOSE,
                                                  "subspace size",
                                                  std::size_t(size));

                        Eigen::VectorXd values(m_k_max), residual_norms(m_k_max);
                        for (unsigned k = 0; k < m_k_max; ++k) {
                            values(k) = m_roots[k].value;
                            residual_norms(k) = residual_norm(m_roots[k]);
                        }
                        io::Log::instance().write(
                            io::Logger::NORMAL, "eigenvalues", values);
                        io::Log::instance().write(
                            io::Logger::NORMAL, "residuum_norms", residual_norms);

                        const std::vector<Root> uncertain = uncertain_roots(eps);
                        m_no_converged = converged(uncertain, eps);

                        if (m_no_converged >= m_k_min || iter + 1 == iter_max)
                            break;

                        if (!expand(uncertain, eps)) {
                            io::Log::instance().write(
                                io::Logger::NORMAL,
                                "warning",
                                std::string("no new directions, stopping"));
                            break;
                        }
                    }

                    order_levels(eps);

                    return std::min(m_no_converged, m_k_min);
                }

                // the k_max lowest roots, in order
                const std::vector<Root>& roots() const { return m_roots; }

                const Subspace& subspace(const Root& r) const
                {
                    return m_subspaces[r.block];
                }

                // a vector of the block of the root as one of all the rows
                Eigen::VectorXd embed(const Root& r, const Eigen::VectorXd& v) const
                {
                    Eigen::VectorXd w = Eigen::VectorXd::Zero(m_n);
                    w(m_rows[r.block]) = v;
                    return w;
                }

            private:
                double residual_norm(const Root& r)
                {
                    return m_subspaces[r.block].residual_norm(r.k);
                }

                void multiply()
                {
                    std::vector<Eigen::MatrixXd> v;
                    Index no_vectors = 0;
                    for (const Subspace& s : m_subspaces) {
                        v.push_back(s.new_vectors());
                        no_vectors += v.back().cols();
                    }

                    Eigen::MatrixXd V = Eigen::MatrixXd::Zero(m_n, no_vectors);
                    for (std::size_t b = 0, first = 0; b < v.size(); ++b) {
                        V(m_rows[b], Eigen::seqN(Index(first), v[b].cols())) = v[b];
                        first += std::size_t(v[b].cols());
                    }

                    const Matrices W = m_products(V);

                    for (std::size_t b = 0, first = 0; b < v.size(); ++b) {
                        if (v[b].cols() == 0)
                            continue;
                        Matrices w;
                        for (const Eigen::MatrixXd& m : W)
                            w.push_back(
                                m(m_rows[b], Eigen::seqN(Index(first), v[b].cols())));
                        m_subspaces[b].set_products(w);
                        first += std::size_t(v[b].cols());
                    }
                }

                // the lowest k_max roots of all the subspaces
                void merge()
                {
                    m_roots.clear();
                    for (std::size_t b = 0; b < m_subspaces.size(); ++b)
                        for (Index k = 0;
                             k < std::min<Index>(m_subspaces[b].size(), m_k_max);
                             ++k)
                            m_roots.push_back({m_subspaces[b].value(k), b, k});
                    std::stable_sort(m_roots.begin(),
                                     m_roots.end(),
                                     [](const Root& a, const Root& b) {
                                         return a.value < b.value;
                                     });
                    m_roots.resize(m_k_max);
                }

                // The next root of each block after those among the k_min
                // lowest, where it can still turn out to be one of them; with
                // k equal to the size of the subspace if it has no next root
                // yet.
                std::vector<Root> uncertain_roots(double eps)
                {
                    std::vector<Root> uncertain;
                    if (m_subspaces.size() == 1)
                        return uncertain;

                    std::vector<Index> next(m_subspaces.size(), 0);
                    for (unsigned k = 0; k < m_k_min; ++k)
                        next[m_roots[k].block] += 1;
                    const double last = m_roots[m_k_min - 1].value;

                    for (std::size_t b = 0; b < m_subspaces.size(); ++b) {
                        Subspace& s = m_subspaces[b];
                        if (next[b] == s.dimension())
                            continue;
                        if (next[b] == s.size()) {
                            // no more is known than for the root before it
                            uncertain.push_back(
                                {s.value(next[b] - 1), b, next[b]});
                            continue;
                        }
                        const double r = s.residual_norm(next[b]);
                        if (r >= eps && s.value(next[b]) - guard_margin * r <= last)
                            uncertain.push_back({s.value(next[b]), b, next[b]});
                    }

                    return uncertain;
                }

                // the number of the lowest roots that have converged and are
                // below what the uncertain ones can become
                unsigned converged(const std::vector<Root>& uncertain, double eps)
                {
                    // not infinity: with -ffast-math the compiler may assume
                    // that there is none, and with Clang no value was below it
                    double limit = std::numeric_limits<double>::max();
                    for (const Root& r : uncertain) {
                        const bool known = r.k < m_subspaces[r.block].size();
                        limit = std::min(
                            limit,
                            known ? r.value - guard_margin * residual_norm(r)
                                  : r.value);
                    }

                    unsigned n = 0;
                    while (n < m_k_max && residual_norm(m_roots[n]) < eps &&
                           m_roots[n].value < limit)
                        ++n;
                    return n;
                }

                bool expand(const std::vector<Root>& uncertain, double eps)
                {
                    // only the uncertain roots once the k_min lowest have
                    // converged
                    const bool done = std::all_of(
                        m_roots.begin(), m_roots.begin() + m_k_min,
                        [&](const Root& r) { return residual_norm(r) < eps; });

                    std::vector<std::vector<Index>> correct(m_subspaces.size());
                    if (!done)
                        for (const Root& r : m_roots)
                            if (residual_norm(r) >= eps)
                                correct[r.block].push_back(r.k);

                    std::vector<bool> unit(m_subspaces.size(), false);
                    for (const Root& r : uncertain) {
                        std::vector<Index>& c = correct[r.block];
                        if (r.k == m_subspaces[r.block].size())
                            unit[r.block] = c.empty();
                        else if (std::find(c.begin(), c.end(), r.k) == c.end())
                            c.push_back(r.k);
                    }

                    bool expanded = false;
                    for (std::size_t b = 0; b < m_subspaces.size(); ++b) {
                        if (!correct[b].empty() && m_subspaces[b].expand(correct[b]))
                            expanded = true;
                        if (unit[b] && m_subspaces[b].expand_by_unit_vector())
                            expanded = true;
                    }
                    return expanded;
                }

                // The order of the components of a degenerate level is that
                // of rounding errors. Those that are in different blocks are
                // put in the order of the blocks, the same in every run.
                void order_levels(double eps)
                {
                    for (std::size_t first = 0; first < m_roots.size();) {
                        std::size_t last = first + 1;
                        while (last < m_roots.size() &&
                               m_roots[last].value - m_roots[last - 1].value <
                                   level_width)
                            ++last;
                        const auto begin = m_roots.begin() + std::ptrdiff_t(first);
                        const auto end = m_roots.begin() + std::ptrdiff_t(last);
                        if (std::all_of(begin, end, [&](const Root& r) {
                                return residual_norm(r) < eps;
                            }))
                            std::stable_sort(begin,
                                             end,
                                             [](const Root& a, const Root& b) {
                                                 return a.block < b.block;
                                             });
                        first = last;
                    }
                }

                const Products m_products;
                const unsigned m_k_min;
                const unsigned m_k_max;
                const Index m_n;
                const std::vector<std::vector<Index>> m_rows;
                std::vector<Subspace> m_subspaces;
                std::vector<Root> m_roots;
                unsigned m_no_converged = 0;
            };

            // the unit vector of the lowest element of the diagonal that is
            // mostly outside the subspace, or the one that is most so; no
            // vector if the subspace is the whole space
            inline Eigen::MatrixXd new_unit_vector(const Basis& basis,
                                                   const Eigen::VectorXd& diagonal)
            {
                const Index n = diagonal.size();
                if (basis.size() == n)
                    return Eigen::MatrixXd(n, 0);

                // the squares of the parts inside
                const Eigen::VectorXd inside =
                    basis.vectors().rowwise().squaredNorm();
                Index best;
                if (inside.minCoeff(&best) < 0.5)
                    for (Index i = 0; i < n; ++i)
                        if (inside(i) < 0.5 && diagonal(i) < diagonal(best))
                            best = i;

                return basis.new_directions(Eigen::VectorXd::Unit(n, best));
            }
        }
    }
}

#endif
