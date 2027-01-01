/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <algorithm>
#include <cassert>
#include "core_kit/occupations.hpp"
#include "io_kit/io_kit.hpp"
#include <format>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace niedoida {

    namespace core {

        void check_electrons_fit(unsigned no_electrons,
                                 Spin s,
                                 std::size_t no_orbitals)
        {
            if (no_electrons > no_orbitals)
                throw std::runtime_error(std::format(
                    "{} {} electrons do not fit in {} orbital{}",
                    no_electrons,
                    s == SPIN_ALPHA ? "alpha" : "beta",
                    no_orbitals,
                    no_orbitals == 1 ? "" : "s"));
        }

        AufbauOccupations::AufbauOccupations(unsigned no_orbitals,
                                             unsigned no_electrons,
                                             unsigned multiplicity,
                                             std::optional<double> tresh) :
            m_tresh(tresh)
        {
            m_occ[SPIN_ALPHA] = Eigen::VectorXd::Zero(no_orbitals);
            m_occ[SPIN_BETA] = Eigen::VectorXd::Zero(no_orbitals);
            m_n[SPIN_BETA] = (no_electrons - multiplicity + 1) / 2;
            m_n[SPIN_ALPHA] = no_electrons - m_n[SPIN_BETA];
            for (const Spin s : {SPIN_ALPHA, SPIN_BETA})
                check_electrons_fit(m_n[s], s, no_orbitals);

            if (!m_tresh)
                for (int s = SPIN_ALPHA; s <= SPIN_BETA; ++s)
                    for (unsigned i = 0; i < m_n[s]; ++i)
                        m_occ[s](i) = 1.0;
        }

        const Eigen::VectorXd& AufbauOccupations::occupation_numbers(
            const Eigen::VectorXd& epsilons, const Eigen::MatrixXd& mocoeffs, Spin s)
        {
            assert(m_occ[SPIN_ALPHA].size() == epsilons.size());

            if (m_tresh) {
                unsigned i = 0;
                while (i < m_n[s]) {

                    // compute quasi-degeneracy of the current level in `k'
                    unsigned k = 1;
                    while (i + k < m_occ[s].size() &&
                           std::abs(epsilons(i) - epsilons(i + k)) < *m_tresh)
                        ++k;

                    std::fill(m_occ[s].begin() + i,
                              m_occ[s].begin() + i + k,
                              std::min(1., double(m_n[s] - i) / k));
                    i += k;
                }
                std::fill(m_occ[s].begin() + i, m_occ[s].end(), 0.);
            }
            return m_occ[s];
        }

        FermiOccupations::FermiOccupations(unsigned no_orbitals,
                                           unsigned no_electrons,
                                           unsigned multiplicity,
                                           double smear) :
            m_beta(1.0 / smear)
        {
            m_occ[SPIN_ALPHA] = Eigen::VectorXd::Zero(no_orbitals);
            m_occ[SPIN_BETA] = Eigen::VectorXd::Zero(no_orbitals);
            m_n[SPIN_BETA] = (no_electrons - multiplicity + 1) / 2;
            m_n[SPIN_ALPHA] = no_electrons - m_n[SPIN_BETA];
            for (const Spin s : {SPIN_ALPHA, SPIN_BETA})
                check_electrons_fit(m_n[s], s, no_orbitals);
        }

        const Eigen::VectorXd& FermiOccupations::occupation_numbers(
            const Eigen::VectorXd& epsilons, const Eigen::MatrixXd& /*coeffs*/, Spin s)
        {
            // without a HOMO or a LUMO there is no Fermi level between them
            if (m_n[s] == 0 || m_n[s] == m_occ[s].size()) {
                m_occ[s].setConstant(m_n[s] == 0 ? 0 : 1);
                return m_occ[s];
            }

            // FIXME
            const double fermi_level =
                0.5 * (epsilons[m_n[s] - 1] + epsilons[m_n[s]]);
            for (unsigned i = 0; i < m_occ[s].size(); ++i)
                m_occ[s](i) =
                    1.0 / (std::exp((epsilons[i] - fermi_level) * m_beta) + 1);
            return m_occ[s];
        }

        AverageOccupations::AverageOccupations(unsigned no_basis_functions,
                                               unsigned no_electrons,
                                               unsigned no_deg_states,
                                               unsigned no_deg_electrons)
        {
            m_occupations[SPIN_ALPHA] =
                Eigen::VectorXd::Zero(no_basis_functions);
            m_occupations[SPIN_BETA] =
                Eigen::VectorXd::Zero(no_basis_functions);

            const double avr_occ_alpha =
                (double)std::min(no_deg_electrons, no_deg_states) /
                no_deg_states;
            const double avr_occ_beta =
                (double)std::max(
                    (signed)no_deg_electrons - (signed)no_deg_states, 0) /
                no_deg_states;

            const unsigned no_core_states =
                (no_electrons - no_deg_electrons) / 2;

            if (no_core_states + no_deg_states > no_basis_functions)
                throw std::runtime_error(std::format(
                    "the electrons of an atom occupy {} orbitals, but it has "
                    "only {} basis functions",
                    no_core_states + no_deg_states,
                    no_basis_functions));

            for (unsigned i = 0; i < no_core_states; ++i)
                m_occupations[SPIN_ALPHA](i) = m_occupations[SPIN_BETA](i) =
                    1.0;

            for (unsigned i = 0; i < no_deg_states; ++i) {
                m_occupations[SPIN_ALPHA](i + no_core_states) = avr_occ_alpha;
                m_occupations[SPIN_BETA](i + no_core_states) = avr_occ_beta;
            }
        }

        MaximumOverlapOccupations::MaximumOverlapOccupations(
            unsigned no_orbitals,
            unsigned no_electrons,
            unsigned multiplicity,
            const Eigen::MatrixXd& overlap_matrix) :
            AufbauOccupations(no_orbitals,
                              no_electrons,
                              multiplicity,
                              std::optional<double>()),
            m_S(overlap_matrix)
        {
        }

        const Eigen::VectorXd& MaximumOverlapOccupations::occupation_numbers(
            const Eigen::VectorXd& epsilons, const Eigen::MatrixXd& mocoeffs, Spin s)
        {
            if (!m_C0[s]) {
                m_C0[s] = mocoeffs.leftCols(m_n[s]);
                return AufbauOccupations::occupation_numbers(
                    epsilons, mocoeffs, s);
            }

            // (for details see: Besley, Gilbert, Gill (2009): J. Chem. Phys.
            // 130, 124308)

            const Eigen::MatrixXd O = m_C0[s]->transpose() * m_S * mocoeffs;
            const Eigen::VectorXd p = O.colwise().squaredNorm(); // projections

            io::Log::instance().write(
                io::Logger::DEBUG,
                "MaximumOverlapOccupations: occupation_numbers: projections",
                p);

            // Occupy the orbitals with the largest projections; of equal
            // ones, those lower in energy.
            std::vector<Eigen::Index> index(p.size());
            std::iota(index.begin(), index.end(), Eigen::Index(0));
            std::stable_sort(index.begin(), index.end(),
                             [&p](Eigen::Index i, Eigen::Index j) {
                                 return p(i) > p(j);
                             });

            m_occ[s].setZero();
            for (unsigned i = 0; i < m_n[s]; ++i)
                m_occ[s](index[i]) = 1.0;

            return m_occ[s];
        }
    }
}
