/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// misc::is_finite in code built with -ffast-math, as this file is

#include <boost/test/unit_test.hpp>

#include <cstdlib>

#include "misc_kit/is_finite.hpp"

using niedoida::misc::is_finite;

namespace {
    // a number the compiler does not know
    double number(const char* text)
    {
        return std::strtod(text, nullptr);
    }
}

BOOST_AUTO_TEST_SUITE(is_finite_test)

BOOST_AUTO_TEST_CASE(numbers)
{
    for (const char* text : {"0", "-0", "1", "-1e-8", "1.7e308", "-1.7e308",
                             "5e-324"})
        BOOST_CHECK_MESSAGE(is_finite(number(text)), text);
    for (const char* text : {"inf", "-inf", "nan", "-nan"})
        BOOST_CHECK_MESSAGE(!is_finite(number(text)), text);
}

// results of arithmetic, which the compiler may assume to be finite
BOOST_AUTO_TEST_CASE(results)
{
    const double large = number("1e200");
    const double product = large * large;
    BOOST_CHECK(!is_finite(product));
    BOOST_CHECK(!is_finite(-product));
    BOOST_CHECK(!is_finite(number("inf") + number("-inf")));
    BOOST_CHECK(is_finite(large * number("1e100")));
}

BOOST_AUTO_TEST_SUITE_END()
