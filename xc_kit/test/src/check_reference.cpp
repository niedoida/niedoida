/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The energy densities of all functionals and of the methods made of them
// against those of libxc.  With check_derivatives.cpp, which differentiates
// the energy density, this covers the derivatives too.

#include <boost/test/unit_test.hpp>

#include "reference_points.hpp"
#include "xc_kit/xc_methods.hpp"

#include <map>
#include <string>

using namespace niedoida::xc;
using namespace xc_test;

namespace {
    struct MethodReference {
        double exact_exchange;
        // at long range
        double long_range_exact_exchange;
        double omega;
        std::vector<double> e;
    };

    const std::map<std::string, std::vector<double>> functional_reference = {
#define XC_FUNCTIONAL_REFERENCE(name, ...) {name, {__VA_ARGS__}},
#define XC_METHOD_REFERENCE(name, exact_exchange, ...)
#define XC_RANGE_SEPARATED_METHOD_REFERENCE(name, short_range, long_range,     \
                                            omega, ...)
#include "reference_data.inc"
#undef XC_FUNCTIONAL_REFERENCE
#undef XC_METHOD_REFERENCE
#undef XC_RANGE_SEPARATED_METHOD_REFERENCE
    };

    const std::map<std::string, MethodReference> method_reference = {
#define XC_FUNCTIONAL_REFERENCE(name, ...)
#define XC_METHOD_REFERENCE(name, exact_exchange, ...)                         \
    {name, {exact_exchange, exact_exchange, 0, {__VA_ARGS__}}},
#define XC_RANGE_SEPARATED_METHOD_REFERENCE(name, short_range, long_range,     \
                                            omega, ...)                        \
    {name, {short_range, long_range, omega, {__VA_ARGS__}}},
#include "reference_data.inc"
#undef XC_FUNCTIONAL_REFERENCE
#undef XC_METHOD_REFERENCE
#undef XC_RANGE_SEPARATED_METHOD_REFERENCE
    };

    void check(const std::string& name,
               const XCFunctional& f,
               const std::vector<double>& reference,
               double tolerance)
    {
        BOOST_REQUIRE_EQUAL(reference.size(), reference_points.size());

        for (std::size_t i = 0; i < reference.size(); ++i) {
            const double e = f(reference_points[i], 0).e;
            BOOST_TEST_INFO(name << " at " << reference_points[i] << ": " << e
                                 << ", libxc " << reference[i]);
            BOOST_TEST(std::abs(e - reference[i]) <=
                       tolerance * std::abs(reference[i]));
        }
    }

    // libxc's own rounding of the parameters of some functionals, and the
    // cancellation in the correlation energies
    const double usual_tolerance = 1e-9;

    // the exponent of the mPW91 exchange, see xc_functionals.def
    const double mpw91_tolerance = 1e-7;
}

BOOST_AUTO_TEST_SUITE(reference)

BOOST_AUTO_TEST_CASE(functionals)
{
    for (const NamedXCFunctional& f : xc_functionals()) {
        // libxc has it interpolated between the spin polarizations otherwise
        // (check_vwn_rpa_c_functional.cpp has values)
        if (f.name == "vwn_rpa_c")
            continue;

        const auto i = functional_reference.find(f.name);
        BOOST_TEST_INFO(f.name << " is not in reference_data.inc; "
                                  "generate_reference.cpp prints it");
        BOOST_REQUIRE(i != functional_reference.end());
        check(f.name,
              f.functional,
              i->second,
              f.name == "mpw91_x" ? mpw91_tolerance : usual_tolerance);
    }
}

BOOST_AUTO_TEST_CASE(methods)
{
    for (const auto& [name, r] : method_reference) {
        const XCMethod* const m = find_xc_method(name);
        BOOST_TEST_INFO(name);
        BOOST_REQUIRE(m);
        BOOST_TEST_INFO(name);
        BOOST_TEST(std::abs(m->exact_exchange - r.exact_exchange) < 1e-9);
        BOOST_TEST_INFO(name);
        BOOST_TEST(std::abs(m->exact_exchange + m->long_range.exact_exchange -
                            r.long_range_exact_exchange) < 1e-9);
        BOOST_TEST_INFO(name);
        BOOST_TEST(std::abs(m->long_range.omega - r.omega) < 1e-9);
        check(name,
              m->functional,
              r.e,
              name.starts_with("mpw") ? mpw91_tolerance : usual_tolerance);
    }
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(method_catalogue)

BOOST_AUTO_TEST_CASE(names)
{
    // each name finds its own method, as does the name in the output
    for (const XCMethod& m : xc_methods()) {
        BOOST_TEST_INFO(m.name);
        BOOST_TEST(find_xc_method(m.name) == &m);
        BOOST_TEST_INFO(m.display_name);
        BOOST_TEST(find_xc_method(m.display_name) == &m);
    }

    BOOST_TEST(find_xc_method("M06-2X") == find_xc_method("m062x"));
    BOOST_TEST(find_xc_method("m06") != find_xc_method("m06-2x"));
    BOOST_TEST(!find_xc_method(""));
    BOOST_TEST(!find_xc_method("b4lyp"));
}

BOOST_AUTO_TEST_CASE(hartree_fock)
{
    const XCMethod& hf = xc_methods().front();
    BOOST_TEST(hf.name == "hf");
    BOOST_TEST(!hf.functional);
    BOOST_TEST(hf.exact_exchange == 1);
    BOOST_TEST(hf.mp2_correlation == 0);

    // no other method is without a functional
    for (const XCMethod& m : xc_methods())
        BOOST_TEST((&m == &hf || m.functional));
}

BOOST_AUTO_TEST_CASE(fractions)
{
    for (const XCMethod& m : xc_methods()) {
        BOOST_TEST_INFO(m.name);
        BOOST_TEST((m.exact_exchange >= 0 && m.exact_exchange <= 1));
        BOOST_TEST_INFO(m.name);
        const double long_range =
            m.exact_exchange + m.long_range.exact_exchange;
        BOOST_TEST((long_range >= 0 && long_range <= 1));
        BOOST_TEST_INFO(m.name);
        BOOST_TEST((m.long_range.exact_exchange != 0) ==
                   (m.long_range.omega > 0));
        BOOST_TEST_INFO(m.name);
        BOOST_TEST((m.mp2_correlation >= 0 && m.mp2_correlation < 1));
    }
}

BOOST_AUTO_TEST_SUITE_END()
