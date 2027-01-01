/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "compat_kit/molden_file_builder.hpp"

#include "core_kit/core_utils.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <ostream>

namespace niedoida {
    namespace compat {
        namespace {
            // The self-overlap of a contraction, whose coefficients refer to
            // normalized primitives
            double self_overlap(unsigned l,
                                const Eigen::VectorXd& exps,
                                const Eigen::VectorXd& coeffs)
            {
                double s = 0;
                for (Eigen::Index i = 0; i < exps.size(); ++i)
                    for (Eigen::Index j = 0; j < exps.size(); ++j)
                        s += coeffs(i) * coeffs(j) *
                             std::pow(2 * std::sqrt(exps(i) * exps(j)) /
                                          (exps(i) + exps(j)),
                                      l + 1.5);
                return s;
            }

            // A basis function of the file: its index in the basis set, and
            // its norm there (in the file it is normalized)
            struct AO {
                std::size_t index;
                double norm;
            };
        }

        MoldenFileBuilder::MoldenFileBuilder(
            std::shared_ptr<const core::System> system) :
            m_system(system)
        {
        }

        void MoldenFileBuilder::add_scf_step(double energy,
                                             const Eigen::VectorXd& mo_energies_alpha,
                                             const Eigen::VectorXd& mo_energies_beta,
                                             const Eigen::MatrixXd& mo_coeffs_alpha,
                                             const Eigen::MatrixXd& mo_coeffs_beta,
                                             const Eigen::VectorXd& mo_occups_alpha,
                                             const Eigen::VectorXd& mo_occups_beta)
        {
            m_scf_energies.push_back(energy);
            m_mo_energies[core::SPIN_ALPHA] = mo_energies_alpha;
            m_mo_energies[core::SPIN_BETA] = mo_energies_beta;
            m_mo_coeffs[core::SPIN_ALPHA] = mo_coeffs_alpha;
            m_mo_coeffs[core::SPIN_BETA] = mo_coeffs_beta;
            m_mo_occups[core::SPIN_ALPHA] = mo_occups_alpha;
            m_mo_occups[core::SPIN_BETA] = mo_occups_beta;

            m_has_two_mo_sets = true;
        }

        void MoldenFileBuilder::add_scf_step(double energy,
                                             const Eigen::VectorXd& mo_energies,
                                             const Eigen::MatrixXd& mo_coeffs,
                                             const Eigen::VectorXd& mo_occups)
        {
            m_scf_energies.push_back(energy);
            m_mo_energies[core::SPIN_ALPHA] = mo_energies;
            m_mo_coeffs[core::SPIN_ALPHA] = mo_coeffs;
            m_mo_occups[core::SPIN_ALPHA] = mo_occups;

            m_has_two_mo_sets = false;
        }

        void MoldenFileBuilder::add_scf_step(double energy,
                                             const Eigen::VectorXd& mo_energies_alpha,
                                             const Eigen::VectorXd& mo_energies_beta,
                                             const Eigen::MatrixXd& mo_coeffs_alpha,
                                             const Eigen::MatrixXd& mo_coeffs_beta)
        {
            add_scf_step(energy,
                         mo_energies_alpha,
                         mo_energies_beta,
                         mo_coeffs_alpha,
                         mo_coeffs_beta,
                         m_system->occupations(core::SPIN_ALPHA),
                         m_system->occupations(core::SPIN_BETA));
        }

        void MoldenFileBuilder::add_scf_step(double energy,
                                             const Eigen::VectorXd& mo_energies,
                                             const Eigen::MatrixXd& mo_coeffs)
        {
            add_scf_step(energy,
                         mo_energies,
                         mo_coeffs,
                         m_system->occupations(core::SPIN_ALPHA) +
                             m_system->occupations(core::SPIN_BETA));
        }

        void MoldenFileBuilder::write(std::ostream& os)
        {
            os << "[Molden Format]\n";

            // in capitals, as in the description of the format: Avogadro 2
            // takes the coordinates to be in angstroms otherwise
            os << "[Atoms] AU\n";

            const std::size_t no_atoms = m_system->atoms.size();

            for (std::size_t a = 0; a < m_system->atoms.size(); ++a) {
                const core::Atom& atom = *m_system->atoms[a];

                os << atom.label << ' ' << a + 1 << ' '
                   << atom.isotope->element->atomic_number << ' '
                   << std::format("{:.10e} {:.10e} {:.10e}\n", atom.coords[0],
                                  atom.coords[1], atom.coords[2]);
            }

            os << "[GTO]\n";

            // Each contraction is a shell of its own: the format has no
            // generally contracted shells, and not all programs read its sp
            // shells. The contractions are normalized, as programs that read
            // the file take them to be or make them. The rows of the MO
            // coefficients are ordered and scaled to match, in AOS.
            // The primitives of the shell that a contraction does not have,
            // which have the coefficient 0, are left out. Avogadro 2 does not
            // draw contractions that begin with them.
            std::vector<AO> aos;
            std::size_t ao_index = 0;
            unsigned l_max = 0;

            for (std::size_t a = 0; a < no_atoms; ++a) {
                os << a + 1 << ' ' << 0 << '\n';

                const core::AtomicBasisSet& abs =
                    *m_system->basis_set.atomic_basis_sets()[a];

                for (const core::Shell* shell : abs.valence_shells()) {
                    const Eigen::VectorXd& exps = shell->primitive_exps();
                    l_max = std::max(l_max, shell->l_max());

                    for (std::size_t i = 0; i < shell->naive_size(); ++i) {
                        const unsigned l = shell->l()[i];
                        const Eigen::VectorXd coeffs =
                            shell->contraction_coeffs().row(i);
                        const double norm =
                            std::sqrt(self_overlap(l, exps, coeffs));

                        os << core::l_to_shell_symbol(l) << ' '
                           << (coeffs.array() != 0.0).count() << " 1.00\n";
                        for (Eigen::Index j = 0; j < exps.size(); ++j)
                            if (coeffs(j) != 0.0)
                                os << std::format("{:18.10e} {:18.10e}\n",
                                                  exps(j),
                                                  coeffs(j) / norm);

                        if (l < 2) // s; px, py, pz
                            for (unsigned m = 0; m < 2 * l + 1; ++m)
                                aos.push_back({ao_index + m, norm});
                        else { // m = 0, +1, -1, +2, -2, ...
                            aos.push_back({ao_index + l, norm});
                            for (unsigned m = 1; m <= l; ++m) {
                                aos.push_back({ao_index + l + m, norm});
                                aos.push_back({ao_index + l - m, norm});
                            }
                        }
                        ao_index += 2 * l + 1;
                    }
                }
                os << '\n';
            }

            os << "[SCFCONV]\n";

            os << "scf-first 1 THROUGH " << m_scf_energies.size() << '\n';

            for (double e : m_scf_energies)
                os << std::format("{:.10f}\n", e);

            // spherical d and f functions; g functions have their own keyword.
            // [5D] is the same, but not to Avogadro 2, which then takes 10 f
            // functions.
            os << "[5D7F]\n";
            if (l_max >= 4)
                os << "[9G]\n";

            os << "[MO]\n";

            // The space after "=" is that of the description of the format.
            // Avogadro 2 needs it: without it the energies and the occupation
            // numbers it reads are 0.
            const std::size_t no_mo = m_mo_energies[0].size();

            // Print one or two MO sets depending on the value of
            // `m_has_two_mo_sets'
            for (int s = 0; s < (m_has_two_mo_sets ? 2 : 1); ++s) {
                for (std::size_t i = 0; i < no_mo; ++i) {
                    os << " Sym= A\n";
                    os << std::format(" Ene= {:.10f}\n",
                                      m_mo_energies[s][i]);
                    os << " Spin= " << (s == 0 ? "Alpha" : "Beta") << '\n';
                    os << std::format(" Occup= {:e}\n",
                                      m_mo_occups[core::Spin(s)][i]);
                    // more than no_mo with linearly dependent functions
                    for (std::size_t j = 0; j < aos.size(); ++j)
                        os << std::format("{} {:.10e}\n", j + 1,
                                          m_mo_coeffs[s](aos[j].index, i) *
                                              aos[j].norm);
                }
            }
        }
    }
}
