/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The torque that turns the density of a linear molecule or an atom, and is
// taken out of the Fock matrices, against turns by a small angle.

#include <boost/test/unit_test.hpp>

#include "core_kit/ao_symmetry.hpp"
#include "core_kit/symmetry_data.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "scf_kit/free_rotations.hpp"

#include "test_systems.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <memory>
#include <numbers>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    const Eigen::Vector3d tilted = Eigen::Vector3d(1, 2, 3).normalized();

    std::shared_ptr<core::System>
    make_system(const std::vector<std::string>& symbols,
                const std::vector<Eigen::Vector3d>& positions)
    {
        std::ifstream file(std::string(NIEDOIDA_BASIS_SETS_DIR) +
                           "/g94-def2-svp.base");
        BOOST_REQUIRE(file.good());
        std::stringstream basis;
        basis << file.rdbuf();
        const std::shared_ptr<core::System> system = create_simple_system(
            symbols, {positions.begin(), positions.end()}, symbols, basis);
        system->basis_set.overlap_matrix.reset(new Eigen::MatrixXd(
            gto::OS1OneElectronIntegralEngineFactory(1e-12)
                .make(system)
                ->overlap_matrix()));
        return system;
    }

    // CuO, with s to f functions, and its axis tilted
    std::shared_ptr<core::System> cuo()
    {
        const Eigen::Vector3d shift(0.3, -0.2, 0.1);
        return make_system({"Cu", "O"}, {shift, shift + 3.25 * tilted});
    }

    void test_axes()
    {
        auto count = [](const core::System& system) {
            return scf::FreeRotations(system).size();
        };

        const std::shared_ptr<core::System> linear = cuo();
        BOOST_TEST(count(*linear) == 1);
        BOOST_TEST(count(*make_system({"Cu"}, {{0.3, -0.2, 0.1}})) == 3);
        const Eigen::Vector3d O(0, 0, 0), H1(0, 0, 1.8), H2(0, 1e-3, -1.8);
        BOOST_TEST(count(*make_system({"O", "H", "H"}, {O, H1, H2})) == 0);

        // charges and a field on the axis, and off it
        const Eigen::Vector3d end = linear->atoms[1]->coords;
        core::Charge on_axis(end + 4 * tilted, 1), off_axis(end + H1, 1);
        linear->ext_chrgs = {&on_axis};
        BOOST_TEST(count(*linear) == 1);
        linear->ext_chrgs = {&on_axis, &off_axis};
        BOOST_TEST(count(*linear) == 0);
        linear->ext_chrgs.clear();
        linear->uniform_electric_field = -0.01 * tilted;
        BOOST_TEST(count(*linear) == 1);
        linear->uniform_electric_field = Eigen::Vector3d(0, 0, 0.01);
        BOOST_TEST(count(*linear) == 0);

        const std::shared_ptr<core::System> atom = make_system({"Cu"}, {O});
        atom->uniform_electric_field = Eigen::Vector3d(0, 0, 0.01);
        BOOST_TEST(count(*atom) == 1);
        atom->uniform_electric_field.setZero();
        atom->atomic_fragment = true;
        BOOST_TEST(count(*atom) == 0);
    }

    Eigen::MatrixXd turn(const core::System& system,
                         const Eigen::Vector3d& axis,
                         double angle)
    {
        return core::ao_rotation(
            system, Eigen::AngleAxisd(angle, axis).toRotationMatrix());
    }

    // The derivative of the sum of tr(F P) when the densities turn.
    double torque(const core::System& system,
                  const Eigen::Vector3d& axis,
                  const Eigen::MatrixXd (&F)[2],
                  const Eigen::MatrixXd (&P)[2])
    {
        const double angle = 1e-4;
        double result = 0;
        for (const int sign : {-1, 1}) {
            const Eigen::MatrixXd D = turn(system, axis, sign * angle);
            for (int s = 0; s < 2; ++s)
                result += sign / (2 * angle) *
                          F[s].cwiseProduct(D * P[s] * D.transpose()).sum();
        }
        return result;
    }

    void check_torque(const core::System& system,
                      const std::vector<Eigen::Vector3d>& axes)
    {
        const scf::FreeRotations rotations(system);
        BOOST_REQUIRE(rotations.size() == axes.size());

        // random densities of 5 and 4 electrons, and random Fock matrices
        std::mt19937 random(1);
        std::uniform_real_distribution<double> uniform(-1, 1);
        const Eigen::MatrixXd& S = *system.basis_set.overlap_matrix;
        const std::size_t n = S.rows();
        const Eigen::MatrixXd S_12 =
            Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd>(S)
                .operatorInverseSqrt();
        Eigen::MatrixXd F[2], P[2];
        for (int s = 0; s < 2; ++s) {
            const Eigen::MatrixXd A =
                Eigen::MatrixXd::NullaryExpr(n, n, [&] { return uniform(random); });
            F[s] = A + A.transpose();
            const Eigen::MatrixXd Q =
                Eigen::HouseholderQR<Eigen::MatrixXd>(A).householderQ();
            const Eigen::MatrixXd C = S_12 * Q.leftCols(5 - s);
            P[s] = C * C.transpose();
        }

        double before = 0;
        for (const Eigen::Vector3d& axis : axes)
            before = std::max(before, std::abs(torque(system, axis, F, P)));
        BOOST_TEST(before > 0.1);

        rotations.remove_torque({{F[0], P[0]}, {F[1], P[1]}});
        for (const Eigen::Vector3d& axis : axes)
            BOOST_TEST(std::abs(torque(system, axis, F, P)) < 1e-6);
        // there is no other one: nothing is left to take out
        const Eigen::MatrixXd F_0[2] = {F[0], F[1]};
        rotations.remove_torque({{F[0], P[0]}, {F[1], P[1]}});
        for (int s = 0; s < 2; ++s)
            BOOST_TEST((F[s] - F_0[s]).cwiseAbs().maxCoeff() < 1e-10);

        // a density symmetric about the axis has no angle, and leaves the
        // Fock matrices as they are
        if (axes.size() == 1) {
            Eigen::MatrixXd symmetric[2];
            for (int s = 0; s < 2; ++s) {
                symmetric[s] = Eigen::MatrixXd::Zero(n, n);
                for (int k = 0; k < 7; ++k) {
                    const Eigen::MatrixXd D =
                        turn(system, axes[0], 2 * std::numbers::pi * k / 7);
                    symmetric[s] += D * P[s] * D.transpose() / 7;
                }
            }
            rotations.remove_torque(
                {{F[0], symmetric[0]}, {F[1], symmetric[1]}});
            for (int s = 0; s < 2; ++s)
                BOOST_TEST((F[s] - F_0[s]).cwiseAbs().maxCoeff() < 1e-10);
        }
    }

    void test_torque()
    {
        check_torque(*cuo(), {tilted});
        check_torque(*make_system({"Cu"}, {{0, 0, 0}}),
                     {Eigen::Vector3d::UnitX(),
                      Eigen::Vector3d::UnitY(),
                      Eigen::Vector3d::UnitZ()});
    }
}

test_suite* test_free_rotations_suite()
{
    test_suite* suite = BOOST_TEST_SUITE("free_rotations_suite");
    suite->add(BOOST_TEST_CASE(&test_axes));
    suite->add(BOOST_TEST_CASE(&test_torque));
    return suite;
}
