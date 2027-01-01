/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/grid_symmetry.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace niedoida {
    namespace grid {
        GridSymmetry::GridSymmetry(
            const core::System& system,
            const core::AOGroupAction& group,
            const std::function<bool(const Operation&)>& grid_has)
        {
            const std::vector<Eigen::MatrixXd>& elements =
                system.symmetry_info->finite_symmetry_group().elements();
            const std::size_t no_atoms = system.atoms.size();

            for (std::size_t g = 0; g < group.order(); ++g) {
                const Eigen::Matrix3d m = elements[group.element(g)];
                Operation o;
                o.matrix = m.array().round();
                // an orthogonal matrix of integers is a signed permutation
                if ((o.matrix - m).cwiseAbs().maxCoeff() > 1e-8)
                    continue;
                for (std::size_t a = 0; a < no_atoms; ++a)
                    o.atom_image.push_back(group.atom_image(g, a));
                if (grid_has(o))
                    m_operations.push_back(std::move(o));
            }
            if (m_operations.empty())
                throw std::logic_error("GridSymmetry: a group without the identity");

            for (std::size_t a = 0; a < no_atoms; ++a) {
                m_atoms.push_back(system.atoms[a]->coords);
                std::size_t first = a;
                std::vector<Eigen::Matrix3d> stabilizer;
                for (const Operation& o : m_operations) {
                    first = std::min(first, o.atom_image[a]);
                    if (o.atom_image[a] == a)
                        stabilizer.push_back(o.matrix);
                }
                m_unique_atom.push_back(first);
                m_stabilizers.push_back(std::move(stabilizer));
            }
        }

        std::size_t GridSymmetry::multiplicity(std::size_t a,
                                               const Eigen::Vector3d& point) const
        {
            const std::vector<Eigen::Matrix3d>& stabilizer = m_stabilizers[a];
            if (stabilizer.size() == 1)
                return 1;

            // The coordinates of a point and of its image are equal or
            // differ by far more than this: the points of the angular grids
            // lie on a symmetry plane or well off it.
            const Eigen::Vector3d u = point - m_atoms[a];
            const double tolerance = 1e-7 * u.norm();

            // the first of the points in the order of their coordinates
            // stands for all
            std::size_t no_fixed = 0;
            for (const Eigen::Matrix3d& m : stabilizer) {
                const Eigen::Vector3d d = m * u - u;
                int i = 0;
                while (i < 3 && std::abs(d(i)) <= tolerance)
                    ++i;
                if (i == 3)
                    no_fixed += 1;
                else if (d(i) < 0)
                    return 0;
            }
            return stabilizer.size() / no_fixed;
        }

        std::shared_ptr<core::Grid::Block>
        GridSymmetry::unique_points(std::size_t a,
                                    const core::Grid::Block& block) const
        {
            std::vector<std::size_t> points;
            std::vector<std::size_t> multiplicities;
            for (std::size_t p = 0; p < block.size; ++p)
                if (const std::size_t m = multiplicity(a, block.coords.col(p))) {
                    points.push_back(p);
                    multiplicities.push_back(m);
                }

            const std::shared_ptr<core::Grid::Block> unique =
                block.subset(points);
            for (std::size_t k = 0; k < points.size(); ++k)
                unique->weights(k) *= double(multiplicities[k]);
            return unique;
        }

        std::vector<Eigen::Vector3d>
        GridSymmetry::other_images(std::size_t a,
                                   const Eigen::Vector3d& point) const
        {
            // the tolerance is that of multiplicity()
            const Eigen::Vector3d u = point - m_atoms[a];
            const double tolerance = 1e-7 * u.norm();

            struct Image {
                std::size_t atom;
                Eigen::Vector3d u;
            };
            std::vector<Image> images = {{a, u}};
            std::vector<Eigen::Vector3d> others;
            for (const Operation& o : m_operations) {
                const Image image{o.atom_image[a], o.matrix * u};
                if (std::any_of(images.begin(), images.end(), [&](const Image& i) {
                        return i.atom == image.atom &&
                               (i.u - image.u).cwiseAbs().maxCoeff() <= tolerance;
                    }))
                    continue;
                images.push_back(image);
                others.push_back(m_atoms[image.atom] + image.u);
            }
            return others;
        }

        Eigen::MatrixXd
        GridSymmetry::average_gradient(const Eigen::MatrixXd& gradient) const
        {
            if (gradient.rows() != 3 ||
                std::size_t(gradient.cols()) != m_atoms.size())
                throw std::invalid_argument(
                    "GridSymmetry: not a gradient on all the atoms");

            Eigen::MatrixXd sum = Eigen::MatrixXd::Zero(3, gradient.cols());
            for (const Operation& o : m_operations)
                for (std::size_t a = 0; a < m_atoms.size(); ++a)
                    sum.col(o.atom_image[a]) += o.matrix * gradient.col(a);
            return sum / double(order());
        }
    }
}
