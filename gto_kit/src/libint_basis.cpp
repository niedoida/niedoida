/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "libint_basis.hpp"

#include <array>
#include <cmath>
#include <map>
#include <mutex>
#include <numbers>
#include <stdexcept>
#include <string>

namespace niedoida {
    namespace gto {
        namespace libint {
            namespace {
                // Normalization constant of the primitive x^l exp(-a r^2),
                // the convention libint (and gto_kit's spherical
                // transformation) builds on.
                double primitive_norm(unsigned l, double a)
                {
                    double df = 1; // (2l - 1)!!, 1 for l = 0
                    for (unsigned k = 3; k < 2 * l; k += 2)
                        df *= k;
                    const double two_a = 2 * a;
                    return std::sqrt(std::pow(2.0, l) *
                                     std::pow(two_a, l + 1.5) /
                                     (std::pow(std::numbers::pi, 1.5) * df));
                }

                libint2::Shell make_shell(unsigned l,
                                          libint2::svector<double> alpha,
                                          libint2::svector<double> coeffs,
                                          const std::array<double, 3>& origin)
                {
                    // p functions stay cartesian (x, y, z), see
                    // libint_basis.hpp
                    const bool pure = l >= 2;
                    return libint2::Shell(
                        std::move(alpha),
                        libint2::svector<libint2::Shell::Contraction>{
                            {static_cast<int>(l), pure, std::move(coeffs)}},
                        origin,
                        false); // normalization already embedded
                }
            }

            void ensure_initialized()
            {
                static std::once_flag flag;
                std::call_once(flag, [] {
#if LIBINT_MAJOR_VERSION > 2 ||                                                \
    (LIBINT_MAJOR_VERSION == 2 && LIBINT_MINOR_VERSION >= 8)
                    libint2::set_solid_harmonics_ordering(
                        libint2::SHGShellOrdering_Standard);
#endif
                    libint2::initialize();
                });
            }

            Basis make_basis(const core::BasisSet& bs, int max_supported_l)
            {
                Basis basis;

                for (const core::AtomicBasisSet* abs : bs.atomic_basis_sets()) {
                    const Eigen::Vector3d& r = abs->atom().coords;
                    const std::array<double, 3> origin = {r[0], r[1], r[2]};

                    for (const core::Shell* shell : abs->valence_shells()) {
                        const Eigen::VectorXd& exps = shell->primitive_exps();
                        const Eigen::MatrixXd& coeffs =
                            shell->contraction_coeffs();
                        const std::vector<unsigned>& ls = shell->l();
                        const unsigned np = exps.size();

                        ShellBlock block;
                        block.size = 0;
                        block.bf_offset = basis.nbf;

                        // offsets of the contractions within the block
                        std::vector<unsigned> offsets;
                        for (unsigned l : ls) {
                            if (static_cast<int>(l) > max_supported_l)
                                throw std::runtime_error(
                                    "libint integral engine: the basis set "
                                    "has functions with l = " +
                                    std::to_string(l) +
                                    ", but libint was built only up to l = " +
                                    std::to_string(max_supported_l) +
                                    " for these integrals");
                            offsets.push_back(block.size);
                            block.size += 2 * l + 1;
                        }

                        // contractions grouped by l, in order of appearance
                        std::map<unsigned, std::vector<unsigned>> by_l;
                        for (unsigned c = 0; c < ls.size(); ++c)
                            by_l[ls[c]].push_back(c);

                        for (const auto& [l, cs] : by_l) {
                            // primitives used by the contractions
                            std::vector<unsigned> used;
                            std::size_t nonzero = 0;
                            for (unsigned q = 0; q < np; ++q) {
                                bool any = false;
                                for (unsigned c : cs)
                                    if (coeffs(c, q) != 0) {
                                        any = true;
                                        ++nonzero;
                                    }
                                if (any)
                                    used.push_back(q);
                            }

                            if (used.empty())
                                throw std::runtime_error(
                                    "libint integral engine: basis set "
                                    "contraction with all coefficients "
                                    "equal to zero");

                            // A general contraction pays off when the
                            // contractions share primitives: computing the
                            // primitive integrals once is cheaper than
                            // repeating them for every contraction.
                            const bool general =
                                cs.size() > 1 && nonzero > used.size();

                            if (general) {
                                Unit u;
                                u.nfunc = 2 * l + 1;
                                u.coeffs.resize(cs.size(), used.size());
                                for (std::size_t i = 0; i < cs.size(); ++i) {
                                    u.offsets.push_back(offsets[cs[i]]);
                                    for (std::size_t p = 0; p < used.size();
                                         ++p)
                                        u.coeffs(i, p) = coeffs(cs[i], used[p]);
                                }
                                for (unsigned q : used)
                                    u.shells.push_back(
                                        make_shell(l,
                                                   {exps[q]},
                                                   {primitive_norm(l, exps[q])},
                                                   origin));
                                block.units.push_back(std::move(u));
                            } else {
                                for (unsigned c : cs) {
                                    libint2::svector<double> alpha, coef;
                                    for (unsigned q = 0; q < np; ++q)
                                        if (coeffs(c, q) != 0) {
                                            alpha.push_back(exps[q]);
                                            coef.push_back(
                                                coeffs(c, q) *
                                                primitive_norm(l, exps[q]));
                                        }
                                    if (alpha.empty())
                                        throw std::runtime_error(
                                            "libint integral engine: basis "
                                            "set contraction with all "
                                            "coefficients equal to zero");

                                    Unit u;
                                    u.nfunc = 2 * l + 1;
                                    u.coeffs = Eigen::MatrixXd::Ones(1, 1);
                                    u.offsets.push_back(offsets[c]);
                                    u.shells.push_back(
                                        make_shell(l,
                                                   std::move(alpha),
                                                   std::move(coef),
                                                   origin));
                                    block.units.push_back(std::move(u));
                                }
                            }
                        }

                        for (const Unit& u : block.units)
                            for (const libint2::Shell& s : u.shells) {
                                basis.max_nprim =
                                    std::max(basis.max_nprim, s.nprim());
                                basis.max_l =
                                    std::max(basis.max_l, s.contr[0].l);
                            }

                        basis.nbf += block.size;
                        basis.blocks.push_back(std::move(block));
                    }
                }

                return basis;
            }

            void accumulate_4(const Unit& U1,
                              const Unit& U2,
                              const Unit& U3,
                              const Unit& U4,
                              std::size_t p1,
                              std::size_t p2,
                              std::size_t p3,
                              std::size_t p4,
                              unsigned n1,
                              unsigned n2,
                              unsigned n3,
                              unsigned n4,
                              unsigned N2,
                              unsigned N3,
                              unsigned N4,
                              const double* r,
                              double* out)
            {
                for (Eigen::Index c1 = 0; c1 < U1.coeffs.rows(); ++c1) {
                    const double w1 = U1.coeffs(c1, p1);
                    if (w1 == 0)
                        continue;
                    const unsigned o1 = U1.offsets[c1];
                    for (Eigen::Index c2 = 0; c2 < U2.coeffs.rows(); ++c2) {
                        const double w2 = w1 * U2.coeffs(c2, p2);
                        if (w2 == 0)
                            continue;
                        const unsigned o2 = U2.offsets[c2];
                        for (Eigen::Index c3 = 0; c3 < U3.coeffs.rows(); ++c3) {
                            const double w3 = w2 * U3.coeffs(c3, p3);
                            if (w3 == 0)
                                continue;
                            const unsigned o3 = U3.offsets[c3];
                            for (Eigen::Index c4 = 0; c4 < U4.coeffs.rows();
                                 ++c4) {
                                const double w = w3 * U4.coeffs(c4, p4);
                                if (w == 0)
                                    continue;
                                const unsigned o4 = U4.offsets[c4];
                                const double* s = r;
                                for (unsigned i = 0; i < n1; ++i)
                                    for (unsigned j = 0; j < n2; ++j)
                                        for (unsigned k = 0; k < n3;
                                             ++k, s += n4) {
                                            double* d =
                                                out +
                                                (((o1 + i) * N2 + o2 + j) * N3 +
                                                 o3 + k) *
                                                    N4 +
                                                o4;
                                            for (unsigned l = 0; l < n4; ++l)
                                                d[l] += w * s[l];
                                        }
                            }
                        }
                    }
                }
            }
        }
    }
}
