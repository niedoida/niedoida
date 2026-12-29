/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <cassert>
#include "core_kit/occupations.hpp"
#include "io_kit/io_kit.hpp"
#include <format>
#include <optional>
#include <stdexcept>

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

        namespace { /* Functions used to implement MaximumOverlapOccupations */

            // Compare two std::pair<> objects by their first items.
            // Used below for sorting a vector of such pairs into descending
            // order.
            template <typename T>
            bool cmp_first_items(std::pair<T, unsigned> x,
                                 std::pair<T, unsigned> y)
            {
                return x.first > y.first;
            }

            // Sort values into descending order and return
            // the std::vector<unsigned> containing
            // the original positions.
            template <typename T>
            std::vector<unsigned> sort_vector(Eigen::Matrix<T, Eigen::Dynamic, 1>& values)
            {
                std::vector<std::pair<T, unsigned>> values_with_indices;
                for (unsigned i = 0; i < values.size(); ++i)
                    values_with_indices.push_back(
                        std::pair<T, unsigned>(values(i), i));
                std::sort(values_with_indices.begin(),
                          values_with_indices.end(),
                          cmp_first_items<T>);
                std::vector<unsigned> index;
                for (unsigned i = 0; i < values.size(); ++i) {
                    values(i) = values_with_indices[i].first;
                    index.push_back(values_with_indices[i].second);
                }
                return index;
            }
        }

        MaximumOverlapOccupations::MaximumOverlapOccupations(
            unsigned no_orbitals,
            unsigned no_electrons,
            unsigned multiplicity,
            const Eigen::MatrixXd& overlap_matrix,
            const Eigen::MatrixXd& initial_mocoeffs_alpha,
            const Eigen::MatrixXd& initial_mocoeffs_beta) :
            AufbauOccupations(no_orbitals,
                              no_electrons,
                              multiplicity,
                              std::optional<double>()),
            m_S(overlap_matrix)
        {
            assert(initial_mocoeffs_alpha.rows() ==
                   initial_mocoeffs_beta.rows());
            assert(initial_mocoeffs_alpha.cols() ==
                   initial_mocoeffs_beta.cols());
            assert(initial_mocoeffs_alpha.rows() == overlap_matrix.rows());

            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "MaximumOverlapOccupations constructor: "
                "initial_mocoeffs_alpha ",
                initial_mocoeffs_alpha);
            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "MaximumOverlapOccupations constructor: initial_mocoeffs_beta ",
                initial_mocoeffs_beta);

            for (int s = SPIN_ALPHA; s <= SPIN_BETA; ++s)
                m_C0[s] = Eigen::MatrixXd::Zero(initial_mocoeffs_alpha.rows(), m_n[s]);

            m_C0[SPIN_ALPHA].middleCols(0, (m_n[SPIN_ALPHA] - 1) + 1) =
                initial_mocoeffs_alpha.middleCols(0, (m_n[SPIN_ALPHA] - 1) + 1);
            m_C0[SPIN_BETA].middleCols(0, (m_n[SPIN_BETA] - 1) + 1) =
                initial_mocoeffs_beta.middleCols(0, (m_n[SPIN_BETA] - 1) + 1);

            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "MaximumOverlapOccupations constructor: m_C0[SPIN_ALPHA] ",
                m_C0[SPIN_ALPHA]);
            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "MaximumOverlapOccupations constructor: m_C0[SPIN_BETA]  ",
                m_C0[SPIN_BETA]);
        }

        const Eigen::VectorXd& MaximumOverlapOccupations::occupation_numbers(
            const Eigen::VectorXd& /*epsilons*/, const Eigen::MatrixXd& mocoeffs, Spin s)
        {
            // (for details see: Besley, Gilbert, Gill (2009): J. Chem. Phys.
            // 130, 124308)

            const Eigen::MatrixXd O = m_C0[s].transpose() * m_S * mocoeffs;

            niedoida::io::Log::instance().write(niedoida::io::Logger::DEBUG,
                                                "MaximumOverlapOccupations: s ",
                                                s);
            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "MaximumOverlapOccupations: m_C0[s] ",
                m_C0[s]);

            Eigen::VectorXd p =
                Eigen::VectorXd::Zero(mocoeffs.cols()); // projections
            for (unsigned i = 0; i < O.cols(); ++i)
                for (unsigned j = 0; j < O.rows(); ++j)
                    p(i) += O(j, i) * O(j, i);

            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "MaximumOverlapOccupations: occupation_numbers: projections",
                p);

            // Sort the projections in descending order and obtain their
            // original indices (to know which orbital a given element of `p[]'
            // refers to)
            const std::vector<unsigned> index = sort_vector(p);

            // Occupy only the orbitals with the largest values of `p[]',
            // i.e., orbitals whose numbers are given by the first m_n[s]
            // elements of `index[]'.

            m_occ[s] = Eigen::VectorXd::Zero(m_occ[s].size());
            for (unsigned i = 0; i < m_n[s]; ++i)
                m_occ[s][index[i]] = 1.0;

            for (unsigned i = 0; i < m_n[s]; ++i)
                niedoida::io::Log::instance().write(
                    niedoida::io::Logger::NORMAL,
                    "MaximumOverlapOccupations: m_occ[s]",
                    m_occ[s]);

            return m_occ[s];
        }
    }
}
