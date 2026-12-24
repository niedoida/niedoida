/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/dress.hpp"
#include "io_kit/log.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <optional>
#include <string>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    // The energy of the state in which a single excitation has its largest
    // weight, or nothing if the states hold less than half of the excitation.
    // amplitudes: those of the excitation in all the states
    std::optional<double>
    single_excitation_energy(const Eigen::VectorXd& amplitudes,
                             const Eigen::VectorXd& energies)
    {
        const Eigen::VectorXd weights = amplitudes.cwiseAbs2();

        if (weights.sum() < 0.5)
            return std::nullopt;

        Eigen::Index n = 0;
        weights.maxCoeff(&n);

        return energies(n);
    }
}

namespace niedoida {
    namespace td {

        void Dress::getHdd(
            std::vector<Double>& H_dd_vector,
            const double double_excitation_min_energy,
            const double double_excitation_max_energy,
            const Eigen::VectorXd& eps,
            const Eigen::MatrixXd& tddft_coeffs,
            const Eigen::VectorXd& tddft_energies,
            DoubleEnergies double_energies)
        {

            // I - poszukiwanie wzbudzen podwojnych o energiach od
            // double_excitation_min_energy do double_excitation_max_energy
            for (std::size_t j = no_occ; j > no_frozen; --j) {
                for (std::size_t b = 0; b < no_virt; ++b) {
                    // koniecznosc wywolywania [j-1]-tego elementu
                    double H_dd = 2 * (eps(b + no_occ) - eps(j - 1));

                    if (double_energies == EXCITATION) {
                        const std::optional<double> omega =
                            single_excitation_energy(
                                tddft_coeffs
                                    .row(la::idx((j - 1 - no_frozen) * no_virt +
                                                 b))
                                    .transpose(),
                                tddft_energies);

                        if (!omega) {
                            // tell only about those which the orbital energies
                            // place in the window
                            if (H_dd >= double_excitation_min_energy &&
                                H_dd <= double_excitation_max_energy)
                                io::Log::instance().write(
                                    io::Logger::TERSE,
                                    "skipped double excitation (its single "
                                    "excitation is not among the calculated "
                                    "states)",
                                    std::to_string(j) + "->" +
                                        std::to_string(b + no_occ + 1));
                            continue;
                        }

                        H_dd = 2 * *omega;
                    }

                    if (H_dd < double_excitation_min_energy) {
                        continue;
                    }

                    if (H_dd > double_excitation_max_energy) {
                        // only the orbital energies grow with b
                        if (double_energies == ORBITAL)
                            break;
                        continue;
                    }

                    std::pair<std::pair<std::size_t, std::size_t>, double>
                        H_dd_info;

                    std::pair<std::size_t, std::size_t> jb;
                    jb.first = j - 1;
                    jb.second = b;

                    H_dd_info.first = jb;
                    H_dd_info.second = H_dd;

                    io::Log::instance().write(io::Logger::TERSE,
                                              "found double excitation",
                                              H_dd_info.second);

                    // element pakowany na koniec
                    H_dd_vector.push_back(H_dd_info);

                    // jesli znajdzie sie dla niego miejsce bardziej stosowne,
                    // to zostanie na nim umieszczony
                    for (std::vector<
                             std::pair<std::pair<std::size_t, std::size_t>,
                                       double>>::iterator iter =
                             H_dd_vector.begin();
                         iter < H_dd_vector.end();
                         ++iter) {
                        // jesli nowa energia jest mniejsza od wskazywanej przez
                        // iterator wtedy wloz nowa wartosc przed wskazywany
                        // element i skasuj stary element na koncu a nastepnie
                        // wyjdz z petli
                        if (H_dd_info.second < (*iter).second) {
                            H_dd_vector.insert(iter, H_dd_info);
                            H_dd_vector.pop_back();
                            break;
                        }
                    }
                }
            }
        }

        Dress::Dress(
            const std::shared_ptr<const core::System>& system,
            const Eigen::MatrixXd& tddft_coeffs,
            const Eigen::VectorXd& calculated_tddft_energies,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
            unsigned no_frozen,
            unsigned no_deleted,
            const MOOneEIntGenerator& mo_one_e_int_gen,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                two_e_ie_factory,
            double integral_threshold,
            const double delta,
            unsigned state,
            DoubleEnergies double_energies) :
            no_occ(system->no_electrons(core::SPIN_ALPHA)),
            no_frozen(no_frozen),
            no_virt(eps.size() - no_occ - no_deleted),
            m_mo_coeffs(mo_coeffs),
            m_ground_state_fakePind(0),
            m_H_dd(0),
            m_omega(0)
        {
            const Eigen::VectorXd& energies = calculated_tddft_energies;

            assert(tddft_coeffs.cols() == energies.size());
            assert(tddft_coeffs.rows() ==
                   Eigen::Index((no_occ - this->no_frozen) * no_virt));

            io::Log::Section section("dress construction");

            if (energies.size() == 0) {
                io::Log::instance().write(
                    io::Logger::TERSE,
                    "Error",
                    std::string("no (converged) excitations"));
                return;
            }

            // the energies of the states are in ascending order
            const double double_excitation_min_energy = energies(0) - delta;
            const double double_excitation_max_energy =
                energies(energies.size() - 1) + delta;

            io::Log::instance().write(io::Logger::NORMAL,
                                      "double excitation min energy",
                                      double_excitation_min_energy);
            io::Log::instance().write(io::Logger::NORMAL,
                                      "double excitation max energy",
                                      double_excitation_max_energy);

            std::vector<Double> H_dd_vector;

            getHdd(H_dd_vector,
                   double_excitation_min_energy,
                   double_excitation_max_energy,
                   eps,
                   tddft_coeffs,
                   energies,
                   double_energies);

            // the couplings need the integrals (pd|dq), i.e. the exchange
            // matrices of the pseudo-densities of the orbitals d of the
            // double excitations
            core::PseudoFockMultiMatrixGenerator fm_gen(
                system, two_e_ie_factory, integral_threshold);

            if (!H_dd_vector.empty()) {
                std::vector<la::Tensor3> fakeP(2);
                makePseudoDensityMatrix(H_dd_vector, fakeP);
                fm_gen.set_density_matrix(fakeP);
            }

            std::vector<Eigen::VectorXd> h_vector;
            for (const Double& d : H_dd_vector)
                h_vector.push_back(couplings(
                    d.first.first, d.first.second, fm_gen, mo_one_e_int_gen));

            // A state couples with a double excitation D if |<state|H|D>| is
            // above this. Without the threshold the numerical noise would
            // couple states of different symmetries.
            const double coupling_threshold = 1e-3;

            unsigned no_coupled_states = 0;

            for (Eigen::Index n = 0; n < energies.size(); ++n) {
                const double omega = energies(n);

                // the double excitations in the window of this state,
                // starting with the nearest one
                const auto distance = [&](std::size_t k) {
                    return std::abs(H_dd_vector[k].second - omega);
                };

                std::vector<std::size_t> candidates;
                for (std::size_t k = 0; k < H_dd_vector.size(); ++k)
                    if (distance(k) <= delta)
                        candidates.push_back(k);

                std::stable_sort(candidates.begin(),
                                 candidates.end(),
                                 [&](std::size_t k1, std::size_t k2) {
                                     return distance(k1) < distance(k2);
                                 });

                for (std::size_t k : candidates) {
                    const Double& d = H_dd_vector[k];
                    const Eigen::VectorXd& h = h_vector[k];

                    if (std::abs(h.dot(tddft_coeffs.col(n))) <=
                        coupling_threshold)
                        continue;

                    const std::size_t j = d.first.first;
                    const std::size_t b = d.first.second;

                    // this state counts
                    if (++no_coupled_states < state)
                        break;

                    m_dress_matrix.emplace(h, omega - d.second);
                    m_H_dd = d.second;
                    m_omega = omega;
                    m_state = tddft_coeffs.col(n);

                    const std::string excitation =
                        std::to_string(j + 1) + "->" +
                        std::to_string(b + no_occ + 1);

                    io::Log::instance().write(io::Logger::NORMAL,
                                              "state to dress",
                                              std::size_t(n + 1));
                    io::Log::instance().write(io::Logger::NORMAL,
                                              "dressed with double excitation",
                                              excitation + "," + excitation);
                    return;
                }
            }

            io::Log::instance().write(
                io::Logger::TERSE,
                "no state to dress",
                std::to_string(no_coupled_states) +
                    " states couple with a double excitation within "
                    "dress_delta_energy, dress_state is " +
                    std::to_string(state));
        }

        // The Slater-Condon rules give, for D = j,j -> b,b,
        //
        //     <S(i -> a)|H|D> = sqrt(2) [delta_ij (ab|bj) - delta_ab (ij|jb)
        //                                + delta_ij delta_ab F_jb],
        //
        // where F is the Fock matrix of the Hartree-Fock theory made of the
        // ground-state orbitals. F_jb vanishes for the Hartree-Fock orbitals,
        // but not for the Kohn-Sham ones.
        Eigen::VectorXd Dress::couplings(
            std::size_t j,
            std::size_t b,
            const core::PseudoFockMultiMatrixGenerator& fm_gen,
            const MOOneEIntGenerator& mo_one_e_int_gen) const
        {
            const Eigen::MatrixXd K_j = -fm_gen.exchange_matrix(
                m_ia2fakePind.at(j), core::SPIN_ALPHA);
            const Eigen::MatrixXd K_b = -fm_gen.exchange_matrix(
                m_ia2fakePind.at(b + no_occ), core::SPIN_ALPHA);

            const Eigen::VectorXd C_j = m_mo_coeffs.col(la::idx(j));
            const Eigen::VectorXd C_b = m_mo_coeffs.col(la::idx(b + no_occ));

            // (pj|jb) and (pb|bj) for all orbitals p
            const Eigen::VectorXd pjjb = m_mo_coeffs.transpose() * (K_j * C_b);
            const Eigen::VectorXd pbbj = m_mo_coeffs.transpose() * (K_b * C_j);

            // the two-electron part of F
            const Eigen::MatrixXd G =
                fm_gen.coulomb_matrix(m_ground_state_fakePind) +
                fm_gen.exchange_matrix(m_ground_state_fakePind,
                                       core::SPIN_ALPHA);

            const auto ia = [this](std::size_t i, std::size_t a) {
                return la::idx((i - no_frozen) * no_virt + a);
            };

            Eigen::VectorXd h =
                Eigen::VectorXd::Zero(la::idx((no_occ - no_frozen) * no_virt));

            for (std::size_t a = 0; a < no_virt; ++a)
                h(ia(j, a)) += pbbj(la::idx(a + no_occ));

            for (std::size_t i = no_frozen; i < no_occ; ++i)
                h(ia(i, b)) -= pjjb(la::idx(i));

            h(ia(j, b)) +=
                mo_one_e_int_gen.value(j, b + no_occ) + C_j.dot(G * C_b);

            return std::sqrt(2.0) * h;
        }

        Eigen::Index Dress::find_state(const Eigen::MatrixXd& new_coeffs) const
        {
            Eigen::Index n = 0;
            (new_coeffs.transpose() * m_state).cwiseAbs().maxCoeff(&n);

            return n;
        }

        void Dress::update_dress(const Eigen::VectorXd& new_tddft_energies,
                                 const Eigen::MatrixXd& new_coeffs)
        {
            assert(is_active());

            const Eigen::Index n = find_state(new_coeffs);

            m_omega = new_tddft_energies(n);
            m_dress_matrix->set_denominator(m_omega - m_H_dd);
        }
    }
}
