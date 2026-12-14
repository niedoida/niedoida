/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks GTOValueEngine's first and second AO derivatives against central
// differences of its values and first derivatives, for s, p and SP shells
// (Pople), d shells, f and g functions and general contractions (MOLCAS).

#define BOOST_TEST_MODULE gto_value_engine
#include <boost/test/included/unit_test.hpp>

#include <algorithm>
#include <cmath>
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
