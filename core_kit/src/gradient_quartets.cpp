/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/gradient_quartets.hpp"

#include <algorithm>

#include "core_kit/gradient_symmetry.hpp"
#include "core_kit/system.hpp"
#include "io_kit/log.hpp"

namespace niedoida {
    namespace core {
        GradientQuartets::GradientQuartets(std::shared_ptr<const System> system,
                                           const BasisSetInfo& bs_info,
                                           double threshold,
                                           const AOGroupAction* group,
                                           const std::vector<unsigned>& atoms) :
            m_system(system),
            m_pairs(bs_info, *system->basis_set.schwartz_estimator, threshold, group),
            m_atoms(atoms),
            m_wanted(system->atoms.size(), false)
        {
            const std::vector<AtomicBasisSet*>& abs = system->basis_set.atomic_basis_sets();
            for (std::size_t a = 0; a < abs.size(); ++a)
                m_shell_atom.insert(m_shell_atom.end(), abs[a]->valence_shells().size(), a);

            for (const unsigned a : atoms)
                for (std::size_t g = 0; g < m_pairs.order(); ++g)
                    m_wanted[group ? group->atom_image(g, a) : a] = true;

            io::Log::instance().write(io::Logger::NORMAL,
                                      "symmetry",
                                      group ? group->name() : std::string("C1"));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "number of shell quartets",
                                      m_pairs.no_quartets(group != nullptr));
        }

        bool GradientQuartets::find_atoms(Quartet& quartet) const
        {
            std::array<std::size_t, 4> a;
            for (std::size_t i = 0; i < 4; ++i)
                a[i] = m_shell_atom[quartet.shells[i]];

            if (a[1] == a[0] && a[2] == a[0] && a[3] == a[0])
                return false;

            quartet.no_atoms = 0;
            for (std::size_t i = 0; i < 4; ++i)
                if (m_wanted[a[i]] && std::find(a.begin(), a.begin() + i, a[i]) == a.begin() + i)
                    quartet.atoms[quartet.no_atoms++] = a[i];
            return quartet.no_atoms != 0;
        }

        Eigen::MatrixXd GradientQuartets::finish(const Eigen::MatrixXd& sum) const
        {
            const Eigen::MatrixXd gradient =
                m_pairs.group() ? average_gradient(*m_system, *m_pairs.group(), sum) : sum;
            return gradient(m_atoms, Eigen::all);
        }
    }
}
