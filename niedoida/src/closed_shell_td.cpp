/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/closed_shell_td.hpp"

#include "core_kit/mo_symmetry.hpp"
#include "io_kit/log.hpp"
#include "td_kit/tdks_dressed_tda.hpp"
#include "td_kit/tdks_linear_dressed_rpa.hpp"
#include "td_kit/tdks_linear_dressed_tda.hpp"
#include "td_kit/tdks_rpa.hpp"
#include "td_kit/tdks_tda.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace niedoida {
    std::string label(const td::DoubleCouplings::Single& s, unsigned no_occ)
    {
        return std::to_string(s.first + 1) + "->" +
               std::to_string(s.second + no_occ + 1);
    }

    std::string label(const td::DoubleCouplings::Configuration& d,
                      unsigned no_occ)
    {
        return label(d.first, no_occ) + "," + label(d.second, no_occ);
    }

    std::string label(const td::DoubleExcitation& d, unsigned no_occ)
    {
        return label(d.configuration, no_occ) + (d.triplet_pair ? "(T)" : "");
    }

    bool is_degenerate(
        std::size_t mo,
        const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy)
    {
        std::size_t end = 0;
        for (Eigen::Index level = 0; level < degeneracy.size(); ++level) {
            end += degeneracy(level);
            if (mo < end)
                return degeneracy(level) > 1;
        }

        return false;
    }

    ClosedShellTD::ClosedShellTD(
        std::shared_ptr<const core::System> system,
        const Eigen::MatrixXd& mo_coeffs,
        const Eigen::VectorXd& eps,
        const InputData::TDParams& params,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
            two_e_ie_factory,
        std::shared_ptr<td::XCMultiKernelGenerator> kernel_generator,
        const core::TwoElectronOperator& hf_exchange) :
        m_system(system),
        m_mo_coeffs(mo_coeffs),
        m_eps(eps),
        m_params(params),
        m_two_e_ie_factory(two_e_ie_factory),
        m_kernel_generator(kernel_generator),
        m_hf_exchange(hf_exchange),
        m_no_occ(system->no_electrons(core::SPIN_ALPHA)),
        m_no_active_virt(unsigned(mo_coeffs.cols()) - m_no_occ -
                         params.no_deleted)
    {
        const unsigned max_no_states = no_active_occ() * no_active_virt();

        m_no_roots = std::min(params.no_roots, max_no_states);
        m_no_states = std::min(params.no_states, m_no_roots);

        if (m_no_states < params.no_states)
            throw std::runtime_error(
                "too many excited states requested, max allowed is " +
                std::to_string(max_no_states));

        if (params.type != InputData::TDParams::TDA &&
            params.type != InputData::TDParams::RPA)
            throw std::logic_error("ClosedShellTD: unknown td type");
    }

    std::unique_ptr<td::RestrictedTD>
    ClosedShellTD::solve(td::RestrictedTD::Multiplicity multiplicity) const
    {
        const auto make = [&]<class TD>() -> std::unique_ptr<td::RestrictedTD> {
            return std::make_unique<TD>(multiplicity,
                                        m_system,
                                        m_mo_coeffs,
                                        m_eps,
                                        m_two_e_ie_factory,
                                        m_params.no_frozen,
                                        m_params.no_deleted,
                                        m_no_states,
                                        m_no_roots,
                                        m_params.no_iterations,
                                        m_params.diagonalization_threshold,
                                        m_params.integral_threshold,
                                        m_kernel_generator,
                                        m_hf_exchange);
        };

        if (m_params.type == InputData::TDParams::RPA)
            return make.operator()<td::TDKS_RPA>();
        return make.operator()<td::TDKS_TDA>();
    }

    td::Dress
    ClosedShellTD::create_dress(const td::RestrictedTD& undressed) const
    {
        return td::Dress(m_system,
                         undressed.coefficients(),
                         undressed.energies(),
                         m_mo_coeffs,
                         m_eps,
                         m_params.no_frozen,
                         m_params.no_deleted,
                         m_two_e_ie_factory,
                         m_params.integral_threshold,
                         m_params.dress_double_config_energy_range,
                         m_params.dress_state,
                         m_params.dress_double_energies ==
                                 InputData::TDParams::EXCITATION_ENERGIES
                             ? td::Dress::EXCITATION
                             : td::Dress::ORBITAL);
    }

    ClosedShellTD::Iterated ClosedShellTD::dress_iteratively(
        td::Dress& dress,
        const td::RestrictedTD& undressed,
        const std::function<void(const td::RestrictedTD&)>& report) const
    {
        Iterated result{nullptr, false};

        for (unsigned k = 0;
             k < m_params.dress_no_iterations && !result.converged;
             ++k) {
            io::Log::instance().write(io::Logger::TERSE, "dress iteration", k);

            const td::RestrictedTD& last =
                result.states ? *result.states : undressed;
            const Eigen::VectorXd old_energies = last.energies();
            const double old_omega = dress.omega();
            const Eigen::MatrixXd v_0 = last.coefficients(true);

            result.states = std::make_unique<td::TDKS_DressedTDA>(
                m_system,
                m_mo_coeffs,
                m_eps,
                m_two_e_ie_factory,
                m_params.no_frozen,
                m_params.no_deleted,
                m_no_states,
                m_params.dress_no_davidson_iterations,
                m_params.dress_diagonalization_threshold,
                m_params.integral_threshold,
                m_kernel_generator,
                dress,
                v_0,
                m_hf_exchange);

            const Eigen::VectorXd energies = result.states->energies();
            dress.update_dress(result.states->energies(true),
                               result.states->coefficients(true));

            report(*result.states);

            double max_energy_change = std::abs(dress.omega() - old_omega);

            for (Eigen::Index i = 0;
                 i < energies.size() && i < old_energies.size();
                 ++i)
                max_energy_change =
                    std::max(max_energy_change,
                             std::abs(energies[i] - old_energies[i]));

            io::Log::instance().write(
                io::Logger::NORMAL, "max energy change", max_energy_change);

            result.converged = max_energy_change <= 0.0001 &&
                               energies.size() == old_energies.size();
        }

        io::Log::instance().write(
            io::Logger::TERSE, "dressing converged", result.converged);

        return result;
    }

    std::vector<ClosedShellTD::Configuration>
    ClosedShellTD::configurations() const
    {
        // j -> b, both counted from 0, b from the first virtual MO
        const auto single = [this](unsigned j, unsigned b) -> Single {
            if (j <= m_params.no_frozen || j > m_no_occ || b <= m_no_occ ||
                b > m_no_occ + m_no_active_virt)
                throw std::runtime_error(
                    "dress_double: " + std::to_string(j) + "->" +
                    std::to_string(b) +
                    " is not an excitation from an active occupied to an "
                    "active virtual orbital");

            return {j - 1, b - m_no_occ - 1};
        };

        std::vector<Configuration> result;
        for (const std::vector<unsigned>& d : m_params.dress_double)
            result.emplace_back(single(d[0], d[1]),
                                d.size() == 2 ? single(d[0], d[1])
                                              : single(d[2], d[3]));
        if (result.empty()) {
            const Single homo_lumo(m_no_occ - 1, 0);
            result.emplace_back(homo_lumo, homo_lumo);
        }

        return result;
    }

    Eigen::Index
    ClosedShellTD::main_state(const Single& s,
                              const td::RestrictedTD& undressed) const
    {
        const Eigen::Index jb = Eigen::Index(
            (s.first - m_params.no_frozen) * m_no_active_virt + s.second);

        Eigen::VectorXd weights =
            undressed.coefficients().row(jb).cwiseAbs2().transpose();
        if (const auto* rpa = dynamic_cast<const td::TDKS_RPA*>(&undressed))
            weights -= rpa->y_coefficients().row(jb).cwiseAbs2().transpose();

        const auto state = td::main_state(weights);

        if (!state)
            throw std::runtime_error(
                "dress_double_energies excitation: the single excitation " +
                label(s, m_no_occ) +
                " of a double excitation is not among the calculated states, "
                "increase no_states");

        io::Log::instance().write(
            io::Logger::NORMAL, "single excitation", label(s, m_no_occ));
        io::Log::instance().write(io::Logger::NORMAL,
                                  "state of the single excitation",
                                  std::size_t(state->first + 1));
        io::Log::instance().write(
            io::Logger::NORMAL, "its weight in that state", state->second);
        if (state->second < 0.8)
            io::Log::instance().write(
                io::Logger::TERSE,
                "warning",
                std::string("the single excitation is spread over several "
                            "states, the energy of the double excitation is "
                            "uncertain"));

        return state->first;
    }

    ClosedShellTD::Dressed
    ClosedShellTD::dress(const std::vector<Configuration>& configurations,
                         const td::RestrictedTD* undressed,
                         unsigned no_states) const
    {
        const bool subtraction = m_params.dress_subtraction;

        // the energies of the single excitations
        std::map<Single, double> energies;
        for (const Configuration& d : configurations)
            for (const Single& s : {d.first, d.second})
                energies[s] = m_eps(s.second + m_no_occ) - m_eps(s.first);

        std::map<Single, Eigen::Index> main_states;
        if (m_params.dress_double_energies ==
            InputData::TDParams::EXCITATION_ENERGIES) {
            if (!undressed)
                throw std::logic_error("ClosedShellTD: no undressed states");

            for (auto& [s, energy] : energies) {
                main_states[s] = main_state(s, *undressed);
                energy = undressed->energies()(main_states[s]);
            }
        }

        Eigen::MatrixXd v_0;
        if (undressed) {
            const Eigen::MatrixXd x = undressed->coefficients(true);
            if (const auto* rpa =
                    dynamic_cast<const td::TDKS_RPA*>(undressed)) {
                const Eigen::MatrixXd y = rpa->y_coefficients(true);
                v_0.resize(x.rows(), 2 * x.cols());
                v_0 << x + y, x - y;
            } else
                v_0 = x;
        }

        const td::DoubleCouplings couplings(m_system,
                                            m_mo_coeffs,
                                            m_params.no_frozen,
                                            m_params.no_deleted,
                                            m_two_e_ie_factory,
                                            m_params.integral_threshold,
                                            configurations);

        const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> degeneracy =
            core::mo_degeneracy(*m_system, m_eps);

        std::vector<td::DoubleExcitation> doubles;
        bool degenerate = false;

        for (const Configuration& d : configurations) {
            const double energy = energies.at(d.first) + energies.at(d.second);

            io::Log::instance().write(io::Logger::NORMAL,
                                      "dressed with double excitation",
                                      label(d, m_no_occ));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "energy of the double excitation",
                                      energy);

            if (subtraction && energy <= 0)
                throw std::runtime_error(
                    "dress_subtraction needs a positive energy of the "
                    "double excitation");

            for (const auto& [i, a] : {d.first, d.second})
                degenerate = degenerate || is_degenerate(i, degeneracy) ||
                             is_degenerate(a + m_no_occ, degeneracy);

            bool triplet_pair = false;
            for (const Eigen::VectorXd& h : couplings(d)) {
                doubles.push_back(
                    {d, energy, h, couplings.irrep(d), triplet_pair});
                triplet_pair = true;
            }
        }

        if (subtraction)
            io::Log::instance().write(
                io::Logger::NORMAL,
                "subtracted",
                std::string("the effect of the double excitation at zero "
                            "frequency"));

        if (degenerate)
            io::Log::instance().write(
                io::Logger::TERSE,
                "warning",
                std::string("a double excitation involves one of several "
                            "degenerate orbitals, the results depend on "
                            "their choice unless dress_double has all the "
                            "combinations of these orbitals"));

        Dressed result{td::DoublesBorder(doubles, subtraction), main_states, {}};

        const auto make = [&]<class TD>() -> std::unique_ptr<td::RestrictedTD> {
            return std::make_unique<TD>(m_system,
                                        m_mo_coeffs,
                                        m_eps,
                                        m_two_e_ie_factory,
                                        m_params.no_frozen,
                                        m_params.no_deleted,
                                        no_states,
                                        m_no_roots,
                                        m_params.no_iterations,
                                        m_params.diagonalization_threshold,
                                        m_params.integral_threshold,
                                        m_kernel_generator,
                                        result.border,
                                        v_0,
                                        m_hf_exchange);
        };

        result.states =
            m_params.type == InputData::TDParams::RPA
                ? make.operator()<td::TDKS_LinearDressedRPA>()
                : make.operator()<td::TDKS_LinearDressedTDA>();

        return result;
    }
}
