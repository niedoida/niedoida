/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/basis_set.hpp"

#include <algorithm>


namespace niedoida {

    namespace core {
        BasisSet::~BasisSet()
        {
            for (auto* p : m_atomic_basis_sets)
                delete p;
        }

        AtomicBasisSet& BasisSet::add_atomic_basis_set(Atom& atom)
        {
            AtomicBasisSet* abs = new AtomicBasisSet(*this, atom);

            m_atomic_basis_sets.push_back(abs);

            return *abs;
        }

        unsigned BasisSet::naive_size() const
        {
            unsigned a = 0;
            for (unsigned i = 0; i < m_atomic_basis_sets.size(); ++i)
                a += (*m_atomic_basis_sets[i]).naive_size();

            return a;
        }

        unsigned BasisSet::real_size() const
        {
            unsigned a = 0;
            for (unsigned i = 0; i < m_atomic_basis_sets.size(); ++i)
                a += (*m_atomic_basis_sets[i]).real_size();

            return a;
        }

        unsigned BasisSet::no_orbitals() const
        {
            return the_basis ? the_basis->cols() : real_size();
        }

        unsigned BasisSet::cartesian_size() const
        {
            unsigned a = 0;
            for (unsigned i = 0; i < m_atomic_basis_sets.size(); ++i)
                a += (*m_atomic_basis_sets[i]).cartesian_size();

            return a;
        }
    }
}
