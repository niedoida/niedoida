/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/os1_integral_gradient_engine.hpp"
#include "gto_d1_kit/eri_gradient.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

#include "misc_kit/special_functions.hpp"

namespace niedoida {
    namespace core {
        OS1TwoElectronIntegralGradientEngine::
            OS1TwoElectronIntegralGradientEngine(
                std::shared_ptr<const System> system,
                const TwoElectronOperator& op) :
            _operator(op),
            _r(Eigen::MatrixXd::Zero(system->atoms.size(), 3))
        {
            const unsigned no_atoms = system->atoms.size();
            for (std::size_t C = 0; C < no_atoms; ++C) {
                const Eigen::VectorXd coords = system->atoms[C]->coords;
                _r(C, 0) = coords[0];
                _r(C, 1) = coords[1];
                _r(C, 2) = coords[2];
            }

            for (std::size_t A = 0, first_Ai = 0; A < no_atoms;
                 first_Ai +=
                 system->basis_set.atomic_basis_sets()[A++]->real_size())
                _first_contraction_on_atom.push_back(first_Ai);

            for (std::size_t A = 0, first_shell = 0; A < no_atoms; ++A) {

                const AtomicBasisSet& Abs =
                    *system->basis_set.atomic_basis_sets()[A];

                _first_subshell_on_atom.push_back(first_shell);

                unsigned count_subshell = 0;

                for (std::size_t Asi = 0; Asi < Abs.valence_shells().size();
                     ++Asi)
                    for (std::size_t subshell = 0;
                         subshell < Abs.valence_shells()[Asi]->l().size();
                         ++subshell)
                        count_subshell++;

                _no_subshells_on_atom.push_back(count_subshell);

                first_shell += count_subshell;

                for (std::size_t Asi = 0; Asi < Abs.valence_shells().size();
                     ++Asi) {
                    for (std::size_t subshell = 0;
                         subshell < Abs.valence_shells()[Asi]->l().size();
                         ++subshell) {

                        // without the primitives with the coefficient 0, of
                        // which general contractions are full (each of the
                        // uncontracted functions of a cc-pVTZ shell has a
                        // single primitive of its many)
                        const Eigen::VectorXd exps =
                            Abs.valence_shells()[Asi]->primitive_exps();
                        const Eigen::VectorXd coeffs =
                            Abs.valence_shells()[Asi]
                                ->contraction_coeffs()
                                .row(subshell);
                        std::vector<Eigen::Index> used;
                        for (Eigen::Index q = 0; q < coeffs.size(); ++q)
                            if (coeffs[q] != 0)
                                used.push_back(q);

                        Subshell As = {
                            Abs.valence_shells()[Asi]->l()[subshell],
                            exps(used),
                            coeffs(used),
                            A};

                        const unsigned l = As.l;
                        for (unsigned q = 0; q < As.coeffs.size(); ++q)
                            As.coeffs[q] *=
                                std::sqrt(2 / std::tgamma(1.5 + l)) *
                                std::pow(2 * As.exps[q], 0.75 + l / 2.0) *
                                std::sqrt((2 * l + 1) / (4 * M_PI));

                        _subshells.push_back(As);
                    }
                }
            }

            for (std::size_t A = 0, first_subshell = 0; A < no_atoms; ++A) {
                const AtomicBasisSet& Abs =
                    *system->basis_set.atomic_basis_sets()[A];

                for (std::size_t Asi = 0; Asi < Abs.valence_shells().size();
                     ++Asi) {
                    _first_subshell_in_shell.push_back(first_subshell);

                    const unsigned no_subshells =
                        Abs.valence_shells()[Asi]->l().size();
                    _no_subshells_in_shell.push_back(no_subshells);
                    first_subshell += no_subshells;

                    _no_contractions_in_shell.push_back(
                        Abs.valence_shells()[Asi]->real_size());
                    _shell_atom.push_back(A);
                }
            }
        }

        void OS1TwoElectronIntegralGradientEngine::calc(const std::size_t I,
                                                        const std::size_t J,
                                                        const std::size_t K,
                                                        const std::size_t L,
                                                        double* const g) const
        {
            const std::size_t sJ = _no_contractions_in_shell[J];
            const std::size_t sK = _no_contractions_in_shell[K];
            const std::size_t sL = _no_contractions_in_shell[L];
            const std::size_t n = _no_contractions_in_shell[I] * sJ * sK * sL;
            std::fill_n(g, 12 * n, 0.0);

            // the integrals depend only on the differences of the centres
            const std::size_t A = _shell_atom[I];
            if (_shell_atom[J] == A && _shell_atom[K] == A && _shell_atom[L] == A)
                return;

            thread_local std::vector<double> t;

            std::size_t oi = 0;
            for (std::size_t i = 0; i < _no_subshells_in_shell[I]; ++i) {
                const std::size_t ii = i + _first_subshell_in_shell[I];
                const std::size_t si = 2 * _subshells[ii].l + 1;

                std::size_t oj = 0;
                for (std::size_t j = 0; j < _no_subshells_in_shell[J]; ++j) {
                    const std::size_t ji = j + _first_subshell_in_shell[J];
                    const std::size_t sj = 2 * _subshells[ji].l + 1;

                    std::size_t ok = 0;
                    for (std::size_t k = 0; k < _no_subshells_in_shell[K]; ++k) {
                        const std::size_t ki = k + _first_subshell_in_shell[K];
                        const std::size_t sk = 2 * _subshells[ki].l + 1;

                        std::size_t ol = 0;
                        for (std::size_t l = 0; l < _no_subshells_in_shell[L]; ++l) {
                            const std::size_t li = l + _first_subshell_in_shell[L];
                            const std::size_t sl = 2 * _subshells[li].l + 1;

                            const std::size_t ns = si * sj * sk * sl;
                            t.resize(12 * ns);
                            calc_subshell(ii, ji, ki, li, t.data());

                            for (std::size_t c = 0; c < 12; ++c) {
                                const double* const from = t.data() + c * ns;
                                double* const to = g + c * n;
                                for (std::size_t a = 0; a < si; ++a)
                                    for (std::size_t b = 0; b < sj; ++b)
                                        for (std::size_t e = 0; e < sk; ++e)
                                            for (std::size_t d = 0; d < sl; ++d)
                                                to[(((oi + a) * sJ + (oj + b)) * sK + (ok + e)) * sL + (ol + d)] =
                                                    from[((a * sj + b) * sk + e) * sl + d];
                            }
                            ol += sl;
                        }
                        ok += sk;
                    }
                    oj += sj;
                }
                oi += si;
            }
        }

        void OS1TwoElectronIntegralGradientEngine::atom_gradient(const std::size_t atom,
                                                                 const std::size_t I,
                                                                 const std::size_t J,
                                                                 const std::size_t K,
                                                                 const std::size_t L,
                                                                 const double* const g,
                                                                 double* const gx,
                                                                 double* const gy,
                                                                 double* const gz) const
        {
            const std::size_t n = _no_contractions_in_shell[I] * _no_contractions_in_shell[J] *
                                  _no_contractions_in_shell[K] * _no_contractions_in_shell[L];
            const std::size_t atoms[4] = {
                _shell_atom[I], _shell_atom[J], _shell_atom[K], _shell_atom[L]};
            double* const out[3] = {gx, gy, gz};
            for (std::size_t c = 0; c < 4; ++c)
                if (atoms[c] == atom)
                    for (std::size_t x = 0; x < 3; ++x) {
                        const double* const from = g + (c * 3 + x) * n;
                        double* const to = out[x];
                        for (std::size_t m = 0; m < n; ++m)
                            to[m] += from[m];
                    }
        }

        void OS1TwoElectronIntegralGradientEngine::calc(const std::size_t atom,
                                                        const std::size_t I,
                                                        const std::size_t J,
                                                        const std::size_t K,
                                                        const std::size_t L,
                                                        double* const gx,
                                                        double* const gy,
                                                        double* const gz) const
        {
            thread_local std::vector<double> g;
            g.resize(12 * _no_contractions_in_shell[I] * _no_contractions_in_shell[J] *
                     _no_contractions_in_shell[K] * _no_contractions_in_shell[L]);
            calc(I, J, K, L, g.data());
            atom_gradient(atom, I, J, K, L, g.data(), gx, gy, gz);
        }

        void OS1TwoElectronIntegralGradientEngine::calc_subshell(const std::size_t I,
                                                                 const std::size_t J,
                                                                 const std::size_t K,
                                                                 const std::size_t L,
                                                                 double* const g) const
        {
            const Subshell& As = _subshells[I];
            const Subshell& Bs = _subshells[J];
            const Subshell& Cs = _subshells[K];
            const Subshell& Ds = _subshells[L];

            const double rA[3] = {_r(As.atom, 0), _r(As.atom, 1), _r(As.atom, 2)};
            const double rB[3] = {_r(Bs.atom, 0), _r(Bs.atom, 1), _r(Bs.atom, 2)};
            const double rC[3] = {_r(Cs.atom, 0), _r(Cs.atom, 1), _r(Cs.atom, 2)};
            const double rD[3] = {_r(Ds.atom, 0), _r(Ds.atom, 1), _r(Ds.atom, 2)};

            // throws for shells beyond the kernels
            thread_local gto_d1::EriGradient eri;
            eri.start(As.l, Bs.l, Cs.l, Ds.l, rA, rB, rC, rD);

            const unsigned N = As.l + Bs.l + Cs.l + Ds.l;
            double bs[4 * gto_d1::EriGradient::max_l + 2];

            // the pairs of primitives of the bra and of the ket, without
            // those whose product is negligible: with a Gaussian product
            // factor exp(-a b / (a + b) |R1 - R2|^2) below exp(-60) = 9e-27,
            // as in gto_d2_kit's eri_hessian
            struct PrimitivePair {
                double e1, e2, c, p;
                double P[3];
            };
            const auto pairs = [](const Subshell& S1, const double* r1,
                                  const Subshell& S2, const double* r2,
                                  std::vector<PrimitivePair>& out) {
                constexpr double max_exponent = 60;
                double r12 = 0;
                for (int x = 0; x < 3; ++x)
                    r12 += (r1[x] - r2[x]) * (r1[x] - r2[x]);
                out.clear();
                for (Eigen::Index u = 0; u < S1.exps.size(); ++u)
                    for (Eigen::Index w = 0; w < S2.exps.size(); ++w) {
                        const double e1 = S1.exps[u];
                        const double e2 = S2.exps[w];
                        const double p = e1 + e2;
                        if (e1 * e2 / p * r12 > max_exponent)
                            continue;
                        PrimitivePair pair{e1, e2, S1.coeffs[u] * S2.coeffs[w], p, {}};
                        for (int x = 0; x < 3; ++x)
                            pair.P[x] = (e1 * r1[x] + e2 * r2[x]) / p;
                        out.push_back(pair);
                    }
            };
            thread_local std::vector<PrimitivePair> bra, ket;
            pairs(As, rA, Bs, rB, bra);
            pairs(Cs, rC, Ds, rD, ket);

            for (const PrimitivePair& ab : bra)
                for (const PrimitivePair& cd : ket) {
                    double PQ2 = 0;
                    for (int x = 0; x < 3; ++x)
                        PQ2 += (ab.P[x] - cd.P[x]) * (ab.P[x] - cd.P[x]);
                    const double p = ab.p;
                    const double q = cd.p;
                    const double rho = p * q / (p + q);
                    _operator.boys(N + 1, rho, rho * PQ2, ab.c * cd.c, bs);
                    eri.add(ab.e1, ab.e2, cd.e1, cd.e2, bs);
                }

            eri.get(g);
        }
    }
}
