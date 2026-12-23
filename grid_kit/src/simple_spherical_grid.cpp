/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/simple_spherical_grid.hpp"

namespace {

    using namespace niedoida;

    inline Eigen::VectorXd atom_coords(const core::Atom& atom)
    {
        Eigen::VectorXd coords = atom.coords;
        return coords;
    }

    inline Eigen::VectorXd shell_coords(const core::Shell& s)
    {
        return atom_coords(s.atomic_basis_set().atom());
    }
}

namespace niedoida {
    namespace grid {
        SimpleSphericalGrid::SimpleSphericalGrid(
            std::shared_ptr<const core::System> system,
            std::function<double(const core::Shell&, double)> shell_range) :
            _shell_range(shell_range)
        {
            for (const core::AtomicBasisSet* abs :
                 system->basis_set.atomic_basis_sets())
                for (auto shell : abs->valence_shells())
                    _shells.push_back(shell);

            for (const core::Atom* atom : system->atoms)
                _atom_coords.push_back(atom_coords(*atom));

            for (const core::Shell* shell : _shells)
                _shell_coords.push_back(shell_coords(*shell));
        }

        bool SimpleSphericalGrid::in_range(std::size_t a,
                                           double r,
                                           double threshold) const
        {
            return !sphere_shells(a, r, threshold).shells.empty();
        }

        const SimpleSphericalGrid::SphereShells&
        SimpleSphericalGrid::sphere_shells(std::size_t a,
                                           double r,
                                           double threshold) const
        {
            SphereShells& ss = _sphere_shells.local();

            if (ss.a == a && ss.r == r && ss.threshold == threshold)
                return ss;

            const std::size_t no_shells = _shells.size();

            ss.ranges.resize(no_shells);
            for (std::size_t s = 0; s < no_shells; ++s)
                ss.ranges[s] = _shell_range(*_shells[s], threshold);

            // the shells whose range around their centre, at the distance
            // d from the atom, reaches the sphere
            ss.shells.clear();
            for (std::size_t s = 0; s < no_shells; ++s) {
                const double d = (_atom_coords[a] - _shell_coords[s]).norm();
                const double sr = ss.ranges[s];

                if ((d < r && r < d + sr) || (d >= r && r >= d - sr))
                    ss.shells.push_back(s);
            }

            ss.a = a;
            ss.r = r;
            ss.threshold = threshold;

            return ss;
        }
    }
}
