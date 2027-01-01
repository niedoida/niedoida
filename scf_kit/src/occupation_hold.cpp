/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/occupation_hold.hpp"

#include <algorithm>

#include "io_kit/log.hpp"

namespace {
    // whether an empty orbital overlaps with the density matrix P more than
    // one of the first n, which are occupied
    bool swapped(const Eigen::MatrixXd& SC,
                 const Eigen::MatrixXd& P,
                 const std::size_t n)
    {
        const std::size_t no_empty = SC.cols() - n;
        if (n == 0 || no_empty == 0)
            return false;

        const Eigen::VectorXd overlap =
            (P * SC).cwiseProduct(SC).colwise().sum();
        return overlap.tail(no_empty).maxCoeff() > overlap.head(n).minCoeff();
    }
}

namespace niedoida {
    namespace scf {
        void OccupationHold::hold()
        {
            if (m_enabled && !held())
                m_shift = first_shift;
        }

        Eigen::MatrixXd
        OccupationHold::shift(const Eigen::MatrixXd& S,
                              const std::vector<Occupied>& spaces) const
        {
            Eigen::MatrixXd shift = Eigen::MatrixXd::Zero(S.rows(), S.cols());

            // S - S P S is the projector on the orbitals empty in P
            if (held())
                for (const Occupied& space : spaces)
                    shift += m_shift * (S - S * space.P * S);

            return shift;
        }

        bool OccupationHold::next(const Eigen::MatrixXd& S,
                                  const std::vector<Occupied>& spaces,
                                  const Eigen::MatrixXd& C,
                                  Eigen::VectorXd& epsilons)
        {
            const bool first = m_first;
            m_first = false;

            if (!m_enabled || (first && !held()))
                return false;

            for (const Occupied& space : spaces)
                epsilons.tail(epsilons.size() - space.n).array() -= m_shift;

            const Eigen::MatrixXd SC = S * C;
            const bool swap = std::any_of(
                spaces.begin(), spaces.end(), [&](const Occupied& space) {
                    return swapped(SC, space.P, space.n);
                });
            if (!swap)
                return false;

            if (held()) {
                // The shift is still too small. The convergence accelerator
                // keeps the iterations with the smaller one: orbitals may be
                // swapped in several iterations in a row, and the SCF would
                // have to do without the accelerator in all of them.
                m_shift *= 2;
                return false;
            }

            if (++m_no_swaps < max_no_swaps)
                return false;

            m_shift = first_shift;
            io::Log::instance().write(
                io::Logger::NORMAL,
                "occupations",
                "held by a level shift, as the aufbau rule keeps swapping "
                "orbitals");
            return true;
        }
    }
}
