/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Construction of molecular grids: the packed AO products, the Lebedev grids
// and the angular grid sizes, the atoms a grid covers, the shells the angular
// grids consider significant at a point, and the integration of a density on
// the grids.

#include <boost/test/unit_test.hpp>

#include "core_kit/core_kit.hpp"
#include "grid_kit/grid_integral_implementation.hpp"
#include "grid_kit/grid_kit.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "gto_kit/xc_integral_engine.hpp"
#include "xc_kit/xc_methods.hpp"

#include "test_systems.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <numbers>
#include <numeric>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    // H2O2 in a geometry without symmetry; extra_O: more shells for O
    std::shared_ptr<core::System>
    create_system_H2O2_3_21G(const std::string& extra_O = "")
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
              << extra_O << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    std::shared_ptr<const core::Grid>
    make_grid(std::shared_ptr<const core::System> system,
              grid::GridFactory::GridType type,
              grid::GridFactory::AngularGridType angular,
              unsigned max_no_radial_points,
              std::optional<unsigned> max_no_angular_points,
              double accuracy = 1e-6)
    {
        std::shared_ptr<const core::AOValueEngineFactory> aove_factory(
            new gto::GTOValueEngineFactory);

        const grid::GridFactory grid_factory(aove_factory,
                                             &gto::gto_shell_range,
                                             xc::find_xc_method("svwn")->functional,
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

    // Beyond gto_shell_range(shell, t) from its centre no function of the
    // shell exceeds t; a shell below t everywhere has the range 0.
    void test_shell_range()
    {
        std::shared_ptr<core::System> system =
            create_system_H2O2_3_21G("D   1   1.00 \n"
                                     "      0.8000000              1.0 \n"
                                     "D   1   1.00 \n"
                                     "      0.1500000              1.0 \n"
                                     "F   1   1.00 \n"
                                     "      0.6000000              1.0 \n");
        const core::BasisSetInfo bs_info(system->basis_set);
        const std::unique_ptr<core::AOValueEngine> ao =
            gto::GTOValueEngineFactory().make(system);

        // the shells in the order of the significant shells of the grids
        std::vector<const core::Shell*> shells;
        for (const core::AtomicBasisSet* abs :
             system->basis_set.atomic_basis_sets())
            for (auto shell : abs->valence_shells())
                shells.push_back(shell);

        // 26 directions: the faces, edges and corners of a cube
        std::vector<Eigen::Vector3d> directions;
        for (int x = -1; x <= 1; ++x)
            for (int y = -1; y <= 1; ++y)
                for (int z = -1; z <= 1; ++z)
                    if (x || y || z)
                        directions.push_back(
                            Eigen::Vector3d(x, y, z).normalized());

        for (const double t : {1e-6, 1e-10, 1e-14}) {
            for (std::size_t s = 0; s < shells.size(); ++s) {
                const double range = gto::gto_shell_range(*shells[s], t);
                BOOST_CHECK(range > 0);

                const Eigen::Vector3d centre =
                    shells[s]->atomic_basis_set().atom().coords;
                std::vector<double> values(bs_info.m_shell_sizes[s]);
                double max_value = 0;
                for (const Eigen::Vector3d& d : directions)
                    for (const double f : {1.0 + 1e-9, 1.1, 1.5}) {
                        ao->calc(centre + f * range * d, {s}, values.data());
                        for (const double v : values)
                            max_value = std::max(max_value, std::abs(v));
                    }
                BOOST_CHECK_MESSAGE(max_value <= t,
                                    "shell " << s << ": " << max_value
                                             << " beyond the range " << range
                                             << " for " << t);
            }
        }

        for (const core::Shell* shell : shells)
            BOOST_CHECK_EQUAL(gto::gto_shell_range(*shell, 1e3), 0.0);
    }

    // The Lebedev grids: the number of points and the largest degree of the
    // spherical harmonics they integrate exactly, from the paper of Lebedev
    // and Laikov.
    const std::vector<std::pair<std::size_t, int>> lebedev_grids = {
        {14, 5},     {26, 7},     {38, 9},     {50, 11},    {86, 15},
        {110, 17},   {146, 19},   {170, 21},   {194, 23},   {302, 29},
        {350, 31},   {434, 35},   {590, 41},   {770, 47},   {974, 53},
        {1202, 59},  {1454, 65},  {1730, 71},  {2030, 77},  {2354, 83},
        {2702, 89},  {3074, 95},  {3470, 101}, {3890, 107}, {4334, 113},
        {4802, 119}, {5294, 125}, {5810, 131}};

    // The largest error of the integrals over the unit sphere of the
    // orthonormal real spherical harmonics, by degree, up to max_degree, on
    // the points and with the weights of a block.
    std::vector<double> harmonics_errors(const core::Grid::Block& block,
                                         int max_degree)
    {
        const Eigen::ArrayXd x = block.coords.row(0).transpose();
        const Eigen::ArrayXd y = block.coords.row(1).transpose();
        const Eigen::ArrayXd z = block.coords.row(2).transpose();
        const Eigen::ArrayXd w = block.weights;

        std::vector<double> errors(std::size_t(max_degree) + 1, 0.0);

        // Y_lm = p_lm(z) c_m and p_lm(z) s_m with c_m + i s_m = (x + i y)^m
        // = sin^m(theta) exp(i m phi), and the normalized associated
        // Legendre functions over sin^m(theta), p_lm, from their three-term
        // recurrence in l
        Eigen::ArrayXd c = Eigen::ArrayXd::Ones(x.size());
        Eigen::ArrayXd s = Eigen::ArrayXd::Zero(x.size());
        double p_mm = 1 / std::sqrt(4 * std::numbers::pi);
        for (int m = 0; m <= max_degree; ++m) {
            if (m > 0) {
                const Eigen::ArrayXd c1 = c * x - s * y;
                s = c * y + s * x;
                c = c1;
                p_mm *= std::sqrt((2.0 * m + 1) / (2.0 * m));
                if (m == 1)
                    p_mm *= std::sqrt(2.0);
            }

            Eigen::ArrayXd p_2 = Eigen::ArrayXd::Zero(x.size());
            Eigen::ArrayXd p_1 = Eigen::ArrayXd::Constant(x.size(), p_mm);
            double b = 0;
            for (int l = m; l <= max_degree; ++l) {
                if (l > m) {
                    const double a = std::sqrt((4.0 * l * l - 1) /
                                               (double(l) * l - double(m) * m));
                    const Eigen::ArrayXd p = a * (z * p_1 - b * p_2);
                    p_2 = p_1;
                    p_1 = p;
                    b = 1 / a;
                }
                const double exact =
                    l == 0 ? std::sqrt(4 * std::numbers::pi) : 0;
                double& e = errors[std::size_t(l)];
                e = std::max(e, std::abs((w * p_1 * c).sum() - exact));
                e = std::max(e, std::abs((w * p_1 * s).sum()));
            }
        }

        return errors;
    }

    // Every Lebedev grid has its points on the sphere, positive weights that
    // sum to its area, and integrates the spherical harmonics up to its
    // degree exactly, but for rounding, and not those of the next even
    // degree (the odd ones vanish by symmetry on any of the grids).
    void test_lebedev_grids()
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();
        const grid::LLSphericalGrid sg(system, &gto::gto_shell_range);

        const std::vector<std::size_t> sizes = sg.allowed_sizes();
        BOOST_REQUIRE_EQUAL(sizes.size(), lebedev_grids.size());

        // atom 0 is in the origin
        BOOST_REQUIRE_EQUAL(system->atoms[0]->coords.norm(), 0.0);

        for (std::size_t i = 0; i < sizes.size(); ++i) {
            const auto [no_points, degree] = lebedev_grids[i];
            BOOST_REQUIRE_EQUAL(sizes[i], no_points);

            const std::shared_ptr<const core::Grid::Block> block =
                sg(0, 1.0, i, 1e-8);
            BOOST_REQUIRE_EQUAL(block->size, no_points);
            BOOST_REQUIRE_EQUAL(std::size_t(block->coords.cols()), no_points);

            const double sphere_error =
                (block->coords.colwise().norm().array() - 1).abs().maxCoeff();
            const double area_error =
                block->weights.sum() / (4 * std::numbers::pi) - 1;
            const std::vector<double> errors =
                harmonics_errors(*block, degree + 1);
            const double error =
                *std::max_element(errors.begin(), errors.end() - 1);

            BOOST_TEST_MESSAGE(no_points << " points: |r| - 1 " << sphere_error
                                         << ", area " << area_error
                                         << ", harmonics to " << degree << " "
                                         << error << ", of " << degree + 1
                                         << " " << errors.back());

            BOOST_CHECK_SMALL(sphere_error, 1e-15);
            BOOST_CHECK_SMALL(area_error, 1e-14);
            BOOST_CHECK(block->weights.minCoeff() > 0);
            BOOST_CHECK_SMALL(error, 1e-13);
            BOOST_CHECK(errors.back() > 1e-3);
        }
    }

    // The numbers of points on the radial shells of the only atom, in the
    // origin, of a grid; those close to the nucleus are left out, as they
    // may lose points with negligible weights.
    std::set<std::size_t> shell_sizes(const core::Grid& grid)
    {
        std::map<long, std::size_t> no_points;
        for (std::size_t b = 0; b < grid.no_blocks(); ++b) {
            const std::shared_ptr<const core::Grid::Block> block =
                grid.get_block(b);
            for (std::size_t p = 0; p < block->size; ++p) {
                const double r = block->coords.col(Eigen::Index(p)).norm();
                if (r > 0.01)
                    no_points[std::lround(1e8 * std::log(r))] += 1;
            }
        }

        std::set<std::size_t> sizes;
        for (const auto& [r, n] : no_points)
            sizes.insert(n);
        return sizes;
    }

    // max_no_angular_points is rounded up to the next angular grid and never
    // down: a number of points beyond the largest grid is an error.  Without
    // it the Lebedev grids have 974 points at most.
    void test_angular_grid_sizes()
    {
        using Sizes = std::set<std::size_t>;
        const auto lebedev = grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID;
        const auto gauss_legendre =
            grid::GridFactory::GAUSS_LEGENDRE_ANGULAR_GRID;

        std::shared_ptr<core::System> molecule = create_system_H2O2_3_21G();
        const grid::LLSphericalGrid sg(molecule, &gto::gto_shell_range);
        std::size_t i = 0;
        for (std::size_t n = 0; n <= 5810; ++n) {
            if (n > lebedev_grids[i].first)
                i += 1;
            BOOST_REQUIRE_EQUAL(sg.size_index(n), i);
        }
        BOOST_CHECK_THROW(sg.size_index(5811), std::invalid_argument);

        std::stringstream basis;
        basis << "BASIS=\"test\" \n"
              << "O     0 \n"
              << "S   1   1.00 \n"
              << "      0.8000000              1.0000000  \n"
              << "****\n";
        const std::shared_ptr<const core::System> atom = create_simple_system(
            {"O"}, {Eigen::VectorXd{{0.0, 0.0, 0.0}}}, {"O1"}, basis);

        auto sizes = [&](grid::GridFactory::GridType type,
                         grid::GridFactory::AngularGridType angular,
                         std::optional<unsigned> max_no_angular_points) {
            return shell_sizes(
                *make_grid(atom, type, angular, 50, max_no_angular_points));
        };

        const auto simple = grid::GridFactory::SIMPLE_GRID;
        const auto pruned = grid::GridFactory::PRUNED_GRID;

        BOOST_CHECK(sizes(simple, lebedev, 974) == Sizes{974});
        BOOST_CHECK(sizes(simple, lebedev, 975) == Sizes{1202});
        BOOST_CHECK(sizes(simple, lebedev, 5810) == Sizes{5810});
        BOOST_CHECK(
            (sizes(pruned, lebedev, 1500) == Sizes{110, 434, 770, 1730}));
        BOOST_CHECK((sizes(pruned, lebedev, 974) == Sizes{86, 302, 590, 974}));

        BOOST_CHECK(sizes(simple, lebedev, std::nullopt) == Sizes{974});
        BOOST_CHECK((sizes(pruned, lebedev, std::nullopt) ==
                     Sizes{110, 434, 770, 974}));
        BOOST_CHECK(sizes(simple, gauss_legendre, std::nullopt) == Sizes{1568});

        for (const auto type : {simple,
                                pruned,
                                grid::GridFactory::ANGULAR_S_ADAPTIVE_GRID,
                                grid::GridFactory::ANGULAR_RHO0_ADAPTIVE_GRID,
                                grid::GridFactory::ANGULAR_VXC0_ADAPTIVE_GRID,
                                grid::GridFactory::FULL_RHO0_ADAPTIVE_GRID}) {
            BOOST_CHECK_THROW(make_grid(atom, type, lebedev, 50, 5811),
                              std::invalid_argument);
            BOOST_CHECK_THROW(make_grid(atom, type, gauss_legendre, 50, 28323),
                              std::invalid_argument);
        }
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

    // What the XC integrators leave out does not grow with the number of
    // points.  On a sphere around the only atom a density of s functions is
    // constant, so every angular grid integrates it exactly, and the
    // energies on the same radial grid differ by the cut-offs alone.  With
    // fixed cut-offs, 1e-12 for the values and 2.2e-16 for the weights,
    // the energy with 5810 points on 200 radial shells was 2.6e-7 hartree
    // off, and 15 times less with 974 points.
    void test_cutoffs_and_number_of_points()
    {
        // the s functions of the 6-31G basis set of Cl
        std::stringstream basis;
        basis << "BASIS=\"test\" \n"
              << "Cl     0 \n"
              << "S   6   1.00 \n"
              << "  25180.1000000              0.0018330 \n"
              << "   3780.3500000              0.0140340 \n"
              << "    860.4740000              0.0690970 \n"
              << "    242.1450000              0.2374520 \n"
              << "     77.3349000              0.4830340 \n"
              << "     26.2470000              0.3398560 \n"
              << "S   6   1.00 \n"
              << "    491.7650000             -0.0022974 \n"
              << "    116.9840000             -0.0307140 \n"
              << "     37.4153000             -0.1125280 \n"
              << "     13.7834000              0.0450160 \n"
              << "      5.4521500              0.5893530 \n"
              << "      2.2258800              0.4652060 \n"
              << "S   3   1.00 \n"
              << "      3.1864900             -0.2518300 \n"
              << "      1.1442700              0.0615890 \n"
              << "      0.4203770              1.0601800 \n"
              << "S   1   1.00 \n"
              << "      0.1426570              1.0000000 \n"
              << "****\n";
        const std::shared_ptr<const core::System> atom = create_simple_system(
            {"Cl"}, {Eigen::VectorXd{{0.0, 0.0, 0.0}}}, {"Cl1"}, basis);
        const Eigen::MatrixXd P = density_matrix(atom);

        std::shared_ptr<const core::AOValueEngineFactory> aove_factory(
            new gto::GTOValueEngineFactory);

        auto energy = [&](unsigned no_radial_points,
                          unsigned no_angular_points) {
            const grid::GridFactory factory(
                aove_factory,
                &gto::gto_shell_range,
                xc::find_xc_method("blyp")->functional,
                grid::GridFactory::SIMPLE_GRID,
                grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                1e-6,
                no_radial_points,
                no_angular_points);
            gto::XCIntegralEngine engine(atom,
                                         factory.make(atom),
                                         aove_factory,
                                         xc::find_xc_method("blyp")->functional,
                                         0,
                                         false);
            engine.set_density_matrix(P, P);
            return engine.energy();
        };

        for (const unsigned no_radial_points : {50, 200}) {
            const double reference = energy(no_radial_points, 110);
            for (const unsigned no_angular_points : {974, 5810}) {
                const double e = energy(no_radial_points, no_angular_points);
                BOOST_TEST_MESSAGE(no_radial_points
                                   << " radial shells: E = " << reference
                                   << " with 110 points, E("
                                   << no_angular_points
                                   << ") - E(110) = " << e - reference);
                BOOST_CHECK_SMALL(e - reference, 5e-9);
            }
        }
    }

    // For a contraction and the grid of an atom, the products
    // w_p |phi(p)| max_k |phi_k(p)| at the points where the XC integrators
    // drop its values sum to less than xc_ao_error, also in a molecule and
    // however many points there are.
    void test_dropped_values()
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();
        const std::size_t no_atoms = system->atoms.size();
        const std::size_t no_contractions = system->basis_set.real_size();
        const grid::GridIntegralImplementation gi(
            system, gto::GTOValueEngineFactory().make(system));

        for (const auto& [no_radial_points, no_angular_points] :
             {std::pair(30u, 110u), std::pair(75u, 302u), std::pair(150u, 974u)}) {
            const std::shared_ptr<const core::Grid> grid =
                make_grid(system,
                          grid::GridFactory::SIMPLE_GRID,
                          grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                          no_radial_points,
                          no_angular_points);

            Eigen::MatrixXd dropped =
                Eigen::MatrixXd::Zero(no_contractions, no_atoms);
            std::vector<std::size_t> atom_points(no_atoms, 0);
            std::vector<std::size_t> no_atom_points(no_atoms, 0);
            for (std::size_t b = 0; b < grid->no_blocks(); ++b) {
                const std::shared_ptr<const core::Grid::Block> block =
                    grid->get_block(b);
                atom_points[block->atom] += block->size;
                if (no_atom_points[block->atom] == 0)
                    no_atom_points[block->atom] = block->no_atom_points;
                BOOST_REQUIRE_EQUAL(block->no_atom_points,
                                    no_atom_points[block->atom]);

                const auto kept = gi.block_ao_data(
                    *block, grid::xc_ao_threshold(block->no_atom_points), 0);
                const std::size_t nk = kept->no_contractions / block->size;
                const std::set<std::size_t> indices(kept->indices.get(),
                                                    kept->indices.get() + nk);

                const auto all = gi.block_ao_data(*block, 1e-30, 0);
                const std::size_t n = all->no_contractions / block->size;
                for (std::size_t i = 0; i < n; ++i) {
                    const std::size_t c = all->indices[i];
                    if (indices.contains(c))
                        continue;
                    for (std::size_t p = 0; p < block->size; ++p)
                        dropped(Eigen::Index(c), Eigen::Index(block->atom)) +=
                            block->weights[Eigen::Index(p)] *
                            std::abs(all->values[p * n + i]) *
                            all->point_ao_data[p].max_value;
                }
            }

            BOOST_TEST_MESSAGE(no_points(*grid)
                               << " points: at most " << dropped.maxCoeff()
                               << " dropped of a contraction");
            BOOST_CHECK(atom_points == no_atom_points);
            BOOST_CHECK(dropped.maxCoeff() > 0);
            BOOST_CHECK(dropped.maxCoeff() < grid::xc_ao_error);
        }
    }

    // The shells a spherical grid finds in range of a point are those
    // whose range includes the point, as found by testing every shell, and
    // a block lists only shells in range of some point.
    std::size_t shell_mismatches(const core::Grid::Block& block,
                                 const std::vector<Eigen::Vector3d>& centres,
                                 const std::vector<double>& ranges,
                                 std::size_t& no_pairs)
    {
        std::size_t no_mismatches = 0;
        for (std::size_t p = 0; p < block.size; ++p) {
            std::vector<std::size_t> expected;
            for (std::size_t s = 0; s < centres.size(); ++s)
                if ((block.coords.col(p) - centres[s]).norm() < ranges[s])
                    expected.push_back(s);
            std::vector<std::size_t> found;
            for (std::size_t i = 0; i < block.shells.size(); ++i)
                if (block.in_range(i, p))
                    found.push_back(block.shells[i]);
            no_pairs += expected.size();
            if (found != expected)
                no_mismatches += 1;
        }

        for (std::size_t i = 0; i < block.shells.size(); ++i) {
            bool any = false;
            for (std::size_t p = 0; p < block.size; ++p)
                any = any || block.in_range(i, p);
            if (!any)
                no_mismatches += 1;
        }

        return no_mismatches;
    }

    template <typename SphericalGrid>
    void check_significant_shells(std::size_t size_index)
    {
        std::shared_ptr<core::System> system = create_system_H2O2_3_21G();

        const SphericalGrid sg(system, &gto::gto_shell_range);
        const grid::LogmRadialGrid rg(misc::gauss_chebyshev_0_quadrature, 50);

        std::vector<Eigen::Vector3d> centres;
        for (const core::AtomicBasisSet* abs :
             system->basis_set.atomic_basis_sets())
            for (std::size_t s = 0; s < abs->valence_shells().size(); ++s)
                centres.push_back(abs->atom().coords);

        const double threshold = 1e-8;
        std::vector<double> ranges;
        for (const core::AtomicBasisSet* abs :
             system->basis_set.atomic_basis_sets())
            for (const core::Shell* shell : abs->valence_shells())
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
                    sg(a, r, size_index, threshold);
                no_mismatches +=
                    shell_mismatches(*block, centres, ranges, no_pairs);
            }
        }

        BOOST_TEST_MESSAGE("point-shell pairs " << no_pairs << ", points "
                                                << "with other shells "
                                                << no_mismatches);
        BOOST_CHECK(no_pairs > 0);
        BOOST_CHECK_EQUAL(no_mismatches, 0u);
    }

    void test_gauss_legendre_significant_shells()
    {
        check_significant_shells<grid::GLSphericalGrid>(10);
    }

    void test_lebedev_significant_shells()
    {
        // 110 points: two words of shell_points
        check_significant_shells<grid::LLSphericalGrid>(5);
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

    // The adaptive grids choose their angular grids at the first geometry
    // of a system a GridFactory sees and keep them at the later ones (new
    // System objects with the same atoms and basis set, as a geometry
    // optimization makes them), so the energy on the grid changes smoothly
    // with the geometry, and the analytic gradient is its derivative.
    // Along a scan in small steps, grids that choose their angular grids at
    // every geometry make the energy jump where a choice changes, which
    // shows in its third differences.
    void test_frozen_angular_grids()
    {
        std::shared_ptr<const core::AOValueEngineFactory> aove_factory(
            new gto::GTOValueEngineFactory);

        auto make_factory = [&]() {
            return std::make_shared<const grid::GridFactory>(
                aove_factory,
                &gto::gto_shell_range,
                xc::find_xc_method("blyp")->functional,
                grid::GridFactory::ANGULAR_S_ADAPTIVE_GRID,
                grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                1e-4,
                50,
                974);
        };

        // H1 moves along x
        auto system_at = [](double t) {
            std::shared_ptr<core::System> s = create_system_H2O2_3_21G();
            s->atoms[2]->coords(0) += t;
            return s;
        };

        const std::shared_ptr<core::System> s0 = system_at(0);
        const Eigen::MatrixXd P = density_matrix(s0);
        std::vector<unsigned> atoms(s0->atoms.size());
        std::iota(atoms.begin(), atoms.end(), 0);

        auto energy = [&](const grid::GridFactory& factory,
                          std::shared_ptr<const core::System> s,
                          Eigen::MatrixXd* g) {
            gto::XCIntegralEngine engine(s,
                                         factory.make(s),
                                         aove_factory,
                                         xc::find_xc_method("blyp")->functional,
                                         64 << 20,
                                         true);
            engine.set_density_matrix(P, P);
            if (g)
                *g = engine.energy_gradient(atoms);
            return engine.energy();
        };

        // the factory of the run, which sees s0 first
        const std::shared_ptr<const grid::GridFactory> factory = make_factory();
        Eigen::MatrixXd g;
        energy(*factory, s0, &g);

        const double h = 1e-4;
        const double fd = (energy(*factory, system_at(h), nullptr) -
                           energy(*factory, system_at(-h), nullptr)) /
                          (2 * h);
        BOOST_TEST_MESSAGE("dE/dx of H1: analytic " << g(0, 2) << " numerical "
                                                    << fd);
        BOOST_CHECK_SMALL(g(0, 2) - fd, 1e-7);

        const double step = 0.002;
        const int n = 31;
        std::vector<double> e_frozen, e_fresh;
        for (int i = 0; i < n; ++i) {
            const double t = (i - n / 2) * step;
            e_frozen.push_back(energy(*factory, system_at(t), nullptr));
            e_fresh.push_back(energy(*make_factory(), system_at(t), nullptr));
        }

        auto max_third_difference = [](const std::vector<double>& e) {
            double m = 0;
            for (std::size_t i = 0; i + 3 < e.size(); ++i)
                m = std::max(
                    m, std::abs(e[i + 3] - 3 * e[i + 2] + 3 * e[i + 1] - e[i]));
            return m;
        };

        const double d3_frozen = max_third_difference(e_frozen);
        const double d3_fresh = max_third_difference(e_fresh);

        BOOST_TEST_MESSAGE("scan in steps of "
                           << step << " bohr, max |third difference|: "
                           << d3_frozen << " with the angular grids of the "
                           << "first geometry, " << d3_fresh
                           << " with angular grids chosen at every geometry");
        BOOST_CHECK_SMALL(d3_frozen, 1e-8);
        BOOST_CHECK(d3_fresh > 10 * d3_frozen);
    }
}

test_suite* test_grid_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("grid");

    ts->add(BOOST_TEST_CASE(&test_packed_products));
    ts->add(BOOST_TEST_CASE(&test_shell_range));
    ts->add(BOOST_TEST_CASE(&test_lebedev_grids));
    ts->add(BOOST_TEST_CASE(&test_angular_grid_sizes));
    ts->add(BOOST_TEST_CASE(&test_few_radial_shells));
    ts->add(BOOST_TEST_CASE(&test_cutoffs_and_number_of_points));
    ts->add(BOOST_TEST_CASE(&test_dropped_values));
    ts->add(BOOST_TEST_CASE(&test_gauss_legendre_significant_shells));
    ts->add(BOOST_TEST_CASE(&test_lebedev_significant_shells));
    ts->add(BOOST_TEST_CASE(&test_s_adaptive_grid));
    ts->add(BOOST_TEST_CASE(&test_frozen_angular_grids));

    return ts;
}
