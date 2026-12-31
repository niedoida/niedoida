/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_GRID_HPP
#define NIEDOIDA_CORE_KIT_GRID_HPP

#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

#include <Eigen/Dense>

namespace niedoida {

    namespace core {

        class Grid {
        public:
            virtual ~Grid() {}

            // value of Block::atom for a block whose points belong to no atom
            static constexpr std::size_t NO_ATOM =
                std::numeric_limits<std::size_t>::max();

            struct Block {
                Block(std::size_t size):
                    size(size),
                    coords(Eigen::MatrixXd::Zero(3, size)),
                    weights(Eigen::VectorXd::Zero(size)),
                    atom(NO_ATOM),
                    no_atom_points(size)
                    {
                    }

                // the points per word of shell_points
                static constexpr std::size_t points_per_word = 64;

                // the words of shell_points per shell
                std::size_t no_words() const
                {
                    return (size + points_per_word - 1) / points_per_word;
                }

                // whether point p is in the range of shell shells[i]
                bool in_range(std::size_t i, std::size_t p) const
                {
                    const std::uint64_t w =
                        shell_points[i * no_words() + p / points_per_word];
                    return (w >> (p % points_per_word)) & 1;
                }

                void set_in_range(std::size_t i, std::size_t p)
                {
                    shell_points[i * no_words() + p / points_per_word] |=
                        std::uint64_t(1) << (p % points_per_word);
                }

                // Sets shells to s, with no points in range.
                void set_shells(std::vector<std::size_t> s)
                {
                    shells = std::move(s);
                    shell_points.assign(shells.size() * no_words(), 0);
                }

                // Drops the shells with no point in range.
                void drop_empty_shells()
                {
                    const std::size_t nw = no_words();
                    std::size_t k = 0;
                    for (std::size_t i = 0; i < shells.size(); ++i) {
                        const std::uint64_t* w = &shell_points[i * nw];
                        if (std::all_of(w, w + nw,
                                        [](std::uint64_t x) { return x == 0; }))
                            continue;
                        if (k != i) {
                            shells[k] = shells[i];
                            std::copy(w, w + nw, &shell_points[k * nw]);
                        }
                        k += 1;
                    }
                    shells.resize(k);
                    shell_points.resize(k * nw);
                }

                // The block of some of the points, and the shells with one of
                // them in range.
                std::shared_ptr<Block>
                subset(const std::vector<std::size_t>& points) const
                {
                    const std::shared_ptr<Block> b =
                        std::make_shared<Block>(points.size());
                    b->atom = atom;
                    for (std::size_t k = 0; k < points.size(); ++k) {
                        b->coords.col(k) = coords.col(points[k]);
                        b->weights(k) = weights(points[k]);
                    }
                    b->set_shells(shells);
                    for (std::size_t i = 0; i < shells.size(); ++i)
                        for (std::size_t k = 0; k < points.size(); ++k)
                            if (in_range(i, points[k]))
                                b->set_in_range(i, k);
                    b->drop_empty_shells();
                    return b;
                }

                std::size_t size;
                Eigen::MatrixXd coords;
                Eigen::VectorXd weights;

                // The shells whose range includes a point of the block, in
                // increasing order, and the points in the range of each:
                // bit p % points_per_word of
                // shell_points[i * no_words() + p / points_per_word] is set
                // when point p is in the range of shell shells[i].  The
                // bits past the last point are 0.
                std::vector<std::size_t> shells;
                std::vector<std::uint64_t> shell_points;

                // the atom the points of the block are attached to, or
                // NO_ATOM
                std::size_t atom;

                // the number of points attached to that atom in all the
                // blocks of the grid; without an atom, that of the block
                std::size_t no_atom_points;
            };

            virtual std::size_t no_blocks() const = 0;
            virtual std::shared_ptr<const Block> get_block(std::size_t block) const = 0;

            // Whether the points of every block are attached to an atom
            // (Block::atom), i.e. move rigidly with it when the geometry
            // changes, and add_weight_gradient() can differentiate their
            // weights.
            virtual bool has_weight_gradient() const { return false; }

            // Adds sum_p f[p] dw_p/dR_b to g.col(b) for every atom b, where
            // w_p are the weights of the points of the block and R_b the
            // coordinates of atom b; the points move together with
            // block.atom.  g is 3 x the number of atoms.
            virtual void add_weight_gradient(
                const Block& /* block */,
                const double* /* f */,
                Eigen::Ref<Eigen::MatrixXd> /* g */) const
            {
                throw std::logic_error(
                    "the weights of this grid cannot be differentiated");
            }
        };

    }
}

#endif
