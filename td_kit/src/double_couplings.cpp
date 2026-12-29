/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/double_excitations.hpp"

#include "core_kit/symmetry_data.hpp"
#include "misc_kit/linear_algebra.hpp"

#include <cmath>

namespace la = niedoida::la;

namespace {
    using namespace niedoida;
    using td::DoubleCouplings;

    bool has_two_singlets(const DoubleCouplings::Configuration& d)
    {
        return d.first.first != d.second.first &&
               d.first.second != d.second.second;
    }

    // i -> b, j -> a from i -> a, j -> b
    DoubleCouplings::Configuration
    exchanged(const DoubleCouplings::Configuration& d)
    {
        return {{d.first.first, d.second.second},
                {d.second.first, d.first.second}};
    }
}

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
            m_system(system),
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

            const auto add_singles = [this](const Configuration& d) {
                m_density_of_single[d.first] = 0;
                m_density_of_single[d.second] = 0;
            };

            for (const Configuration& d : configurations) {
                add_singles(d);
                if (has_two_singlets(d))
                    add_singles(exchanged(d));
            }

            // The couplings need the integrals (pq|jb), i.e. the Coulomb
            // matrix of the transition density of each single excitation
            // j -> b, and the Fock matrix of the ground state.
            std::vector<la::Tensor3> densities(2);
            for (la::Tensor3& p : densities)
                p.resize(m_mo_coeffs.rows(),
                         m_mo_coeffs.rows(),
                         la::idx(m_density_of_single.size() + 1));

            const auto set_density = [&](std::size_t k,
                                         const Eigen::MatrixXd& P) {
                la::slice(densities[core::SPIN_ALPHA], la::idx(k)) = P;
                la::slice(densities[core::SPIN_BETA], la::idx(k)) = P;
            };

            std::size_t k = 0;
            for (auto& [single, density] : m_density_of_single) {
                density = k++;

                // half of the symmetrized density for each spin
                const Eigen::MatrixXd P =
                    m_mo_coeffs.col(la::idx(single.first)) *
                    m_mo_coeffs.col(la::idx(single.second + m_no_occ))
                        .transpose();
                set_density(density, (P + P.transpose()) / 4);
            }

            const Eigen::MatrixXd C_occ =
                m_mo_coeffs.leftCols(la::idx(m_no_occ));
            m_ground_state_density = k;
            set_density(m_ground_state_density, C_occ * C_occ.transpose());

            m_fm_gen.set_density_matrix(densities);
        }

        // The matrix elements between the singlets and |k -> c> of one spin
        // follow from the Slater-Condon rules. x(ia,jb) of
        // DoubleCouplings::Term is that of |k_alpha -> c_alpha> and
        // |i_alpha -> a_alpha, j_beta -> b_beta>. F_jb vanishes for the
        // Hartree-Fock orbitals, but not for the Kohn-Sham ones.
        Eigen::VectorXd DoubleCouplings::half(const Single& s1,
                                              const Single& s2) const
        {
            const auto [i, a] = s1;
            const auto [j, b] = s2;

            const Eigen::MatrixXd J =
                m_fm_gen.coulomb_matrix(m_density_of_single.at(s2));

            // (pi|jb) and (pa|jb) for all orbitals p
            const Eigen::VectorXd pijb =
                m_mo_coeffs.transpose() * (J * m_mo_coeffs.col(la::idx(i)));
            const Eigen::VectorXd pajb =
                m_mo_coeffs.transpose() *
                (J * m_mo_coeffs.col(la::idx(a + m_no_occ)));

            // the two-electron part of F
            const Eigen::MatrixXd G =
                m_fm_gen.coulomb_matrix(m_ground_state_density) +
                m_fm_gen.exchange_matrix(m_ground_state_density,
                                         core::SPIN_ALPHA);

            const auto kc = [this](std::size_t k, std::size_t c) {
                return la::idx((k - m_no_frozen) * m_no_virt + c);
            };

            Eigen::VectorXd x = Eigen::VectorXd::Zero(
                la::idx((m_no_occ - m_no_frozen) * m_no_virt));

            for (std::size_t c = 0; c < m_no_virt; ++c)
                x(kc(i, c)) += pajb(la::idx(c + m_no_occ));

            for (std::size_t k = m_no_frozen; k < m_no_occ; ++k)
                x(kc(k, a)) -= pijb(la::idx(k));

            x(kc(i, a)) += m_mo_one_e_int_gen.value(j, b + m_no_occ) +
                           m_mo_coeffs.col(la::idx(j)).dot(
                               G * m_mo_coeffs.col(la::idx(b + m_no_occ)));

            return x;
        }

        // With y(ia,jb) = x(ia,jb) + x(jb,ia) the couplings of the
        // normalized singlets are
        //
        //     y(ia,ia) / sqrt(2)                      for i,i -> a,a,
        //     y(ia,jb)                                if i = j or a = b,
        //     [2 y(ia,jb) - y(ib,ja)] / sqrt(2)       for two singlets,
        //     sqrt(3/2) y(ib,ja)                      for two triplets.
        std::vector<std::vector<DoubleCouplings::Term>>
        DoubleCouplings::expansion(const Configuration& d)
        {
            const auto [s1, s2] = d;

            if (s1 == s2)
                return {{{std::sqrt(2.0), s1, s1}}};

            if (!has_two_singlets(d))
                return {{{1, s1, s2}, {1, s2, s1}}};

            const auto [x1, x2] = exchanged(d);
            const double c1 = std::sqrt(2.0);
            const double c2 = -std::sqrt(0.5);
            const double c3 = std::sqrt(1.5);

            return {{{c1, s1, s2}, {c1, s2, s1}, {c2, x1, x2}, {c2, x2, x1}},
                    {{c3, x1, x2}, {c3, x2, x1}}};
        }

        std::vector<Eigen::VectorXd>
        DoubleCouplings::operator()(const Configuration& d) const
        {
            std::map<Configuration, Eigen::VectorXd> x;
            std::vector<Eigen::VectorXd> h;

            for (const std::vector<Term>& singlet : expansion(d)) {
                h.push_back(Eigen::VectorXd::Zero(
                    la::idx((m_no_occ - m_no_frozen) * m_no_virt)));
                for (const auto& [coefficient, s1, s2] : singlet) {
                    if (!x.contains({s1, s2}))
                        x[{s1, s2}] = half(s1, s2);
                    h.back() += coefficient * x[{s1, s2}];
                }
            }

            return h;
        }

        std::size_t DoubleCouplings::irrep(const Configuration& d) const
        {
            const core::SymmetryData* symmetry = m_system->scf_symmetry.get();
            if (!symmetry)
                return 0;

            Eigen::MatrixXd C(m_mo_coeffs.rows(), 4);
            C << m_mo_coeffs.col(la::idx(d.first.first)),
                m_mo_coeffs.col(la::idx(d.first.second + m_no_occ)),
                m_mo_coeffs.col(la::idx(d.second.first)),
                m_mo_coeffs.col(la::idx(d.second.second + m_no_occ));

            std::size_t product = 0;
            for (const std::size_t mo : symmetry->orbital_irreps(C))
                product = symmetry->irrep_product(product, mo);
            return product;
        }
    }
}
