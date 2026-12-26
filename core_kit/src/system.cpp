/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/system.hpp"

#include <format>
#include <stdexcept>

namespace niedoida {

    namespace core {

        System::System() :
            uniform_electric_field(Eigen::VectorXd::Zero(3)),
            no_core_electrons(0)
        {
        }

        System::~System()
        {
            for (std::size_t a = 0; a < atoms.size(); ++a)
                delete atoms[a];
            for (std::size_t i = 0; i < ext_chrgs.size(); ++i)
                delete ext_chrgs[i];
        }

        unsigned System::no_electrons(Spin s) const
        {
            const unsigned n = no_electrons();
            const unsigned u = multiplicity - 1;
            const unsigned p = (n - u) / 2;

            return s == SPIN_ALPHA ? p + u : p;
        }

        unsigned System::no_electrons() const
        {
            unsigned n = 0;
            for (const Atom* a : atoms)
                n += a->isotope->element->atomic_number;

            return n - charge - no_core_electrons;
        }

        Eigen::VectorXd System::occupations(Spin s) const
        {
            Eigen::VectorXd occ = Eigen::VectorXd::Zero(basis_set.no_orbitals());

            const unsigned n = no_electrons(s);

            if (n > occ.size())
                throw std::runtime_error(
                    std::format("{} {} electrons do not fit in {} orbitals",
                                n,
                                s == SPIN_ALPHA ? "alpha" : "beta",
                                occ.size()));

            occ.head(n).setOnes();

            return occ;
        }
    }
}
