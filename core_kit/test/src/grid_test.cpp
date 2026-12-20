/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Construction of molecular grids: the packed AO products, the atoms a grid
// covers, the shells the angular grids consider significant at a point, and
// the integration of a density on the grids.

#include <boost/test/unit_test.hpp>

#include "core_kit/core_kit.hpp"
#include "grid_kit/grid_integral_implementation.hpp"
#include "grid_kit/grid_kit.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "xc_kit/xc_functionals.hpp"

#include "test_systems.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <set>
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

    std::shared_ptr<const core::Grid>
    make_grid(std::shared_ptr<const core::System> system,
              grid::GridFactory::GridType type,
              grid::GridFactory::AngularGridType angular,
              unsigned max_no_radial_points,
              unsigned max_no_angular_points,
              double accuracy = 1e-6)
    {
        std::shared_ptr<const core::AOValueEngineFactory> aove_factory(
            new gto::GTOValueEngineFactory);

        const grid::GridFactory grid_factory(aove_factory,
                                             &gto::gto_shell_range,
                                             &xc::svwn_xc_functional,
                                             type,
                                             angular,
                                             accuracy,
                                             max_no_radial_points,
                                             max_no_angular_points);

        return std::shared_ptr<const core::Grid>(
            grid_factory.make(system).release());
    }

    std::size_t no_points(const core::Grid& grid)
    {
        std::size_t n = 0;
        for (std::size_t b = 0; b < grid.no_blocks(); ++b)
            n += grid.get_block(b)->size;
        return n;
    }

    // int rho for rho = sum_ij P_ij phi_i phi_j
    double integrate_density(std::shared_ptr<const core::System> system,
                             const core::Grid& grid,
                             const Eigen::MatrixXd& P)
    {
        const grid::GridIntegralImplementation gi(
            system, gto::GTOValueEngineFactory().make(system));

        double n = 0;
        for (std::size_t b = 0; b < grid.no_blocks(); ++b) {
            const std::shared_ptr<const core::Grid::Block> block =
                grid.get_block(b);
            const std::shared_ptr<
                const grid::GridIntegralImplementation::BlockAOData>
                data = gi.block_ao_data(*block, 1e-14, 0);
            const Eigen::Index np = Eigen::Index(block->size);
            const Eigen::Index nb =
                Eigen::Index(data->no_contractions / block->size);
            if (nb == 0)
                continue;

            const Eigen::Map<const Eigen::Matrix<double,
                                                 Eigen::Dynamic,
                                                 Eigen::Dynamic,
                                                 Eigen::RowMajor>>
                C(data->values.get(), np, nb);

            Eigen::MatrixXd Pb(nb, nb);
            for (Eigen::Index i = 0; i < nb; ++i)
                for (Eigen::Index j = 0; j < nb; ++j)
                    Pb(i, j) = P(Eigen::Index(data->indices[i]),
                                 Eigen::Index(data->indices[j]));

            const Eigen::VectorXd rho =
                (C * Pb).cwiseProduct(C).rowwise().sum();
            n += rho.dot(block->weights);
        }
        return n;
    }

    // a density matrix of 9 electrons
    Eigen::MatrixXd density_matrix(std::shared_ptr<const core::System> system)
    {
        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngineFactory(1e-12)
                .make(system)
                ->overlap_matrix();
        return 9.0 / S.rows() * S.inverse();
    }

    // calc_overlap and calc_overlap_derivs pack the products of the values
    // of the significant contractions as density() reads them, for any
    // subset of the contractions
    void test_packed_products()
    {
        const std::size_t nb = 20;
        Eigen::MatrixXd P(nb, nb);
        for (std::size_t i = 0; i < nb; ++i)
            for (std::size_t j = 0; j < nb; ++j)
                P(i, j) = std::sin(1.0 + i + 0.37 * j) +
                          std::sin(1.0 + j + 0.37 * i);

        const std::vector<std::size_t> indices = {1, 2, 5, 8, 9, 13, 19};
        const std::size_t n = indices.size();
        std::vector<double> v(n), d(n);
        for (std::size_t i = 0; i < n; ++i) {
            v[i] = std::cos(0.3 + 1.1 * i);
            d[i] = std::sin(0.7 + 0.9 * i);
        }

        double rho = 0, drho = 0;
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j) {
                const double p = P(indices[i], indices[j]);
                rho += p * v[i] * v[j];
                drho += p * (d[i] * v[j] + v[i] * d[j]);
            }

        std::vector<double> s(n * (n + 1) / 2, -1e300);
        std::vector<double> ds(n * (n + 1) / 2, -1e300);
        grid::calc_overlap(n, v.data(), s.data());
        grid::calc_overlap_derivs(n, v.data(), d.data(), ds.data());

        BOOST_CHECK_CLOSE(
            grid::density(P, n, s.data(), indices.data()), rho, 1e-10);
        BOOST_CHECK_CLOSE(
            grid::density(P, n, ds.data(), indices.data()), drho, 1e-10);

        const Eigen::MatrixXd PP[2] = {P, 2 * P};
        const std::pair<double, double> rho_ab =
            grid::density(PP, n, s.data(), indices.data());
        BOOST_CHECK_CLOSE(rho_ab.first, rho, 1e-10);
        BOOST_CHECK_CLOSE(rho_ab.second, 2 * rho, 1e-10);
    }

    // Every atom gets points, however few radial shells it keeps: H keeps
    // 0.8 max_no_radial_points of them, fewer than 10 here.
    void test_few_radial_shells()
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();

        const std::shared_ptr<const core::Grid> grid =
            make_grid(system,
                      grid::GridFactory::SIMPLE_GRID,
                      grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                      10,
                      302);

        std::vector<std::size_t> points_of_atom(system->atoms.size(), 0);
        for (std::size_t b = 0; b < grid->no_blocks(); ++b) {
            const std::shared_ptr<const core::Grid::Block> block =
                grid->get_block(b);
            BOOST_REQUIRE(block->atom < system->atoms.size());
            points_of_atom[block->atom] += block->size;
        }

        for (std::size_t a = 0; a < system->atoms.size(); ++a) {
            BOOST_TEST_MESSAGE("atom " << a << ": " << points_of_atom[a]
                                       << " points");
            BOOST_CHECK(points_of_atom[a] > 0);
        }
    }

    // The shells the Gauss-Legendre grid lists for a point are those whose
    // range includes the point, as found by testing every shell.
    void test_gauss_legendre_significant_shells()
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();

        const grid::GLSphericalGrid sg(system, &gto::gto_shell_range);
        const grid::LogmRadialGrid rg(misc::gauss_chebyshev_0_quadrature, 50);

        std::vector<const core::Shell*> shells;
        std::vector<Eigen::Vector3d> centres;
        for (const core::AtomicBasisSet* abs :
             system->basis_set.atomic_basis_sets())
            for (const core::Shell* shell : abs->valence_shells()) {
                shells.push_back(shell);
                centres.push_back(abs->atom().coords);
            }

        const double threshold = 1e-8;
        std::vector<double> ranges;
        for (const core::Shell* shell : shells)
            ranges.push_back(gto::gto_shell_range(*shell, threshold));

        std::size_t no_mismatches = 0;
        std::size_t no_pairs = 0;
        for (std::size_t a = 0; a < system->atoms.size(); ++a) {
            const misc::Quadrature q =
                rg(*system->basis_set.atomic_basis_sets()[a]);
            for (const auto& point : q) {
                const double r = point.first;
                if (r > 10)
                    continue;
                const std::shared_ptr<core::Grid::Block> block =
                    sg(a, r, 10, threshold);
                for (std::size_t p = 0; p < block->size; ++p) {
                    std::vector<std::size_t> expected;
                    for (std::size_t s = 0; s < shells.size(); ++s)
                        if ((block->coords.col(p) - centres[s]).norm() <
                            ranges[s])
                            expected.push_back(s);
                    no_pairs += expected.size();
                    if (block->significant_shells[p] != expected)
                        no_mismatches += 1;
                }
            }
        }

        BOOST_TEST_MESSAGE("point-shell pairs " << no_pairs << ", points "
                                                << "with other shells "
                                                << no_mismatches);
        BOOST_CHECK_EQUAL(no_mismatches, 0u);
    }

    // The angular grid sizes of the S-adaptive grid come from the overlap
    // matrices of the trial spheres: the grid is reproducible and
    // integrates a molecular density about as well as a grid with the
    // largest angular grid on every shell.
    void test_s_adaptive_grid()
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();
        const Eigen::MatrixXd P = density_matrix(system);

        const std::shared_ptr<const core::Grid> reference =
            make_grid(system,
                      grid::GridFactory::SIMPLE_GRID,
                      grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                      75,
                      974);
        const double n_reference = integrate_density(system, *reference, P);

        const std::shared_ptr<const core::Grid> grid1 =
            make_grid(system,
                      grid::GridFactory::ANGULAR_S_ADAPTIVE_GRID,
                      grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                      75,
                      974);
        const std::shared_ptr<const core::Grid> grid2 =
            make_grid(system,
                      grid::GridFactory::ANGULAR_S_ADAPTIVE_GRID,
                      grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                      75,
                      974);

        const double n1 = integrate_density(system, *grid1, P);
        const double n2 = integrate_density(system, *grid2, P);

        BOOST_TEST_MESSAGE("S-adaptive grid: " << no_points(*grid1)
                                               << " points, N - 9 = "
                                               << n1 - 9);
        BOOST_TEST_MESSAGE("974 points on every shell: "
                           << no_points(*reference)
                           << " points, N - 9 = " << n_reference - 9);

        BOOST_CHECK_EQUAL(no_points(*grid1), no_points(*grid2));
        BOOST_CHECK_EQUAL(n1, n2);
        BOOST_CHECK_SMALL(n_reference - 9, 1e-5);
        BOOST_CHECK_SMALL(n1 - 9, 1e-5);
        BOOST_CHECK(no_points(*grid1) < no_points(*reference));
    }
}

test_suite* test_grid_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("grid");

    ts->add(BOOST_TEST_CASE(&test_packed_products));
    ts->add(BOOST_TEST_CASE(&test_few_radial_shells));
    ts->add(BOOST_TEST_CASE(&test_gauss_legendre_significant_shells));
    ts->add(BOOST_TEST_CASE(&test_s_adaptive_grid));

    return ts;
}
