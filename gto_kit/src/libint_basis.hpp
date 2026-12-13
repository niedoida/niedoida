/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GTO_KIT_LIBINT_BASIS_HPP
#define NIEDOIDA_GTO_KIT_LIBINT_BASIS_HPP

// Private to gto_kit: translation of niedoida basis sets into libint
// shells.  Only the libint_*.cpp sources include this header, so libint's
// headers never leak into the rest of the code base.

#include <algorithm>
#include <cstddef>
#include <vector>

#include <libint2.hpp>

#include "core_kit/basis_set.hpp"

#if defined(LIBINT_SHGSHELL_ORDERING) &&                                       \
    defined(LIBINT_SHGSHELL_ORDERING_STANDARD) &&                              \
    LIBINT_SHGSHELL_ORDERING != LIBINT_SHGSHELL_ORDERING_STANDARD &&           \
    (LIBINT_MAJOR_VERSION < 2 ||                                               \
     (LIBINT_MAJOR_VERSION == 2 && LIBINT_MINOR_VERSION < 8))
// Before 2.8 the solid harmonics ordering is fixed when libint is
// configured; later versions select it at run time (see
// ensure_initialized).
#    error                                                                     \
        "niedoida needs libint configured with the standard solid harmonics ordering (LIBINT2_SHGAUSS_ORDERING=standard)"
#endif

namespace niedoida {
    namespace gto {
        namespace libint {
            /* A niedoida shell may hold several contractions sharing the
               exponents: SP shells, or general contractions as in the
               MOLCAS basis sets, where every contraction of a given l runs
               over the same primitives.  libint's engines only accept
               shells with a single contraction, so each niedoida shell
               ("block") is split into "units":

               - a contraction of its own (segmented basis sets, or the s
                 and the p part of an SP shell) becomes one contracted
                 libint shell;
               - contractions of the same l that share primitives (general
                 contraction) become one unit holding one libint shell per
                 primitive, plus the contraction matrix.  Integrals over
                 the primitives are computed once and contracted
                 afterwards, instead of being recomputed for each
                 contraction.

               The functions of a block keep the order of core::Shell::l(),
               exactly as in the built-in OS1 engine.  Other conventions
               match the OS1 engine as well:
               - functions with l >= 2 are real solid harmonics, ordered
                 m = -l, ..., l (libint's "standard" ordering, the same
                 transformation as gto_kit's cartesian_to_spherical);
               - p functions are ordered x, y, z, so p shells are given to
                 libint as cartesian shells;
               - primitives are unit-normalized, but contracted functions
                 are NOT renormalized: the contraction coefficients are
                 used as given in the basis set file. */
            struct Unit {
                std::vector<libint2::Shell> shells;
                // coeffs(c, p): weight of shells[p] in the c-th contraction
                // of the unit
                Eigen::MatrixXd coeffs;
                // offset of the c-th contraction within the block
                std::vector<unsigned> offsets;
                unsigned nfunc; // functions per contraction, 2l + 1
            };

            struct ShellBlock {
                std::vector<Unit> units;
                unsigned size;      // no of functions
                unsigned bf_offset; // first function in the basis set
            };

            struct Basis {
                std::vector<ShellBlock> blocks; // same order as OS1 shells
                std::size_t max_nprim = 0;
                int max_l = 0;
                unsigned nbf = 0;
            };

            // `max_supported_l` is the highest angular momentum the
            // libint build supports for the integrals the basis set will
            // be used for (one of the LIBINT2_MAX_AM_* macros); a basis
            // set exceeding it is rejected with a clear message instead
            // of failing inside libint.
            Basis make_basis(const core::BasisSet&, int max_supported_l);

            // Calls libint2::initialize() once per process and selects
            // the standard solid harmonics ordering.
            void ensure_initialized();

            // Adds the libint result `r` for the primitive/contracted
            // shells (p1, p2, p3, p4) of units U1..U4, weighted by the
            // contraction coefficients, to the block buffer `out`.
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
                              double* out);

            /* block_integrals() computes the integrals of one shell set (a
               pair, triple or quartet of blocks) into a row-major buffer
               over the blocks' functions, the layout niedoida's requests
               use.  `compute` is called with libint shells and returns
               libint's result pointer (null when libint screened the
               shell set out). */

            template <typename Compute>
            void block_integrals(const ShellBlock& B1,
                                 const ShellBlock& B2,
                                 Compute&& compute,
                                 double* out)
            {
                const unsigned N2 = B2.size;
                std::fill_n(out, B1.size * N2, 0.0);

                for (const Unit& U1 : B1.units)
                    for (const Unit& U2 : B2.units) {
                        const unsigned n1 = U1.nfunc, n2 = U2.nfunc;
                        for (std::size_t p1 = 0; p1 < U1.shells.size(); ++p1)
                            for (std::size_t p2 = 0; p2 < U2.shells.size();
                                 ++p2) {
                                const double* r =
                                    compute(U1.shells[p1], U2.shells[p2]);
                                if (!r)
                                    continue;
                                for (Eigen::Index c1 = 0; c1 < U1.coeffs.rows();
                                     ++c1)
                                    for (Eigen::Index c2 = 0;
                                         c2 < U2.coeffs.rows();
                                         ++c2) {
                                        const double w = U1.coeffs(c1, p1) *
                                                         U2.coeffs(c2, p2);
                                        if (w == 0)
                                            continue;
                                        const unsigned o1 = U1.offsets[c1];
                                        const unsigned o2 = U2.offsets[c2];
                                        for (unsigned i = 0; i < n1; ++i) {
                                            double* d =
                                                out + (o1 + i) * N2 + o2;
                                            const double* s = r + i * n2;
                                            for (unsigned j = 0; j < n2; ++j)
                                                d[j] += w * s[j];
                                        }
                                    }
                            }
                    }
            }

            template <typename Compute>
            void block_integrals(const ShellBlock& B1,
                                 const ShellBlock& B2,
                                 const ShellBlock& B3,
                                 Compute&& compute,
                                 double* out)
            {
                const unsigned N2 = B2.size, N3 = B3.size;
                std::fill_n(out, B1.size * N2 * N3, 0.0);

                for (const Unit& U1 : B1.units)
                    for (const Unit& U2 : B2.units)
                        for (const Unit& U3 : B3.units) {
                            const unsigned n1 = U1.nfunc, n2 = U2.nfunc,
                                           n3 = U3.nfunc;
                            for (std::size_t p1 = 0; p1 < U1.shells.size();
                                 ++p1)
                                for (std::size_t p2 = 0; p2 < U2.shells.size();
                                     ++p2)
                                    for (std::size_t p3 = 0;
                                         p3 < U3.shells.size();
                                         ++p3) {
                                        const double* r =
                                            compute(U1.shells[p1],
                                                    U2.shells[p2],
                                                    U3.shells[p3]);
                                        if (!r)
                                            continue;
                                        for (Eigen::Index c1 = 0;
                                             c1 < U1.coeffs.rows();
                                             ++c1)
                                            for (Eigen::Index c2 = 0;
                                                 c2 < U2.coeffs.rows();
                                                 ++c2)
                                                for (Eigen::Index c3 = 0;
                                                     c3 < U3.coeffs.rows();
                                                     ++c3) {
                                                    const double w =
                                                        U1.coeffs(c1, p1) *
                                                        U2.coeffs(c2, p2) *
                                                        U3.coeffs(c3, p3);
                                                    if (w == 0)
                                                        continue;
                                                    const unsigned o1 =
                                                        U1.offsets[c1];
                                                    const unsigned o2 =
                                                        U2.offsets[c2];
                                                    const unsigned o3 =
                                                        U3.offsets[c3];
                                                    const double* s = r;
                                                    for (unsigned i = 0; i < n1;
                                                         ++i)
                                                        for (unsigned j = 0;
                                                             j < n2;
                                                             ++j, s += n3) {
                                                            double* d =
                                                                out +
                                                                ((o1 + i) * N2 +
                                                                 o2 + j) *
                                                                    N3 +
                                                                o3;
                                                            for (unsigned k = 0;
                                                                 k < n3;
                                                                 ++k)
                                                                d[k] +=
                                                                    w * s[k];
                                                        }
                                                }
                                    }
                        }
            }

            template <typename Compute>
            void block_integrals(const ShellBlock& B1,
                                 const ShellBlock& B2,
                                 const ShellBlock& B3,
                                 const ShellBlock& B4,
                                 Compute&& compute,
                                 double* out)
            {
                const unsigned N2 = B2.size, N3 = B3.size, N4 = B4.size;
                std::fill_n(out, B1.size * N2 * N3 * N4, 0.0);

                for (const Unit& U1 : B1.units)
                    for (const Unit& U2 : B2.units)
                        for (const Unit& U3 : B3.units)
                            for (const Unit& U4 : B4.units) {
                                const unsigned n1 = U1.nfunc, n2 = U2.nfunc,
                                               n3 = U3.nfunc, n4 = U4.nfunc;
                                for (std::size_t p1 = 0; p1 < U1.shells.size();
                                     ++p1)
                                    for (std::size_t p2 = 0;
                                         p2 < U2.shells.size();
                                         ++p2)
                                        for (std::size_t p3 = 0;
                                             p3 < U3.shells.size();
                                             ++p3)
                                            for (std::size_t p4 = 0;
                                                 p4 < U4.shells.size();
                                                 ++p4) {
                                                const double* r =
                                                    compute(U1.shells[p1],
                                                            U2.shells[p2],
                                                            U3.shells[p3],
                                                            U4.shells[p4]);
                                                if (!r)
                                                    continue;
                                                accumulate_4(U1,
                                                             U2,
                                                             U3,
                                                             U4,
                                                             p1,
                                                             p2,
                                                             p3,
                                                             p4,
                                                             n1,
                                                             n2,
                                                             n3,
                                                             n4,
                                                             N2,
                                                             N3,
                                                             N4,
                                                             r,
                                                             out);
                                            }
                            }
            }
        }
    }
}

#endif
