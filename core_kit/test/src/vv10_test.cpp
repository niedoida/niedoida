/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The kernel of the non-local correlation VV10 for a few points with given
// densities.  xc_gradient_test.cpp checks the matrix and the energy gradient
// made of it.

#include <boost/test/unit_test.hpp>

#include "grid_kit/vv10.hpp"

#include <array>
#include <cmath>

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    // the last but one is below the density threshold; the last has no
    // gradient
    struct Points {
        Eigen::MatrixXd coords{{0.0, 0.3, 1.2, -1.0, 3.0, -4.0, 2.0, 0.0},
                               {0.0, -0.1, 0.4, 2.0, -1.5, 4.5, 2.0, -2.2},
                               {0.0, 0.2, -0.5, 0.7, 2.5, -3.0, 2.0, 1.0}};
        Eigen::VectorXd weights{{0.02, 0.05, 0.3, 0.8, 2.0, 6.0, 5.0, 0.6}};
        Eigen::VectorXd rho{{8.0, 0.6, 0.12, 0.02, 1e-3, 2e-6, 5e-9, 0.05}};
        Eigen::VectorXd gamma =
            Eigen::VectorXd{{50.0, 1.1, 0.09, 0.03, 2e-3, 4e-6, 1e-8, 0.0}}
                .cwiseAbs2();
    };

    const Eigen::Index left_out = 6;

    Eigen::MatrixXd evaluate(const Points& p,
                             const xc::VV10Parameters& parameters,
                             bool coordinates = true)
    {
        const grid::VV10 vv10(parameters, p.coords, p.weights, p.rho, p.gamma);
        Eigen::MatrixXd values =
            Eigen::MatrixXd::Zero(grid::VV10::NO_VALUES, p.rho.size());
        // in two parts
        const std::size_t n = vv10.no_points();
        vv10.evaluate(0, n / 2, coordinates, values);
        vv10.evaluate(n / 2, n, coordinates, values);
        return values;
    }

    double energy(const Points& p, const xc::VV10Parameters& parameters)
    {
        return evaluate(p, parameters, false).row(grid::VV10::ENERGY) *
               p.weights;
    }

    // The energy per electron and the derivatives with respect to rho and
    // gamma that _vv10nlc of PySCF 2.15.1 gives.  Its derivative with respect
    // to gamma is not a number where gamma is zero.
    using Reference = std::array<std::array<double, 3>, 8>;

    void check_reference(const xc::VV10Parameters& parameters,
                         const Reference& reference)
    {
        const Points p;
        const Eigen::MatrixXd v = evaluate(p, parameters);

        for (Eigen::Index i = 0; i < p.rho.size(); ++i) {
            const auto& [e, d_rho, d_gamma] = reference[i];
            BOOST_TEST_INFO("point " << i);
            BOOST_CHECK_SMALL(v(grid::VV10::ENERGY, i) - p.rho(i) * e,
                              1e-13 * p.rho(i));
            BOOST_TEST_INFO("point " << i);
            BOOST_CHECK_SMALL(v(grid::VV10::D_RHO, i) - d_rho, 1e-13);
            BOOST_TEST_INFO("point " << i);
            BOOST_CHECK_SMALL(v(grid::VV10::D_GAMMA, i) - d_gamma,
                              1e-12 * std::abs(d_gamma) + 1e-30);
        }
    }

    void test_vv10_reference()
    {
        check_reference({6.0, 0.01},
                        {{{4.838449400998734e-03,
                           4.832999541685704e-03,
                           3.245071404541305e-09},
                          {4.827235385747634e-03,
                           4.818938181675549e-03,
                           1.450802780735771e-07},
                          {4.824224017432001e-03,
                           4.814981557457892e-03,
                           7.278832094581382e-07},
                          {4.825054337240105e-03,
                           4.807884738227123e-03,
                           7.700950196959981e-05},
                          {4.829938822551024e-03,
                           4.786605146906320e-03,
                           3.974870534254758e-03},
                          {4.843975484412104e-03,
                           4.830934902224395e-03,
                           6.629210323025312e-01},
                          {0.000000000000000e+00,
                           0.000000000000000e+00,
                           0.000000000000000e+00},
                          {4.826238728771930e-03, 4.817937453760733e-03, 0}}});
        check_reference({5.9, 0.0093},
                        {{{4.961774202847167e-03,
                           4.956185354089736e-03,
                           3.232126959689731e-09},
                          {4.950043345137437e-03,
                           4.941407694270768e-03,
                           1.424891926565839e-07},
                          {4.946920804494281e-03,
                           4.937273328449173e-03,
                           7.123372386573470e-07},
                          {4.947804377246022e-03,
                           4.930276245176078e-03,
                           7.662375716184047e-05},
                          {4.952780543918601e-03,
                           4.907558630195449e-03,
                           4.137481266112150e-03},
                          {4.967536854142741e-03,
                           4.953690910402792e-03,
                           7.034824635552279e-01},
                          {0.000000000000000e+00,
                           0.000000000000000e+00,
                           0.000000000000000e+00},
                          {4.949045365196917e-03, 4.940377905230442e-03, 0}}});
    }

    void test_vv10_points_left_out()
    {
        Points p;
        const xc::VV10Parameters parameters{6.0, 0.01};

        BOOST_TEST(grid::VV10(parameters, p.coords, p.weights, p.rho, p.gamma)
                       .no_points() == std::size_t(p.rho.size() - 1));
        BOOST_TEST(evaluate(p, parameters).col(left_out).isZero(0));

        const double e = energy(p, parameters);
        p.weights(left_out) = 1000;
        BOOST_TEST(energy(p, parameters) == e);

        // no electrons at all
        p.rho.setZero();
        p.gamma.setZero();
        BOOST_TEST(energy(p, parameters) == 0);
    }

    // The derivatives with respect to what the points are given by.  The
    // finite differences are of sixth order, which allows for a wide step:
    // gamma of the outermost point changes the energy so little that with a
    // narrow one the change is lost in the rounding of the energy.
    void test_vv10_derivatives()
    {
        const xc::VV10Parameters parameters{6.0, 0.01};
        Points p;
        const Eigen::MatrixXd v = evaluate(p, parameters);

        auto check = [&](const char* what,
                         Eigen::Index i,
                         double& x,
                         double analytic,
                         double h) {
            const double x_0 = x;
            auto difference = [&](double d) {
                x = x_0 + d;
                const double e_plus = energy(p, parameters);
                x = x_0 - d;
                const double e_minus = energy(p, parameters);
                x = x_0;
                return e_plus - e_minus;
            };
            const double numerical =
                (45 * difference(h) - 9 * difference(2 * h) +
                 difference(3 * h)) /
                (60 * h);
            BOOST_TEST_INFO(what << ", point " << i << ": " << analytic
                                 << ", numerical " << numerical);
            BOOST_CHECK_SMALL(analytic - numerical,
                              1e-6 * std::abs(numerical) + 1e-13);
        };

        for (Eigen::Index i = 0; i < p.rho.size(); ++i) {
            if (i == left_out)
                continue;

            const double w = p.weights(i);
            check("rho",
                  i,
                  p.rho(i),
                  w * v(grid::VV10::D_RHO, i),
                  2e-2 * p.rho(i));
            if (p.gamma(i) > 0)
                check("gamma",
                      i,
                      p.gamma(i),
                      w * v(grid::VV10::D_GAMMA, i),
                      2e-2 * p.gamma(i));
            check("weight",
                  i,
                  p.weights(i),
                  v(grid::VV10::D_WEIGHT, i),
                  2e-2 * w);
            for (Eigen::Index k = 0; k < 3; ++k)
                check("coordinate",
                      i,
                      p.coords(k, i),
                      w * v(grid::VV10::D_X + k, i),
                      2e-3);
        }
    }
}

test_suite* test_vv10_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("vv10");

    ts->add(BOOST_TEST_CASE(&test_vv10_reference));
    ts->add(BOOST_TEST_CASE(&test_vv10_points_left_out));
    ts->add(BOOST_TEST_CASE(&test_vv10_derivatives));

    return ts;
}
