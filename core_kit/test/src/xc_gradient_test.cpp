/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The exchange-correlation energy gradient at a fixed density matrix and the
// exchange-correlation matrix against finite differences of the energy
// computed on the grid.

#include <boost/test/unit_test.hpp>

#include "core_kit/core_kit.hpp"
#include "grid_kit/grid_kit.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "gto_kit/vv10_integral_engine.hpp"
#include "gto_kit/xc_integral_engine.hpp"
#include "xc_kit/xc_methods.hpp"

#include "test_systems.hpp"

#include <functional>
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

    // The functional of a method with its non-local correlation, if any; or
    // the non-local correlation VV10 alone, method "vv10".
    std::unique_ptr<gto::XCIntegralEngine>
    make_xc_engine(std::shared_ptr<const core::System> system,
                   const std::string& method_name,
                   bool grid_response)
    {
        const bool vv10_alone = method_name == "vv10";
        const xc::XCMethod& method =
            *xc::find_xc_method(vv10_alone ? "wb97x-v" : method_name);
        const xc::XCFunctional& functional = method.functional;

        std::shared_ptr<const core::AOValueEngineFactory> aove_factory(
            new gto::GTOValueEngineFactory);

        // a fresh factory, which caches the grids by system, for every
        // geometry
        auto make_grid = [&](unsigned no_radial, unsigned no_angular) {
            return grid::GridFactory(
                       aove_factory,
                       &gto::gto_shell_range,
                       functional,
                       grid::GridFactory::PRUNED_GRID,
                       grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                       1e-6,
                       no_radial,
                       no_angular)
                .make(system);
        };

        std::unique_ptr<gto::XCIntegralEngine> vv10;
        if (method.vv10)
            vv10 = std::make_unique<gto::VV10IntegralEngine>(system,
                                                             make_grid(25, 110),
                                                             aove_factory,
                                                             *method.vv10,
                                                             64 << 20,
                                                             grid_response);
        if (vv10_alone)
            return vv10;

        return std::make_unique<gto::XCIntegralEngine>(system,
                                                       make_grid(50, 302),
                                                       aove_factory,
                                                       functional,
                                                       64 << 20,
                                                       grid_response,
                                                       std::move(vv10));
    }

    // open_shell: 6 of the 18 electrons unpaired
    void check_xc_gradient(const std::string& method,
                           bool open_shell,
                           bool grid_response,
                           double tolerance)
    {
        BOOST_TEST_MESSAGE(method << (open_shell ? ", open shell" : ""));

        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();

        // a positive semidefinite density matrix of 9 electrons per spin,
        // fixed in the basis of the atomic orbitals while the atoms move
        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngineFactory(1e-12)
                .make(system)
                ->overlap_matrix();
        const Eigen::MatrixXd P = 9.0 / S.rows() * S.inverse();
        const Eigen::MatrixXd Pb = open_shell ? (3.0 / 9.0 * P).eval() : P;

        std::vector<unsigned> atoms(system->atoms.size());
        std::iota(atoms.begin(), atoms.end(), 0);

        Eigen::MatrixXd g;
        {
            std::unique_ptr<gto::XCIntegralEngine> engine =
                make_xc_engine(system, method, grid_response);
            g = engine->energy_gradient(P, Pb, atoms);
        }

        auto energy = [&]() {
            std::unique_ptr<gto::XCIntegralEngine> engine =
                make_xc_engine(system, method, grid_response);
            engine->set_density_matrix(P, Pb);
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
    void check_xc_matrix(const std::string& method,
                         bool open_shell,
                         double tolerance)
    {
        BOOST_TEST_MESSAGE(method << (open_shell ? ", open shell" : ""));

        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();

        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngineFactory(1e-12)
                .make(system)
                ->overlap_matrix();
        const Eigen::MatrixXd P = 9.0 / S.rows() * S.inverse();
        const Eigen::MatrixXd Pb = open_shell ? (3.0 / 9.0 * P).eval() : P;
        const Eigen::Index n = P.rows();

        Eigen::MatrixXd D(n, n);
        for (Eigen::Index i = 0; i < n; ++i)
            for (Eigen::Index j = 0; j < n; ++j)
                D(i, j) = std::sin(1.0 + i + 0.37 * j) +
                          std::sin(1.0 + j + 0.37 * i);
        D *= 0.01;

        std::unique_ptr<gto::XCIntegralEngine> engine =
            make_xc_engine(system, method, true);
        engine->set_density_matrix(P, Pb);
        // the changes of the two density matrices differ for an open shell
        const double c = open_shell ? -0.4 : 1;
        const double analytic =
            engine->integrals(core::SPIN_ALPHA).cwiseProduct(D).sum() +
            c * engine->integrals(core::SPIN_BETA).cwiseProduct(D).sum();

        const double h = 1e-3;
        engine->set_density_matrix(P + h * D, Pb + c * h * D);
        const double e_plus = engine->energy();
        engine->set_density_matrix(P - h * D, Pb - c * h * D);
        const double e_minus = engine->energy();
        const double fd = (e_plus - e_minus) / (2 * h);

        BOOST_TEST_MESSAGE("dE_xc/dP . D: analytic " << analytic
                                                     << " numerical " << fd
                                                     << " difference "
                                                     << analytic - fd);
        BOOST_CHECK_SMALL(analytic - fd, tolerance);
    }

    void test_xc_matrix()
    {
        for (const char* const method :
             {"svwn", "blyp", "tpss", "r2scan", "m06-2x"})
            for (const bool open_shell : {false, true})
                check_xc_matrix(method, open_shell, 1e-7);
    }

    void test_vv10_matrix()
    {
        for (const bool open_shell : {false, true}) {
            check_xc_matrix("vv10", open_shell, 1e-9);
            check_xc_matrix("wb97x-v", open_shell, 1e-7);
            check_xc_matrix("wb97m-v", open_shell, 1e-7);
        }
    }

    void test_xc_gradient_lda()
    {
        check_xc_gradient("svwn", false, true, 1e-6);
    }

    void test_xc_gradient_gga()
    {
        check_xc_gradient("blyp", false, true, 1e-6);
        check_xc_gradient("blyp", true, true, 1e-6);
    }

    void test_xc_gradient_mgga()
    {
        check_xc_gradient("tpss", false, true, 1e-6);
        check_xc_gradient("m06-2x", true, true, 1e-6);
    }

    void test_vv10_gradient()
    {
        for (const bool open_shell : {false, true})
            check_xc_gradient("vv10", open_shell, true, 1e-8);
        check_xc_gradient("b97m-v", false, true, 1e-6);
    }

    // the memory of the arrays of a block, added up one by one
    std::size_t
    no_bytes(const grid::GridIntegralImplementation::BlockAOData& data)
    {
        std::size_t n = 0;
        for (const auto* const array :
             {&data.values, &data.derivs_x, &data.derivs_y, &data.derivs_z,
              &data.derivs_xx, &data.derivs_xy, &data.derivs_xz,
              &data.derivs_yy, &data.derivs_yz, &data.derivs_zz})
            if (*array)
                n += data.no_contractions * sizeof(double);
        // the indices of the functions are the same at all the points
        n += data.point_ao_data[0].no_contractions * sizeof(std::size_t);
        n += data.no_points *
             sizeof(grid::GridIntegralImplementation::PointAOData);
        return n;
    }

    // an engine that shows its cache of the values of the basis functions
    template <typename Engine>
    class EngineWithCache: public Engine {
    public:
        using Engine::Engine;

        std::size_t no_blocks() const { return this->m_grid->no_blocks(); }
        std::size_t no_blocks_held() const
        {
            return this->m_cache.data.size();
        }

        // the blocks looked for in the cache, by this process
        unsigned long no_blocks_looked_up() const
        {
            return this->m_cache.no_hits + this->m_cache.no_misses;
        }

        // the memory of the blocks held, as counted by the engine
        std::size_t size_counted() const { return this->m_cache.size; }

        // the memory of the blocks held, and of the largest one
        std::pair<std::size_t, std::size_t> size() const
        {
            std::size_t sum = 0, largest = 0;
            for (const auto& [b, data] : this->m_cache.data) {
                const std::size_t n = no_bytes(*data);
                BOOST_CHECK_EQUAL(data->no_bytes(), n);
                sum += n;
                largest = std::max(largest, n);
            }
            return {sum, largest};
        }
    };

    typedef EngineWithCache<gto::XCIntegralEngine> CacheEngine;

    // The cache of the values of the basis functions counts the memory the
    // blocks take, holds as many as fit into its limit, and does not change
    // the results.
    void test_ao_cache()
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();
        const std::shared_ptr<const core::AOValueEngineFactory> aove_factory(
            new gto::GTOValueEngineFactory);

        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngineFactory(1e-12)
                .make(system)
                ->overlap_matrix();
        const Eigen::MatrixXd P = 9.0 / S.rows() * S.inverse();

        std::vector<unsigned> atoms(system->atoms.size());
        std::iota(atoms.begin(), atoms.end(), 0);

        // the values only, and the values with their first derivatives
        for (const char* const method : {"svwn", "blyp"}) {
            const xc::XCFunctional& functional =
                xc::find_xc_method(method)->functional;
            const grid::GridFactory grid_factory(
                aove_factory,
                &gto::gto_shell_range,
                functional,
                grid::GridFactory::PRUNED_GRID,
                grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                1e-6,
                50,
                302);
            auto make_engine = [&](std::size_t max_cache_size) {
                return std::make_unique<CacheEngine>(system,
                                                     grid_factory.make(system),
                                                     aove_factory,
                                                     functional,
                                                     max_cache_size);
            };

            const auto all = make_engine(std::size_t(1) << 30);
            all->set_density_matrix(P, P);
            const auto [size, largest] = all->size();
            BOOST_TEST_MESSAGE(method << ": " << all->no_blocks()
                                      << " blocks, " << size << " bytes");
            BOOST_CHECK_EQUAL(all->no_blocks_held(), all->no_blocks());
            BOOST_CHECK_EQUAL(all->size_counted(), size);

            // the gradient needs derivatives of one order more, which are
            // not held in place of those of the energy
            const Eigen::MatrixXd g = all->energy_gradient(P, P, atoms);
            BOOST_CHECK_EQUAL(all->size_counted(), size);
            BOOST_CHECK_EQUAL(all->size().first, size);

            for (const std::size_t limit : {size, size / 2, std::size_t(0)}) {
                const auto engine = make_engine(limit);
                engine->set_density_matrix(P, P);

                BOOST_CHECK_EQUAL(engine->size_counted(),
                                  engine->size().first);
                BOOST_CHECK_LE(engine->size_counted(), limit);
                BOOST_CHECK_GE(engine->size_counted() + largest, limit);
                if (limit == size)
                    BOOST_CHECK_EQUAL(engine->no_blocks_held(),
                                      engine->no_blocks());

                // once more, with the blocks held
                engine->set_density_matrix(P, P);
                BOOST_CHECK_SMALL(engine->energy() - all->energy(), 1e-11);
                BOOST_CHECK_SMALL((engine->integrals(core::SPIN_ALPHA) -
                                   all->integrals(core::SPIN_ALPHA))
                                      .cwiseAbs()
                                      .maxCoeff(),
                                  1e-11);
                BOOST_CHECK_SMALL(
                    (engine->energy_gradient(P, P, atoms) - g)
                        .cwiseAbs()
                        .maxCoeff(),
                    1e-11);
                BOOST_CHECK_LE(engine->size().first, limit);
            }
        }

        // the second derivatives
        const auto grid = grid::GridFactory(
                              aove_factory,
                              &gto::gto_shell_range,
                              xc::find_xc_method("blyp")->functional,
                              grid::GridFactory::PRUNED_GRID,
                              grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                              1e-6,
                              50,
                              302)
                              .make(system);
        const grid::GridIntegralImplementation gi(system,
                                                  aove_factory->make(system));
        const auto block = grid->get_block(0);
        for (const unsigned order : {0u, 1u, 2u}) {
            const auto data = gi.block_ao_data(*block, 1e-14, order);
            BOOST_CHECK_EQUAL(data->no_bytes(), no_bytes(*data));
            BOOST_CHECK_GT(data->no_bytes(),
                           (order == 0 ? 1 : order == 1 ? 4 : 10) *
                               data->no_contractions * sizeof(double));
        }
    }

    // The gradient needs no matrix: it takes one pass over the grid, or two
    // for the points and the gradient of VV10, and leaves the matrix, the
    // energy and the cache as they are.
    template <typename Engine>
    void check_gradient_alone(
        const std::string& name,
        const std::function<std::unique_ptr<EngineWithCache<Engine>>()>& make,
        unsigned no_passes)
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();
        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngineFactory(1e-12)
                .make(system)
                ->overlap_matrix();
        const Eigen::MatrixXd P = 9.0 / S.rows() * S.inverse();
        const Eigen::MatrixXd Q = 0.9 * P;

        std::vector<unsigned> atoms(system->atoms.size());
        std::iota(atoms.begin(), atoms.end(), 0);

        auto difference = [](const Eigen::MatrixXd& a,
                             const Eigen::MatrixXd& b) {
            return (a - b).cwiseAbs().maxCoeff();
        };

        for (const bool open_shell : {false, true}) {
            BOOST_TEST_MESSAGE(name << (open_shell ? ", open shell" : ""));
            const Eigen::MatrixXd Pb = open_shell ? (P / 3).eval() : P;

            const auto alone = make();
            const Eigen::MatrixXd g = alone->energy_gradient(P, Pb, atoms);
            BOOST_CHECK_EQUAL(alone->no_blocks_held(), 0);
            BOOST_CHECK_EQUAL(alone->size_counted(), 0);
            BOOST_CHECK_EQUAL(alone->no_blocks_looked_up(),
                              no_passes * alone->no_blocks());

            // after the matrix of another density, which it does not change
            const auto after = make();
            after->set_density_matrix(Q, Q);
            const double e = after->energy();
            const Eigen::MatrixXd V = after->integrals(core::SPIN_ALPHA);
            BOOST_CHECK_EQUAL(after->no_blocks_held(), after->no_blocks());
            BOOST_CHECK_SMALL(
                difference(after->energy_gradient(P, Pb, atoms), g), 1e-11);
            BOOST_CHECK_EQUAL(after->energy(), e);
            BOOST_CHECK_EQUAL(
                difference(after->integrals(core::SPIN_ALPHA), V), 0);
            BOOST_CHECK_EQUAL(after->no_blocks_held(), after->no_blocks());

            // the first matrix fills the cache, also after a gradient
            alone->set_density_matrix(Q, Q);
            BOOST_CHECK_EQUAL(alone->no_blocks_held(), alone->no_blocks());
            BOOST_CHECK_SMALL(alone->energy() - e, 1e-11);
            BOOST_CHECK_SMALL(
                difference(alone->integrals(core::SPIN_ALPHA), V), 1e-11);
        }
    }

    void test_xc_gradient_alone()
    {
        const std::shared_ptr<const core::AOValueEngineFactory> aove_factory(
            new gto::GTOValueEngineFactory);
        const std::shared_ptr<core::System> system = create_system_H2O2_3_21G();
        const std::size_t cache_size = std::size_t(1) << 30;

        auto make_grid = [&](const xc::XCFunctional& functional) {
            return grid::GridFactory(
                       aove_factory,
                       &gto::gto_shell_range,
                       functional,
                       grid::GridFactory::PRUNED_GRID,
                       grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                       1e-6,
                       25,
                       110)
                .make(system);
        };

        for (const char* const method : {"svwn", "blyp", "tpss"}) {
            const xc::XCFunctional& functional =
                xc::find_xc_method(method)->functional;
            check_gradient_alone<gto::XCIntegralEngine>(
                method,
                [&] {
                    return std::make_unique<CacheEngine>(system,
                                                         make_grid(functional),
                                                         aove_factory,
                                                         functional,
                                                         cache_size);
                },
                1);
        }

        const xc::XCMethod& method = *xc::find_xc_method("wb97x-v");
        check_gradient_alone<gto::VV10IntegralEngine>(
            "vv10",
            [&] {
                return std::make_unique<
                    EngineWithCache<gto::VV10IntegralEngine>>(
                    system,
                    make_grid(method.functional),
                    aove_factory,
                    *method.vv10,
                    cache_size);
            },
            2);
    }

    // without the grid response the gradient is only approximately the
    // derivative of the energy computed on the grid
    void test_xc_gradient_fixed_grid()
    {
        for (const char* const method : {"svwn", "blyp", "tpss"})
            check_xc_gradient(method, false, false, 1e-2);
    }
}

test_suite* test_xc_gradient_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("xc_gradient");

    ts->add(BOOST_TEST_CASE(&test_xc_matrix));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_lda));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_gga));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_mgga));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_fixed_grid));
    ts->add(BOOST_TEST_CASE(&test_ao_cache));
    ts->add(BOOST_TEST_CASE(&test_xc_gradient_alone));
    ts->add(BOOST_TEST_CASE(&test_vv10_matrix));
    ts->add(BOOST_TEST_CASE(&test_vv10_gradient));

    return ts;
}
