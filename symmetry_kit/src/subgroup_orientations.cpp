/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "symmetry_kit/symmetry_group.hpp"

#include <Eigen/Eigenvalues>

#include <algorithm>
#include <cmath>
#include <functional>

namespace {
    using namespace niedoida::symmetry;

    /**
     * The axis of a rotation (eigenvector of eigenvalue 1) or of an improper
     * rotation (eigenvalue -1), from the symmetric part of the matrix.
     */
    Eigen::Vector3d operation_axis(const Eigen::Matrix3d& g)
    {
        const Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> es(0.5 * (g + g.transpose()));
        return g.determinant() > 0 ? es.eigenvectors().col(2) : es.eigenvectors().col(0);
    }

    /**
     * The axes of the elements of a group other than the identity and the
     * inversion, and the unit axes, so that the identity frame is among
     * those tried.
     */
    std::vector<Eigen::Vector3d> element_axes(const std::vector<Eigen::Matrix3d>& elements,
                                              double tol)
    {
        std::vector<Eigen::Vector3d> axes = {
            Eigen::Vector3d::UnitZ(), Eigen::Vector3d::UnitX(), Eigen::Vector3d::UnitY()};
        for (const Eigen::Matrix3d& g : elements) {
            if ((g - Eigen::Matrix3d::Identity()).cwiseAbs().maxCoeff() <= tol ||
                (g + Eigen::Matrix3d::Identity()).cwiseAbs().maxCoeff() <= tol)
                continue;
            const Eigen::Vector3d u = operation_axis(g);
            if (std::none_of(axes.begin(), axes.end(), [&](const Eigen::Vector3d& a) {
                    return u.cross(a).norm() <= tol;
                }))
                axes.push_back(u);
        }
        return axes;
    }

    /**
     * The proper rotations R, with z and x of the standard frame of sub
     * along the axes, or x along z cross an axis, such that R^T s R is in
     * the group for every element s of sub.
     */
    std::vector<Eigen::Matrix3d>
    orientations(const FiniteSymmetryGroup& sub,
                 const std::vector<Eigen::Vector3d>& axes,
                 const std::function<bool(const Eigen::Matrix3d&)>& in_group,
                 double tol)
    {
        std::vector<Eigen::Matrix3d> result;

        const auto try_frame = [&](const Eigen::Vector3d& z, const Eigen::Vector3d& x0) {
            // exactly orthonormal, for axes given within tol
            const Eigen::Vector3d x = (x0 - x0.dot(z) * z).normalized();
            for (double sz : {1.0, -1.0})
                for (double sx : {1.0, -1.0}) {
                    Eigen::Matrix3d R;
                    R.row(0) = sx * x;
                    R.row(2) = sz * z;
                    R.row(1) = R.row(2).cross(R.row(0));
                    if (std::any_of(result.begin(), result.end(), [&](const Eigen::Matrix3d& S) {
                            return (S - R).cwiseAbs().maxCoeff() <= tol;
                        }))
                        continue;
                    if (std::all_of(sub.elements().begin(),
                                    sub.elements().end(),
                                    [&](const Eigen::MatrixXd& s) {
                                        return in_group(R.transpose() * s * R);
                                    }))
                        result.push_back(R);
                }
        };

        for (const Eigen::Vector3d& z0 : axes) {
            const Eigen::Vector3d z = z0.normalized();
            for (const Eigen::Vector3d& a : axes)
                if (std::abs(a.normalized().dot(z)) <= tol) {
                    try_frame(z, a);
                    try_frame(z, z.cross(a));
                }
            // any perpendicular direction, if sub allows rotations about z
            const Eigen::Vector3d e =
                std::abs(z(0)) < 0.9 ? Eigen::Vector3d::UnitX() : Eigen::Vector3d::UnitY();
            try_frame(z, e);
        }

        return result;
    }
}

namespace niedoida {
    namespace symmetry {
        std::vector<Eigen::Matrix3d> subgroup_orientations(const FiniteSymmetryGroup& sub,
                                                           const SymmetryGroup& super)
        {
            const double tol = 1e-6;

            if (!super.is_finite())
                return orientations(
                    sub,
                    {Eigen::Vector3d::UnitZ(), Eigen::Vector3d::UnitX(), Eigen::Vector3d::UnitY()},
                    [&](const Eigen::Matrix3d& g) { return super.contains(g, tol); },
                    tol);

            const FiniteSymmetryGroup& fsuper = dynamic_cast<const FiniteSymmetryGroup&>(super);
            std::vector<Eigen::Matrix3d> elements(fsuper.elements().begin(),
                                                  fsuper.elements().end());
            return subgroup_orientations(sub, elements, tol);
        }

        std::vector<Eigen::Matrix3d>
        subgroup_orientations(const FiniteSymmetryGroup& sub,
                              const std::vector<Eigen::Matrix3d>& super_elements,
                              double tol)
        {
            // Lagrange's theorem
            if (super_elements.size() % sub.rank() != 0)
                return {};

            return orientations(
                sub,
                element_axes(super_elements, tol),
                [&](const Eigen::Matrix3d& g) {
                    return std::any_of(super_elements.begin(),
                                       super_elements.end(),
                                       [&](const Eigen::Matrix3d& e) {
                                           return (e - g).cwiseAbs().maxCoeff() <= tol;
                                       });
                },
                tol);
        }
    }
}
