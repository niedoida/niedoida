/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "symmetry_kit/symmetry_group.hpp"
#include "symmetry_kit/symmetry_info.hpp"

#include "misc_kit/phys_consts.hpp"

#include <Eigen/Geometry>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <numbers>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace niedoida;
using namespace niedoida::symmetry;

namespace {
    const double phi = std::numbers::phi;

    struct Molecule {
        std::vector<unsigned> q;
        std::vector<Eigen::Vector3d> r; // angstrom

        Molecule& add(unsigned z, const Eigen::Vector3d& x)
        {
            q.push_back(z);
            r.push_back(x);
            return *this;
        }

        // the images of x under all the elements of g (in the group's
        // standard orientation)
        Molecule& add_orbit(const std::string& group,
                            unsigned z,
                            const Eigen::Vector3d& x)
        {
            const FiniteSymmetryGroup& g = dynamic_cast<const FiniteSymmetryGroup&>(
                SymmetryGroups::instance().get(group));
            std::vector<Eigen::Vector3d> orbit;
            for (const Eigen::MatrixXd& e : g.elements()) {
                const Eigen::Vector3d y = e * x;
                bool found = false;
                for (const Eigen::Vector3d& o : orbit)
                    if ((o - y).norm() < 1e-8)
                        found = true;
                if (!found)
                    orbit.push_back(y);
            }
            for (const Eigen::Vector3d& y : orbit)
                add(z, y);
            return *this;
        }

        // all the sign combinations of x (with an even number of minus signs
        // if even_signs)
        Molecule& add_signs(unsigned z, const Eigen::Vector3d& x, bool even_signs = false)
        {
            std::vector<Eigen::Vector3d> pts;
            for (int s = 0; s < 8; ++s) {
                const int n_minus = (s & 1) + ((s >> 1) & 1) + ((s >> 2) & 1);
                if (even_signs && n_minus % 2)
                    continue;
                Eigen::Vector3d y{(s & 1) ? -x(0) : x(0),
                                  (s & 2) ? -x(1) : x(1),
                                  (s & 4) ? -x(2) : x(2)};
                bool found = false;
                for (const Eigen::Vector3d& o : pts)
                    if ((o - y).norm() < 1e-8)
                        found = true;
                if (!found)
                    pts.push_back(y);
            }
            for (const Eigen::Vector3d& y : pts)
                add(z, y);
            return *this;
        }

        // the cyclic permutations of all the sign combinations of x
        Molecule& add_cyclic_signs(unsigned z, const Eigen::Vector3d& x)
        {
            for (int c = 0; c < 3; ++c)
                add_signs(z, Eigen::Vector3d{x((c) % 3), x((c + 1) % 3), x((c + 2) % 3)});
            return *this;
        }

        // n atoms on a ring of radius rho at height h, the first at angle
        // theta0; with alternate, the heights alternate +h, -h
        Molecule& add_ring(unsigned z, unsigned n, double rho, double h,
                           double theta0 = 0, bool alternate = false)
        {
            for (unsigned k = 0; k < n; ++k) {
                const double theta = theta0 + 2 * std::numbers::pi * k / n;
                const double hk = (alternate && k % 2) ? -h : h;
                add(z, {rho * std::cos(theta), rho * std::sin(theta), hk});
            }
            return *this;
        }

        Eigen::MatrixXd coords() const
        {
            Eigen::MatrixXd x(3, r.size());
            for (std::size_t i = 0; i < r.size(); ++i)
                x.col(i) = r[i] * misc::angstrom_to_bohr;
            return x;
        }

        double min_distance() const
        {
            double d = 1e100;
            for (std::size_t i = 0; i < r.size(); ++i)
                for (std::size_t j = i + 1; j < r.size(); ++j)
                    d = std::min(d, (r[i] - r[j]).norm());
            return d;
        }
    };

    struct Case {
        std::string label;
        std::string expected;
        Molecule m;
    };

    // a point group with generic orbits: its symmetry is exactly the group.
    // n is the order of the principal axis; the points are placed between
    // the planes and two-fold axes perpendicular to it, which lie at
    // multiples of pi / (2 n), so that their images are well apart
    Molecule generic(const std::string& g, unsigned n)
    {
        const double sector = std::numbers::pi / (2 * n);
        const double rho = std::max(1.3, 0.45 * n);
        Molecule m;
        m.add_orbit(g, 6, {rho * std::cos(0.35 * sector), rho * std::sin(0.35 * sector), 0.7});
        m.add_orbit(g, 8, {0.8 * rho * std::cos(0.7 * sector), 0.8 * rho * std::sin(0.7 * sector), -0.9});
        m.add_orbit(g, 1, {0.0, 0.0, 1.6});
        return m;
    }

    std::vector<Case> generic_cases()
    {
        std::vector<Case> cases;
        std::vector<std::pair<std::string, unsigned>> groups = {
            {"Cs", 1}, {"Ci", 1}, {"S4", 2}, {"S6", 3}, {"S8", 4}, {"S10", 5}};
        for (unsigned n = 2; n <= 8; ++n)
            for (const char* f : {"C%", "C%v", "C%h", "D%", "D%h", "D%d"}) {
                std::string g(f);
                g.replace(g.find('%'), 1, std::to_string(n));
                groups.push_back({g, std::string(f) == "D%d" ? 2 * n : n});
            }
        for (const auto& [g, n] : groups)
            cases.push_back({"generic " + g, g, generic(g, n)});

        {
            Molecule m;
            m.add_orbit("T", 6, {1.3, 0.4, 0.7})
                .add_orbit("T", 8, {0.9, 0.9, 0.9})
                .add(14, {0, 0, 0});
            cases.push_back({"generic T", "T", m});
        }
        {
            Molecule m;
            m.add_orbit("Th", 6, {1.0, 2.3, 0.0})
                .add_orbit("Th", 8, {0.9, 0.9, 0.9})
                .add(14, {0, 0, 0});
            cases.push_back({"generic Th", "Th", m});
        }
        {
            Molecule m;
            m.add_orbit("Td", 6, {0.9, 0.9, 0.9})
                .add_orbit("Td", 1, {1.6, 1.6, 0.4})
                .add(14, {0, 0, 0});
            cases.push_back({"generic Td", "Td", m});
        }
        {
            Molecule m;
            m.add_orbit("O", 6, {1.3, 0.4, 0.7})
                .add_orbit("O", 8, {1.5, 0.0, 0.0})
                .add(14, {0, 0, 0});
            cases.push_back({"generic O", "O", m});
        }
        {
            Molecule m;
            m.add_orbit("Oh", 9, {1.6, 0.0, 0.0})
                .add_orbit("Oh", 6, {0.9, 0.9, 0.9})
                .add_orbit("Oh", 1, {1.2, 0.5, 0.0})
                .add(14, {0, 0, 0});
            cases.push_back({"generic Oh", "Oh", m});
        }
        {
            Molecule m;
            m.add_orbit("I", 6, {1.3, 0.4, 0.7}).add(14, {0, 0, 0});
            cases.push_back({"generic I", "I", m});
        }
        {
            Molecule m;
            m.add_orbit("Ih", 6, {0.0, 0.0, 2.2})
                .add_orbit("Ih", 8, {1.0, 1.0, 1.0})
                .add(14, {0, 0, 0});
            cases.push_back({"generic Ih", "Ih", m});
        }
        return cases;
    }

    std::vector<Case> molecule_cases()
    {
        std::vector<Case> cases;
        const double pi = std::numbers::pi;

        cases.push_back({"water", "C2v",
                         Molecule()
                             .add(8, {0, 0, 0.1173})
                             .add(1, {0, 0.7572, -0.4692})
                             .add(1, {0, -0.7572, -0.4692})});
        cases.push_back({"ammonia", "C3v",
                         Molecule().add(7, {0, 0, 0.1}).add_ring(1, 3, 0.94, -0.27)});
        cases.push_back({"methane", "Td",
                         Molecule().add(6, {0, 0, 0}).add_signs(1, {0.629, 0.629, 0.629}, true)});
        cases.push_back({"P4", "Td", Molecule().add_signs(15, {0.78, 0.78, 0.78}, true)});
        cases.push_back({"benzene", "D6h",
                         Molecule().add_ring(6, 6, 1.39, 0).add_ring(1, 6, 2.47, 0)});
        cases.push_back({"ethylene", "D2h",
                         Molecule()
                             .add(6, {0.667, 0, 0})
                             .add(6, {-0.667, 0, 0})
                             .add_signs(1, {1.232, 0.926, 0})});
        cases.push_back({"allene", "D2d",
                         Molecule()
                             .add(6, {0, 0, 0})
                             .add(6, {0, 0, 1.31})
                             .add(6, {0, 0, -1.31})
                             .add(1, {0.93, 0, 1.87})
                             .add(1, {-0.93, 0, 1.87})
                             .add(1, {0, 0.93, -1.87})
                             .add(1, {0, -0.93, -1.87})});
        cases.push_back({"staggered ethane", "D3d",
                         Molecule()
                             .add(6, {0, 0, 0.765})
                             .add(6, {0, 0, -0.765})
                             .add_ring(1, 3, 1.02, 1.16)
                             .add_ring(1, 3, 1.02, -1.16, pi / 3)});
        cases.push_back({"eclipsed ethane", "D3h",
                         Molecule()
                             .add(6, {0, 0, 0.765})
                             .add(6, {0, 0, -0.765})
                             .add_ring(1, 3, 1.02, 1.16)
                             .add_ring(1, 3, 1.02, -1.16)});
        cases.push_back({"eclipsed ferrocene", "D5h",
                         Molecule()
                             .add(26, {0, 0, 0})
                             .add_ring(6, 5, 1.22, 1.66)
                             .add_ring(6, 5, 1.22, -1.66)
                             .add_ring(1, 5, 2.30, 1.68)
                             .add_ring(1, 5, 2.30, -1.68)});
        cases.push_back({"staggered ferrocene", "D5d",
                         Molecule()
                             .add(26, {0, 0, 0})
                             .add_ring(6, 5, 1.22, 1.66)
                             .add_ring(6, 5, 1.22, -1.66, pi / 5)
                             .add_ring(1, 5, 2.30, 1.68)
                             .add_ring(1, 5, 2.30, -1.68, pi / 5)});
        cases.push_back({"S8 crown", "D4d", Molecule().add_ring(16, 8, 2.04, 0.36, 0, true)});
        cases.push_back({"SF6", "Oh",
                         Molecule()
                             .add(16, {0, 0, 0})
                             .add_signs(9, {1.56, 0, 0})
                             .add_signs(9, {0, 1.56, 0})
                             .add_signs(9, {0, 0, 1.56})});
        cases.push_back({"cubane", "Oh",
                         Molecule()
                             .add_signs(6, {0.78, 0.78, 0.78})
                             .add_signs(1, {1.41, 1.41, 1.41})});
        cases.push_back({"C60", "Ih",
                         Molecule()
                             .add_cyclic_signs(6, 0.7 * Eigen::Vector3d{0, 1, 3 * phi})
                             .add_cyclic_signs(6, 0.7 * Eigen::Vector3d{1, 2 + phi, 2 * phi})
                             .add_cyclic_signs(6, 0.7 * Eigen::Vector3d{phi, 2, phi * phi * phi})});
        cases.push_back({"dodecahedrane", "Ih",
                         Molecule()
                             .add_signs(6, {1.25, 1.25, 1.25})
                             .add_cyclic_signs(6, 1.25 * Eigen::Vector3d{0, 1 / phi, phi})
                             .add_signs(1, {1.88, 1.88, 1.88})
                             .add_cyclic_signs(1, 1.88 * Eigen::Vector3d{0, 1 / phi, phi})});
        cases.push_back({"B12H12", "Ih",
                         Molecule()
                             .add_cyclic_signs(5, 0.85 * Eigen::Vector3d{0, 1, phi})
                             .add_cyclic_signs(1, 1.45 * Eigen::Vector3d{0, 1, phi})});
        cases.push_back({"hydrogen peroxide", "C2",
                         Molecule()
                             .add(8, {0.7375, 0, 0})
                             .add(8, {-0.7375, 0, 0})
                             .add(1, {0.95, 0.75, 0.45})
                             .add(1, {-0.95, 0.75, -0.45})});
        cases.push_back({"CHFClBr", "C1",
                         Molecule()
                             .add(6, {0, 0, 0})
                             .add(1, {0, 0, 1.09})
                             .add(9, {1.33, 0, -0.45})
                             .add(17, {-0.85, 1.45, -0.6})
                             .add(35, {-0.95, -1.6, -0.65})});
        cases.push_back({"HOCl", "Cs",
                         Molecule()
                             .add(8, {0, 0, 0})
                             .add(1, {0.97, 0, 0})
                             .add(17, {-0.4, 1.6, 0})});
        cases.push_back({"trans-C2H2F2", "C2h",
                         Molecule()
                             .add(6, {0.66, 0.1, 0})
                             .add(6, {-0.66, -0.1, 0})
                             .add(9, {1.35, -1.05, 0})
                             .add(9, {-1.35, 1.05, 0})
                             .add(1, {1.2, 1.05, 0})
                             .add(1, {-1.2, -1.05, 0})});
        cases.push_back({"cis-C2H2F2", "C2v",
                         Molecule()
                             .add(6, {0.66, 0, 0})
                             .add(6, {-0.66, 0, 0})
                             .add(9, {1.35, 1.15, 0})
                             .add(9, {-1.35, 1.15, 0})
                             .add(1, {1.2, -0.95, 0})
                             .add(1, {-1.2, -0.95, 0})});
        cases.push_back({"B(OH)3", "C3h",
                         Molecule()
                             .add(5, {0, 0, 0})
                             .add_ring(8, 3, 1.36, 0)
                             .add_ring(1, 3, 1.80, 0, 0.5)});
        // linear molecules and an atom
        cases.push_back({"CO2", "D*h",
                         Molecule().add(6, {0, 0, 0}).add(8, {0, 0, 1.16}).add(8, {0, 0, -1.16})});
        cases.push_back({"HCN", "C*v",
                         Molecule().add(1, {0, 0, -1.06}).add(6, {0, 0, 0}).add(7, {0, 0, 1.15})});
        cases.push_back({"acetylene", "D*h",
                         Molecule()
                             .add(6, {0.6, 0, 0})
                             .add(6, {-0.6, 0, 0})
                             .add(1, {1.66, 0, 0})
                             .add(1, {-1.66, 0, 0})});
        cases.push_back({"argon", "Kh", Molecule().add(18, {0.3, -0.2, 0.1})});
        return cases;
    }

    struct Result {
        std::string found;
        double max_asymmetry = 0;   // of the symmetrized coordinates
        double max_displacement = 0; // symmetrized - input (std frame)
        double seconds = 0;
        std::string error;
        Eigen::MatrixXd rotation; // to the standard frame
        Eigen::MatrixXd symmetrized;
    };

    Result analyse(const Molecule& m, const Eigen::Matrix3d& R,
                   const Eigen::Vector3d& t, double noise, std::mt19937& gen)
    {
        Eigen::MatrixXd x = R * m.coords();
        x.colwise() += t;
        std::uniform_real_distribution<double> u(-noise, noise);
        for (Eigen::Index i = 0; i < x.size(); ++i)
            x(i) += u(gen) * misc::angstrom_to_bohr;

        Result res;
        const auto t0 = std::chrono::steady_clock::now();
        try {
            const SymmetryInfo si(
                x, m.q, SymmetryTolerances::uniform(5e-3).scaled(misc::angstrom_to_bohr));
            res.seconds = std::chrono::duration<double>(
                              std::chrono::steady_clock::now() - t0)
                              .count();

            res.rotation = si.rotation_to_std_frame();
            res.symmetrized = si.symmetrized_coords();
            res.found = si.symmetry_group().is_finite()
                            ? si.finite_symmetry_group().name()
                            : si.symmetry_group().name();

            const FiniteSymmetryGroup& g = si.finite_symmetry_group();
            const Eigen::MatrixXd& sc = si.symmetrized_coords(); // n x 3
            if (m.q.size() > 1) {
                for (std::size_t e = 0; e < g.rank(); ++e)
                    for (std::size_t a = 0; a < m.q.size(); ++a) {
                        const unsigned b = si.perm_rep()[e][a];
                        if (m.q[b] != m.q[a])
                            res.error = "perm_rep maps different elements";
                        const double d = (g.elements()[e] * sc.row(a).transpose() -
                                          sc.row(b).transpose())
                                             .norm();
                        res.max_asymmetry = std::max(res.max_asymmetry, d);
                    }
                const Eigen::MatrixXd xs =
                    si.rotation_to_std_frame() *
                    (x.colwise() - si.translation_to_std_frame());
                res.max_displacement = (xs - sc.transpose()).colwise().norm().maxCoeff();
            }
        } catch (const std::exception& e) {
            res.error = e.what();
        }
        return res;
    }

    Eigen::Matrix3d random_rotation(std::mt19937& gen)
    {
        std::normal_distribution<double> n(0, 1);
        Eigen::Quaterniond qq(n(gen), n(gen), n(gen), n(gen));
        qq.normalize();
        return qq.toRotationMatrix();
    }

    unsigned survey_orientations()
    {
        const char* s = std::getenv("SYMMETRY_SURVEY_ORIENTATIONS");
        return s ? std::atoi(s) : 2;
    }

    void survey(const std::vector<Case>& cases, double noise)
    {
        std::mt19937 gen(20261221);
        const unsigned n_orient = survey_orientations();
        for (const Case& c : cases) {
            BOOST_REQUIRE_MESSAGE(c.m.min_distance() > 0.2,
                                  c.label << ": atoms too close");
            for (unsigned k = 0; k < n_orient; ++k) {
                const Eigen::Matrix3d R =
                    k == 0 ? Eigen::Matrix3d::Identity() : random_rotation(gen);
                const Eigen::Vector3d t =
                    k == 0 ? Eigen::Vector3d(Eigen::Vector3d::Zero())
                           : Eigen::Vector3d(3 * Eigen::Vector3d::Random());
                const Result res = analyse(c.m, R, t, noise, gen);
                if (std::getenv("SYMMETRY_PRINT_FRAMES")) {
                    const Eigen::IOFormat fmt(8, Eigen::DontAlignCols, " ", " ");
                    std::cout << "frame " << c.label << " " << noise << " " << k << " "
                              << res.found << " R " << res.rotation.format(fmt) << std::endl;
                    std::cout << "coords " << c.label << " " << noise << " " << k << " "
                              << res.symmetrized.format(fmt) << std::endl;
                }
                if (std::getenv("SYMMETRY_SURVEY_VERBOSE") || res.found != c.expected)
                    std::cout << std::left << std::setw(22) << c.label << " noise "
                          << std::setw(7) << noise << " orient " << k
                          << " expected " << std::setw(4) << c.expected
                          << " found " << std::setw(4) << res.found
                          << (res.found == c.expected ? " OK  " : " BAD ")
                          << " asym " << std::setw(9) << std::setprecision(2)
                          << res.max_asymmetry << " disp " << std::setw(9)
                          << res.max_displacement << " t " << res.seconds
                          << " s " << res.error << std::setprecision(6)
                          << std::endl;
                BOOST_CHECK_MESSAGE(res.error.empty(), c.label << ": " << res.error);
                BOOST_CHECK_MESSAGE(res.found == c.expected,
                                    c.label << " (noise " << noise << ", orientation "
                                            << k << "): expected " << c.expected
                                            << ", found " << res.found);
                BOOST_CHECK_MESSAGE(res.max_asymmetry < 1e-10,
                                    c.label << " (noise " << noise << ", orientation "
                                            << k << "): symmetrized coordinates "
                                               "off by "
                                            << res.max_asymmetry);
            }
        }
    }
}

BOOST_AUTO_TEST_SUITE(symmetry_info)

BOOST_AUTO_TEST_CASE(generic_exact) { survey(generic_cases(), 0.0); }
BOOST_AUTO_TEST_CASE(generic_noisy) { survey(generic_cases(), 1e-3); }
BOOST_AUTO_TEST_CASE(molecules_exact) { survey(molecule_cases(), 0.0); }
BOOST_AUTO_TEST_CASE(molecules_rounded) { survey(molecule_cases(), 1e-4); }
BOOST_AUTO_TEST_CASE(molecules_noisy) { survey(molecule_cases(), 1e-3); }

// the time symmetry detection takes for larger molecules; run explicitly
// with --run_test=symmetry_info/timing
BOOST_AUTO_TEST_CASE(timing, *boost::unit_test::disabled())
{
    std::mt19937 gen(7);
    std::uniform_real_distribution<double> u(-1, 1);
    for (unsigned n : {25u, 50u, 100u, 200u, 400u}) {
        // a random cloud (C1) of n atoms at least 1 angstrom apart
        Molecule c1;
        const double box = std::cbrt(double(n)) * 1.2;
        while (c1.q.size() < n) {
            const Eigen::Vector3d x{box * u(gen), box * u(gen), box * u(gen)};
            bool ok = true;
            for (const Eigen::Vector3d& y : c1.r)
                if ((x - y).norm() < 1.0)
                    ok = false;
            if (ok)
                c1.add(6, x);
        }
        // n / 12 generic orbits of D3d
        Molecule d3d;
        for (unsigned k = 0; d3d.q.size() < n; ++k)
            d3d.add_orbit("D3d", 6, {0.9 + 0.8 * k, 0.3 + 0.1 * k, 0.5 + 0.37 * (k % 5)});
        for (const auto& [label, m] : {std::pair<std::string, Molecule>{"C1", c1}, {"D3d", d3d}}) {
            const auto t0 = std::chrono::steady_clock::now();
            const SymmetryInfo si(m.coords(), m.q,
                                  SymmetryTolerances::uniform(5e-3).scaled(misc::angstrom_to_bohr));
            const double t = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            std::cout << "timing " << label << " " << m.q.size() << " atoms: "
                      << si.finite_symmetry_group().name() << " in " << t << " s" << std::endl;
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()

#include "symmetry_kit/symmetry_operation_info.hpp"

BOOST_AUTO_TEST_SUITE(symmetry_groups)

// every predefined finite group: one identity, a complete character table,
// a label for every irreducible representation, the totally symmetric one
// first (core::state_symmetry relies on it)
BOOST_AUTO_TEST_CASE(group_tables)
{
    for (auto i = SymmetryGroups::instance().begin(); i != SymmetryGroups::instance().end(); ++i) {
        if (!i->second->is_finite())
            continue;
        const FiniteSymmetryGroup& g = dynamic_cast<const FiniteSymmetryGroup&>(*i->second);

        unsigned n_identity = 0;
        std::string ops;
        for (const Eigen::MatrixXd& e : g.elements()) {
            const SymmetryOperationInfo info(e);
            if (info.label() == "C1")
                ++n_identity;
            ops += " " + info.label();
        }
        BOOST_CHECK_MESSAGE(n_identity == 1, g.name() << ": " << n_identity
                                                      << " elements labelled C1:" << ops);

        double sum_dim2 = 0;
        for (Eigen::Index r = 0; r < g.character_table().rows(); ++r)
            sum_dim2 += std::norm(g.character_table()(r, 0));
        BOOST_CHECK_MESSAGE(std::abs(sum_dim2 - g.rank()) < 1e-8,
                            g.name() << ": sum of squared dimensions " << sum_dim2
                                     << " != " << g.rank());

        const std::vector<std::string>& labels = g.real_character_labels();
        BOOST_CHECK_MESSAGE(labels.size() == std::size_t(g.real_character_table().rows()),
                            g.name() << ": " << labels.size() << " labels for "
                                     << g.real_character_table().rows() << " irreps");
        std::string l;
        for (const std::string& s : labels) {
            BOOST_CHECK_MESSAGE(!s.empty(), g.name() << ": empty irrep label");
            l += " " + s;
        }
        BOOST_CHECK_MESSAGE(
            (g.real_character_table().row(0).array() - 1).abs().maxCoeff() < 1e-8,
            g.name() << ": the first irrep, " << labels.front()
                     << ", is not the totally symmetric one");
        BOOST_CHECK_MESSAGE(std::set<std::string>(labels.begin(), labels.end()).size() ==
                                labels.size(),
                            g.name() << ": repeated irrep labels:" << l);
        if (std::getenv("SYMMETRY_PRINT_TABLES")) {
            std::cout << std::left << std::setw(4) << g.name() << " rank " << std::setw(4)
                      << g.rank() << " irreps" << l << std::endl;
            std::cout << std::right << "      ";
            for (const auto& cc : g.conjugacy_classes())
                std::cout << std::setw(7)
                          << (cc.size() > 1 ? std::to_string(cc.size()) : std::string()) +
                                 SymmetryOperationInfo(g.elements()[cc.front()]).label();
            std::cout << "\n";
            for (Eigen::Index r = 0; r < g.real_character_table().rows(); ++r) {
                std::cout << std::setw(6) << labels[r];
                for (Eigen::Index c = 0; c < g.real_character_table().cols(); ++c)
                    std::cout << std::setw(7) << std::setprecision(3)
                              << g.real_character_table()(r, c);
                std::cout << "\n";
            }
            std::cout << std::left;
        }
    }
}

namespace {
    const FiniteSymmetryGroup& finite_group(const std::string& name)
    {
        return dynamic_cast<const FiniteSymmetryGroup&>(SymmetryGroups::instance().get(name));
    }

    // the character, an integer here, of the irreducible representation
    // irrep of g under the operation op of g
    double character(const FiniteSymmetryGroup& g, const std::string& irrep,
                     const Eigen::Matrix3d& op)
    {
        const std::vector<std::string>& labels = g.real_character_labels();
        const auto r = std::find(labels.begin(), labels.end(), irrep);
        BOOST_REQUIRE_MESSAGE(r != labels.end(), g.name() << " has no irrep " << irrep);
        for (std::size_t c = 0; c < g.conjugacy_classes().size(); ++c)
            for (unsigned e : g.conjugacy_classes()[c])
                if ((g.elements()[e] - op).norm() < 1e-8) {
                    const double chi = g.real_character_table()(r - labels.begin(), c);
                    BOOST_CHECK_SMALL(chi - std::round(chi), 1e-8);
                    return std::round(chi);
                }
        BOOST_FAIL(g.name() << " does not contain the operation\n" << op);
        return 0;
    }

    std::vector<std::string> sorted_labels(const FiniteSymmetryGroup& g)
    {
        std::vector<std::string> labels = g.real_character_labels();
        std::sort(labels.begin(), labels.end());
        return labels;
    }

    // rotation by pi about, and reflection through the plane normal to, the
    // direction of angle phi from x in the xy plane
    Eigen::Matrix3d c2_xy(double phi)
    {
        const Eigen::Vector3d n(std::cos(phi), std::sin(phi), 0);
        return 2 * n * n.transpose() - Eigen::Matrix3d::Identity();
    }

    Eigen::Matrix3d sigma(double phi) { return -c2_xy(phi); }
}

// Mulliken's labels, with the conventions of Cotton's tables: B1 is
// symmetric under the C2' axes, along x, and the sigma_v planes, through x;
// in D2 and D2h, B1, B2 and B3 are symmetric under the C2 along z, y and x.
BOOST_AUTO_TEST_CASE(mulliken_labels)
{
    using std::numbers::pi;
    const Eigen::Matrix3d c2x = c2_xy(0);
    const Eigen::Matrix3d c2y = c2_xy(pi / 2);
    const Eigen::Matrix3d c2z = Eigen::Vector3d(-1, -1, 1).asDiagonal();
    const Eigen::Matrix3d sxz = sigma(pi / 2); // the plane normal to y
    const Eigen::Matrix3d syz = sigma(0);
    const Eigen::Matrix3d inv = -Eigen::Matrix3d::Identity();

    const FiniteSymmetryGroup& c2v = finite_group("C2v");
    BOOST_CHECK((sorted_labels(c2v) == std::vector<std::string>{"A1", "A2", "B1", "B2"}));
    BOOST_CHECK_EQUAL(character(c2v, "B1", sxz), 1);
    BOOST_CHECK_EQUAL(character(c2v, "B1", syz), -1);
    BOOST_CHECK_EQUAL(character(c2v, "B2", syz), 1);

    for (const char* name : {"C4v", "C6v", "C8v"}) {
        const FiniteSymmetryGroup& g = finite_group(name);
        const unsigned n = name[1] - '0';
        BOOST_CHECK_EQUAL(character(g, "B1", sxz), 1);
        BOOST_CHECK_EQUAL(character(g, "B1", sigma(pi / 2 + pi / n)), -1);
        BOOST_CHECK_EQUAL(character(g, "B2", sigma(pi / 2 + pi / n)), 1);
    }

    const FiniteSymmetryGroup& d2 = finite_group("D2");
    BOOST_CHECK((d2.real_character_labels() == std::vector<std::string>{"A", "B1", "B2", "B3"}));
    for (const auto& [irrep, op] : {std::pair{"B1", c2z}, {"B2", c2y}, {"B3", c2x}})
        for (const Eigen::Matrix3d& c2 : {c2x, c2y, c2z})
            BOOST_CHECK_EQUAL(character(d2, irrep, c2), (c2 - op).norm() < 1e-8 ? 1 : -1);

    const FiniteSymmetryGroup& d2h = finite_group("D2h");
    BOOST_CHECK((d2h.real_character_labels() ==
                 std::vector<std::string>{"Ag", "B1g", "B2g", "B3g", "Au", "B1u", "B2u", "B3u"}));
    BOOST_CHECK_EQUAL(character(d2h, "B1u", c2z), 1);
    BOOST_CHECK_EQUAL(character(d2h, "B1u", inv), -1);
    BOOST_CHECK_EQUAL(character(d2h, "B3g", c2x), 1);
    BOOST_CHECK_EQUAL(character(d2h, "B3g", c2y), -1);

    for (const char* name : {"D4", "D4h", "D6", "D6h", "D8", "D8h"}) {
        const FiniteSymmetryGroup& g = finite_group(name);
        const unsigned n = name[1] - '0';
        const bool h = std::string(name).back() == 'h';
        const std::string b1 = h ? "B1g" : "B1", b2 = h ? "B2g" : "B2";
        BOOST_CHECK_EQUAL(character(g, b1, c2x), 1);
        BOOST_CHECK_EQUAL(character(g, b1, c2_xy(pi / n)), -1);
        BOOST_CHECK_EQUAL(character(g, b2, c2x), -1);
        if (h) {
            BOOST_CHECK_EQUAL(character(g, "B1u", c2x), 1);
            BOOST_CHECK_EQUAL(character(g, "B1u", inv), -1);
        }
    }

    for (const char* name : {"D2d", "D4d", "D6d", "D8d"}) {
        const FiniteSymmetryGroup& g = finite_group(name);
        const unsigned n = name[1] - '0';
        BOOST_CHECK_EQUAL(character(g, "B1", c2x), 1);
        BOOST_CHECK_EQUAL(character(g, "B2", c2x), -1);
        // sigma_d bisects neighbouring C2' axes
        BOOST_CHECK_EQUAL(character(g, "B1", sigma(pi / 2 + pi / (2 * n))), -1);
        BOOST_CHECK_EQUAL(character(g, "B2", sigma(pi / 2 + pi / (2 * n))), 1);
    }
}

// The labels in the cubic and icosahedral groups of the irreducible
// representations of 1, of (x, y, z), of the rotations about x, y and z, of
// (xy, yz, zx) and of xyz, as in the last columns of the character tables.
BOOST_AUTO_TEST_CASE(labels_of_functions)
{
    using Character = std::function<double(const Eigen::Matrix3d&)>;

    const auto label = [](const FiniteSymmetryGroup& g, const Character& chi) {
        for (Eigen::Index r = 0; r < g.real_character_table().rows(); ++r) {
            double d = 0;
            for (std::size_t c = 0; c < g.conjugacy_classes().size(); ++c)
                for (unsigned e : g.conjugacy_classes()[c])
                    d = std::max(d, std::abs(g.real_character_table()(r, c) -
                                             chi(g.elements()[e])));
            if (d < 1e-8)
                return g.real_character_labels()[r];
        }
        return std::string("none");
    };

    const Character one = [](const Eigen::Matrix3d&) { return 1.; };
    const Character vector = [](const Eigen::Matrix3d& g) { return g.trace(); };
    const Character rotations = [](const Eigen::Matrix3d& g) {
        return g.determinant() * g.trace();
    };
    // these for the cubic groups, whose elements permute the axes and
    // change their signs
    const Character products = [](const Eigen::Matrix3d& g) {
        double chi = 0;
        for (int i = 0; i < 3; ++i) {
            const int j = (i + 1) % 3;
            chi += g(i, i) * g(j, j) + g(i, j) * g(j, i);
        }
        return chi;
    };
    const Character xyz = [](const Eigen::Matrix3d& g) {
        return g.colwise().sum().prod();
    };

    const std::map<std::string, std::array<std::string, 5>> cubic = {
        {"T", {"A", "T", "T", "T", "A"}},
        {"Th", {"Ag", "Tu", "Tg", "Tg", "Au"}},
        {"Td", {"A1", "T2", "T1", "T2", "A1"}},
        {"O", {"A1", "T1", "T1", "T2", "A2"}},
        {"Oh", {"A1g", "T1u", "T1g", "T2g", "A2u"}}};
    for (const auto& [name, expected] : cubic)
        BOOST_TEST_CONTEXT(name)
        {
            const FiniteSymmetryGroup& g = finite_group(name);
            BOOST_CHECK_EQUAL(label(g, one), expected[0]);
            BOOST_CHECK_EQUAL(label(g, vector), expected[1]);
            BOOST_CHECK_EQUAL(label(g, rotations), expected[2]);
            BOOST_CHECK_EQUAL(label(g, products), expected[3]);
            BOOST_CHECK_EQUAL(label(g, xyz), expected[4]);
        }

    const std::map<std::string, std::array<std::string, 3>> icosahedral = {
        {"I", {"A", "T1", "T1"}}, {"Ih", {"Ag", "T1u", "T1g"}}};
    for (const auto& [name, expected] : icosahedral)
        BOOST_TEST_CONTEXT(name)
        {
            const FiniteSymmetryGroup& g = finite_group(name);
            BOOST_CHECK_EQUAL(label(g, one), expected[0]);
            BOOST_CHECK_EQUAL(label(g, vector), expected[1]);
            BOOST_CHECK_EQUAL(label(g, rotations), expected[2]);
        }
}

// A planar C2v molecule lies in the yz plane (Mulliken), so that the
// out-of-plane lone pair of water belongs to B1.
BOOST_AUTO_TEST_CASE(water_orientation)
{
    // O at the origin, the hydrogens at 0.96 A and 104.5 degrees, rotated
    const double r = 0.96 * misc::angstrom_to_bohr, a = 104.5 * std::numbers::pi / 180;
    Eigen::Matrix3d coords;
    coords.col(0) = Eigen::Vector3d::Zero();
    coords.col(1) = r * Eigen::Vector3d(std::sin(a / 2), 0, std::cos(a / 2));
    coords.col(2) = r * Eigen::Vector3d(-std::sin(a / 2), 0, std::cos(a / 2));
    const Eigen::Matrix3d q = Eigen::Quaterniond(0.3, 0.5, -0.4, 0.7).normalized().toRotationMatrix();
    const SymmetryInfo info(q * coords, {8, 1, 1},
                            SymmetryTolerances::uniform(5e-3).scaled(misc::angstrom_to_bohr));

    BOOST_CHECK_EQUAL(info.finite_symmetry_group().name(), "C2v");
    BOOST_CHECK_SMALL(info.symmetrized_coords().col(0).norm(), 1e-10);
}

namespace {
    double rotation_angle(const Eigen::MatrixXd& R)
    {
        return std::acos(std::clamp(0.5 * (R.trace() - 1), -1.0, 1.0));
    }

    // how far the symmetrized coordinates are from symmetric
    double asymmetry(const SymmetryInfo& si)
    {
        const FiniteSymmetryGroup& g = si.finite_symmetry_group();
        const Eigen::MatrixXd& sc = si.symmetrized_coords(); // n x 3
        double d = 0;
        for (std::size_t e = 0; e < g.rank(); ++e)
            for (Eigen::Index a = 0; a < sc.rows(); ++a)
                d = std::max(d,
                             (g.elements()[e] * sc.row(a).transpose() -
                              sc.row(si.perm_rep()[e][a]).transpose())
                                 .norm());
        return d;
    }

    std::string group_name(const SymmetryInfo& si)
    {
        return si.symmetry_group().name();
    }

    /**
     * NEAREST_FRAME: a molecule in any of its standard orientations, with
     * noise, stays in it, rotated by no more than the noise; from a random
     * orientation it gets the group of CONVENTIONAL_FRAME, symmetrized
     * coordinates as symmetric, and a rotation by no larger an angle.
     */
    void nearest_frame_survey(const std::vector<Case>& cases)
    {
        std::mt19937 gen(20261224);
        const SymmetryTolerances tol =
            SymmetryTolerances::uniform(5e-3).scaled(misc::angstrom_to_bohr);
        std::uniform_real_distribution<double> noise(-1e-6 * misc::angstrom_to_bohr,
                                                     1e-6 * misc::angstrom_to_bohr);

        for (const Case& c : cases) {
            const Eigen::MatrixXd x0 = random_rotation(gen) * c.m.coords();
            const SymmetryInfo conventional(
                x0, c.m.q, tol, nullptr, SymmetryInfo::CONVENTIONAL_FRAME);
            const SymmetryInfo nearest(x0, c.m.q, tol, nullptr, SymmetryInfo::NEAREST_FRAME);
            BOOST_CHECK_EQUAL(group_name(nearest), group_name(conventional));
            BOOST_CHECK_MESSAGE(rotation_angle(nearest.rotation_to_std_frame()) <=
                                    rotation_angle(conventional.rotation_to_std_frame()) + 1e-8,
                                c.label << ": the nearest frame is further away");
            if (c.m.q.size() > 1)
                BOOST_CHECK_MESSAGE(asymmetry(nearest) < 1e-10,
                                    c.label << ": symmetrized coordinates off by "
                                            << asymmetry(nearest));

            // the standard orientations: the rotations that take the group,
            // in its standard frame, onto itself; for a linear molecule,
            // the standard frame only
            const Eigen::MatrixXd s = conventional.symmetrized_coords().transpose();
            std::vector<Eigen::Matrix3d> frames{Eigen::Matrix3d::Identity()};
            if (conventional.symmetry_type() == SymmetryInfo::NON_LINEAR_SYMMETRY) {
                const FiniteSymmetryGroup& g = conventional.finite_symmetry_group();
                frames = subgroup_orientations(
                    g, std::vector<Eigen::Matrix3d>(g.elements().begin(), g.elements().end()),
                    1e-6);
            }
            BOOST_CHECK_MESSAGE(!frames.empty(), c.label << ": no standard orientation");

            for (const Eigen::Matrix3d& N : frames) {
                Eigen::MatrixXd x = N * s;
                for (Eigen::Index i = 0; i < x.size(); ++i)
                    x(i) += noise(gen);
                const SymmetryInfo info(x, c.m.q, tol, nullptr, SymmetryInfo::NEAREST_FRAME);
                BOOST_CHECK_EQUAL(group_name(info), group_name(conventional));
                BOOST_CHECK_MESSAGE(rotation_angle(info.rotation_to_std_frame()) < 1e-4,
                                    c.label << ": a standard orientation turned by "
                                            << rotation_angle(info.rotation_to_std_frame()));
            }
        }
    }
}

BOOST_AUTO_TEST_CASE(nearest_frame_generic) { nearest_frame_survey(generic_cases()); }
BOOST_AUTO_TEST_CASE(nearest_frame_molecules) { nearest_frame_survey(molecule_cases()); }

// The steps of a geometry optimization of NH3 (C3v): the conventional
// frame takes the in-plane axes from the degenerate principal axes, so
// rounding decides which of the six frames about z the step gets, half of
// them with the H triangle mirrored; the nearest frame stays put.
BOOST_AUTO_TEST_CASE(nearest_frame_ammonia)
{
    const SymmetryTolerances tol = SymmetryTolerances::uniform(1e-3);
    const double pi = std::numbers::pi;
    Eigen::MatrixXd x(3, 4);
    x.col(0) = Eigen::Vector3d(0, 0, 0.2);
    for (int k = 0; k < 3; ++k)
        x.col(k + 1) = Eigen::Vector3d(1.8 * std::cos(2 * pi * k / 3),
                                       1.8 * std::sin(2 * pi * k / 3),
                                       -0.5);
    const std::vector<unsigned> q{7, 1, 1, 1};

    std::mt19937 gen(37);
    std::uniform_real_distribution<double> noise(-1e-9, 1e-9);
    std::set<long> conventional_frames;
    for (int trial = 0; trial < 50; ++trial) {
        Eigen::MatrixXd y = x;
        for (Eigen::Index i = 0; i < y.size(); ++i)
            y(i) += noise(gen);

        const SymmetryInfo nearest(y, q, tol, nullptr, SymmetryInfo::NEAREST_FRAME);
        BOOST_CHECK_EQUAL(nearest.finite_symmetry_group().name(), "C3v");
        BOOST_CHECK_SMALL(rotation_angle(nearest.rotation_to_std_frame()), 1e-6);
        BOOST_CHECK_SMALL((nearest.symmetrized_coords().transpose() -
                           (x.colwise() - nearest.translation_to_std_frame()))
                              .cwiseAbs()
                              .maxCoeff(),
                          1e-6);

        // the turn about z of the conventional frame, in degrees
        const SymmetryInfo conventional(y, q, tol);
        const Eigen::MatrixXd& R = conventional.rotation_to_std_frame();
        conventional_frames.insert(
            std::lround(std::atan2(R(1, 0), R(0, 0)) * 180 / pi) % 360);
    }
    BOOST_TEST_MESSAGE("conventional frames turned by " << conventional_frames.size()
                                                         << " different angles");

    // lowered to Cs, as with symmetry_group: z along the normal of one of
    // the planes, and any turn about it allowed
    const SymmetryGroup& cs = SymmetryGroups::instance().get("Cs");
    const SymmetryInfo lowered(x, q, tol, &cs, SymmetryInfo::CONVENTIONAL_FRAME);
    const Eigen::MatrixXd s = lowered.symmetrized_coords().transpose();
    for (int trial = 0; trial < 10; ++trial) {
        Eigen::MatrixXd y = s;
        for (Eigen::Index i = 0; i < y.size(); ++i)
            y(i) += noise(gen);
        const SymmetryInfo nearest(y, q, tol, &cs, SymmetryInfo::NEAREST_FRAME);
        BOOST_CHECK_EQUAL(nearest.finite_symmetry_group().name(), "Cs");
        BOOST_CHECK_SMALL(rotation_angle(nearest.rotation_to_std_frame()), 1e-6);
    }
}

BOOST_AUTO_TEST_SUITE_END()

// Symmetry lowered on request to a subgroup of that of the molecule
BOOST_AUTO_TEST_SUITE(lowered_symmetry)

namespace {
    const FiniteSymmetryGroup& finite_group(const std::string& name)
    {
        return dynamic_cast<const FiniteSymmetryGroup&>(SymmetryGroups::instance().get(name));
    }

    const SymmetryTolerances tol5 =
        SymmetryTolerances::uniform(5e-3).scaled(misc::angstrom_to_bohr);

    std::vector<const FiniteSymmetryGroup*> finite_groups()
    {
        std::vector<const FiniteSymmetryGroup*> groups;
        for (auto i = SymmetryGroups::instance().begin(); i != SymmetryGroups::instance().end(); ++i)
            if (i->second->is_finite())
                groups.push_back(dynamic_cast<const FiniteSymmetryGroup*>(i->second));
        return groups;
    }

    // the distinct copies of sub in super: sets of elements R^T s R
    std::size_t copies(const FiniteSymmetryGroup& sub, const SymmetryGroup& super)
    {
        std::vector<std::vector<Eigen::Matrix3d>> sets;
        for (const Eigen::Matrix3d& R : subgroup_orientations(sub, super)) {
            std::vector<Eigen::Matrix3d> set;
            for (const Eigen::MatrixXd& s : sub.elements())
                set.push_back(R.transpose() * s * R);
            const auto same = [&](const std::vector<Eigen::Matrix3d>& other) {
                return std::all_of(set.begin(), set.end(), [&](const Eigen::Matrix3d& g) {
                    return std::any_of(other.begin(), other.end(), [&](const Eigen::Matrix3d& h) {
                        return (g - h).cwiseAbs().maxCoeff() < 1e-6;
                    });
                });
            };
            if (std::none_of(sets.begin(), sets.end(), same))
                sets.push_back(set);
        }
        return sets.size();
    }

    bool has_identity(const std::vector<Eigen::Matrix3d>& frames)
    {
        return std::any_of(frames.begin(), frames.end(), [](const Eigen::Matrix3d& R) {
            return (R - Eigen::Matrix3d::Identity()).cwiseAbs().maxCoeff() < 1e-10;
        });
    }

    const Molecule& molecule(const std::string& label)
    {
        static const std::vector<Case> cases = molecule_cases();
        for (const Case& c : cases)
            if (c.label == label)
                return c.m;
        throw std::runtime_error("no molecule " + label);
    }

    std::string group_name(const SymmetryInfo& si)
    {
        return si.symmetry_group().is_finite() ? si.finite_symmetry_group().name()
                                               : si.symmetry_group().name();
    }

    // the input moved at random
    Eigen::MatrixXd moved(const Molecule& m, std::mt19937& gen)
    {
        Eigen::MatrixXd x = random_rotation(gen) * m.coords();
        x.colwise() += Eigen::Vector3d(1.3, -0.7, 2.1);
        return x;
    }

    // the properties every result has: a proper rotation, symmetrized
    // coordinates that the elements permute as perm_rep says, close to the
    // input in the standard frame
    void check_info(const SymmetryInfo& si, const Eigen::MatrixXd& x,
                    const std::vector<unsigned>& q, const std::string& context,
                    double max_displacement = 1e-8)
    {
        const Eigen::MatrixXd& R = si.rotation_to_std_frame();
        BOOST_CHECK_MESSAGE((R.transpose() * R - Eigen::Matrix3d::Identity()).norm() < 1e-10 &&
                                std::abs(R.determinant() - 1) < 1e-10,
                            context << ": not a proper rotation\n"
                                    << R);
        const FiniteSymmetryGroup& g = si.finite_symmetry_group();
        BOOST_REQUIRE_EQUAL(si.perm_rep().size(), g.rank());
        const Eigen::MatrixXd& sc = si.symmetrized_coords();
        double asym = 0;
        for (std::size_t e = 0; e < g.rank(); ++e)
            for (std::size_t a = 0; a < q.size(); ++a) {
                const unsigned b = si.perm_rep()[e][a];
                BOOST_CHECK_MESSAGE(q[b] == q[a], context << ": perm_rep maps different elements");
                asym = std::max(asym, (g.elements()[e] * sc.row(a).transpose() -
                                       sc.row(b).transpose())
                                          .norm());
            }
        BOOST_CHECK_MESSAGE(asym < 1e-10, context << ": symmetrized coordinates off by " << asym);
        const Eigen::MatrixXd xs = R * (x.colwise() - si.translation_to_std_frame());
        const double disp = (xs - sc.transpose()).colwise().norm().maxCoeff();
        BOOST_CHECK_MESSAGE(disp < max_displacement,
                            context << ": the atoms moved by " << disp);
    }

    // the number of atoms within 1e-8 of the line along u
    unsigned on_line(const SymmetryInfo& si, const Eigen::Vector3d& u)
    {
        unsigned n = 0;
        for (Eigen::Index a = 0; a < si.symmetrized_coords().rows(); ++a)
            if (u.cross(Eigen::Vector3d(si.symmetrized_coords().row(a))).norm() < 1e-8)
                ++n;
        return n;
    }

    // whether all the atoms are within 1e-8 of the plane normal to u
    bool in_plane(const SymmetryInfo& si, const Eigen::Vector3d& u)
    {
        return (si.symmetrized_coords() * u).cwiseAbs().maxCoeff() < 1e-8;
    }
}

// every orientation found is a proper rotation that takes sub into super;
// a group is a subgroup of itself in its own standard orientation
BOOST_AUTO_TEST_CASE(orientations_valid)
{
    for (const FiniteSymmetryGroup* sup : finite_groups())
        for (const FiniteSymmetryGroup* sub : finite_groups()) {
            const std::vector<Eigen::Matrix3d> frames = subgroup_orientations(*sub, *sup);
            for (const Eigen::Matrix3d& R : frames) {
                BOOST_CHECK_SMALL((R.transpose() * R - Eigen::Matrix3d::Identity()).norm(), 1e-12);
                BOOST_CHECK_SMALL(R.determinant() - 1, 1e-12);
                for (const Eigen::MatrixXd& s : sub->elements())
                    BOOST_CHECK_MESSAGE(sup->contains(R.transpose() * s * R, 1e-8),
                                        sub->name() << " in " << sup->name());
            }
            if (sub == sup)
                BOOST_CHECK_MESSAGE(has_identity(frames), sub->name() << " in itself");
            if (sub->rank() > sup->rank() || sup->rank() % sub->rank())
                BOOST_CHECK_MESSAGE(frames.empty(), sub->name() << " in " << sup->name());
        }
}

// every copy of the subgroup is found
BOOST_AUTO_TEST_CASE(copies_of_subgroups)
{
    const struct {
        const char* sub;
        const char* super;
        std::size_t n;
    } cases[] = {
        {"C2v", "D2h", 3}, {"Cs", "C2v", 2},  {"C1", "C2v", 1},  {"C2v", "C2v", 1},
        {"C3v", "Td", 4},  {"D2d", "Td", 3},  {"S4", "Td", 3},   {"D2", "Td", 1},
        {"Cs", "Td", 6},   {"C2v", "Td", 3},  {"Cs", "D6h", 7},  {"C2v", "D6h", 9},
        {"C2h", "D6h", 7}, {"D2h", "D6h", 3}, {"D3h", "D6h", 2}, {"D3d", "D6h", 2},
        {"C6v", "D6h", 1}, {"C2", "Oh", 9},   {"C3", "Oh", 4},   {"C4", "Oh", 3},
        {"D3d", "Oh", 4},  {"D4h", "Oh", 3},  {"Td", "Oh", 1},   {"Th", "Oh", 1},
        {"C5v", "Ih", 6},  {"D5d", "Ih", 6},  {"D3d", "Ih", 10}, {"D2h", "Ih", 5},
        {"Th", "Ih", 5},   {"T", "I", 5},     {"Ci", "D3d", 1},  {"D4d", "D8h", 2},
        {"S8", "D4d", 1},  {"C4h", "D4h", 1}, {"S6", "Th", 4},   {"C3h", "D6h", 1}};
    for (const auto& c : cases)
        BOOST_CHECK_MESSAGE(copies(finite_group(c.sub), finite_group(c.super)) == c.n,
                            c.sub << " in " << c.super << ": "
                                  << copies(finite_group(c.sub), finite_group(c.super))
                                  << " copies, expected " << c.n);

    const std::pair<const char*, const char*> not_subgroups[] = {
        {"C3v", "D2h"}, {"Th", "Td"},  {"Td", "Th"},  {"D5h", "Ih"}, {"D3h", "Oh"},
        {"O", "I"},     {"Td", "Ih"},  {"D4d", "D4h"}, {"C2h", "C2v"}, {"Ci", "C2v"},
        {"S4", "C4v"},  {"C4h", "D4d"}, {"D6", "Oh"},  {"C5v", "Oh"}, {"S6", "Td"}};
    for (const auto& [sub, super] : not_subgroups)
        BOOST_CHECK_MESSAGE(subgroup_orientations(finite_group(sub), finite_group(super)).empty(),
                            sub << " is not a subgroup of " << super);
}

// subgroups of the groups of linear molecules and atoms
BOOST_AUTO_TEST_CASE(infinite_groups)
{
    const SymmetryGroups& groups = SymmetryGroups::instance();
    const SymmetryGroup& dinfh = groups.get("D*h");
    const SymmetryGroup& cinfv = groups.get("C*v");
    const SymmetryGroup& kh = groups.get("Kh");

    for (const char* g : {"C2v", "D2h", "D6h", "D8d", "C2h", "S10", "Ci", "Cs"})
        BOOST_CHECK_MESSAGE(has_identity(subgroup_orientations(finite_group(g), dinfh)), g);
    for (const char* g : {"Td", "Oh", "T", "Ih"})
        BOOST_CHECK_MESSAGE(subgroup_orientations(finite_group(g), dinfh).empty(), g);
    for (const char* g : {"C2v", "C3v", "C8v", "C5"})
        BOOST_CHECK_MESSAGE(has_identity(subgroup_orientations(finite_group(g), cinfv)), g);
    // the plane of Cs contains the axis, never perpendicular as in Cs itself
    const std::vector<Eigen::Matrix3d> cs = subgroup_orientations(finite_group("Cs"), cinfv);
    BOOST_CHECK(!cs.empty() && !has_identity(cs));
    for (const char* g : {"Ci", "C2h", "D2", "S4"})
        BOOST_CHECK_MESSAGE(subgroup_orientations(finite_group(g), cinfv).empty(), g);
    for (const FiniteSymmetryGroup* g : finite_groups())
        BOOST_CHECK_MESSAGE(has_identity(subgroup_orientations(*g, kh)), g->name());

    BOOST_CHECK_EQUAL(groups.find("c2V").name(), "C2v");
    BOOST_CHECK_EQUAL(groups.find("d*H").name(), "D*h");
    BOOST_CHECK_THROW(groups.find("C9v"), std::runtime_error);
}

// with its own group, the result is the same as without a request
BOOST_AUTO_TEST_CASE(own_group_unchanged)
{
    std::mt19937 gen(20261222);
    for (const Case& c : molecule_cases()) {
        const Eigen::MatrixXd x = moved(c.m, gen);
        const SymmetryInfo plain(x, c.m.q, tol5);
        std::vector<std::string> names = {c.expected};
        if (!plain.symmetry_group().is_finite())
            names.push_back(plain.finite_symmetry_group().name());
        for (const std::string& name : names) {
            const SymmetryInfo si(x, c.m.q, tol5, SymmetryGroups::instance().get(name));
            BOOST_CHECK_MESSAGE(&si.symmetry_group() == &plain.symmetry_group() &&
                                    &si.finite_symmetry_group() == &plain.finite_symmetry_group() &&
                                    si.rotation_to_std_frame() == plain.rotation_to_std_frame() &&
                                    si.symmetrized_coords() == plain.symmetrized_coords() &&
                                    si.perm_rep() == plain.perm_rep() &&
                                    si.unique_atoms() == plain.unique_atoms(),
                                c.label << " with " << name);
        }
    }
}

// a group that is not a subgroup of that of the molecule
BOOST_AUTO_TEST_CASE(too_high)
{
    std::mt19937 gen(5);
    const std::pair<const char*, const char*> cases[] = {
        {"water", "D2h"},    {"water", "C3v"},   {"water", "Ci"},    {"water", "D*h"},
        {"benzene", "Oh"},   {"benzene", "D6d"}, {"ethylene", "D2d"}, {"methane", "Oh"},
        {"methane", "Th"},   {"methane", "S6"},  {"CO2", "Td"},      {"CO2", "Kh"},
        {"HCN", "D*h"},      {"HCN", "Ci"},      {"HCN", "C2h"},     {"C60", "Oh"},
        {"C60", "D5h"},      {"CHFClBr", "Cs"}};
    for (const auto& [label, group] : cases) {
        const Molecule& m = molecule(label);
        BOOST_CHECK_THROW(SymmetryInfo(moved(m, gen), m.q, tol5,
                                       SymmetryGroups::instance().get(group)),
                          std::runtime_error);
    }
}

// lowered symmetry of real molecules, from inputs in random orientations
BOOST_AUTO_TEST_CASE(molecules)
{
    std::mt19937 gen(1221);
    const Eigen::Vector3d x = Eigen::Vector3d::UnitX();
    const Eigen::Vector3d y = Eigen::Vector3d::UnitY();
    const Eigen::Vector3d z = Eigen::Vector3d::UnitZ();

    const auto lowered = [&](const std::string& label, const std::string& group) {
        const Molecule& m = molecule(label);
        const Eigen::MatrixXd coords = moved(m, gen);
        const SymmetryInfo si(coords, m.q, tol5, SymmetryGroups::instance().get(group));
        const std::string context = label + " in " + group;
        BOOST_CHECK_MESSAGE(group_name(si) == group, context << ": " << group_name(si));
        check_info(si, coords, m.q, context);
        return si;
    };

    for (const char* g : {"C2", "Cs", "C1"})
        BOOST_CHECK_EQUAL(lowered("water", g).detected_symmetry_group().name(), "C2v");
    // the mirror plane of the molecule, which leaves all the atoms in place
    BOOST_CHECK(in_plane(lowered("water", "Cs"), z));
    BOOST_CHECK_EQUAL(on_line(lowered("water", "C2"), z), 1u);

    for (const char* g : {"Cs", "C2h"})
        BOOST_CHECK_MESSAGE(in_plane(lowered("benzene", g), z), g);
    for (const char* g : {"D6", "C6v", "C6h", "D3d", "D2h", "D2", "C2", "C3", "S6"})
        lowered("benzene", g);
    // C2' through atoms
    BOOST_CHECK_EQUAL(on_line(lowered("benzene", "D3h"), x), 4u);
    {
        // C2 through atoms, the plane of the molecule a mirror plane
        const SymmetryInfo si = lowered("benzene", "C2v");
        BOOST_CHECK_EQUAL(on_line(si, z), 4u);
        BOOST_CHECK(in_plane(si, x) || in_plane(si, y));
    }

    {
        const SymmetryInfo si = lowered("methane", "C3v");
        BOOST_CHECK_EQUAL(on_line(si, z), 2u);
        BOOST_CHECK_SMALL(si.symmetrized_coords().row(0).norm(), 1e-10);
    }
    for (const char* g : {"D2d", "S4", "C2v", "Cs", "C3", "D2", "T", "C2", "C1"})
        lowered("methane", g);

    // C2 along C=C, the plane of the molecule a mirror plane
    BOOST_CHECK_EQUAL(on_line(lowered("ethylene", "C2v"), z), 2u);
    BOOST_CHECK(in_plane(lowered("ethylene", "C2h"), z));
    lowered("ethylene", "D2");

    for (const char* g : {"D2h", "C2v", "D6h", "D4d", "C2h", "S10"})
        BOOST_CHECK_MESSAGE(on_line(lowered("CO2", g), z) == 3u, "CO2 in " << g);
    BOOST_CHECK(in_plane(lowered("CO2", "Cs"), z));
    BOOST_CHECK_EQUAL(lowered("CO2", "C*v").finite_symmetry_group().name(), "C4v");
    BOOST_CHECK(in_plane(lowered("HCN", "Cs"), z));
    BOOST_CHECK_EQUAL(on_line(lowered("HCN", "C3v"), z), 3u);

    for (const char* g : {"Oh", "Td", "C2v", "C1"})
        lowered("argon", g);
    BOOST_CHECK_EQUAL(lowered("argon", "D*h").finite_symmetry_group().name(), "D4h");

    for (const char* g : {"Th", "D5d", "D3d", "D2h", "C5v", "I", "Ci"})
        lowered("C60", g);
    for (const char* g : {"D4h", "D3d", "Td", "C4v", "D2d"})
        lowered("SF6", g);
}

// coordinates already in a standard orientation of the requested group stay
// where they are (centred), so that the input can pick one copy of it
BOOST_AUTO_TEST_CASE(input_orientation_kept)
{
    const Eigen::Vector3d t(0.4, -1.1, 0.2);
    for (const auto& [label, group] :
         {std::pair<const char*, const char*>{"benzene", "C2v"},
          {"methane", "D2d"},
          {"methane", "C1"},
          {"ethylene", "C2v"},
          {"CO2", "D2h"}}) {
        const Molecule& m = molecule(label);
        Eigen::MatrixXd coords = m.coords();
        coords.colwise() += t;
        const SymmetryInfo si(coords, m.q, tol5, SymmetryGroups::instance().get(group));
        BOOST_CHECK_EQUAL(group_name(si), group);
        BOOST_CHECK_MESSAGE((si.rotation_to_std_frame() - Eigen::Matrix3d::Identity()).norm() < 1e-10,
                            label << " in " << group << ":\n"
                                  << si.rotation_to_std_frame());
        check_info(si, coords, m.q, std::string(label) + " in " + group);
    }
    // the C2 perpendicular to the ring, not through atoms
    const Molecule& benzene = molecule("benzene");
    const SymmetryInfo si(benzene.coords(), benzene.q, tol5, SymmetryGroups::instance().get("C2v"));
    BOOST_CHECK_EQUAL(on_line(si, Eigen::Vector3d::UnitZ()), 0u);
}

// the symmetrized coordinates of a lowered symmetry, given again as in a
// step of a geometry optimization, keep their frame
BOOST_AUTO_TEST_CASE(stable_frame)
{
    std::mt19937 gen(77);
    const SymmetryTolerances step_tol = SymmetryTolerances::uniform(1e-3);
    for (const auto& [label, group] :
         {std::pair<const char*, const char*>{"water", "Cs"},
          {"benzene", "C2v"},
          {"benzene", "D3h"},
          {"methane", "C3v"},
          {"ethylene", "C2h"},
          {"CO2", "Cs"},
          {"C60", "D3d"}}) {
        const Molecule& m = molecule(label);
        const SymmetryGroup& g = SymmetryGroups::instance().get(group);
        const SymmetryInfo first(moved(m, gen), m.q, tol5, g);
        const Eigen::MatrixXd x = first.symmetrized_coords().transpose();
        const SymmetryInfo next(x, m.q, step_tol, g);
        BOOST_CHECK_EQUAL(group_name(next), group);
        BOOST_CHECK_MESSAGE((next.rotation_to_std_frame() - Eigen::Matrix3d::Identity()).norm() < 1e-10,
                            label << " in " << group);
        BOOST_CHECK_MESSAGE((next.symmetrized_coords() - first.symmetrized_coords()).norm() < 1e-10,
                            label << " in " << group);
    }
}

// continue_from: the transformation to the standard frame of the last step of
// a geometry optimization, from the frame of the input
BOOST_AUTO_TEST_CASE(transformation_from_the_input)
{
    std::mt19937 gen(78);
    const SymmetryTolerances step_tol = SymmetryTolerances::uniform(1e-3);
    for (const char* label : {"water", "methane", "CO2"}) {
        const Molecule& m = molecule(label);
        const SymmetryInfo first(moved(m, gen), m.q, tol5);
        // larger, and moved on, as by the optimization
        const Eigen::Matrix3d turn =
            Eigen::AngleAxisd(0.3, Eigen::Vector3d(1, 2, -1).normalized()).toRotationMatrix();
        const Eigen::Vector3d shift(0.2, -0.1, 0.3);
        const Eigen::MatrixXd x =
            (1.1 * turn * first.symmetrized_coords().transpose()).colwise() + shift;
        SymmetryInfo last(x, m.q, step_tol, nullptr, SymmetryInfo::NEAREST_FRAME);
        last.continue_from(first);

        // x in the frame of the input
        const Eigen::MatrixXd input =
            (first.rotation_to_std_frame().transpose() * x).colwise() +
            Eigen::Vector3d(first.translation_to_std_frame());
        const Eigen::MatrixXd got =
            last.rotation_to_std_frame() *
            (input.colwise() - Eigen::Vector3d(last.translation_to_std_frame()));
        BOOST_CHECK_MESSAGE((got.transpose() - last.symmetrized_coords()).norm() < 1e-8, label);
    }
}

// a distortion within tol_dist that the requested group allows is kept
BOOST_AUTO_TEST_CASE(symmetrized_with_requested_group_only)
{
    const double r1 = 0.960, r2 = 0.962, a = 104.5 * std::numbers::pi / 180;
    Molecule m;
    m.add(8, {0, 0, 0})
        .add(1, {r1 * std::sin(a / 2), 0, r1 * std::cos(a / 2)})
        .add(1, {-r2 * std::sin(a / 2), 0, r2 * std::cos(a / 2)});
    const auto bond = [](const SymmetryInfo& si, int h) {
        return (si.symmetrized_coords().row(h) - si.symmetrized_coords().row(0)).norm() /
               misc::angstrom_to_bohr;
    };

    const SymmetryInfo full(m.coords(), m.q, tol5);
    BOOST_CHECK_EQUAL(full.finite_symmetry_group().name(), "C2v");
    BOOST_CHECK_SMALL(bond(full, 1) - bond(full, 2), 1e-10);

    const SymmetryInfo low(m.coords(), m.q, tol5, SymmetryGroups::instance().get("Cs"));
    BOOST_CHECK_EQUAL(low.finite_symmetry_group().name(), "Cs");
    BOOST_CHECK_SMALL(bond(low, 1) - r1, 1e-10);
    BOOST_CHECK_SMALL(bond(low, 2) - r2, 1e-10);
}

// every predefined group requested for molecules of every predefined
// symmetry: used if it is a subgroup, an error otherwise
BOOST_AUTO_TEST_CASE(survey_of_subgroups)
{
    std::mt19937 gen(31);
    std::size_t n_lowered = 0, n_refused = 0;
    std::vector<Case> cases = generic_cases();
    for (const char* label : {"CO2", "HCN", "argon"})
        for (const Case& c : molecule_cases())
            if (c.label == label)
                cases.push_back(c);

    for (const Case& c : cases) {
        const SymmetryGroup& molecular = SymmetryGroups::instance().get(c.expected);
        const Eigen::MatrixXd x = moved(c.m, gen);
        for (const FiniteSymmetryGroup* g : finite_groups()) {
            const std::string context = c.label + " in " + g->name();
            if (!subgroup_orientations(*g, molecular).empty()) {
                try {
                    const SymmetryInfo si(x, c.m.q, tol5, *g);
                    BOOST_CHECK_MESSAGE(&si.finite_symmetry_group() == g,
                                        context << ": " << si.finite_symmetry_group().name());
                    BOOST_CHECK_EQUAL(si.detected_symmetry_group().name(), c.expected);
                    check_info(si, x, c.m.q, context);
                    ++n_lowered;
                } catch (const std::exception& e) {
                    BOOST_ERROR(context << ": " << e.what());
                }
            } else {
                BOOST_CHECK_THROW(SymmetryInfo(x, c.m.q, tol5, *g), std::runtime_error);
                ++n_refused;
            }
        }
    }
    BOOST_TEST_MESSAGE("lowered " << n_lowered << ", refused " << n_refused);
}

BOOST_AUTO_TEST_SUITE_END()

// Molecules on the border between linear and bent: linear if no atom is
// further than tol_dist from the axis, else with the symmetry they have
BOOST_AUTO_TEST_SUITE(almost_linear)

namespace {
    using lowered_symmetry::check_info;

    // displacements of the atoms from a line, from none to clearly bent, bohr
    const std::vector<double> bends = {0,     1e-6, 1e-5, 1e-4, 5e-4, 1e-3,  2e-3, 3e-3, 4e-3,
                                       5e-3,  6e-3, 7e-3, 8e-3, 0.01, 0.015, 0.02, 0.03, 0.04,
                                       0.05,  0.06, 0.07, 0.08, 0.1,  0.12,  0.15, 0.2,  0.3, 0.5};

    // the default tol_dist, one that made no difference, one that did
    const std::vector<double> tolerances = {5e-3, 1e-4, 0.1};

    struct Chain {
        std::string label;
        std::vector<unsigned> q;
        std::vector<double> z;    // along the line
        std::vector<double> bend; // off it, times the deviation
        std::string linear, bent;
    };

    // the first atom of some is off the line, or in the middle of the
    // molecule: no pair of atoms gives the direction of the axis
    const std::vector<Chain> chains = {
        {"HOH", {1, 8, 1}, {-2.2267, 0, 2.2267}, {0, 1, 0}, "D*h", "C2v"},
        {"OHH", {8, 1, 1}, {0, 2.2267, -2.2267}, {1, 0, 0}, "D*h", "C2v"},
        {"HHO", {1, 1, 8}, {2.2267, -2.2267, 0}, {0, 0, 1}, "D*h", "C2v"},
        {"OCO", {8, 6, 8}, {-2.2, 0, 2.2}, {0, 1, 0}, "D*h", "C2v"},
        {"COO", {6, 8, 8}, {0, 2.2, -2.2}, {1, 0, 0}, "D*h", "C2v"},
        {"H3", {1, 1, 1}, {0, 1.8, -1.8}, {1, 0, 0}, "D*h", "C2v"},
        {"HgCl2", {80, 17, 17}, {0, 4.3, -4.3}, {1, 0, 0}, "D*h", "C2v"},
        {"HCN", {1, 6, 7}, {-2, 0, 2.2}, {0, 1, 0}, "C*v", "Cs"},
        {"cis HCCH", {1, 6, 6, 1}, {-3.1, -1.1, 1.1, 3.1}, {1, 0, 0, 1}, "D*h", "C2v"},
        {"trans HCCH", {1, 6, 6, 1}, {-3.1, -1.1, 1.1, 3.1}, {1, 0, 0, -1}, "D*h", "C2h"},
        {"trans CCHH", {6, 6, 1, 1}, {-1.1, 1.1, -3.1, 3.1}, {0, 0, 1, -1}, "D*h", "C2h"},
        {"C4H2", {6, 6, 6, 6, 1, 1}, {-1.3, 1.3, -3.6, 3.6, -5.6, 5.6}, {0, 0, 0.3, 0.3, 1, 1},
         "D*h", "C2v"},
        {"HC3N", {1, 6, 6, 6, 7}, {-4, -2, 0.3, 2.9, 5.1}, {1, 0.2, 0, 0, 0}, "C*v", "Cs"},
    };

    Eigen::MatrixXd coordinates(const Chain& c, double deviation)
    {
        Eigen::MatrixXd x(3, c.q.size());
        for (std::size_t a = 0; a < c.q.size(); ++a)
            x.col(a) = Eigen::Vector3d(deviation * c.bend[a], 0, c.z[a]);
        return x;
    }

    // as given, along x, along -z, and two at random
    std::vector<Eigen::Matrix3d> orientations(std::mt19937& gen)
    {
        const auto turn = [](double angle, const Eigen::Vector3d& u) {
            return Eigen::Matrix3d(Eigen::AngleAxisd(angle, u).toRotationMatrix());
        };
        const double pi = std::numbers::pi;
        return {Eigen::Matrix3d::Identity(), turn(pi / 2, Eigen::Vector3d::UnitY()),
                turn(pi, Eigen::Vector3d::UnitY()), random_rotation(gen), random_rotation(gen)};
    }

    /**
     * The largest distance of an atom from the best axis, the line through
     * the centre of the nuclear charges about which the sum of q d^2 is the
     * smallest, for atoms in the xz plane.
     */
    double off_axis(const Eigen::MatrixXd& coords, const std::vector<unsigned>& q)
    {
        Eigen::Vector2d centre(0, 0);
        double sum_q = 0;
        for (std::size_t a = 0; a < q.size(); ++a) {
            centre += q[a] * Eigen::Vector2d(coords(0, a), coords(2, a));
            sum_q += q[a];
        }
        centre /= sum_q;
        double xx = 0, xz = 0, zz = 0;
        for (std::size_t a = 0; a < q.size(); ++a) {
            const Eigen::Vector2d r = Eigen::Vector2d(coords(0, a), coords(2, a)) - centre;
            xx += q[a] * r(0) * r(0);
            xz += q[a] * r(0) * r(1);
            zz += q[a] * r(1) * r(1);
        }
        const double angle = 0.5 * std::atan2(2 * xz, zz - xx); // from z
        double d = 0;
        for (std::size_t a = 0; a < q.size(); ++a) {
            const Eigen::Vector2d r = Eigen::Vector2d(coords(0, a), coords(2, a)) - centre;
            d = std::max(d, std::abs(r(0) * std::cos(angle) - r(1) * std::sin(angle)));
        }
        return d;
    }
}

// the group, and symmetrized coordinates close to the input, for any
// deviation from the line; both kinds of frame, the second one as in the
// steps of a geometry optimization
BOOST_AUTO_TEST_CASE(any_deviation)
{
    std::mt19937 gen(20261225);
    std::size_t n_linear = 0, n_bent = 0;
    for (const Chain& c : chains)
        for (const double tol : tolerances)
            for (const double deviation : bends) {
                const Eigen::MatrixXd x0 = coordinates(c, deviation);
                const double d = off_axis(x0, c.q);
                if (std::abs(d - tol) < 1e-6 * tol) // on the border, up to rounding
                    continue;
                const bool linear = d < tol;
                ++(linear ? n_linear : n_bent);
                for (const Eigen::Matrix3d& R : orientations(gen))
                    for (const auto frame :
                         {SymmetryInfo::CONVENTIONAL_FRAME, SymmetryInfo::NEAREST_FRAME}) {
                        const std::string context = c.label + " bent by " +
                                                    std::to_string(deviation) + ", tol_dist " +
                                                    std::to_string(tol);
                        Eigen::MatrixXd x = R * x0;
                        x.colwise() += Eigen::Vector3d(0.3, -1.2, 0.7);
                        try {
                            const SymmetryInfo si(
                                x, c.q, SymmetryTolerances::uniform(tol), nullptr, frame);
                            BOOST_CHECK_MESSAGE(si.symmetry_group().name() ==
                                                    (linear ? c.linear : c.bent),
                                                context << ": found "
                                                        << si.symmetry_group().name());
                            BOOST_CHECK_EQUAL(si.symmetry_type() == SymmetryInfo::LINEAR_SYMMETRY,
                                              linear);
                            // a linear molecule is made exactly linear, a
                            // bent one was symmetric already
                            check_info(si, x, c.q, context, linear ? 1.5 * tol + 1e-8 : 1e-8);
                            if (linear)
                                BOOST_CHECK_SMALL(
                                    si.symmetrized_coords().leftCols(2).cwiseAbs().maxCoeff(),
                                    1e-10);
                        } catch (const std::exception& e) {
                            BOOST_ERROR(context << ": " << e.what());
                        }
                    }
            }
    BOOST_TEST_MESSAGE(n_linear << " linear, " << n_bent << " bent");
}

// symmetry_group: the subgroups that the molecule has whether it is linear
// or not; the deviation from the line is kept, as all of them allow it
BOOST_AUTO_TEST_CASE(requested_group)
{
    std::mt19937 gen(8);
    for (const Chain& c : chains)
        for (const double tol : tolerances)
            for (const double deviation : bends)
                for (const std::string& group : {c.bent, std::string("Cs"), std::string("C1")}) {
                    const std::string context = c.label + " bent by " + std::to_string(deviation) +
                                                " in " + group + ", tol_dist " +
                                                std::to_string(tol);
                    const Eigen::MatrixXd x = random_rotation(gen) * coordinates(c, deviation);
                    try {
                        const SymmetryInfo si(x, c.q, SymmetryTolerances::uniform(tol),
                                              SymmetryGroups::instance().get(group));
                        BOOST_CHECK_EQUAL(si.symmetry_group().name(), group);
                        check_info(si, x, c.q, context, 1.5 * tol + 1e-8);
                    } catch (const std::exception& e) {
                        BOOST_ERROR(context << ": " << e.what());
                    }
                }
}

// atoms displaced at random, by 0.03 to 30 tolerances, as in the steps of
// an optimization: any group is right that the coordinates have within the
// tolerance, but only a linear molecule has rotations by less than 180
// degrees about its axis
BOOST_AUTO_TEST_CASE(random_displacements)
{
    std::mt19937 gen(1225);
    std::uniform_real_distribution<double> u(-1, 1);
    for (const Chain& c : chains)
        for (int trial = 0; trial < 300; ++trial) {
            const double tol = std::pow(10, -2.5 + 1.5 * u(gen)); // 1e-4 to 0.1
            const double size = tol * std::pow(10, 1.5 * u(gen));
            Eigen::MatrixXd x = coordinates(c, trial % 3 ? size : 0);
            const double noise = trial % 3 == 1 ? 0.5 * tol * std::abs(u(gen)) : size;
            for (Eigen::Index i = 0; i < x.size(); ++i)
                x(i) += noise * u(gen);
            x = random_rotation(gen) * x;

            const std::string context = c.label + ", trial " + std::to_string(trial);
            try {
                const SymmetryInfo si(x, c.q, SymmetryTolerances::uniform(tol));
                check_info(si, x, c.q, context, 2 * tol);
                if (si.symmetry_type() == SymmetryInfo::NON_LINEAR_SYMMETRY)
                    BOOST_CHECK_MESSAGE(si.finite_symmetry_group().rank() <= 4,
                                        context << ": " << si.symmetry_group().name()
                                                << " but not linear");
            } catch (const std::exception& e) {
                BOOST_ERROR(context << ": " << e.what());
            }
        }
}

BOOST_AUTO_TEST_SUITE_END()
