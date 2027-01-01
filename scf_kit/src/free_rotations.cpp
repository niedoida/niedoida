/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/free_rotations.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core_kit/ao_symmetry.hpp"
#include "io_kit/log.hpp"

namespace {
    using namespace niedoida;

    // The largest distance of an atom from the axis of a linear molecule, in
    // bohr. The energy depends on the angle of the density by about the
    // square of it, 1e-8 hartree or less.
    const double max_distance = 1e-4;

    // The least square of the norm of the derivative of the density matrix
    // with respect to the angle, in an orthonormal basis: 2 for an electron
    // in one of two pi orbitals, and 0 for a density that is symmetric about
    // the axis, which has no angle.
    const double min_derivative = 1e-2;

    // the axes of the rotations that leave the system as it is
    std::vector<Eigen::Vector3d> free_axes(const core::System& system)
    {
        if (system.atoms.empty())
            return {};

        const Eigen::Vector3d origin = system.atoms.front()->coords;
        std::vector<Eigen::Vector3d> points;
        for (const core::Atom* atom : system.atoms)
            points.push_back(atom->coords - origin);
        for (const core::Charge* charge : system.ext_chrgs)
            points.push_back(charge->coords - origin);

        const auto longer = [](const Eigen::Vector3d& a,
                               const Eigen::Vector3d& b) {
            return a.norm() < b.norm();
        };
        const Eigen::Vector3d farthest =
            *std::max_element(points.begin(), points.end(), longer);
        const Eigen::VectorXd& field = system.uniform_electric_field;
        const bool is_field = field.size() == 3 && field.norm() != 0;

        if (farthest.norm() == 0 && !is_field)
            return {Eigen::Vector3d::UnitX(),
                    Eigen::Vector3d::UnitY(),
                    Eigen::Vector3d::UnitZ()};

        const Eigen::Vector3d axis = farthest.norm() != 0
                                         ? farthest.normalized()
                                         : Eigen::Vector3d(field.normalized());
        for (const Eigen::Vector3d& point : points)
            if (point.cross(axis).norm() > max_distance)
                return {};
        if (is_field &&
            Eigen::Vector3d(field).cross(axis).norm() > 1e-10 * field.norm())
            return {};
        return {axis};
    }

    // The derivative of the matrix of a rotation on the AOs (ao_rotation)
    // with respect to the angle, at 0. The matrix is a trigonometric
    // polynomial of the angle, of the degree of the largest angular momentum
    // l, so its values at 2 l + 1 angles give the derivative exactly.
    Eigen::MatrixXd generator(const core::System& system,
                              const Eigen::Vector3d& axis)
    {
        unsigned l = 0;
        for (const core::AtomicBasisSet* abs :
             system.basis_set.atomic_basis_sets())
            for (const auto& shell : abs->valence_shells())
                l = std::max(l, shell->l_max());

        const std::size_t n = system.basis_set.real_size();
        Eigen::MatrixXd G = Eigen::MatrixXd::Zero(n, n);
        for (unsigned k = 1; k <= 2 * l; ++k) {
            const double angle = 2 * std::numbers::pi * k / (2 * l + 1);
            const Eigen::Matrix3d op =
                Eigen::AngleAxisd(angle, axis).toRotationMatrix();
            G += (k % 2 ? 0.5 : -0.5) / std::sin(angle / 2) *
                 core::ao_rotation(system, op);
        }
        return G;
    }
}

namespace niedoida {
    namespace scf {
        FreeRotations::FreeRotations(const core::System& system)
        {
            // the density of a fragment is spherical
            if (system.scf_symmetry || system.atomic_fragment)
                return;

            for (const Eigen::Vector3d& axis : free_axes(system))
                m_G.push_back(generator(system, axis));
            if (!m_G.empty())
                m_S = *system.basis_set.overlap_matrix;
        }

        void FreeRotations::remove_torque(
            const std::vector<Electrons>& electrons) const
        {
            const std::size_t n = size();
            if (n == 0)
                return;

            // the derivatives T = G P + P G^T of the densities with respect
            // to the angles as S T S, their scalar products, and the torques
            std::vector<std::vector<Eigen::MatrixXd>> STS(n);
            Eigen::VectorXd torque = Eigen::VectorXd::Zero(n);
            Eigen::MatrixXd N = Eigen::MatrixXd::Zero(n, n);
            for (const Electrons& e : electrons)
                for (std::size_t i = 0; i < n; ++i) {
                    const Eigen::MatrixXd GP = m_G[i] * e.P;
                    const Eigen::MatrixXd T = GP + GP.transpose();
                    STS[i].push_back(m_S * T * m_S);
                    torque(i) += e.F.cwiseProduct(T).sum();
                    for (std::size_t j = 0; j <= i; ++j)
                        N(i, j) += STS[j].back().cwiseProduct(T).sum();
                }

            // only the lower triangle of N is used
            const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> eig(N);
            Eigen::VectorXd c = Eigen::VectorXd::Zero(n);
            for (std::size_t i = 0; i < n; ++i)
                if (eig.eigenvalues()(i) > min_derivative) {
                    const Eigen::VectorXd v = eig.eigenvectors().col(i);
                    c += v.dot(torque) / eig.eigenvalues()(i) * v;
                }
            if (c.isZero(0))
                return;

            io::Log::instance().write(io::Logger::VERBOSE,
                                      "torque on the density",
                                      torque.norm(),
                                      "%.1e");
            for (std::size_t s = 0; s < electrons.size(); ++s)
                for (std::size_t i = 0; i < n; ++i)
                    electrons[s].F -= c(i) * STS[i][s];
        }
    }
}
