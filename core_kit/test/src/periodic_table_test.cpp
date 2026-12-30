/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The elements and their isotopes: every element can be used without a mass
// number, and then has the isotope of its rounded atomic weight.

#include <boost/test/unit_test.hpp>

#include "core_kit/periodic_table.hpp"

#include <array>
#include <string>

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    const std::array<std::string, 111> symbols = {
        "H",  "He", "Li", "Be", "B",  "C",  "N",  "O",  "F",  "Ne", "Na", "Mg",
        "Al", "Si", "P",  "S",  "Cl", "Ar", "K",  "Ca", "Sc", "Ti", "V",  "Cr",
        "Mn", "Fe", "Co", "Ni", "Cu", "Zn", "Ga", "Ge", "As", "Se", "Br", "Kr",
        "Rb", "Sr", "Y",  "Zr", "Nb", "Mo", "Tc", "Ru", "Rh", "Pd", "Ag", "Cd",
        "In", "Sn", "Sb", "Te", "I",  "Xe", "Cs", "Ba", "La", "Ce", "Pr", "Nd",
        "Pm", "Sm", "Eu", "Gd", "Tb", "Dy", "Ho", "Er", "Tm", "Yb", "Lu", "Hf",
        "Ta", "W",  "Re", "Os", "Ir", "Pt", "Au", "Hg", "Tl", "Pb", "Bi", "Po",
        "At", "Rn", "Fr", "Ra", "Ac", "Th", "Pa", "U",  "Np", "Pu", "Am", "Cm",
        "Bk", "Cf", "Es", "Fm", "Md", "No", "Lr", "Rf", "Db", "Sg", "Bh", "Hs",
        "Mt", "Ds", "Rg"};

    void test_default_isotopes()
    {
        for (std::size_t i = 0; i < symbols.size(); ++i) {
            BOOST_TEST_CONTEXT(symbols[i])
            {
                const core::Element& element =
                    core::get_element_by_symbol(symbols[i]);
                BOOST_CHECK_EQUAL(element.symbol, symbols[i]);
                BOOST_CHECK_EQUAL(element.atomic_number, i + 1);

                BOOST_REQUIRE_NO_THROW(core::get_isotope_by_symbol(symbols[i]));
                const core::Isotope& isotope =
                    core::get_isotope_by_symbol(symbols[i]);
                BOOST_CHECK_EQUAL(isotope.element, &element);

                // 1 to 1.6 neutrons per proton, but for hydrogen
                if (i > 0) {
                    BOOST_CHECK_GE(isotope.atomic_weight, 2 * (i + 1));
                    BOOST_CHECK_LE(isotope.atomic_weight, 2.6 * double(i + 1));
                }

                BOOST_CHECK_EQUAL(&core::get_isotope_by_name(element.name),
                                  &isotope);
                BOOST_CHECK_EQUAL(&core::get_isotope_by_symbol(
                                      symbols[i], isotope.atomic_weight),
                                  &isotope);
            }
        }

        const auto mass_number = [](const char* symbol) {
            return core::get_isotope_by_symbol(symbol).atomic_weight;
        };
        BOOST_CHECK_EQUAL(mass_number("H"), 1);
        BOOST_CHECK_EQUAL(mass_number("Sn"), 119);
        BOOST_CHECK_EQUAL(mass_number("Sb"), 122);
        BOOST_CHECK_EQUAL(mass_number("Te"), 128);
        BOOST_CHECK_EQUAL(mass_number("Pb"), 207);
    }

    void test_isotopes_by_mass_number()
    {
        BOOST_CHECK_EQUAL(core::get_isotope_by_symbol("H", 2).atomic_weight, 2);
        BOOST_CHECK_EQUAL(core::get_isotope_by_symbol("Sb", 121).atomic_weight,
                          121);
        BOOST_CHECK_EQUAL(core::get_isotope_by_symbol("sb", 123).atomic_weight,
                          123);

        BOOST_CHECK_THROW(core::get_isotope_by_symbol("Sb", 1),
                          core::IsotopeNotFoundError);
        BOOST_CHECK_THROW(core::get_isotope_by_symbol("Xx"),
                          core::ElementNotFoundError);
    }
}

test_suite* test_periodic_table_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("periodic_table");
    ts->add(BOOST_TEST_CASE(&test_default_isotopes));
    ts->add(BOOST_TEST_CASE(&test_isotopes_by_mass_number));
    return ts;
}
