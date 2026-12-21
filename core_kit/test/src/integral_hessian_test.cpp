/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the second derivatives of the integrals (OS1TwoElectronD2IntegralEngine
// and OneElectronD2IntegralEngine) against central finite differences of the
// first derivatives, which integral_gradient_test.cpp checks in turn, for every
// pair of atoms of a small system with s, p, SP and d shells.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <sstream>
#include <string>
#include <vector>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/hessian_engine.hpp"
#include "core_kit/os1_integral_gradient_engine.hpp"

#include "test_systems.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    std::shared_ptr<core::System> create_system()
    {
        std::vector<std::string> symbols{"N", "C", "H"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.1, -0.2, 0.3}},
                                            Eigen::VectorXd{{1.7, 0.4, -0.5}},
                                            Eigen::VectorXd{{-0.6, 1.5, 0.9}}};
        std::vector<std::string> labels{"N1", "C1", "H1"};
        std::stringstream basis;

        basis << "BASIS=\"test\" \n"
              << "N     0 \n"
              << "SP   2   1.00 \n"
              << "      2.5000000              0.7000000              "
                 "0.4000000 \n"
              << "      0.8000000              0.5000000              "
                 "0.8000000 \n"
              << "D   1   1.00 \n"
              << "      0.9000000              1.0000000 \n"
              << "****\n"
              << "C     0 \n"
              << "S   2   1.00 \n"
              << "      6.0000000              0.4000000 \n"
              << "      1.5000000              0.7000000 \n"
              << "D   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "****\n"
              << "H     0 \n"
              << "P   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    // calls f(I, J, K, L, number of integrals) for all shell quartets
    template <class F>
    void for_each_quartet(const std::vector<std::size_t>& sizes, F&& f)
    {
        for (std::size_t I = 0; I < sizes.size(); ++I)
            for (std::size_t J = 0; J < sizes.size(); ++J)
                for (std::size_t K = 0; K < sizes.size(); ++K)
                    for (std::size_t L = 0; L < sizes.size(); ++L)
                        f(I, J, K, L, sizes[I] * sizes[J] * sizes[K] * sizes[L]);
    }

    void test_two_electron_hessian()
    {
        std::shared_ptr<core::System> system = create_system();
        const std::size_t no_atoms = system->atoms.size();
        const core::BasisSetInfo bs_info(system->basis_set);
        const std::vector<std::size_t> sizes(bs_info.m_shell_sizes.begin(),
                                             bs_info.m_shell_sizes.end());
        const double h = 1e-4;

        std::size_t total = 0;
        for_each_quartet(sizes, [&](auto, auto, auto, auto, std::size_t size) {
            total += size;
        });

        // [3 * atom + axis][integral]
        using Gradient = std::vector<std::vector<double>>;
        auto gradient = [&] {
            core::OS1TwoElectronIntegralGradientEngine engine(system);
            Gradient g(3 * no_atoms, std::vector<double>(total));
            for (std::size_t atom = 0; atom < no_atoms; ++atom) {
                std::size_t offset = 0;
                for_each_quartet(sizes,
                                 [&](std::size_t I,
                                     std::size_t J,
                                     std::size_t K,
                                     std::size_t L,
                                     std::size_t size) {
                                     engine.calc(atom,
                                                 I,
                                                 J,
                                                 K,
                                                 L,
                                                 &g[3 * atom + 0][offset],
                                                 &g[3 * atom + 1][offset],
                                                 &g[3 * atom + 2][offset]);
                                     offset += size;
                                 });
            }
            return g;
        };

        const core::OS1TwoElectronD2IntegralEngine engine(system);

        for (std::size_t atom1 = 0; atom1 < no_atoms; ++atom1)
            for (unsigned k = 0; k < 3; ++k) {
                perturb_system(system, atom1, k, h);
                const Gradient plus = gradient();
                perturb_system(system, atom1, k, -2 * h);
                const Gradient minus = gradient();
                perturb_system(system, atom1, k, h);

                for (std::size_t atom2 = 0; atom2 < no_atoms; ++atom2) {
                    double max_error = 0;
                    std::size_t offset = 0;
                    std::vector<double> d[9];
                    for_each_quartet(
                        sizes,
                        [&](std::size_t I,
                            std::size_t J,
                            std::size_t K,
                            std::size_t L,
                            std::size_t size) {
                            for (auto& component : d)
                                component.assign(size, 0);
                            engine.calc(atom1,
                                        atom2,
                                        I,
                                        J,
                                        K,
                                        L,
                                        d[0].data(),
                                        d[1].data(),
                                        d[2].data(),
                                        d[3].data(),
                                        d[4].data(),
                                        d[5].data(),
                                        d[6].data(),
                                        d[7].data(),
                                        d[8].data());
                            for (unsigned l = 0; l < 3; ++l)
                                for (std::size_t i = 0; i < size; ++i) {
                                    const std::size_t c = 3 * atom2 + l;
                                    const double fd = (plus[c][offset + i] -
                                                       minus[c][offset + i]) /
                                                      (2 * h);
                                    max_error = std::max(
                                        max_error,
                                        std::abs(d[3 * k + l][i] - fd));
                                }
                            offset += size;
                        });
                    BOOST_TEST_MESSAGE("two-electron, atoms "
                                       << atom1 << " " << atom2 << " axis " << k
                                       << ": max error " << max_error);
                    BOOST_CHECK_SMALL(max_error, 1e-6);
                }
            }
    }

    void test_one_electron_hessian()
    {
        std::shared_ptr<core::System> system = create_system();
        const std::size_t no_atoms = system->atoms.size();
        const double h = 1e-4;

        // [integral][3 * atom + axis]
        using Gradient = std::array<std::vector<Eigen::MatrixXd>, 3>;
        auto gradient = [&] {
            const core::OS1OneElectronIntegralGradientEngine engine(system);
            Gradient g;
            for (auto& x : g)
                x.resize(3 * no_atoms);
            for (std::size_t a = 0; a < 3 * no_atoms; a += 3) {
                engine.overlap_gradient(a / 3, g[0][a], g[0][a + 1], g[0][a + 2]);
                engine.kinetic_gradient(a / 3, g[1][a], g[1][a + 1], g[1][a + 2]);
                engine.ne_gradient(a / 3, g[2][a], g[2][a + 1], g[2][a + 2]);
            }
            return g;
        };
        const char* names[] = {"overlap", "kinetic", "nuclear attraction"};

        const core::OneElectronD2IntegralEngine engine(system);

        for (std::size_t atom1 = 0; atom1 < no_atoms; ++atom1)
            for (std::size_t atom2 = 0; atom2 < no_atoms; ++atom2) {
                std::array<std::array<Eigen::MatrixXd, 9>, 3> d;
                for (unsigned t = 0; t < 2; ++t) {
                    auto& x = d[t];
                    if (t == 0)
                        engine.d2_overlap(
                            atom1, atom2, x[0], x[1], x[2], x[4], x[5], x[8]);
                    else
                        engine.d2_kinetic(
                            atom1, atom2, x[0], x[1], x[2], x[4], x[5], x[8]);
                    x[3] = x[1];
                    x[6] = x[2];
                    x[7] = x[5];
                    // only the integrals with the first function on atom1 are
                    // calculated
                    for (Eigen::MatrixXd& m : x)
                        m = (m + m.transpose()).eval();
                }
                engine.d2_ne(atom1, atom2, d[2][0], d[2][1], d[2][2], d[2][3],
                             d[2][4], d[2][5], d[2][6], d[2][7], d[2][8]);

                for (unsigned k = 0; k < 3; ++k) {
                    perturb_system(system, atom1, k, h);
                    const Gradient plus = gradient();
                    perturb_system(system, atom1, k, -2 * h);
                    const Gradient minus = gradient();
                    perturb_system(system, atom1, k, h);

                    for (unsigned t = 0; t < 3; ++t)
                        for (unsigned l = 0; l < 3; ++l) {
                            const Eigen::MatrixXd fd =
                                (plus[t][3 * atom2 + l] -
                                 minus[t][3 * atom2 + l]) /
                                (2 * h);
                            const double error = (d[t][3 * k + l] - fd)
                                                     .cwiseAbs()
                                                     .maxCoeff();
                            BOOST_TEST_MESSAGE(
                                names[t] << ", atoms " << atom1 << " " << atom2
                                         << " axes " << k << l
                                         << ": max error " << error);
                            BOOST_CHECK_SMALL(error, 1e-6);
                        }
                }
            }
    }
}

test_suite* test_integral_hessian_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("integral_hessian");
    ts->add(BOOST_TEST_CASE(&test_one_electron_hessian));
    ts->add(BOOST_TEST_CASE(&test_two_electron_hessian));
    return ts;
}
