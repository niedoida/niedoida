/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#define BOOST_TEST_MODULE geometry_minimizer_test
#include <boost/test/unit_test.hpp>

#include "niedoida/geometry_minimizer.hpp"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace niedoida;
using geometry_minimizer::Coordinates;

namespace {
    // a molecule with a spring between some of its atoms, in atomic units
    struct Spring {
        int a, b;
        double r, k;
    };

    struct Molecule {
        std::vector<unsigned> atomic_numbers;
        std::vector<Spring> springs;
        std::vector<Eigen::Vector3d> start;
        // the constant of a spring from the first atom to a point in space
        double anchor = 0;

        double energy(const Eigen::VectorXd& x, Eigen::VectorXd& g) const
        {
            const Eigen::Vector3d to_anchor =
                x.segment<3>(0) - Eigen::Vector3d(1, 0, 0);
            double energy = -76 + 0.5 * anchor * to_anchor.squaredNorm();
            g = Eigen::VectorXd::Zero(x.size());
            g.segment<3>(0) = anchor * to_anchor;
            for (const Spring& s : springs) {
                const Eigen::Vector3d d =
                    x.segment<3>(3 * s.a) - x.segment<3>(3 * s.b);
                const double dr = d.norm() - s.r;
                const Eigen::Vector3d f = s.k * dr / d.norm() * d;
                energy += 0.5 * s.k * dr * dr;
                g.segment<3>(3 * s.a) += f;
                g.segment<3>(3 * s.b) -= f;
            }
            return energy;
        }
    };

    const double r_oh = 1.79;
    const double r_hh = 2.82;

    const Molecule water = {
        {8, 1, 1},
        {{0, 1, r_oh, 0.5}, {0, 2, r_oh, 0.5}, {1, 2, r_hh, 0.2}},
        {{0, 0, 0.2156}, {0, 1.4746, -0.8623}, {0, -1.4746, -0.8623}}};

    // H-C-N, whose ends repel each other, so that it is linear
    Molecule hcn(double degrees)
    {
        const double a = degrees * std::acos(-1.0) / 180;
        return {{1, 6, 7},
                {{0, 1, 2.0, 0.4}, {1, 2, 2.2, 1.0}, {0, 2, 4.5, 0.05}},
                {{0, 0, 2.08},
                 {0, 0, 0},
                 {2.27 * std::sin(a), 0, 2.27 * std::cos(a)}}};
    }

    struct Outcome {
        geometry_minimizer::Result result;
        std::size_t calls = 0;
        Eigen::VectorXd x, last_x;

        double distance(int a, int b) const
        {
            return (x.segment<3>(3 * a) - x.segment<3>(3 * b)).norm();
        }
    };

    Outcome minimize(const Molecule& molecule,
                     Coordinates coordinates,
                     std::size_t max_evaluations)
    {
        geometry_minimizer::Options options;
        options.coordinates = coordinates;
        options.max_evaluations = max_evaluations;

        Outcome o;
        o.x.resize(3 * molecule.start.size());
        for (std::size_t a = 0; a < molecule.start.size(); ++a)
            o.x.segment<3>(3 * a) = molecule.start[a];
        o.result = geometry_minimizer::minimize(
            molecule.atomic_numbers,
            o.x,
            [&](const Eigen::VectorXd& x, Eigen::VectorXd& g) {
                ++o.calls;
                o.last_x = x;
                return molecule.energy(x, g);
            },
            options);
        return o;
    }

    void check_converged(const Molecule& molecule, const Outcome& o)
    {
        BOOST_CHECK(o.result.converged);
        BOOST_CHECK_EQUAL(o.result.evaluations, o.calls);
        BOOST_CHECK(o.x == o.last_x);

        Eigen::VectorXd g;
        molecule.energy(o.x, g);
        // DL-FIND applies its tolerance of 4.5e-4 to the gradient in the
        // coordinates it works in
        BOOST_CHECK_LE(g.cwiseAbs().maxCoeff(), 9e-4);
    }

    // the limit counts evaluations, and a run that converges on the last one
    // allowed has converged
    void check_limit(const Molecule& molecule, Coordinates c)
    {
        const std::size_t needed = minimize(molecule, c, 100).calls;
        BOOST_REQUIRE_GT(needed, 2);

        for (std::size_t max = 1; max <= needed + 1; ++max) {
            const Outcome o = minimize(molecule, c, max);
            BOOST_CHECK_EQUAL(o.result.converged, max >= needed);
            BOOST_CHECK_EQUAL(o.calls, std::min(max, needed));
            BOOST_CHECK_EQUAL(o.result.evaluations, o.calls);
            BOOST_CHECK(o.x == o.last_x);
        }
    }
}

BOOST_AUTO_TEST_CASE(converges)
{
    for (const Coordinates c :
         {Coordinates::CARTESIAN, Coordinates::DELOCALIZED_INTERNAL}) {
        const Outcome o = minimize(water, c, 100);
        check_converged(water, o);
        BOOST_CHECK_SMALL(o.distance(0, 1) - r_oh, 2e-3);
        BOOST_CHECK_SMALL(o.distance(1, 2) - r_hh, 5e-3);
    }
}

// DL-FIND has a delocalized internal coordinate too few for a linear
// molecule: HCN kept its length, and was said to have converged
BOOST_AUTO_TEST_CASE(linear_molecules)
{
    const Molecule hf = {{1, 9}, {{0, 1, 1.75, 0.5}}, {{0, 0, 0}, {0, 0, 1.9}}};

    for (const Coordinates c :
         {Coordinates::CARTESIAN, Coordinates::DELOCALIZED_INTERNAL}) {
        const Outcome o = minimize(hf, c, 100);
        check_converged(hf, o);
        BOOST_CHECK_SMALL(o.distance(0, 1) - 1.75, 2e-3);

        // straight, nearly so, and bent: this one becomes linear on the way
        for (const double degrees :
             {180., 178., 176., 172., 150., 145., 120.}) {
            const Molecule m = hcn(degrees);
            const Outcome o = minimize(m, c, 100);
            BOOST_TEST_CONTEXT("angle " << degrees)
            {
                check_converged(m, o);
                // the forces of the three springs are equal
                const double f = 0.3 / (1 / 0.4 + 1 / 1.0 + 1 / 0.05);
                BOOST_CHECK_SMALL(o.distance(0, 1) - 2.0 - f / 0.4, 3e-3);
                BOOST_CHECK_SMALL(o.distance(1, 2) - 2.2 - f / 1.0, 3e-3);
                BOOST_CHECK_SMALL(o.distance(0, 2) - 4.5 + f / 0.05, 5e-3);
            }
        }
    }
}

// internal coordinates do not show a force on the whole molecule either
BOOST_AUTO_TEST_CASE(forces_not_shown)
{
    Molecule m = water;
    m.anchor = 0.1;
    check_converged(m, minimize(m, Coordinates::DELOCALIZED_INTERNAL, 100));
    check_limit(m, Coordinates::DELOCALIZED_INTERNAL);
}

BOOST_AUTO_TEST_CASE(limit_of_evaluations)
{
    for (const Coordinates c :
         {Coordinates::CARTESIAN, Coordinates::DELOCALIZED_INTERNAL}) {
        check_limit(water, c);
        check_limit(hcn(180), c);
        check_limit(hcn(120), c);
    }
}

// more than DL-FIND's integers hold
BOOST_AUTO_TEST_CASE(huge_limit)
{
    const Outcome o = minimize(
        water, Coordinates::CARTESIAN, std::numeric_limits<std::size_t>::max());
    BOOST_CHECK(o.result.converged);
}

// last: DL-FIND does not run again in the process after this
BOOST_AUTO_TEST_CASE(exceptions_get_through)
{
    Eigen::VectorXd x = Eigen::VectorXd::LinSpaced(6, 0, 1);
    const auto fails = [](const Eigen::VectorXd&, Eigen::VectorXd&) -> double {
        throw std::domain_error("no energy");
    };
    BOOST_CHECK_THROW(geometry_minimizer::minimize({1, 1}, x, fails, {}),
                      std::domain_error);
    const auto works = [](const Eigen::VectorXd& x, Eigen::VectorXd& g) {
        g = x;
        return 0.5 * x.squaredNorm();
    };
    BOOST_CHECK_THROW(geometry_minimizer::minimize({1, 1}, x, works, {}),
                      std::runtime_error);
}
