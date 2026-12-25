/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/diagonalize_fock_matrix.hpp"

#include <algorithm>
#include <cassert>
#include <utility>
#include <numeric>
#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace scf {
        LinIndDiagonalizeFockMatrix::LinIndDiagonalizeFockMatrix(
            const Eigen::MatrixXd& B, const std::vector<std::size_t>& blocks) :
            _B(B)
        {
            if (blocks.size() > 1) {
                const std::size_t n =
                    std::accumulate(blocks.begin(), blocks.end(), std::size_t(0));
                if (n != std::size_t(B.cols()))
                    throw std::invalid_argument(
                        "LinIndDiagonalizeFockMatrix: the blocks do not add up "
                        "to the columns of the basis");
                _blocks = blocks;
            }
        }

        void LinIndDiagonalizeFockMatrix::
        operator()(const Eigen::MatrixXd& F, Eigen::MatrixXd& C, Eigen::VectorXd& epsilons) const
        {
            assert(F.cols() == F.rows());

            if (_blocks.empty()) {
                Eigen::MatrixXd beta;
                la::eig_sym(epsilons, beta, _B.transpose() * F * _B);
                C = _B * beta;
                _mo_blocks.assign(C.cols(), 0);
                return;
            }

            const std::size_t n = _B.cols();
            Eigen::VectorXd e(n);
            Eigen::MatrixXd D(_B.rows(), n);
            std::vector<std::size_t> block_of(n);
            std::size_t o = 0;
            for (std::size_t b = 0; b < _blocks.size(); ++b) {
                const std::size_t m = _blocks[b];
                if (m == 0)
                    continue;
                const auto B_b = _B.middleCols(o, m);
                Eigen::VectorXd e_b;
                Eigen::MatrixXd beta;
                la::eig_sym(e_b, beta, B_b.transpose() * F * B_b);
                e.segment(o, m) = e_b;
                D.middleCols(o, m) = B_b * beta;
                std::fill(block_of.begin() + o, block_of.begin() + o + m, b);
                o += m;
            }

            std::vector<std::size_t> order(n);
            std::iota(order.begin(), order.end(), std::size_t(0));
            std::stable_sort(order.begin(), order.end(),
                             [&e](std::size_t i, std::size_t j) { return e(i) < e(j); });

            epsilons.resize(n);
            C.resize(_B.rows(), n);
            _mo_blocks.resize(n);
            for (std::size_t k = 0; k < n; ++k) {
                epsilons(k) = e(order[k]);
                C.col(k) = D.col(order[k]);
                _mo_blocks[k] = block_of[order[k]];
            }
        }

        SphericalDiagonalizeFockMatrix::SphericalDiagonalizeFockMatrix(
            const Eigen::MatrixXd& S,
            const std::vector<unsigned>& functions,
            const std::vector<unsigned>& subshells) :
            _size(S.rows()), _subshells(subshells)
        {
            std::size_t i = 0;
            for (const unsigned l : functions) {
                if (_first.size() <= l)
                    _first.resize(l + 1);
                _first[l].push_back(i);
                i += 2 * l + 1;
            }

            assert(i == _size);

            for (unsigned l = 0; l < _first.size(); ++l) {
                Eigen::VectorXd lambda;
                Eigen::MatrixXd beta;
                la::eig_sym(lambda, beta, block(S, l));

                _S_12.push_back(beta *
                                lambda.cwiseSqrt().cwiseInverse().asDiagonal() *
                                beta.transpose());
            }
        }

        Eigen::MatrixXd
        SphericalDiagonalizeFockMatrix::block(const Eigen::MatrixXd& A,
                                              unsigned l) const
        {
            const std::vector<std::size_t>& first = _first[l];
            const std::size_t n = first.size();

            Eigen::MatrixXd result(n, n);
            for (std::size_t i = 0; i < n; ++i)
                for (std::size_t j = 0; j < n; ++j)
                    result(i, j) =
                        A.block(first[i], first[j], 2 * l + 1, 2 * l + 1)
                            .trace() /
                        (2 * l + 1);
            return result;
        }

        void SphericalDiagonalizeFockMatrix::operator()(
            const Eigen::MatrixXd& F,
            Eigen::MatrixXd& C,
            Eigen::VectorXd& epsilons) const
        {
            assert(F.cols() == F.rows());
            assert(std::size_t(F.rows()) == _size);

            // the radial parts and energies
            std::vector<Eigen::MatrixXd> R(_first.size());
            std::vector<Eigen::VectorXd> e(_first.size());
            for (unsigned l = 0; l < _first.size(); ++l) {
                Eigen::MatrixXd beta;
                la::eig_sym(e[l], beta, _S_12[l] * block(F, l) * _S_12[l]);
                R[l] = _S_12[l] * beta;
            }

            // the angular momentum of each subshell, and its number among
            // those of this angular momentum
            using Subshell = std::pair<unsigned, std::size_t>;
            std::vector<Subshell> order;
            std::vector<std::size_t> no_occupied(_first.size(), 0);
            for (const unsigned l : _subshells)
                // a basis set may lack functions of a subshell; the orbitals
                // next in energy take its place
                if (l < _first.size() && no_occupied[l] < _first[l].size())
                    order.emplace_back(l, no_occupied[l]++);
            const std::size_t no_ordered = order.size();
            for (unsigned l = 0; l < _first.size(); ++l)
                for (std::size_t i = no_occupied[l]; i < _first[l].size(); ++i)
                    order.emplace_back(l, i);
            std::stable_sort(order.begin() + no_ordered,
                             order.end(),
                             [&](const Subshell& a, const Subshell& b) {
                                 return e[a.first](a.second) <
                                        e[b.first](b.second);
                             });

            C = Eigen::MatrixXd::Zero(_size, _size);
            epsilons.resize(_size);
            _mo_blocks.assign(_size, 0);
            std::size_t k = 0;
            for (const auto& [l, i] : order)
                for (unsigned m = 0; m < 2 * l + 1; ++m, ++k) {
                    for (std::size_t s = 0; s < _first[l].size(); ++s)
                        C(_first[l][s] + m, k) = R[l](s, i);
                    epsilons(k) = e[l](i);
                }
        }
    }
}
