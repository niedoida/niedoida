/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#define BOOST_TEST_MODULE geometry_minimizer_test
#include <boost/test/unit_test.hpp>

#include "niedoida/geometry_minimizer.hpp"

#include <algorithm>
#include <initializer_list>
#include <limits>
#include <stdexcept>

using namespace niedoida;
using geometry_minimizer::Coordinates;

namespace {
    // water with a spring between each two atoms, in atomic units
    const double r_oh = 1.79;
    const double r_hh = 2.82;

    double springs(const Eigen::VectorXd& x, Eigen::VectorXd& g)
    {
        const struct {
            int a, b;
            double r, k;
        } bonds[] = {{0, 1, r_oh, 0.5}, {0, 2, r_oh, 0.5}, {1, 2, r_hh, 0.2}};

        double energy = -76;
        g = Eigen::VectorXd::Zero(9);
        for (const auto& bond : bonds) {
            const Eigen::Vector3d d =
                x.segment<3>(3 * bond.a) - x.segment<3>(3 * bond.b);
            const double dr = d.norm() - bond.r;
            const Eigen::Vector3d f = bond.k * dr / d.norm() * d;
            energy += 0.5 * bond.k * dr * dr;
            g.segment<3>(3 * bond.a) += f;
            g.segment<3>(3 * bond.b) -= f;
        }
        return energy;
    }

    struct Outcome {
        geometry_minimizer::Result result;
        std::size_t calls = 0;
        Eigen::VectorXd x, last_x;
    };

    Outcome minimize(Coordinates coordinates, std::size_t max_evaluations)
    {
        geometry_minimizer::Options options;
        options.coordinates = coordinates;
        options.max_evaluations = max_evaluations;

        Outcome o;
        o.x.resize(9);
        o.x << 0, 0, 0.2156, 0, 1.4746, -0.8623, 0, -1.4746, -0.8623;
        o.result = geometry_minimizer::minimize(
            {8, 1, 1},
            o.x,
            [&o](const Eigen::VectorXd& x, Eigen::VectorXd& g) {
                ++o.calls;
                o.last_x = x;
                return springs(x, g);
            },
            options);
        return o;
    }
}

BOOST_AUTO_TEST_CASE(converges)
{
    for (const Coordinates c :
         {Coordinates::CARTESIAN, Coordinates::DELOCALIZED_INTERNAL}) {
        const Outcome o = minimize(c, 100);
        BOOST_CHECK(o.result.converged);
        BOOST_CHECK_EQUAL(o.result.evaluations, o.calls);
        BOOST_CHECK(o.x == o.last_x);

        Eigen::VectorXd g;
        springs(o.x, g);
        BOOST_CHECK_SMALL(g.cwiseAbs().maxCoeff(), 4.5e-4);
        BOOST_CHECK_SMALL((o.x.segment<3>(0) - o.x.segment<3>(3)).norm() - r_oh,
                          2e-3);
        BOOST_CHECK_SMALL((o.x.segment<3>(3) - o.x.segment<3>(6)).norm() - r_hh,
                          5e-3);
    }
}

// the limit counts evaluations, and a run that converges on the last one
// allowed has converged
BOOST_AUTO_TEST_CASE(limit_of_evaluations)
{
    for (const Coordinates c :
         {Coordinates::CARTESIAN, Coordinates::DELOCALIZED_INTERNAL}) {
        const std::size_t needed = minimize(c, 100).calls;
        BOOST_REQUIRE_GT(needed, 2);

        for (std::size_t max = 1; max <= needed + 1; ++max) {
            const Outcome o = minimize(c, max);
            BOOST_CHECK_EQUAL(o.result.converged, max >= needed);
            BOOST_CHECK_EQUAL(o.calls, std::min(max, needed));
            BOOST_CHECK_EQUAL(o.result.evaluations, o.calls);
            BOOST_CHECK(o.x == o.last_x);
        }
    }
}

// more than DL-FIND's integers hold
BOOST_AUTO_TEST_CASE(huge_limit)
{
    const Outcome o = minimize(Coordinates::CARTESIAN,
                               std::numeric_limits<std::size_t>::max());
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
    BOOST_CHECK_THROW(geometry_minimizer::minimize({1, 1}, x, springs, {}),
                      std::runtime_error);
}
