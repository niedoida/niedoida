/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The Stratmann-Scuseria-Frisch partition function on a chain of atoms,
// where most cell functions and factors vanish: its weights against a
// direct evaluation over every pair of atoms, and the derivatives of the
// weights against finite differences.

#include <boost/test/unit_test.hpp>

#include "core_kit/core_kit.hpp"
#include "grid_kit/partition_function.hpp"

#include <cmath>
#include <limits>
#include <random>

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    // a zig-zag chain of carbon atoms, a little out of plane
    std::shared_ptr<core::System> create_chain(std::size_t n)
    {
        std::shared_ptr<core::System> system(new core::System);
        for (std::size_t i = 0; i < n; ++i) {
            const Eigen::Vector3d r(2.4 * i,
                                    1.4 * (i % 2) + 0.1 * std::sin(1.0 * i),
                                    0.2 * std::cos(0.7 * i));
            system->atoms.push_back(
                new core::Atom(core::get_isotope_by_symbol("C"), r, "C"));
        }
        return system;
    }

    // points around atom a, the radii spread over the ranges the
    // partition function treats differently
    Eigen::MatrixXd points_around(const core::System& system,
                                  std::size_t a,
                                  std::size_t no_points)
    {
        std::mt19937 gen(12345 + a);
        std::uniform_real_distribution<double> u(-1, 1);
        Eigen::MatrixXd p(3, no_points);
        for (std::size_t i = 0; i < no_points; ++i) {
            Eigen::Vector3d d(u(gen), u(gen), u(gen));
            d.normalize();
            const double r = 0.2 + 8.0 * (u(gen) + 1) / 2;
            p.col(i) = system.atoms[a]->coords + r * d;
        }
        return p;
    }

    // P_A(r) w0 as SSPartitionFunction defines it, with every cell function
    // a product over all the other atoms and the normalization a sum over
    // all the atoms
    double reference_weight(const core::System& system,
                            std::size_t atom,
                            const Eigen::Vector3d& r,
                            double w0)
    {
        const double a = 0.64;
        const std::size_t n = system.atoms.size();

        auto s = [&](double mu) {
            if (mu <= -a)
                return 1.0;
            if (mu >= a)
                return 0.0;
            const double x = mu / a;
            const double x2 = x * x;
            const double z =
                x * (35.0 - x2 * (35.0 - x2 * (21.0 - 5.0 * x2))) / 16.0;
            return 0.5 * (1 - z);
        };

        auto R = [&](std::size_t k) -> const Eigen::Vector3d& {
            return system.atoms[k]->coords;
        };

        auto cell = [&](std::size_t k) {
            double w = 1;
            for (std::size_t i = 0; i < n; ++i)
                if (i != k)
                    w *= s(((r - R(k)).norm() - (r - R(i)).norm()) /
                           (R(k) - R(i)).norm());
            return w;
        };

        // the partition function is 1 within (1 - a) / 2 of the distance
        // to the nearest neighbour
        double nearest = std::numeric_limits<double>::max();
        for (std::size_t i = 0; i < n; ++i)
            if (i != atom)
                nearest = std::min(nearest, (R(atom) - R(i)).norm());
        if ((r - R(atom)).norm() < 0.5 * (1 - a) * nearest)
            return w0;

        const double wa = cell(atom);
        if (wa <= std::numeric_limits<double>::epsilon())
            return 0;

        double norm = 0;
        for (std::size_t k = 0; k < n; ++k)
            norm += cell(k);

        return w0 * wa / norm;
    }

    void test_ssf_weights()
    {
        std::shared_ptr<core::System> system = create_chain(40);
        const grid::SSPartitionFunction pf(system);

        double max_error = 0;
        std::size_t no_nonzero = 0;
        for (std::size_t a : {0u, 1u, 7u, 20u, 39u}) {
            const std::size_t np = 400;
            const Eigen::MatrixXd p = points_around(*system, a, np);
            Eigen::VectorXd w = Eigen::VectorXd::Constant(np, 1.3);
            pf(a, np, p.data(), w.data());

            for (std::size_t i = 0; i < np; ++i) {
                const double ref = reference_weight(*system, a, p.col(i), 1.3);
                max_error = std::max(max_error, std::abs(w(i) - ref));
                if (ref != 0)
                    no_nonzero += 1;
            }
        }

        BOOST_TEST_MESSAGE("SSF weights: " << no_nonzero
                                           << " non-zero, max error "
                                           << max_error);
        BOOST_CHECK(no_nonzero > 100);
        BOOST_CHECK_SMALL(max_error, 1e-14);
    }

    // d/dR_b sum_p f_p w_p, the points moving with their atom
    void test_ssf_gradient()
    {
        const std::size_t n = 24;
        std::shared_ptr<core::System> system = create_chain(n);

        for (std::size_t a : {0u, 11u}) {
            const std::size_t np = 300;
            const Eigen::MatrixXd offsets =
                points_around(*system, a, np).colwise() -
                Eigen::Vector3d(system->atoms[a]->coords);
            Eigen::VectorXd f(np);
            for (std::size_t i = 0; i < np; ++i)
                f(i) = 1 + 0.1 * std::sin(1.0 * i);

            auto weighted_sum = [&]() {
                const grid::SSPartitionFunction pf(system);
                const Eigen::MatrixXd p =
                    offsets.colwise() +
                    Eigen::Vector3d(system->atoms[a]->coords);
                Eigen::VectorXd w = Eigen::VectorXd::Ones(np);
                pf(a, np, p.data(), w.data());
                return f.dot(w);
            };

            Eigen::MatrixXd g = Eigen::MatrixXd::Zero(3, n);
            {
                const grid::SSPartitionFunction pf(system);
                const Eigen::MatrixXd p =
                    offsets.colwise() +
                    Eigen::Vector3d(system->atoms[a]->coords);
                Eigen::VectorXd w = Eigen::VectorXd::Ones(np);
                pf(a, np, p.data(), w.data());
                pf.add_gradient(a, np, p.data(), w.data(), f.data(), g);
            }

            const double h = 1e-5;
            double max_error = 0, max_g = 0;
            for (std::size_t b = 0; b < n; ++b)
                for (int x = 0; x < 3; ++x) {
                    system->atoms[b]->coords(x) += h;
                    const double plus = weighted_sum();
                    system->atoms[b]->coords(x) -= 2 * h;
                    const double minus = weighted_sum();
                    system->atoms[b]->coords(x) += h;
                    const double fd = (plus - minus) / (2 * h);
                    max_error = std::max(max_error, std::abs(g(x, b) - fd));
                    max_g = std::max(max_g, std::abs(g(x, b)));
                }

            BOOST_TEST_MESSAGE("SSF gradient, atom "
                               << a << ": max |g| " << max_g
                               << ", max |g - finite differences| " << max_error
                               << ", |sum over atoms| "
                               << g.rowwise().sum().norm());
            BOOST_CHECK(max_g > 1);
            BOOST_CHECK_SMALL(max_error, 1e-6 * max_g);
            BOOST_CHECK_SMALL(g.rowwise().sum().norm(), 1e-10 * max_g);
        }
    }
}

test_suite* test_ssf_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("ssf");

    ts->add(BOOST_TEST_CASE(&test_ssf_weights));
    ts->add(BOOST_TEST_CASE(&test_ssf_gradient));

    return ts;
}
