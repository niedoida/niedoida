/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "symmetry_kit/symmetry_group.hpp"
#include "symmetry_kit/symmetry_info.hpp"

#include "misc_kit/phys_consts.hpp"

#include <Eigen/Geometry>

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numbers>
#include <random>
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
// a label for every irreducible representation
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

BOOST_AUTO_TEST_SUITE_END()
