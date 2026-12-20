/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_GRID_HPP
#define NIEDOIDA_CORE_KIT_GRID_HPP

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
                    significant_shells(size),
                    atom(NO_ATOM)
                    {
                    }

                std::size_t size;
                Eigen::MatrixXd coords;
                Eigen::VectorXd weights;
                std::vector<std::vector<std::size_t> > significant_shells;
                std::vector<std::size_t> block_significant_shells;

                // the atom the points of the block are attached to, or
                // NO_ATOM
                std::size_t atom;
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
