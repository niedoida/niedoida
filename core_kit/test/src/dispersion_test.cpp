/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The D3 dispersion correction with zero damping, against the program of the
// group that made it (the Python package dftd3 1.7.0, without the three-body
// term, s9 = 0), and its gradient against central differences.

#include <boost/test/unit_test.hpp>

#include "core_kit/atom.hpp"
#include "core_kit/dispersion.hpp"
#include "core_kit/periodic_table.hpp"
#include "core_kit/system.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    struct Nucleus {
        std::string symbol;
        Eigen::Vector3d coords; // bohr
    };
    typedef std::vector<Nucleus> Molecule;

    struct Parameters {
        double rs6, rs8, s6, s8;
    };
    const Parameters b3lyp{1.261, 1, 1, 1.703};
    // not those of a functional: all four different from 1
    const Parameters other{1.394, 1.094, 0.84, 0.748};

    double energy(const Molecule& molecule,
                  const Parameters& p,
                  Eigen::MatrixXd* gradient = nullptr)
    {
        core::System system;
        for (const Nucleus& n : molecule)
            system.atoms.push_back(
                new core::Atom(core::get_isotope_by_symbol(n.symbol),
                               n.coords,
                               n.symbol));
        return core::grimme_d3(
            system, p.rs6, p.rs8, 14, 16, p.s6, p.s8, gradient);
    }

    // The elements in all parts of the periodic table, for the tables of the
    // cut-off radii and of the C6 coefficients. The last pair is far apart:
    // there is no limit of the distance.
    void test_pairs()
    {
        const struct {
            const char* a;
            const char* b;
            double r;
            double energy;
        } pairs[] = {{"H", "H", 4, -2.2314528515e-04},
                     {"H", "O", 4, -4.0503003595e-04},
                     {"C", "H", 5, -5.8716180505e-04},
                     {"C", "C", 6.5, -5.7652219554e-04},
                     {"Ne", "Ne", 6, -1.7686352780e-04},
                     {"Cl", "Cu", 4, -3.4874508497e-05},
                     {"Fe", "O", 3.5, -7.3748458345e-06},
                     {"Br", "N", 6, -9.7195200715e-04},
                     {"I", "I", 5, -9.6095212643e-05},
                     {"Xe", "Ar", 8, -8.0003372450e-04},
                     {"Au", "Cl", 4.2, -1.3539702161e-04},
                     {"Bi", "Pb", 7, -1.0475635561e-03},
                     {"Xe", "Xe", 60, -6.4642320422e-09}};

        for (const auto& p : pairs)
            BOOST_TEST_CONTEXT(p.a << "-" << p.b)
            {
                const Nucleus a{p.a, {0, 0, 0}};
                const Nucleus b{p.b, {0, 0, p.r}};
                BOOST_CHECK_CLOSE(energy({a, b}, b3lyp), p.energy, 1e-5);
                BOOST_CHECK_CLOSE(energy({b, a}, b3lyp), p.energy, 1e-5);
            }
    }

    // Atoms with more than one neighbour: the coordination numbers
    void test_molecules()
    {
        struct {
            const char* name;
            Molecule molecule;
            double energy_b3lyp;
            double energy_other;
        } cases[] = {{"water dimer",
                      {{"O", {-2.93, -0.22, 0}},
                       {"H", {-3.66, 1.44, 0}},
                       {"H", {-1.13, 0.08, 0}},
                       {"O", {2.55, 0.21, 0}},
                       {"H", {3.18, -0.71, -1.43}},
                       {"H", {3.18, -0.71, 1.43}}},
                      -1.1926145524e-03,
                      -3.3223299039e-04},
                     {"CuCl2",
                      {{"Cu", {0, 0, 0}},
                       {"Cl", {0, 0, 3.9}},
                       {"Cl", {0, 0, -3.9}}},
                      -6.0186729907e-04,
                      -1.9550050225e-04},
                     {"ethylene and argon",
                      {{"C", {1.26, 0, 0}},
                       {"C", {-1.26, 0, 0}},
                       {"H", {2.33, 1.75, 0}},
                       {"H", {2.33, -1.75, 0}},
                       {"H", {-2.33, 1.75, 0}},
                       {"H", {-2.33, -1.75, 0}},
                       {"Ar", {0, 0, 6.6}}},
                      -2.5191558439e-03,
                      -7.8996918182e-04}};

        for (auto& c : cases)
            BOOST_TEST_CONTEXT(c.name)
            {
                for (int order = 0; order < 2; ++order) {
                    BOOST_CHECK_CLOSE(
                        energy(c.molecule, b3lyp), c.energy_b3lyp, 1e-5);
                    BOOST_CHECK_CLOSE(
                        energy(c.molecule, other), c.energy_other, 1e-5);
                    std::reverse(c.molecule.begin(), c.molecule.end());
                }
            }
    }

    void test_gradient()
    {
        // No symmetry, with atoms from several rows, and three distances,
        // C-H, C-Cl and Cu-O, between a bond and none, where the coordination
        // numbers, and with them the C6 coefficients, change the most
        const Molecule molecule = {{"C", {0.1, -0.2, 0.3}},
                                   {"H", {2.1, 0.1, 0.2}},
                                   {"H", {-0.9, 2.2, 0.4}},
                                   {"Cl", {-1.5, -2.4, 3.2}},
                                   {"Cu", {0.4, 1.0, -5.1}},
                                   {"O", {3.9, 1.3, -6.9}},
                                   {"Xe", {6.5, -4.0, 1.5}}};

        for (const Parameters& p : {b3lyp, other}) {
            Eigen::MatrixXd gradient;
            BOOST_CHECK_EQUAL(energy(molecule, p, &gradient),
                              energy(molecule, p));
            BOOST_REQUIRE_EQUAL(std::size_t(gradient.rows()), molecule.size());
            BOOST_REQUIRE_EQUAL(gradient.cols(), 3);

            for (std::size_t a = 0; a < molecule.size(); ++a)
                for (int i = 0; i < 3; ++i)
                    BOOST_TEST_CONTEXT(molecule[a].symbol << ", " << i)
                    {
                        const double h = 1e-3;
                        const auto shifted = [&](double d) {
                            Molecule m = molecule;
                            m[a].coords(i) += d;
                            return energy(m, p);
                        };
                        const double numerical =
                            (8 * (shifted(h) - shifted(-h)) -
                             (shifted(2 * h) - shifted(-2 * h))) /
                            (12 * h);
                        BOOST_CHECK_SMALL(gradient(a, i) - numerical, 1e-11);
                    }

            BOOST_CHECK_SMALL(gradient.colwise().sum().norm(), 1e-15);
        }
    }
}

test_suite* test_dispersion_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("dispersion");
    ts->add(BOOST_TEST_CASE(&test_pairs));
    ts->add(BOOST_TEST_CASE(&test_molecules));
    ts->add(BOOST_TEST_CASE(&test_gradient));
    return ts;
}
