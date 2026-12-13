/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/grid_utils.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {

    using namespace niedoida;

    Eigen::VectorXd T(const core::System& s)
    {
        Eigen::VectorXd t = Eigen::VectorXd::Zero(3);
        double zz = 0;
        const std::size_t no_atoms = s.atoms.size();

        for (std::size_t a = 0; a < no_atoms; ++a) {
            const core::Atom& atom = *s.atoms[a];
            const double z = atom.isotope->element->atomic_number;
            t += z * atom.coords;
            zz += z;
        }

        return t / zz;
    }

    Eigen::MatrixXd M(const core::System& s)
    {
        const Eigen::VectorXd t = T(s);

        Eigen::MatrixXd m = Eigen::MatrixXd::Zero(3, 3);

        const std::size_t no_atoms = s.atoms.size();

        for (std::size_t a = 0; a < no_atoms; ++a) {
            const core::Atom& atom = *s.atoms[a];
            const double z = atom.isotope->element->atomic_number;

            const Eigen::VectorXd p = atom.coords - t;

            m += z *
                 (p.dot(p) * Eigen::MatrixXd::Identity(3, 3) - p * p.transpose());
        }

        return m;
    }
}

namespace niedoida {
    namespace grid {
        Eigen::MatrixXd grid_orientation(const core::System& s)
        {
            const Eigen::MatrixXd m = M(s);

            Eigen::VectorXd eval;
            Eigen::MatrixXd evec;

            la::eig_sym(eval, evec, M(s));

            return evec;
        }
    }
}
