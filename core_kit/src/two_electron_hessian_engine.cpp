/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/hessian_engine.hpp"

#include <cmath>
#include <numbers>
#include <stdexcept>

#include "gto_d2_kit/eri_hessian.hpp"

namespace niedoida {
    namespace core {

        OS1TwoElectronD2IntegralEngine::OS1TwoElectronD2IntegralEngine(
            std::shared_ptr<const System> system)
        {
            for (std::size_t A = 0; A < system->atoms.size(); ++A) {
                const Eigen::VectorXd& coords = system->atoms[A]->coords;
                const AtomicBasisSet& Abs =
                    *system->basis_set.atomic_basis_sets()[A];

                for (const auto& As : Abs.valence_shells()) {
                    Shell shell{
                        A, {coords[0], coords[1], coords[2]}, As->real_size(), {}};

                    for (std::size_t p = 0; p < As->l().size(); ++p) {
                        const unsigned l = As->l()[p];
                        if (l > gto_d2::eri_hessian_max_l)
                            throw std::invalid_argument(
                                "second derivatives of the electron repulsion "
                                "integrals are available up to d functions");

                        Subshell subshell{l,
                                          As->primitive_exps(),
                                          As->contraction_coeffs().row(p)};
                        for (Eigen::Index q = 0; q < subshell.coeffs.size(); ++q)
                            subshell.coeffs[q] *=
                                std::sqrt(2 / std::tgamma(1.5 + l)) *
                                std::pow(2 * subshell.exps[q], 0.75 + l / 2.0) *
                                std::sqrt((2 * l + 1) / (4 * std::numbers::pi));
                        shell.subshells.push_back(std::move(subshell));
                    }
                    _shells.push_back(std::move(shell));
                }
            }
        }

        OS1TwoElectronD2IntegralEngine::ShellPair
        OS1TwoElectronD2IntegralEngine::pair(std::size_t I, std::size_t J) const
        {
            const Shell& s1 = _shells[I];
            const Shell& s2 = _shells[J];

            const auto primitives = [](const Shell& shell, const Subshell& sub) {
                return gto_d2::Shell{sub.l,
                                     shell.r.data(),
                                     std::size_t(sub.exps.size()),
                                     sub.exps.data(),
                                     sub.coeffs.data()};
            };

            ShellPair result{s1.size, s2.size, {}};
            std::size_t offset1 = 0;
            for (const Subshell& i : s1.subshells) {
                std::size_t offset2 = 0;
                for (const Subshell& j : s2.subshells) {
                    result.subshells.push_back(
                        {offset1,
                         offset2,
                         gto_d2::ShellPair(primitives(s1, i), primitives(s2, j))});
                    offset2 += 2 * j.l + 1;
                }
                offset1 += 2 * i.l + 1;
            }
            return result;
        }

        void OS1TwoElectronD2IntegralEngine::calc(const ShellPair& IJ,
                                                  const ShellPair& KL,
                                                  double* h) const
        {
            if (IJ.subshells.size() == 1 && KL.subshells.size() == 1) {
                gto_d2::eri_hessian(
                    IJ.subshells[0].functions, KL.subshells[0].functions, h);
                return;
            }

            constexpr std::size_t no_components =
                9 * gto_d2::eri_hessian_no_blocks;
            const std::size_t size = IJ.size1 * IJ.size2 * KL.size1 * KL.size2;

            std::vector<double> buffer;
            for (const auto& ij : IJ.subshells)
                for (const auto& kl : KL.subshells) {
                    const std::size_t ni = 2 * ij.functions.l1() + 1;
                    const std::size_t nj = 2 * ij.functions.l2() + 1;
                    const std::size_t nk = 2 * kl.functions.l1() + 1;
                    const std::size_t nl = 2 * kl.functions.l2() + 1;

                    buffer.assign(no_components * ni * nj * nk * nl, 0);
                    gto_d2::eri_hessian(
                        ij.functions, kl.functions, buffer.data());

                    const double* from = buffer.data();
                    for (std::size_t m = 0; m < no_components; ++m)
                        for (std::size_t i = 0; i < ni; ++i)
                            for (std::size_t j = 0; j < nj; ++j)
                                for (std::size_t k = 0; k < nk; ++k) {
                                    double* const to =
                                        h + m * size +
                                        (((ij.offset1 + i) * IJ.size2 +
                                          ij.offset2 + j) *
                                             KL.size1 +
                                         kl.offset1 + k) *
                                            KL.size2 +
                                        kl.offset2;
                                    for (std::size_t l = 0; l < nl; ++l)
                                        to[l] += *from++;
                                }
                }
        }

        void OS1TwoElectronD2IntegralEngine::calc(std::size_t atom1,
                                                  std::size_t atom2,
                                                  std::size_t I,
                                                  std::size_t J,
                                                  std::size_t K,
                                                  std::size_t L,
                                                  double* const d2eexx,
                                                  double* const d2eexy,
                                                  double* const d2eexz,
                                                  double* const d2eeyx,
                                                  double* const d2eeyy,
                                                  double* const d2eeyz,
                                                  double* const d2eezx,
                                                  double* const d2eezy,
                                                  double* const d2eezz) const
        {
            const std::size_t atoms[4] = {_shells[I].atom,
                                          _shells[J].atom,
                                          _shells[K].atom,
                                          _shells[L].atom};

            bool has_atom1 = false;
            bool has_atom2 = false;
            bool one_center = true;
            for (const std::size_t atom : atoms) {
                has_atom1 |= atom == atom1;
                has_atom2 |= atom == atom2;
                one_center &= atom == atoms[0];
            }
            // integrals over functions on one atom do not depend on its position
            if (one_center || !has_atom1 || !has_atom2)
                return;

            const std::size_t size = _shells[I].size * _shells[J].size *
                                     _shells[K].size * _shells[L].size;
            std::vector<double> h(9 * gto_d2::eri_hessian_no_blocks * size);
            calc(I, J, K, L, h.data());

            double* const out[3][3] = {{d2eexx, d2eexy, d2eexz},
                                       {d2eeyx, d2eeyy, d2eeyz},
                                       {d2eezx, d2eezy, d2eezz}};
            for (unsigned a = 0; a < 4; ++a)
                for (unsigned b = 0; b < 4; ++b) {
                    if (atoms[a] != atom1 || atoms[b] != atom2)
                        continue;
                    const unsigned block = a <= b
                                               ? gto_d2::eri_hessian_block(a, b)
                                               : gto_d2::eri_hessian_block(b, a);
                    for (unsigned k = 0; k < 3; ++k)
                        for (unsigned l = 0; l < 3; ++l) {
                            const unsigned kl = a <= b ? 3 * k + l : 3 * l + k;
                            const double* from =
                                h.data() + (9 * block + kl) * size;
                            for (std::size_t e = 0; e < size; ++e)
                                out[k][l][e] += from[e];
                        }
                }
        }
    }
}
