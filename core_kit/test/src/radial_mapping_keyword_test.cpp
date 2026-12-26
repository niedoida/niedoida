/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The keyword radial_mapping of the grid section, from the text of an input
// to the radii of the grid points, for every type of grid, and the type that
// was removed.

#include <boost/test/unit_test.hpp>

#include "core_kit/core_kit.hpp"
#include "core_kit/promolecule.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_efield.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "misc_kit/quadratures.hpp"
#include "niedoida/niedoida.hpp"
#include "niedoida/parse_input.hpp"
#include "xc_kit/xc_methods.hpp"

#include "test_Fock_Matrices.hpp"
#include "test_systems.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <numbers>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    const unsigned max_no_radial_points = 50;

    InputData parse_grid_section(const std::string& grid_section,
                                 bool default_no_radial_points = false)
    {
        std::istringstream input("theory: svwn\n"
                                 "atoms:\n"
                                 "  - H 0 0 -0.7\n"
                                 "  - H 0 0 0.7\n"
                                 "grid:\n"
                                 "  accuracy: 1e-5\n"
                                 "  max_no_angular_points: 302\n" +
                                 (default_no_radial_points
                                      ? ""
                                      : "  max_no_radial_points: " +
                                            std::to_string(
                                                max_no_radial_points) +
                                            "\n") +
                                 grid_section);
        return parse_input(input);
    }

    // H2 with a promolecule, which the grids adapted to its density need
    std::shared_ptr<const core::System> create_H2()
    {
        const std::shared_ptr<core::System> system = create_system_H2_3_21G();

        const auto fm_gen_factory = create_simple_HF_Matrix_Generator(system);

        const auto ef_potential_factory =
            std::make_shared<core::TotalEFieldPotentialFactory>();
        ef_potential_factory->contributions.push_back(
            std::make_shared<gto::OS1NucPotentialFactory>());
        const auto ef_energy_factory =
            std::make_shared<core::TotalEFieldEnergyFactory>();
        ef_energy_factory->contributions.push_back(
            std::make_shared<core::Nuc2EnergyFactory>());

        system->promolecule = std::make_shared<core::Promolecule>(
            system,
            std::make_shared<gto::OS1OneElectronIntegralEngineFactory>(1e-10),
            std::make_shared<gto::OS1TwoElectronIntegralEngineFactory>(1e-10),
            ef_potential_factory,
            ef_energy_factory,
            fm_gen_factory);

        return system;
    }

    // The radii of the shells of H, from the formulas of the mappings: logm
    // is r = 5 atanh^1.7(x) on n Gauss-Chebyshev points x on (0, 1)
    std::vector<double> logm_radii(std::size_t n)
    {
        std::vector<double> radii;
        for (std::size_t i = 1; i <= n; ++i) {
            const double x = (1 + std::cos(i * std::numbers::pi / (n + 1))) / 2;
            radii.push_back(5 * std::pow(std::atanh(x), 1.7));
        }
        return radii;
    }

    // and koester r = ln(2 / (1 - x)) / ln 2 on the n points x on (-1, 1) of
    // the transformed Gauss-Chebyshev quadrature
    std::vector<double> koester_radii(std::size_t n)
    {
        std::vector<double> radii;
        for (std::size_t i = 1; i <= n; ++i) {
            const double t = i * std::numbers::pi / (n + 1);
            const double s = std::sin(t);
            const double x = 1 - 2 * t / std::numbers::pi +
                             2 / std::numbers::pi * (1 + 2.0 / 3.0 * s * s) *
                                 std::cos(t) * s;
            radii.push_back(std::log(2 / (1 - x)) / std::log(2.0));
        }
        return radii;
    }

    // and treutler, for H, r = 0.8 (1 + x)^0.6 ln(2 / (1 - x)) / ln 2 on the n
    // Gauss-Chebyshev points x on (-1, 1)
    std::vector<double> treutler_radii(std::size_t n)
    {
        std::vector<double> radii;
        for (std::size_t i = 1; i <= n; ++i) {
            const double x = std::cos(i * std::numbers::pi / (n + 1));
            radii.push_back(0.8 * std::pow(1 + x, 0.6) *
                            std::log(2 / (1 - x)) / std::log(2.0));
        }
        return radii;
    }

    // Whether the points of the grid lie on spheres with the given radii
    // about their atoms, with points on all of those between 0.05 and 5 bohr
    bool on_shells(const core::Grid& grid,
                   const core::System& system,
                   const std::vector<double>& radii)
    {
        std::vector<char> found(radii.size(), 0);
        for (std::size_t b = 0; b < grid.no_blocks(); ++b) {
            const std::shared_ptr<const core::Grid::Block> block =
                grid.get_block(b);
            const Eigen::Vector3d centre = system.atoms[block->atom]->coords;
            for (std::size_t p = 0; p < block->size; ++p) {
                const double r = (block->coords.col(p) - centre).norm();
                const auto i = std::min_element(
                    radii.begin(), radii.end(), [r](double r1, double r2) {
                        return std::abs(r1 - r) < std::abs(r2 - r);
                    });
                if (std::abs(*i - r) > 1e-8)
                    return false;
                found[i - radii.begin()] = 1;
            }
        }
        for (std::size_t i = 0; i < radii.size(); ++i)
            if (radii[i] > 0.05 && radii[i] < 5 && !found[i])
                return false;
        return true;
    }

    // int sum_a exp(-2 |r - R_a|) / pi dr, which is 2
    double integrate_atomic_densities(const core::Grid& grid,
                                      const core::System& system)
    {
        double sum = 0;
        for (std::size_t b = 0; b < grid.no_blocks(); ++b) {
            const std::shared_ptr<const core::Grid::Block> block =
                grid.get_block(b);
            for (std::size_t p = 0; p < block->size; ++p)
                for (const core::Atom* atom : system.atoms)
                    sum +=
                        block->weights(p) *
                        std::exp(-2 *
                                 (block->coords.col(p) - atom->coords).norm()) /
                        std::numbers::pi;
        }
        return sum;
    }

    void test_keyword_selects_mapping()
    {
        const std::shared_ptr<const core::System> system = create_H2();
        const auto aove_factory =
            std::make_shared<gto::GTOValueEngineFactory>();

        for (const std::string type : {"simple",
                                       "pruned",
                                       "angular_s_adaptive",
                                       "angular_rho0_adaptive",
                                       "angular_vxc0_adaptive"}) {
            // H gets 0.8 of the points with logm, which drops the first of
            // one more
            std::vector<double> logm =
                logm_radii(max_no_radial_points * 4 / 5 + 1);
            logm.erase(logm.begin());
            const std::vector<double> koester =
                koester_radii(max_no_radial_points);
            const std::vector<double> treutler =
                treutler_radii(max_no_radial_points);

            for (const std::string mapping : {"", "logm", "koester", "treutler"}) {
                const InputData input_data = parse_grid_section(
                    "  type: " + type + "\n" +
                    (mapping.empty() ? ""
                                     : "  radial_mapping: " + mapping + "\n"));

                const std::unique_ptr<const core::Grid> grid =
                    create_grid_factory(
                        input_data,
                        xc::find_xc_method("svwn")->functional,
                        aove_factory)
                        ->make(system);

                auto matches = [&](const std::vector<double>& radii) {
                    return on_shells(*grid, *system, radii);
                };

                BOOST_TEST_CONTEXT("type: " << type
                                            << ", radial_mapping: " << mapping)
                {
                    BOOST_CHECK_EQUAL(matches(logm),
                                      mapping.empty() || mapping == "logm");
                    BOOST_CHECK_EQUAL(matches(treutler), mapping == "treutler");
                    BOOST_CHECK_EQUAL(matches(koester), mapping == "koester");
                    BOOST_CHECK_SMALL(
                        integrate_atomic_densities(*grid, *system) - 2, 1e-3);
                }
            }
        }
    }

    // Without max_no_radial_points the number of shells depends on the
    // mapping: 110 with logm, of which H gets 0.8, 85 with koester and 70
    // with treutler
    void test_default_no_radial_points()
    {
        const std::shared_ptr<const core::System> system = create_H2();
        const auto aove_factory =
            std::make_shared<gto::GTOValueEngineFactory>();

        std::vector<double> logm = logm_radii(88 + 1);
        logm.erase(logm.begin());

        for (const auto& [mapping, radii] :
             std::vector<std::pair<std::string, std::vector<double>>>{
                 {"", logm},
                 {"logm", logm},
                 {"koester", koester_radii(85)},
                 {"treutler", treutler_radii(70)}}) {
            const InputData input_data = parse_grid_section(
                "  type: simple\n" +
                    (mapping.empty() ? ""
                                     : "  radial_mapping: " + mapping + "\n"),
                true);
            const std::unique_ptr<const core::Grid> grid =
                create_grid_factory(input_data,
                                    xc::find_xc_method("svwn")->functional,
                                    aove_factory)
                    ->make(system);
            BOOST_TEST_CONTEXT("radial_mapping: " << mapping)
            BOOST_CHECK(on_shells(*grid, *system, radii));
        }
    }

    void test_unknown_mapping()
    {
        for (const std::string value : {"becke", "LogM", "1"})
            BOOST_CHECK_EXCEPTION(
                parse_grid_section("  radial_mapping: " + value + "\n"),
                std::runtime_error,
                [&](const std::runtime_error& e) {
                    const std::string what = e.what();
                    BOOST_TEST_MESSAGE(what);
                    // the message names the keyword, the value and those
                    // it could have had
                    for (const std::string& s : {std::string("radial_mapping"),
                                                 value,
                                                 std::string("treutler"),
                                                 std::string("logm"),
                                                 std::string("koester")})
                        if (what.find(s) == std::string::npos)
                            return false;
                    return true;
                });
    }

    // An input with the grid type that was removed stops with a message that
    // names the type to use instead
    void test_removed_grid_type()
    {
        BOOST_CHECK_EXCEPTION(
            parse_grid_section("  type: full_rho0_adaptive\n"),
            std::runtime_error,
            [](const std::runtime_error& e) {
                const std::string what = e.what();
                BOOST_TEST_MESSAGE(what);
                return what.find("full_rho0_adaptive") != std::string::npos &&
                       what.find("angular_rho0_adaptive") != std::string::npos;
            });
    }
}

test_suite* test_radial_mapping_keyword_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("radial_mapping_keyword");

    ts->add(BOOST_TEST_CASE(&test_keyword_selects_mapping));
    ts->add(BOOST_TEST_CASE(&test_default_no_radial_points));
    ts->add(BOOST_TEST_CASE(&test_unknown_mapping));
    ts->add(BOOST_TEST_CASE(&test_removed_grid_type));

    return ts;
}
