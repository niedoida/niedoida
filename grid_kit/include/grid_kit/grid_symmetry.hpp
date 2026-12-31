/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_GRID_SYMMETRY_HPP
#define NIEDOIDA_GRID_KIT_GRID_SYMMETRY_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/ao_group_action.hpp"
#include "core_kit/grid.hpp"
#include "core_kit/system.hpp"

namespace niedoida {
    namespace grid {
        /**
         * @brief The point operations that take a molecular grid into
         * itself, and its symmetry-unique points.
         *
         * The operations are those of a group of the molecule that only
         * permute the coordinate axes and reverse some of them. They take
         * the angular grids, which are all oriented along the axes, into
         * themselves, and the weights of the partitioning depend on
         * distances only, so they take the points of each atom to those of
         * its image, with the same weights. All elements of the subgroup H
         * of core::SymmetryData are of this kind, and of the point group G
         * those that are symmetries of a cube with its faces along the
         * axes: all of Td, Oh and D4h, 8 of the 24 of D6h. The grid must
         * have the same angular grids on the atoms they relate, which
         * GridFactory::symmetry() sees to.
         *
         * The integral over the grid of a function invariant under the
         * group is the sum over one point of each orbit, with its weight
         * times the size of the orbit. A matrix is the average over the
         * group (core::AOGroupAction::symmetrize), or over a larger one, of
         * what these points give, and so is the gradient of the integral
         * (average_gradient).
         */
        class GridSymmetry {
        public:
            struct Operation {
                // one entry of +-1 in each row and column
                Eigen::Matrix3d matrix;
                std::vector<std::size_t> atom_image;
            };

            /// The operations of group, a group of the system, of the kind
            /// above that the grid has. grid_has must hold for the
            /// elements of a subgroup.
            GridSymmetry(const core::System& system,
                         const core::AOGroupAction& group,
                         const std::function<bool(const Operation&)>& grid_has);

            std::size_t order() const { return m_operations.size(); }
            const std::vector<Operation>& operations() const { return m_operations; }

            /// the first of the atoms the operations take atom a to
            std::size_t unique_atom(std::size_t a) const { return m_unique_atom[a]; }

            /// the number of those atoms
            std::size_t no_images(std::size_t a) const
            {
                return order() / m_stabilizers[a].size();
            }

            /// The number of points of the angular grids of atom a that the
            /// operations which leave the atom in its place take the point
            /// to, itself included; 0 unless it is the one of them that
            /// stands for all.
            std::size_t multiplicity(std::size_t a, const Eigen::Vector3d& point) const;

            /// The points of a block of atom a with a multiplicity, their
            /// weights times it.
            std::shared_ptr<core::Grid::Block>
            unique_points(std::size_t a, const core::Grid::Block& block) const;

            /// The points the operations take a point of the angular grids of
            /// atom a to, each once and without the point itself:
            /// no_images(a) * multiplicity(a, point) - 1 of them if it
            /// stands for the others.
            std::vector<Eigen::Vector3d>
            other_images(std::size_t a, const Eigen::Vector3d& point) const;

            /// The average over the operations of a gradient, 3 x all the
            /// atoms: each takes the column of an atom to that of its image.
            Eigen::MatrixXd average_gradient(const Eigen::MatrixXd& gradient) const;

        private:
            std::vector<Operation> m_operations;
            std::vector<Eigen::Vector3d> m_atoms;
            std::vector<std::size_t> m_unique_atom;
            // for each atom, the matrices of the operations that leave it in
            // its place
            std::vector<std::vector<Eigen::Matrix3d>> m_stabilizers;
        };
    }
}

#endif
