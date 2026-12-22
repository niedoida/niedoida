/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/dress.hpp"
#include "io_kit/log.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace td {

        void Dress::getHdd(
            std::vector<Double>& H_dd_vector,
            const double double_excitation_min_energy,
            const double double_excitation_max_energy,
            const Eigen::VectorXd& eps)
        {

            // I - poszukiwanie wzbudzen podwojnych o energiach od
            // double_excitation_min_energy do double_excitation_max_energy
            for (std::size_t j = no_occ; j > no_frozen; --j) {
                for (std::size_t b = 0; b < no_virt; ++b) {
                    // koniecznosc wywolywania [j-1]-tego elementu
                    const double H_dd = 2 * (eps(b + no_occ) - eps(j - 1));

                    if (H_dd < double_excitation_min_energy) {
                        continue;
                    }

                    if (H_dd > double_excitation_max_energy) {
                        break;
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
            unsigned state) :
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
                   eps);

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

            unsigned no_coupled_states = 0;

            for (Eigen::Index n = 0; n < energies.size(); ++n) {
                const double omega = energies(n);

                // the double excitations in the window of this state,
                // starting with the nearest one
                std::vector<Double> candidates;
                for (const Double& d : H_dd_vector)
                    if (std::abs(d.second - omega) <= delta)
                        candidates.push_back(d);

                std::stable_sort(candidates.begin(),
                                 candidates.end(),
                                 [omega](const Double& d1, const Double& d2) {
                                     return std::abs(d1.second - omega) <
                                            std::abs(d2.second - omega);
                                 });

                for (const Double& d : candidates) {
                    const std::size_t j = d.first.first;
                    const std::size_t b = d.first.second;

                    const Eigen::VectorXd h = couplings(
                        j, b, tddft_coeffs.col(n), fm_gen, mo_one_e_int_gen);

                    if (h.isZero(0))
                        continue;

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
            const Eigen::VectorXd& c,
            const core::PseudoFockMultiMatrixGenerator& fm_gen,
            const MOOneEIntGenerator& mo_one_e_int_gen) const
        {
            const double coefficient_threshold = 5e-2;
            const double coupling_threshold = 1e-5;

            const Eigen::MatrixXd K_j = -fm_gen.exchange_matrix(
                m_ia2fakePind.at(j), core::SPIN_ALPHA);
            const Eigen::MatrixXd K_b = -fm_gen.exchange_matrix(
                m_ia2fakePind.at(b + no_occ), core::SPIN_ALPHA);

            const Eigen::VectorXd C_j = m_mo_coeffs.col(la::idx(j));
            const Eigen::VectorXd C_b = m_mo_coeffs.col(la::idx(b + no_occ));

            // (pj|jb) and (pb|bj) for all orbitals p
            const Eigen::VectorXd pjjb = m_mo_coeffs.transpose() * (K_j * C_b);
            const Eigen::VectorXd pbbj = m_mo_coeffs.transpose() * (K_b * C_j);

            Eigen::VectorXd h = Eigen::VectorXd::Zero(c.size());

            for (std::size_t i = no_frozen; i < no_occ; ++i)
                for (std::size_t a = 0; a < no_virt; ++a) {
                    const Eigen::Index ia =
                        la::idx((i - no_frozen) * no_virt + a);

                    if (std::abs(c(ia)) <= coefficient_threshold)
                        continue;

                    double v = 0;

                    if (i == j)
                        v += pbbj(la::idx(a + no_occ));

                    if (a == b)
                        v -= pjjb(la::idx(i));

                    if (i == j && a == b) {
                        const Eigen::MatrixXd G =
                            fm_gen.coulomb_matrix(m_ground_state_fakePind) +
                            fm_gen.exchange_matrix(m_ground_state_fakePind,
                                                   core::SPIN_ALPHA);

                        v += mo_one_e_int_gen.value(j, b + no_occ) +
                             C_j.dot(G * C_b);
                    }

                    v *= std::sqrt(2.0);

                    if (std::abs(v) > coupling_threshold)
                        h(ia) = v;
                }

            return h;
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
            m_state = new_coeffs.col(n);
            m_dress_matrix->set_denominator(m_omega - m_H_dd);
        }
    }
}
