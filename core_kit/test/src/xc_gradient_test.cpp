/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The exchange-correlation energy gradient at a fixed density matrix against
// finite differences of the energy computed on the grid.

#include <boost/test/unit_test.hpp>

#include "core_kit/core_kit.hpp"
#include "grid_kit/grid_kit.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "gto_kit/xc_integral_engine.hpp"
#include "xc_kit/xc_functionals.hpp"

#include "test_systems.hpp"

#include <numeric>
#include <sstream>

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    // H2O2 in a geometry without symmetry
    std::shared_ptr<core::System> create_system_H2O2_3_21G()
    {
        std::vector<std::string> symbols{"O", "O", "H", "H"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.0, 0.0, 0.0}},
                                            Eigen::VectorXd{{2.75, 0.1, 0.05}},
                                            Eigen::VectorXd{{-0.4, 1.75, 0.3}},
                                            Eigen::VectorXd{{3.1, -0.5, 1.6}}};
        std::vector<std::string> labels{"O1", "O2", "H1", "H2"};
        std::stringstream basis;

        basis << "BASIS=\"3-21G\" \n"
              << "H     0 \n"
              << "S   2   1.00 \n"
              << "      5.4471780              0.1562850  \n"
              << "      0.8245470              0.9046910  \n"
              << "S   1   1.00 \n"
              << "      0.1831920              1.0000000  \n"
              << "****\n"
              << "O     0 \n"
              << "S   3   1.00 \n"
              << "    322.0370000              0.0592394 \n"
              << "     48.4308000              0.3515000 \n"
              << "     10.4206000              0.7076580 \n"
              << "SP   2   1.00 \n"
              << "      7.4029400             -0.4044530             "
                 "0.2445860 \n"
              << "      1.5762000              1.2215600             "
                 "0.8539550 \n"
              << "SP   1   1.00 \n"
              << "      0.3736840              1.0000000             "
                 "1.0000000 \n"
              << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    template <typename Functional>
    std::unique_ptr<gto::XCIntegralEngine>
    make_xc_engine(std::shared_ptr<const core::System> system,
                   Functional functional,
                   bool grid_response)
    {
        std::shared_ptr<const core::AOValueEngineFactory> aove_factory(
            new gto::GTOValueEngineFactory);

        // a fresh factory, which caches the grids by system, for every
        // geometry
        const grid::GridFactory grid_factory(
            aove_factory,
            &gto::gto_shell_range,
            functional,
            grid::GridFactory::PRUNED_GRID,
            grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
            1e-6,
            50,
            302);

        return std::unique_ptr<gto::XCIntegralEngine>(
            new gto::XCIntegralEngine(system,
                                      grid_factory.make(system),
                                      aove_factory,
                                      functional,
                                      64 << 20,
                                      grid_response));
    }

    template <typename Functional>
    void check_xc_gradient(Functional functional,
                           bool grid_response,
                           double tolerance)
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();

        // a positive semidefinite density matrix of 9 electrons per spin,
        // fixed in the basis of the atomic orbitals while the atoms move
        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngineFactory(1e-12)
                .make(system)
                ->overlap_matrix();
        const Eigen::MatrixXd P = 9.0 / S.rows() * S.inverse();

        std::vector<unsigned> atoms(system->atoms.size());
        std::iota(atoms.begin(), atoms.end(), 0);

        Eigen::MatrixXd g;
        {
            std::unique_ptr<gto::XCIntegralEngine> engine =
                make_xc_engine(system, functional, grid_response);
            engine->set_density_matrix(P, P);
            g = engine->energy_gradient(atoms);
        }

        auto energy = [&]() {
            std::unique_ptr<gto::XCIntegralEngine> engine =
                make_xc_engine(system, functional, grid_response);
            engine->set_density_matrix(P, P);
            return engine->energy();
        };

        const double h = 1e-4;

        double max_error = 0;
        for (unsigned a = 0; a < atoms.size(); ++a)
            for (unsigned x = 0; x < 3; ++x) {
                perturb_system(system, a, x, h);
                const double e_plus = energy();
                perturb_system(system, a, x, -2 * h);
                const double e_minus = energy();
                perturb_system(system, a, x, h);

                const double fd = (e_plus - e_minus) / (2 * h);

                BOOST_TEST_MESSAGE("atom " << a << " coord " << x
                                           << ": analytic " << g(x, a)
                                           << " numerical " << fd
                                           << " difference " << g(x, a) - fd);

                max_error = std::max(max_error, std::abs(g(x, a) - fd));
                BOOST_CHECK_SMALL(g(x, a) - fd, tolerance);
            }

        const double drift = g.rowwise().sum().norm();

        BOOST_TEST_MESSAGE("grid response "
                           << grid_response << ": max |analytic - numerical| "
                           << max_error << ", |sum of forces| " << drift);

        // the energy computed on the moving grid does not change when the
        // molecule is translated
        if (grid_response)
            BOOST_CHECK_SMALL(drift, tolerance);
    }

    // the exchange-correlation matrix is the derivative of the energy with
    // respect to the density matrix
    template <typename Functional>
    void check_xc_matrix(Functional functional)
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();

        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngineFactory(1e-12)
                .make(system)
                ->overlap_matrix();
        const Eigen::MatrixXd P = 9.0 / S.rows() * S.inverse();
        const Eigen::Index n = P.rows();

        Eigen::MatrixXd D(n, n);
        for (Eigen::Index i = 0; i < n; ++i)
            for (Eigen::Index j = 0; j < n; ++j)
                D(i, j) = std::sin(1.0 + i + 0.37 * j) +
                          std::sin(1.0 + j + 0.37 * i);
        D *= 0.01;

        std::unique_ptr<gto::XCIntegralEngine> engine =
            make_xc_engine(system, functional, true);
        engine->set_density_matrix(P, P);
        const double analytic =
            2 * (engine->integrals(core::SPIN_ALPHA).cwiseProduct(D)).sum();

        const double h = 1e-3;
        engine->set_density_matrix(P + h * D, P + h * D);
        const double e_plus = engine->energy();
        engine->set_density_matrix(P - h * D, P - h * D);
        const double e_minus = engine->energy();
        const double fd = (e_plus - e_minus) / (2 * h);

        BOOST_TEST_MESSAGE("dE_xc/dP . D: analytic " << analytic
                                                     << " numerical " << fd
                                                     << " difference "
                                                     << analytic - fd);
        BOOST_CHECK_SMALL(analytic - fd, 1e-7);
    }

    void test_xc_matrix_lda() { check_xc_matrix(&xc::svwn_xc_functional); }

    void test_xc_matrix_gga() { check_xc_matrix(&xc::blyp_xc_functional); }

    void test_xc_gradient_lda()
    {
        check_xc_gradient(&xc::svwn_xc_functional, true, 1e-6);
    }

    void test_xc_gradient_gga()
    {
        check_xc_gradient(&xc::blyp_xc_functional, true, 1e-6);
    }

    // without the grid response the gradient is only approximately the
    // derivative of the energy computed on the grid
    void test_xc_gradient_lda_fixed_grid()
    {
        check_xc_gradient(&xc::svwn_xc_functional, false, 1e-2);
    }

    void test_xc_gradient_gga_fixed_grid()
    {
        check_xc_gradient(&xc::blyp_xc_functional, false, 1e-2);
    }
}

test_suite* test_xc_gradient_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("xc_gradient");

    ts->add(BOOST_TEST_CASE(&test_xc_matrix_lda));
    ts->add(BOOST_TEST_CASE(&test_xc_matrix_gga));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_lda));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_gga));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_lda_fixed_grid));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_gga_fixed_grid));

    return ts;
}
