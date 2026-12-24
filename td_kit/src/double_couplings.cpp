/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/double_excitations.hpp"

#include "misc_kit/linear_algebra.hpp"

#include <cmath>

namespace la = niedoida::la;

namespace niedoida {
    namespace td {
        DoubleCouplings::DoubleCouplings(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& mo_coeffs,
            unsigned no_frozen,
            unsigned no_deleted,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                two_e_ie_factory,
            double integral_threshold,
            const std::vector<Configuration>& configurations) :
            m_no_occ(system->no_electrons(core::SPIN_ALPHA)),
            m_no_frozen(no_frozen),
            m_no_virt(mo_coeffs.cols() - m_no_occ - no_deleted),
            m_mo_coeffs(mo_coeffs),
            m_mo_one_e_int_gen(*system, mo_coeffs),
            m_fm_gen(system, two_e_ie_factory, integral_threshold),
            m_ground_state_density(0)
        {
            if (configurations.empty())
                return;

            for (const Configuration& d : configurations) {
                m_density_of_mo[d.first] = 0;
                m_density_of_mo[d.second + m_no_occ] = 0;
            }

            // The couplings need the integrals (pd|dq), i.e. the exchange
            // matrices of the pseudo-densities of the orbitals d of the
            // configurations: one matrix for each orbital and one for the
            // ground state.
            std::vector<la::Tensor3> densities(2);
            for (la::Tensor3& p : densities)
                p.resize(m_mo_coeffs.rows(),
                         m_mo_coeffs.rows(),
                         la::idx(m_density_of_mo.size() + 1));

            const auto set_density = [&](std::size_t k,
                                         const Eigen::MatrixXd& C) {
                const Eigen::MatrixXd P = C * C.transpose();
                la::slice(densities[core::SPIN_ALPHA], la::idx(k)) = P;
                la::slice(densities[core::SPIN_BETA], la::idx(k)) = P;
            };

            std::size_t k = 0;
            for (auto& [mo, density] : m_density_of_mo) {
                density = k++;
                set_density(density, m_mo_coeffs.col(la::idx(mo)));
            }

            m_ground_state_density = k;
            set_density(m_ground_state_density,
                        m_mo_coeffs.leftCols(la::idx(m_no_occ)));

            m_fm_gen.set_density_matrix(densities);
        }

        // The Slater-Condon rules give, for D = j,j -> b,b,
        //
        //     <S(i -> a)|H|D> = sqrt(2) [delta_ij (ab|bj) - delta_ab (ij|jb)
        //                                + delta_ij delta_ab F_jb],
        //
        // where F is the Fock matrix of the Hartree-Fock theory made of the
        // ground-state orbitals. F_jb vanishes for the Hartree-Fock orbitals,
        // but not for the Kohn-Sham ones.
        Eigen::VectorXd
        DoubleCouplings::operator()(const Configuration& d) const
        {
            const auto [j, b] = d;

            const Eigen::MatrixXd K_j = -m_fm_gen.exchange_matrix(
                m_density_of_mo.at(j), core::SPIN_ALPHA);
            const Eigen::MatrixXd K_b = -m_fm_gen.exchange_matrix(
                m_density_of_mo.at(b + m_no_occ), core::SPIN_ALPHA);

            const Eigen::VectorXd C_j = m_mo_coeffs.col(la::idx(j));
            const Eigen::VectorXd C_b = m_mo_coeffs.col(la::idx(b + m_no_occ));

            // (pj|jb) and (pb|bj) for all orbitals p
            const Eigen::VectorXd pjjb = m_mo_coeffs.transpose() * (K_j * C_b);
            const Eigen::VectorXd pbbj = m_mo_coeffs.transpose() * (K_b * C_j);

            // the two-electron part of F
            const Eigen::MatrixXd G =
                m_fm_gen.coulomb_matrix(m_ground_state_density) +
                m_fm_gen.exchange_matrix(m_ground_state_density,
                                         core::SPIN_ALPHA);

            const auto ia = [this](std::size_t i, std::size_t a) {
                return la::idx((i - m_no_frozen) * m_no_virt + a);
            };

            Eigen::VectorXd h = Eigen::VectorXd::Zero(
                la::idx((m_no_occ - m_no_frozen) * m_no_virt));

            for (std::size_t a = 0; a < m_no_virt; ++a)
                h(ia(j, a)) += pbbj(la::idx(a + m_no_occ));

            for (std::size_t i = m_no_frozen; i < m_no_occ; ++i)
                h(ia(i, b)) -= pjjb(la::idx(i));

            h(ia(j, b)) +=
                m_mo_one_e_int_gen.value(j, b + m_no_occ) + C_j.dot(G * C_b);

            return std::sqrt(2.0) * h;
        }
    }
}
