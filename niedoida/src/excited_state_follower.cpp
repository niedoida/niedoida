/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/excited_state_follower.hpp"

#include "io_kit/log.hpp"
#include "td_kit/tdks_rpa.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>

namespace {
    using namespace niedoida;

    // the amplitudes of the excitations i -> a, in the order i * no_virt + a,
    // as a matrix
    Eigen::MatrixXd amplitudes(const Eigen::VectorXd& v,
                               Eigen::Index no_occ,
                               Eigen::Index no_virt)
    {
        return Eigen::Map<const Eigen::Matrix<double,
                                              Eigen::Dynamic,
                                              Eigen::Dynamic,
                                              Eigen::RowMajor>>(
            v.data(), no_occ, no_virt);
    }

    // the inverse of amplitudes
    Eigen::VectorXd flatten(const Eigen::MatrixXd& m)
    {
        return Eigen::MatrixXd(m.transpose()).reshaped();
    }

    // The Y amplitudes of the states; zero for CIS and TDA
    Eigen::MatrixXd y_amplitudes(const td::RestrictedTD& states)
    {
        if (const auto* rpa = dynamic_cast<const td::TDKS_RPA*>(&states))
            return rpa->y_coefficients();

        const Eigen::MatrixXd x = states.coefficients();
        return Eigen::MatrixXd::Zero(x.rows(), x.cols());
    }

    // The orbitals among those in the rows of overlap with the largest
    // overlaps (absolute values) with the ones given, which are columns of
    // overlap; no two of them the same.
    std::map<std::size_t, std::size_t> match(const std::set<std::size_t>& orbitals,
                                             const Eigen::MatrixXd& overlap)
    {
        std::map<std::size_t, std::size_t> result;

        Eigen::MatrixXd s(overlap.rows(), Eigen::Index(orbitals.size()));
        const std::vector<std::size_t> columns(orbitals.begin(), orbitals.end());
        for (std::size_t k = 0; k < columns.size(); ++k)
            s.col(Eigen::Index(k)) =
                overlap.col(Eigen::Index(columns[k])).cwiseAbs();

        while (result.size() < columns.size()) {
            Eigen::Index p = 0, k = 0;
            s.maxCoeff(&p, &k);
            result[columns[std::size_t(k)]] = std::size_t(p);
            s.row(p).setConstant(-1);
            s.col(k).setConstant(-1);
        }

        return result;
    }
}

namespace niedoida {
    ExcitedStateFollower::ExcitedStateFollower(
        const InputData::TDParams& params) :
        m_params(params),
        // singlets if the td multiplicity includes them, else triplets
        m_multiplicity((params.multiplicity & (1 << 0))
                           ? td::RestrictedTD::SINGLET
                           : td::RestrictedTD::TRIPLET)
    {
    }

    bool ExcitedStateFollower::iterative() const
    {
        return m_params.dress_method ==
                   InputData::TDParams::ITERATIVE_DRESSING &&
               m_params.dress_no_iterations > 0;
    }

    bool ExcitedStateFollower::dressed() const
    {
        return m_multiplicity == td::RestrictedTD::SINGLET &&
               (iterative() ||
                m_params.dress_method == InputData::TDParams::LINEAR_DRESSING);
    }

    void ExcitedStateFollower::rotate(const Eigen::MatrixXd& D)
    {
        if (is_first())
            return;

        m_mo_coeffs = D * m_mo_coeffs;
        m_x_ao = D * m_x_ao * D.transpose();
    }

    void ExcitedStateFollower::follow_configurations(
        const ClosedShellTD& td,
        const Eigen::MatrixXd& mo_overlap,
        std::vector<double>& signs)
    {
        const Eigen::Index no_occ = td.no_occ();
        const Eigen::Index no_virt = mo_overlap.rows() - no_occ;

        std::set<std::size_t> occ, virt;
        for (const Configuration& d : m_configurations)
            for (const auto& [i, a] : {d.first, d.second}) {
                occ.insert(i);
                virt.insert(a);
            }

        const Eigen::MatrixXd s_occ = mo_overlap.topLeftCorner(no_occ, no_occ);
        const Eigen::MatrixXd s_virt =
            mo_overlap.bottomRightCorner(no_virt, no_virt);
        const std::map<std::size_t, std::size_t> new_occ = match(occ, s_occ);
        const std::map<std::size_t, std::size_t> new_virt = match(virt, s_virt);

        // an orbital can change a lot in one step only if it mixes with
        // another one, almost degenerate with it
        const auto check = [](const std::map<std::size_t, std::size_t>& orbitals,
                              const Eigen::MatrixXd& s,
                              std::size_t first) {
            for (const auto& [last, now] : orbitals)
                if (std::abs(s(Eigen::Index(now), Eigen::Index(last))) < 0.7)
                    io::Log::instance().write(
                        io::Logger::TERSE,
                        "warning",
                        "orbital " + std::to_string(now + first + 1) +
                            " of a double excitation differs much from that "
                            "at the last geometry");
        };
        check(new_occ, s_occ, 0);
        check(new_virt, s_virt, std::size_t(no_occ));

        signs.clear();
        for (Configuration& d : m_configurations) {
            double sign = 1;
            for (ClosedShellTD::Single* const s : {&d.first, &d.second}) {
                const ClosedShellTD::Single last = *s;
                *s = {new_occ.at(last.first), new_virt.at(last.second)};
                if (s_occ(Eigen::Index(s->first), Eigen::Index(last.first)) *
                        s_virt(Eigen::Index(s->second),
                               Eigen::Index(last.second)) <
                    0)
                    sign = -sign;
            }
            signs.push_back(sign);
        }
    }

    FollowedState ExcitedStateFollower::next(const ClosedShellTD& td,
                                             const Eigen::MatrixXd& overlap)
    {
        const bool first = is_first();

        const Eigen::MatrixXd& C = td.mo_coeffs();
        const Eigen::Index no_occ = td.no_occ();
        const Eigen::Index no_virt = C.cols() - no_occ;
        const Eigen::MatrixXd C_occ = C.leftCols(no_occ);
        const Eigen::MatrixXd C_virt = C.rightCols(no_virt);

        const auto ao = [&](const Eigen::MatrixXd& x) {
            return Eigen::MatrixXd(C_occ * x * C_virt.transpose());
        };

        // The last state in the orbitals of this geometry. Not its
        // amplitudes themselves: the signs of the orbitals, and the
        // combinations of those of a degenerate level, are not the same at
        // the two geometries.
        Eigen::MatrixXd last_x;
        if (!first)
            last_x = C_occ.transpose() * overlap * m_x_ao * overlap * C_virt;

        std::unique_ptr<td::RestrictedTD> undressed;
        std::optional<ClosedShellTD::Dressed> dressing;

        if (!dressed())
            undressed = td.solve(m_multiplicity);
        else {
            // the undressed states give the energies of the configurations,
            // and the choice of the state and of its configuration
            if (m_params.dress_double_energies ==
                    InputData::TDParams::EXCITATION_ENERGIES ||
                (iterative() && first)) {
                undressed = td.solve(m_multiplicity);

                const std::size_t no_converged =
                    std::size_t(undressed->energies().size());
                if (no_converged < td.no_states())
                    throw std::runtime_error(
                        "td: the dressing needs all the undressed singlet "
                        "states, " +
                        std::to_string(no_converged) + " of " +
                        std::to_string(td.no_states()) +
                        " converged (no_iterations: " +
                        std::to_string(m_params.no_iterations) + ")");
            }

            // one for each configuration
            std::vector<double> signs;

            if (!first)
                follow_configurations(
                    td, C.transpose() * overlap * m_mo_coeffs, signs);
            else if (iterative()) {
                td::Dress dress = td.create_dress(*undressed);

                if (!dress.is_active())
                    throw std::runtime_error(
                        "td: no state to dress, see dress_state and "
                        "dress_delta_energy");

                m_configurations = {{dress.single(), dress.single()}};

                const ClosedShellTD::Iterated iterated = td.dress_iteratively(
                    dress, *undressed, [](const td::RestrictedTD&) {});

                if (!iterated.converged)
                    throw std::runtime_error(
                        "td: the dressing did not converge "
                        "(max_no_dressing_iterations: " +
                        std::to_string(m_params.dress_no_iterations) + ")");

                // the state found, normalized together with the configuration
                const Eigen::MatrixXd c = iterated.states->coefficients(true);
                const Eigen::VectorXd c_n = c.col(dress.find_state(c));
                const td::Dress_matrix& matrix = dress.dress_matrix();
                last_x = std::sqrt(matrix.singles_weight(c_n)) *
                         amplitudes(c_n, no_occ, no_virt);
                m_double_amplitudes = Eigen::VectorXd::Constant(
                    1, matrix.double_amplitude(c_n));
            } else
                m_configurations = td.configurations();

            // The configuration of the iterative dressing adds one state,
            // which can be below the dressed one
            dressing.emplace(
                td.dress(m_configurations,
                         undressed.get(),
                         td.no_states() + (iterative() ? 1 : 0)));

            if (!first) {
                // the singlets of a configuration follow one another
                std::size_t n = 0;
                for (std::size_t k = 0; k < dressing->border.doubles().size();
                     ++k) {
                    if (k > 0 && !dressing->border.doubles()[k].triplet_pair)
                        ++n;
                    m_double_amplitudes(Eigen::Index(k)) *= signs[n];
                }
            }
        }

        const td::RestrictedTD& states =
            dressing ? *dressing->states : *undressed;
        const Eigen::MatrixXd x = states.coefficients();
        const Eigen::MatrixXd y = y_amplitudes(states);

        // the amplitudes of the configurations; no rows without dressing
        Eigen::MatrixXd double_x(0, x.cols()), double_y(0, x.cols());
        if (const auto* linear =
                dynamic_cast<const td::LinearDressing*>(&states)) {
            double_x = linear->double_amplitudes();
            double_y = linear->double_y_amplitudes();
        }

        // the state with the largest overlap with the last one, or with that
        // of the iterations
        Eigen::Index state = m_params.state_of_interest;
        if (last_x.size() != 0) {
            const Eigen::VectorXd s =
                x.transpose() * flatten(last_x) +
                double_x.transpose() * m_double_amplitudes;
            const double max_overlap = s.cwiseAbs().maxCoeff(&state);

            if (first && max_overlap < 0.7)
                throw std::runtime_error(
                    "td: the dressed state is not among the calculated "
                    "states, increase no_states");
        }

        if (state >= x.cols())
            throw std::runtime_error(
                "td: the state of interest (" + std::to_string(state) +
                ", counted from 0) did not converge; " +
                std::to_string(x.cols()) + " states converged");

        FollowedState result;
        result.multiplicity = m_multiplicity;
        result.energy = states.energies()(state);

        const auto add_state = [&](double weight,
                                   const Eigen::VectorXd& x_n,
                                   const Eigen::VectorXd& y_n) {
            const Eigen::MatrixXd X = amplitudes(x_n, no_occ, no_virt);
            const Eigen::MatrixXd Y = amplitudes(y_n, no_occ, no_virt);
            result.terms.states.push_back({weight, X, Y});
            result.transition_densities.push_back({ao(X), ao(Y)});
        };

        add_state(1, x.col(state), y.col(state));

        io::Log::instance().write(
            io::Logger::NORMAL, "excited state", std::size_t(state + 1));
        io::Log::instance().write(
            io::Logger::NORMAL, "excitation energy", result.energy);

        if (result.energy < 0)
            io::Log::instance().write(
                io::Logger::TERSE,
                "warning",
                std::string("the excited state is below the reference, which "
                            "may not be the ground state at this geometry"));

        if (dressing) {
            const td::DoublesBorder& border = dressing->border;
            const Eigen::VectorXd double_weights =
                double_x.col(state).cwiseAbs2() -
                double_y.col(state).cwiseAbs2();

            io::Log::instance().write(io::Logger::NORMAL,
                                      "weight of the double excitation",
                                      double_weights.sum());

            // omega = (p^T M+ p + m^T M- m) / 2, where p = X + Y, m = X - Y
            // and M+- = A +- B, with the parts of the configurations
            const Eigen::Index n = x.rows();
            const Eigen::Index no_doubles = double_x.rows();
            Eigen::VectorXd p(n + no_doubles), m(n + no_doubles);
            p << x.col(state) + y.col(state),
                double_x.col(state) + double_y.col(state);
            m << x.col(state) - y.col(state),
                double_x.col(state) - double_y.col(state);
            const td::DoublesBorder::Derivatives d_p = border.derivatives(p);
            const td::DoublesBorder::Derivatives d_m = border.derivatives(m);

            result.terms.orbital_weights = Eigen::VectorXd::Zero(C.cols());
            std::map<Eigen::Index, double> state_weights;
            std::set<std::size_t> orbitals;

            for (Eigen::Index k = 0; k < no_doubles; ++k) {
                const td::DoubleExcitation& d =
                    border.doubles()[std::size_t(k)];
                const Eigen::VectorXd v =
                    (d_p.couplings.col(k) + d_m.couplings.col(k)) / 2;
                const double w = (d_p.energies(k) + d_m.energies(k)) / 2;

                // not in this state, e.g. of another symmetry
                if (std::max(v.cwiseAbs().maxCoeff(), std::abs(w)) < 1e-8)
                    continue;

                result.terms.couplings.push_back(
                    {d.configuration,
                     d.triplet_pair,
                     amplitudes(v, no_occ, no_virt)});

                for (const ClosedShellTD::Single& s :
                     {d.configuration.first, d.configuration.second}) {
                    const std::size_t i = s.first;
                    const std::size_t a = s.second + std::size_t(no_occ);
                    orbitals.insert({i, a});

                    if (dressing->main_states.empty()) {
                        result.terms.orbital_weights(Eigen::Index(i)) -= w;
                        result.terms.orbital_weights(Eigen::Index(a)) += w;
                    } else
                        state_weights[dressing->main_states.at(s)] += w;
                }
            }

            if (!state_weights.empty()) {
                const Eigen::MatrixXd undressed_x = undressed->coefficients();
                const Eigen::MatrixXd undressed_y = y_amplitudes(*undressed);
                for (const auto& [k, weight] : state_weights)
                    add_state(weight, undressed_x.col(k), undressed_y.col(k));
            }

            for (const std::size_t q : orbitals)
                result.densities.push_back(C.col(Eigen::Index(q)) *
                                           C.col(Eigen::Index(q)).transpose());
        }

        m_state = unsigned(state);
        m_mo_coeffs = C;
        m_x_ao = result.transition_densities.front().front();
        m_double_amplitudes = double_x.col(state);

        return result;
    }
}
