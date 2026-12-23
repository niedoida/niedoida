/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The RHF energy Hessian (HFFockMatrixGenerator::energy_hessian) against the
// analytic Hessian calculated with GAMESS (ISPHER=1, tight thresholds) for the
// same basis set and geometry: water, distorted, so that no element vanishes.

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/core_kit.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "scf_kit/scf_utils.hpp"

#include "test_Fock_Matrices.hpp"
#include "test_systems.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    std::shared_ptr<core::System> create_system()
    {
        std::vector<std::string> symbols{"O", "H", "H"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.1, -0.2, 0.3}},
                                            Eigen::VectorXd{{1.7, 0.5, -0.4}},
                                            Eigen::VectorXd{{-0.9, 1.3, 0.6}}};
        std::vector<std::string> labels{"O1", "H1", "H2"};
        std::stringstream basis;

        basis << "BASIS=\"cc-pVDZ\" \n"
              << "O 0 \n"
              << "S 8 1.00 \n"
              << "11720.0000 0.710000000E-03 \n"
              << "1759.00000 0.547000000E-02 \n"
              << "400.800000 0.278370000E-01 \n"
              << "113.700000 0.104800000 \n"
              << "37.0300000 0.283062000 \n"
              << "13.2700000 0.448719000 \n"
              << "5.02500000 0.270952000 \n"
              << "1.01300000 0.154580000E-01 \n"
              << "S 8 1.00 \n"
              << "11720.0000 -0.160000000E-03 \n"
              << "1759.00000 -0.126300000E-02 \n"
              << "400.800000 -0.626700000E-02 \n"
              << "113.700000 -0.257160000E-01 \n"
              << "37.0300000 -0.709240000E-01 \n"
              << "13.2700000 -0.165411000 \n"
              << "5.02500000 -0.116955000 \n"
              << "1.01300000 0.557368000 \n"
              << "S 1 1.00 \n"
              << "0.302300000 1.00000000 \n"
              << "P 3 1.00 \n"
              << "17.7000000 0.430180000E-01 \n"
              << "3.85400000 0.228913000 \n"
              << "1.04600000 0.508728000 \n"
              << "P 1 1.00 \n"
              << "0.275300000 1.00000000 \n"
              << "D 1 1.00 \n"
              << "1.18500000 1.00000000 \n"
              << "**** \n"
              << "H 0 \n"
              << "S 3 1.00 \n"
              << "13.0100000 0.196850000E-01 \n"
              << "1.96200000 0.137977000 \n"
              << "0.444600000 0.478148000 \n"
              << "S 1 1.00 \n"
              << "0.122000000 1.00000000 \n"
              << "P 1 1.00 \n"
              << "0.727000000 1.00000000 \n"
              << "**** \n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    // plain Roothaan iterations
    void solve_scf(const core::System& system,
                   core::FockMatrixGenerator& generator,
                   Eigen::MatrixXd& C,
                   Eigen::VectorXd& eps)
    {
        const Eigen::MatrixXd& S = *system.basis_set.overlap_matrix;
        const Eigen::MatrixXd h = *system.basis_set.kinetic_matrix +
                                  *system.external_potential_matrix;
        const std::size_t no_occupied = system.no_electrons(core::SPIN_ALPHA);

        Eigen::MatrixXd F = h;
        Eigen::MatrixXd P = Eigen::MatrixXd::Zero(S.rows(), S.cols());
        double change = 1;
        for (unsigned i = 0; i < 300 && change > 1e-10; ++i) {
            const Eigen::GeneralizedSelfAdjointEigenSolver<Eigen::MatrixXd>
                solver(F, S);
            C = solver.eigenvectors();
            eps = solver.eigenvalues();
            const Eigen::MatrixXd previous = P;
            P = scf::density_matrix(C, no_occupied);
            change = (P - previous).cwiseAbs().maxCoeff();
            P = 0.7 * P + 0.3 * previous;
            generator.set_density_matrix(P, P);
            F = h + generator.coulomb_matrix() +
                generator.exchange_matrix(core::SPIN_ALPHA);
        }
        BOOST_REQUIRE_SMALL(change, 1e-10);
    }

    void test_HF_H2O_cc_pvdz_hessian()
    {
        const Eigen::MatrixXd reference{
            {0.50548002, -0.09141171, -0.18320581, -0.31829189, -0.14424626, 0.12892369, -0.18718814, 0.23565797, 0.05428213},
            {-0.09141171, 0.51089866, 0.00364887, -0.08720016, -0.12830230, 0.04268262, 0.17861188, -0.38259636, -0.04633149},
            {-0.18320581, 0.00364887, 0.11298013, 0.12487526, 0.06586909, -0.08171487, 0.05833056, -0.06951797, -0.03126526},
            {-0.31829189, -0.08720016, 0.12487526, 0.34414744, 0.10402335, -0.13681198, -0.02585555, -0.01682318, 0.01193673},
            {-0.14424626, -0.12830230, 0.06586909, 0.10402335, 0.11615874, -0.04869945, 0.04022291, 0.01214356, -0.01716965},
            {0.12892369, 0.04268262, -0.08171487, -0.13681198, -0.04869945, 0.08477287, 0.00788830, 0.00601683, -0.00305800},
            {-0.18718814, 0.17861188, 0.05833056, -0.02585555, 0.04022291, 0.00788830, 0.21304369, -0.21883479, -0.06621885},
            {0.23565797, -0.38259636, -0.06951797, -0.01682318, 0.01214356, 0.00601683, -0.21883479, 0.37045280, 0.06350114},
            {0.05428213, -0.04633149, -0.03126526, 0.01193673, -0.01716965, -0.00305800, -0.06621885, 0.06350114, 0.03432326}};

        const std::shared_ptr<core::System> system = create_system();
        const std::shared_ptr<const core::FockMatrixGeneratorFactory> factory =
            create_simple_HF_Matrix_Generator(system);
        const std::unique_ptr<core::FockMatrixGenerator> generator =
            factory->make(system);

        Eigen::MatrixXd C;
        Eigen::VectorXd eps;
        solve_scf(*system, *generator, C, eps);

        const std::vector<unsigned> atoms{0, 1, 2};
        const auto engine_factory =
            std::make_shared<const gto::OS1TwoElectronIntegralEngineFactory>(
                1e-6);
        const Eigen::MatrixXd hessian = generator->energy_hessian(
            system, C, eps, atoms, engine_factory, factory);

        BOOST_REQUIRE_EQUAL(hessian.rows(), reference.rows());
        BOOST_REQUIRE_EQUAL(hessian.cols(), reference.cols());
        const double error = (hessian - reference).cwiseAbs().maxCoeff();
        BOOST_TEST_MESSAGE("RHF Hessian: max error " << error);
        // the thresholds of the generator (1e-6) limit the accuracy
        BOOST_CHECK_SMALL(error, 1e-5);
    }
}

test_suite* test_HF_hessian_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("HF_hessian");
    ts->add(BOOST_TEST_CASE(&test_HF_H2O_cc_pvdz_hessian));
    return ts;
}
