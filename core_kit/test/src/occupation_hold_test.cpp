/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The level shift that ends an SCF in which the aufbau rule swaps orbitals,
// on models where an orbital gains energy when it is filled.

#include <boost/test/unit_test.hpp>

#include "misc_kit/linear_algebra.hpp"
#include "scf_kit/convergence_accelerators.hpp"
#include "scf_kit/occupation_hold.hpp"

#include <cmath>
#include <vector>

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    // One electron in orthonormal orbitals of the energies levels, each of
    // which rises by 1 when it is filled.
    struct Model {
        Model(const Eigen::VectorXd& levels, bool enabled) :
            levels(levels),
            S(Eigen::MatrixXd::Identity(levels.size(), levels.size())),
            P(Eigen::MatrixXd::Zero(levels.size(), levels.size())),
            hold(enabled)
        {
            P(0, 0) = 1;
            C = S;
        }

        // the largest change of the density
        double next_iteration()
        {
            Eigen::MatrixXd F = levels.asDiagonal();
            F.diagonal() += P.diagonal();
            F += hold.shift(S, {{P, 1}});
            la::eig_sym(epsilons, C, F);
            hold.next(S, {{P, 1}}, C, epsilons);

            const Eigen::MatrixXd P_0 = P;
            P = C.col(0) * C.col(0).transpose();
            return (P - P_0).cwiseAbs().maxCoeff();
        }

        const Eigen::VectorXd levels;
        const Eigen::MatrixXd S;
        Eigen::MatrixXd P;
        Eigen::MatrixXd C;
        Eigen::VectorXd epsilons;
        scf::OccupationHold hold;
    };

    // The filled one of two equal levels is always the higher: the aufbau
    // rule fills the other one in every iteration.
    void test_swaps()
    {
        Model aufbau(Eigen::Vector2d(0, 0), false);
        aufbau.hold.hold(); // not enabled
        for (int i = 0; i < 50; ++i)
            BOOST_TEST(aufbau.next_iteration() == 1);
        BOOST_TEST(!aufbau.hold.held());

        // the shift must grow over the gap of 1
        Model held(Eigen::Vector2d(0, 0), true);
        BOOST_TEST(held.next_iteration() == 1);
        BOOST_TEST(!held.hold.held());
        for (int i = 0; i < 50; ++i)
            held.next_iteration();
        BOOST_TEST(held.hold.held());
        BOOST_TEST(held.next_iteration() < 1e-12);
        // the energies without the shift, the occupied orbital first
        BOOST_TEST(std::abs(held.epsilons(0) - 1) < 1e-12);
        BOOST_TEST(std::abs(held.epsilons(1)) < 1e-12);

        // held from the start, the density stays the initial one: the gap is
        // smaller than the first shift
        Model from_start(Eigen::Vector2d(0, 0.99), true);
        from_start.hold.hold();
        for (int i = 0; i < 3; ++i)
            BOOST_TEST(from_start.next_iteration() < 1e-12);
        BOOST_TEST(std::abs(from_start.epsilons(0) - 1) < 1e-12);
        BOOST_TEST(std::abs(from_start.epsilons(1) - 0.99) < 1e-12);
    }

    // The aufbau rule finds the lowest level and stays there.
    void test_no_swaps()
    {
        Model model(Eigen::Vector3d(3, 0, 1.5), true);
        BOOST_TEST(model.next_iteration() == 1);
        for (int i = 0; i < 50; ++i)
            BOOST_TEST(model.next_iteration() < 1e-12);
        BOOST_TEST(!model.hold.held());
        BOOST_TEST(std::abs(model.epsilons(0) - 1) < 1e-12);
    }

    // With the spaces of ROHF a swap between the doubly and the singly
    // occupied orbitals counts, too, and the empty orbitals of both spaces
    // are shifted.
    void test_nested_spaces()
    {
        const Eigen::MatrixXd S = Eigen::MatrixXd::Identity(3, 3);
        const Eigen::MatrixXd P_alpha = Eigen::Vector3d(1, 1, 0).asDiagonal();
        const Eigen::MatrixXd P_beta = Eigen::Vector3d(1, 0, 0).asDiagonal();
        const Eigen::MatrixXd P_swapped =
            Eigen::Vector3d(0, 1, 0).asDiagonal();
        const Eigen::MatrixXd F_0 = Eigen::Vector3d(1, 2, 3).asDiagonal();

        scf::OccupationHold hold(true);
        for (int i = 0; i < 50 && !hold.held(); ++i) {
            Eigen::MatrixXd F = F_0;
            F += hold.shift(S, {{P_alpha, 2}, {P_swapped, 1}});
            BOOST_TEST((F == F_0));
            Eigen::VectorXd epsilons = F.diagonal();
            hold.next(S, {{P_alpha, 2}, {P_swapped, 1}}, S, epsilons);
            BOOST_TEST((epsilons == F_0.diagonal()));
        }
        BOOST_TEST(hold.held());

        Eigen::MatrixXd F = F_0;
        F += hold.shift(S, {{P_alpha, 2}, {P_beta, 1}});
        const Eigen::VectorXd shifts = (F - F_0).diagonal();
        BOOST_TEST(shifts(0) == 0);
        BOOST_TEST(shifts(1) > 0);
        BOOST_TEST(std::abs(shifts(2) - 2 * shifts(1)) < 1e-12);

        Eigen::VectorXd epsilons = F.diagonal();
        hold.next(S, {{P_alpha, 2}, {P_beta, 1}}, S, epsilons);
        BOOST_TEST((epsilons - F_0.diagonal()).norm() < 1e-12);
    }

    // Two nearly equal levels, like the pi orbitals of a radical: any
    // combination of the two rises when it is filled, so the energy hardly
    // depends on how they are mixed. The SCF, with DIIS, has to find the
    // lowest one. With only the shift of the last density it goes away from it.
    void test_diis()
    {
        const double rise = 0.025; // less than the first shift
        const Eigen::MatrixXd S = Eigen::MatrixXd::Identity(2, 2);
        const Eigen::MatrixXd h = Eigen::Vector2d(0, 1e-3).asDiagonal();

        const Eigen::Vector2d mixed(std::cos(0.1), std::sin(0.1));
        Eigen::MatrixXd P = mixed * mixed.transpose();
        Eigen::MatrixXd g = rise * P;
        Eigen::MatrixXd F = h + g;
        scf::OccupationHold hold(true);
        hold.hold();
        scf::DIIS diis(1);

        double change = 1;
        for (int i = 0; i < 20 && change > 1e-10; ++i) {
            F += hold.shift(S, {{P, 1}});
            Eigen::VectorXd epsilons;
            Eigen::MatrixXd C;
            la::eig_sym(epsilons, C, F);
            if (hold.next(S, {{P, 1}}, C, epsilons))
                diis.reset();

            const Eigen::MatrixXd P_0 = P;
            P = C.col(0) * C.col(0).transpose();
            change = (P - P_0).cwiseAbs().maxCoeff();

            g = rise * P;
            const Eigen::MatrixXd shift = hold.shift(S, {{P, 1}});
            const Eigen::MatrixXd FPS = (h + g) * P * S;
            const Eigen::MatrixXd FPS_shift = (h + g + shift) * P * S;
            // the shift does not change the error of DIIS
            BOOST_TEST(((FPS - FPS.transpose()) -
                        (FPS_shift - FPS_shift.transpose()))
                           .norm() < 1e-12);
            F = diis.apply(S, h, g + shift, P, g + shift, P, 0).first - shift;
        }

        BOOST_TEST(change <= 1e-10);
        BOOST_TEST(std::abs(P(0, 0) - 1) < 1e-9);
    }
}

test_suite* test_occupation_hold_suite()
{
    test_suite* suite = BOOST_TEST_SUITE("occupation_hold_suite");
    suite->add(BOOST_TEST_CASE(&test_swaps));
    suite->add(BOOST_TEST_CASE(&test_no_swaps));
    suite->add(BOOST_TEST_CASE(&test_nested_spaces));
    suite->add(BOOST_TEST_CASE(&test_diis));
    return suite;
}
