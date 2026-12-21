/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks GTOValueEngine's first and second AO derivatives against central
// differences of its values and first derivatives, for s, p and SP shells
// (Pople), d shells, f and g functions and general contractions (MOLCAS),
// and its values for many points of one shell (calc_shell) against those
// for one point.

#define BOOST_TEST_MODULE gto_value_engine
#include <boost/test/included/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "compat_kit/g94_basis_set_builder.hpp"
#include "compat_kit/molcas_basis_set_builder.hpp"
#include "core_kit/periodic_table.hpp"
#include "core_kit/system.hpp"
#include "gto_kit/gto_value_engine.hpp"

namespace {
    using namespace niedoida;

    // calc_shell against calc: the values and derivatives of every shell
    // at n points, 0 at the points out of `points`, the entries for points
    // past n untouched
    void check_shells(const gto::GTOValueEngine& engine,
                      const core::BasisSet& basis_set)
    {
        constexpr std::size_t N = core::AOValueEngine::max_shell_points;
        const double untouched = 12345;

        std::vector<std::size_t> shell_sizes;
        for (const core::AtomicBasisSet* abs : basis_set.atomic_basis_sets())
            for (const core::Shell* shell : abs->valence_shells())
                shell_sizes.push_back(shell->real_size());
        const std::size_t max_shell_size =
            *std::max_element(shell_sizes.begin(), shell_sizes.end());

        std::mt19937_64 rng(11);
        std::uniform_real_distribution<double> u(-2.5, 3.0);

        double x[N], y[N], z[N];
        // array a (value, 3 first and 6 second derivatives) of function k
        // at point q: rows[(a * max_shell_size + k) * N + q]
        const std::size_t m = max_shell_size * N;
        std::vector<double> rows(10 * m);
        std::vector<double> v(max_shell_size), d(3 * max_shell_size),
            d2(6 * max_shell_size);

        std::size_t no_mismatches = 0;
        double max_error = 0;
        for (std::size_t n : {N, std::size_t(37), std::size_t(1)})
            for (unsigned order = 0; order <= 2; ++order)
                for (std::size_t s = 0; s < shell_sizes.size(); ++s) {
                    for (std::size_t q = 0; q < n; ++q) {
                        x[q] = u(rng);
                        y[q] = u(rng);
                        z[q] = u(rng);
                    }
                    // about a third of the points out of range; none for
                    // every fourth shell
                    std::uint64_t points = 0;
                    for (std::size_t q = 0; q < n; ++q)
                        if (s % 4 == 0 || rng() % 3 != 0)
                            points |= std::uint64_t(1) << q;

                    std::fill(rows.begin(), rows.end(), untouched);
                    double* const derivs[3] = {&rows[m], &rows[2 * m],
                                               &rows[3 * m]};
                    double* const derivs2[6] = {&rows[4 * m], &rows[5 * m],
                                                &rows[6 * m], &rows[7 * m],
                                                &rows[8 * m], &rows[9 * m]};
                    engine.calc_shell(s, n, points, x, y, z, rows.data(),
                                      order > 0 ? derivs : nullptr,
                                      order > 1 ? derivs2 : nullptr);

                    const std::size_t no_arrays =
                        order == 0 ? 1 : order == 1 ? 4 : 10;
                    const std::vector<std::size_t> shells{s};
                    for (std::size_t q = 0; q < N; ++q) {
                        const bool in = q < n && ((points >> q) & 1);
                        if (in)
                            engine.calc(Eigen::Vector3d(x[q], y[q], z[q]),
                                        shells, v.data(), d.data(), d2.data());
                        for (std::size_t k = 0; k < shell_sizes[s]; ++k)
                            for (std::size_t a = 0; a < 10; ++a) {
                                const double r = rows[a * m + k * N + q];
                                if (q >= n || a >= no_arrays) {
                                    no_mismatches += r != untouched;
                                } else if (!in) {
                                    no_mismatches += r != 0;
                                } else {
                                    const double e =
                                        a == 0 ? v[k]
                                        : a < 4 ? d[3 * k + a - 1]
                                                : d2[6 * k + a - 4];
                                    max_error = std::max(
                                        max_error,
                                        std::abs(r - e) / (1 + std::abs(e)));
                                }
                            }
                    }
                }

        BOOST_TEST_MESSAGE("calc_shell: " << no_mismatches
                           << " entries not 0 or not untouched, largest error "
                           << max_error);
        BOOST_CHECK_EQUAL(no_mismatches, 0u);
        BOOST_CHECK_SMALL(max_error, 1e-13);
    }

    void check(const std::string& format,
               const std::string& file,
               const std::vector<std::string>& symbols)
    {
        core::System system;
        for (std::size_t i = 0; i < symbols.size(); ++i)
            system.atoms.push_back(new core::Atom(
                core::get_isotope_by_symbol(symbols[i]),
                Eigen::Vector3d(0.3 + 1.1 * i, -0.4 + 0.7 * i, 0.2 - 0.9 * i),
                symbols[i]));

        std::ifstream is(std::string(NIEDOIDA_BASIS_SETS_DIR) + "/" + file);
        BOOST_REQUIRE(is);
        std::unique_ptr<core::BasisSetBuilder> builder;
        if (format == "g94")
            builder.reset(new compat::G94BasisSetBuilder(is));
        else
            builder.reset(new compat::MolcasBasisSetBuilder(is));

        std::size_t no_shells = 0;
        for (core::Atom* atom : system.atoms) {
            core::AtomicBasisSet& abs =
                system.basis_set.add_atomic_basis_set(*atom);
            builder->build_atomic_basis_set(abs);
            no_shells += abs.valence_shells().size();
        }

        const std::size_t n = system.basis_set.real_size();
        const gto::GTOValueEngine engine(system.basis_set);
        check_shells(engine, system.basis_set);
        std::vector<std::size_t> shells(no_shells);
        for (std::size_t s = 0; s < no_shells; ++s)
            shells[s] = s;

        std::vector<double> v(n), d(3 * n), d2(6 * n);
        std::vector<double> vp(n), vm(n), dp(3 * n), dm(3 * n), d2s(6 * n);
        // the order of second derivatives: xx, xy, xz, yy, yz, zz
        const int pairs[6][2] = {{0, 0}, {0, 1}, {0, 2}, {1, 1}, {1, 2}, {2, 2}};
        const double h = 1e-5;
        const double tolerance = 1e-6;

        std::mt19937 rng(7);
        std::uniform_real_distribution<double> u(-2.0, 2.5);
        for (int t = 0; t < 20; ++t) {
            const Eigen::Vector3d r(u(rng), u(rng), u(rng));
            engine.calc(r, shells, v.data(), d.data(), d2.data());
            for (int j = 0; j < 3; ++j) {
                Eigen::Vector3d rp = r, rm = r;
                rp[j] += h;
                rm[j] -= h;
                engine.calc(rp, shells, vp.data(), dp.data(), d2s.data());
                engine.calc(rm, shells, vm.data(), dm.data(), d2s.data());
                for (std::size_t k = 0; k < n; ++k) {
                    BOOST_CHECK_SMALL((vp[k] - vm[k]) / (2 * h) - d[3 * k + j],
                                      tolerance);
                    for (int c = 0; c < 6; ++c) {
                        if (pairs[c][1] != j)
                            continue;
                        const int i = pairs[c][0];
                        BOOST_CHECK_SMALL(
                            (dp[3 * k + i] - dm[3 * k + i]) / (2 * h) - d2[6 * k + c],
                            tolerance);
                    }
                }
            }
        }
    }
}

BOOST_AUTO_TEST_CASE(sto_3g_s_sp) { check("g94", "g94-sto-3g.base", {"O", "H"}); }

BOOST_AUTO_TEST_CASE(pople_6_31g_star_sp_d) { check("g94", "g94-6-31g-star.base", {"O", "C"}); }

BOOST_AUTO_TEST_CASE(cc_pvdz_g94_d) { check("g94", "g94-cc-pvdz.base", {"O", "H"}); }

BOOST_AUTO_TEST_CASE(cc_pvtz_molcas_general_f) { check("molcas", "molcas-cc-pVTZ.base", {"O", "H"}); }

BOOST_AUTO_TEST_CASE(cc_pvqz_molcas_g) { check("molcas", "molcas-cc-pVQZ.base", {"C"}); }
