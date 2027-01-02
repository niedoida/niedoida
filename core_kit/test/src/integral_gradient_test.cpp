/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the integral derivatives used by the analytic SCF gradient against
// central finite differences of the integrals themselves: those of
// OS1TwoElectronIntegralGradientEngine (every ordered shell quartet) against
// OS1TwoElectronIntegralEngine, and the overlap, kinetic-energy and
// nuclear-attraction derivatives of OS1OneElectronIntegralGradientEngine
// against OS1OneElectronIntegralEngine, for every atom of a small system with
// s, p and d shells, and of two with f and g shells too.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/integral_engine.hpp"
#include "core_kit/os1_integral_gradient_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"

#include "test_systems.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    // d shells on N and C, p shells on all three atoms and an SP shell on
    // N, with no atom on a symmetry element, so that every combination of
    // s, p and d functions on two or more centres occurs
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
              << "S   2   1.00 \n"
              << "     12.0000000              0.4000000 \n"
              << "      2.5000000              0.7000000 \n"
              << "SP   1   1.00 \n"
              << "      0.8000000              1.0000000              "
                 "1.0000000 \n"
              << "D   1   1.00 \n"
              << "      0.9000000              1.0000000 \n"
              << "****\n"
              << "C     0 \n"
              << "S   1   1.00 \n"
              << "      1.5000000              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      0.6000000              1.0000000 \n"
              << "D   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "****\n"
              << "H     0 \n"
              << "S   1   1.00 \n"
              << "      0.6000000              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    // f shells on N and C, which no other test of derivative integrals has
    std::shared_ptr<core::System> create_system_with_f()
    {
        std::vector<std::string> symbols{"N", "C", "H"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.1, -0.2, 0.3}},
                                            Eigen::VectorXd{{1.7, 0.4, -0.5}},
                                            Eigen::VectorXd{{-0.6, 1.5, 0.9}}};
        std::vector<std::string> labels{"N1", "C1", "H1"};
        std::stringstream basis;

        basis << "BASIS=\"test\" \n"
              << "N     0 \n"
              << "S   1   1.00 \n"
              << "      2.5000000              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      0.8000000              1.0000000 \n"
              << "D   1   1.00 \n"
              << "      0.9000000              1.0000000 \n"
              << "F   2   1.00 \n"
              << "      1.1000000              0.6000000 \n"
              << "      0.5000000              0.5000000 \n"
              << "****\n"
              << "C     0 \n"
              << "S   1   1.00 \n"
              << "      1.5000000              1.0000000 \n"
              << "D   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "F   1   1.00 \n"
              << "      0.8000000              1.0000000 \n"
              << "****\n"
              << "H     0 \n"
              << "S   1   1.00 \n"
              << "      0.6000000              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    // contracted shells that mix steep and diffuse primitives, as core and
    // valence shells do: the old kernels for (dd|dd) lost up to 3e-4 of the
    // largest derivative of a quartet with such exponents
    std::shared_ptr<core::System> create_system_skewed()
    {
        std::vector<std::string> symbols{"N", "C", "H"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.1, -0.2, 0.3}},
                                            Eigen::VectorXd{{1.7, 0.4, -0.5}},
                                            Eigen::VectorXd{{-0.6, 1.5, 0.9}}};
        std::vector<std::string> labels{"N1", "C1", "H1"};
        std::stringstream basis;

        basis << "BASIS=\"test\" \n"
              << "N     0 \n"
              << "P   2   1.00 \n"
              << "     25.0000000              0.5000000 \n"
              << "      0.0800000              0.6000000 \n"
              << "D   2   1.00 \n"
              << "     30.0000000              0.4000000 \n"
              << "      0.0500000              0.7000000 \n"
              << "****\n"
              << "C     0 \n"
              << "S   2   1.00 \n"
              << "     40.0000000              0.3000000 \n"
              << "      0.0600000              0.8000000 \n"
              << "D   1   1.00 \n"
              << "      1.1000000              1.0000000 \n"
              << "****\n"
              << "H     0 \n"
              << "P   1   1.00 \n"
              << "      0.4500000              1.0000000 \n"
              << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    // s, p, d, f and g shells, one of each, those of d, f and g functions on
    // different atoms, and a contracted one of f functions
    std::shared_ptr<core::System> create_system_with_g()
    {
        std::vector<std::string> symbols{"N", "C", "H"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.1, -0.2, 0.3}},
                                            Eigen::VectorXd{{1.7, 0.4, -0.5}},
                                            Eigen::VectorXd{{-0.6, 1.5, 0.9}}};
        std::vector<std::string> labels{"N1", "C1", "H1"};
        std::stringstream basis;

        basis << "BASIS=\"test\" \n"
              << "N     0 \n"
              << "S   1   1.00 \n"
              << "      1.3000000              1.0000000 \n"
              << "F   2   1.00 \n"
              << "      1.9000000              0.4000000 \n"
              << "      0.6000000              0.7000000 \n"
              << "****\n"
              << "C     0 \n"
              << "P   1   1.00 \n"
              << "      0.6000000              1.0000000 \n"
              << "G   1   1.00 \n"
              << "      1.2000000              1.0000000 \n"
              << "****\n"
              << "H     0 \n"
              << "D   1   1.00 \n"
              << "      0.8000000              1.0000000 \n"
              << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    // all two-electron integrals, quartet by quartet, in the order of
    // the loops in calc_all
    std::vector<double> calc_all(std::shared_ptr<const core::System> system,
                                 const core::TwoElectronOperator& op)
    {
        const core::BasisSetInfo bs_info(system->basis_set);
        const std::size_t no_shells = bs_info.m_shell_sizes.size();

        std::unique_ptr<core::TwoElectronIntegralEngine> engine =
            gto::OS1TwoElectronIntegralEngineFactory(0).make(system, op);

        std::vector<double> all;
        std::vector<double> buf;
        for (std::size_t I = 0; I < no_shells; ++I)
            for (std::size_t J = 0; J < no_shells; ++J)
                for (std::size_t K = 0; K < no_shells; ++K)
                    for (std::size_t L = 0; L < no_shells; ++L) {
                        buf.assign(bs_info.m_shell_sizes[I] *
                                       bs_info.m_shell_sizes[J] *
                                       bs_info.m_shell_sizes[K] *
                                       bs_info.m_shell_sizes[L],
                                   0);
                        std::vector<core::Request> r{{{unsigned(I),
                                                       unsigned(J),
                                                       unsigned(K),
                                                       unsigned(L)},
                                                      false,
                                                      buf.data()}};
                        engine->calc(r);
                        all.insert(all.end(), buf.begin(), buf.end());
                    }
        return all;
    }

    // the derivatives of the two-electron integrals of every ordered shell
    // quartet against central finite differences: within 1e-5 relative, and
    // 1e-6 absolute, or, with relative_to_quartet, 1e-6 of the largest
    // derivative of the quartet (and 1e-10 for the rounding of the
    // differences); with op, those of the integrals of this operator
    void check_two_electron_gradient(std::shared_ptr<core::System> system,
                                     bool relative_to_quartet,
                                     const core::TwoElectronOperator& op = {})
    {

        const core::BasisSetInfo bs_info(system->basis_set);
        const std::size_t no_shells = bs_info.m_shell_sizes.size();
        const std::size_t no_atoms = system->atoms.size();
        const double h = 1e-4;

        core::OS1TwoElectronIntegralGradientEngine engine(system, op);

        std::size_t no_checked = 0;
        std::size_t no_failed = 0;
        // failures by the angular momenta of the quartet and the positions
        // in it that sit on the differentiated atom
        std::map<std::string, std::size_t> failed_classes;
        const char* l_name[] = {"s", "sp", "p", "d", "f", "g"};
        auto shell_kind = [&](std::size_t S) {
            std::size_t first = 0;
            for (std::size_t a = 0; a < no_atoms; ++a) {
                const auto& shells =
                    system->basis_set.atomic_basis_sets()[a]->valence_shells();
                if (S < first + shells.size()) {
                    const auto& l = shells[S - first]->l();
                    return std::make_pair(
                        a,
                        std::string(l.size() > 1
                                        ? l_name[1]
                                        : l_name[l[0] == 0 ? 0 : l[0] + 1]));
                }
                first += shells.size();
            }
            return std::make_pair(no_atoms, std::string("?"));
        };

        for (std::size_t atom = 0; atom < no_atoms; ++atom) {
            std::vector<double> fd[3];
            for (unsigned k = 0; k < 3; ++k) {
                perturb_system(system, atom, k, h);
                const std::vector<double> plus = calc_all(system, op);
                perturb_system(system, atom, k, -2 * h);
                const std::vector<double> minus = calc_all(system, op);
                perturb_system(system, atom, k, h);

                fd[k].resize(plus.size());
                for (std::size_t i = 0; i < plus.size(); ++i)
                    fd[k][i] = (plus[i] - minus[i]) / (2 * h);
            }

            std::size_t offset = 0;
            std::vector<double> g[3];
            for (std::size_t I = 0; I < no_shells; ++I)
                for (std::size_t J = 0; J < no_shells; ++J)
                    for (std::size_t K = 0; K < no_shells; ++K)
                        for (std::size_t L = 0; L < no_shells; ++L) {
                            const std::size_t size = bs_info.m_shell_sizes[I] *
                                                     bs_info.m_shell_sizes[J] *
                                                     bs_info.m_shell_sizes[K] *
                                                     bs_info.m_shell_sizes[L];
                            for (unsigned k = 0; k < 3; ++k)
                                g[k].assign(size, 0);
                            engine.calc(atom,
                                        I,
                                        J,
                                        K,
                                        L,
                                        g[0].data(),
                                        g[1].data(),
                                        g[2].data());

                            double scale = 1;
                            if (relative_to_quartet) {
                                scale = 0;
                                for (std::size_t i = 0; i < size; ++i)
                                    for (unsigned k = 0; k < 3; ++k)
                                        scale = std::max(scale, std::abs(fd[k][offset + i]));
                            }

                            for (std::size_t i = 0; i < size; ++i)
                                for (unsigned k = 0; k < 3; ++k) {
                                    const double ref = fd[k][offset + i];
                                    const double err = std::abs(g[k][i] - ref);
                                    ++no_checked;
                                    if (err > 1e-10 + 1e-6 * scale + 1e-5 * std::abs(ref)) {
                                        ++no_failed;
                                        std::string key;
                                        for (std::size_t S : {I, J, K, L}) {
                                            const auto [a, l] = shell_kind(S);
                                            key += l + (a == atom ? "*" : "") +
                                                   "@" + std::to_string(a) +
                                                   " ";
                                        }
                                        ++failed_classes[key];
                                    }
                                }
                            offset += size;
                        }
        }

        for (const auto& [key, count] : failed_classes)
            BOOST_TEST_MESSAGE("failed class " << key << ": " << count);
        BOOST_TEST_MESSAGE(no_failed << " of " << no_checked
                                     << " derivative integrals wrong");
        BOOST_CHECK_EQUAL(no_failed, 0u);
    }

    // the overlap, kinetic-energy and nuclear-attraction derivative
    // matrices of every atom against central finite differences
    void check_one_electron_gradient(std::shared_ptr<core::System> system)
    {
        const std::size_t no_atoms = system->atoms.size();
        const double h = 1e-4;

        auto matrices = [](std::shared_ptr<const core::System> s) {
            std::unique_ptr<core::OneElectronIntegralEngine> e =
                gto::OS1OneElectronIntegralEngineFactory(0).make(s);
            // the gradient engine differentiates the attraction of the
            // electrons to the nuclei with the opposite sign
            return std::array<Eigen::MatrixXd, 3>{
                e->overlap_matrix(),
                e->kinetic_matrix(),
                -e->external_potential_matrix_from_nucl()};
        };
        const char* names[] = {"overlap", "kinetic", "nuclear attraction"};

        const core::OS1OneElectronIntegralGradientEngine engine(system);

        for (std::size_t atom = 0; atom < no_atoms; ++atom) {
            std::array<Eigen::MatrixXd, 3> g[3];
            engine.overlap_gradient(atom, g[0][0], g[0][1], g[0][2]);
            engine.kinetic_gradient(atom, g[1][0], g[1][1], g[1][2]);
            engine.ne_gradient(atom, g[2][0], g[2][1], g[2][2]);

            for (unsigned k = 0; k < 3; ++k) {
                perturb_system(system, atom, k, h);
                const auto plus = matrices(system);
                perturb_system(system, atom, k, -2 * h);
                const auto minus = matrices(system);
                perturb_system(system, atom, k, h);

                for (unsigned t = 0; t < 3; ++t) {
                    const Eigen::MatrixXd fd = (plus[t] - minus[t]) / (2 * h);
                    const double err = (g[t][k] - fd).cwiseAbs().maxCoeff();
                    BOOST_TEST_MESSAGE(names[t] << " derivative, atom " << atom
                                                << " axis " << k
                                                << ": max error " << err);
                    BOOST_CHECK_SMALL(err, 1e-6);
                }
            }
        }
    }

    void test_one_electron_gradient()
    {
        check_one_electron_gradient(create_system());
    }

    void test_one_electron_gradient_f()
    {
        check_one_electron_gradient(create_system_with_f());
    }

    void test_one_electron_gradient_g()
    {
        check_one_electron_gradient(create_system_with_g());
    }

    void test_two_electron_gradient()
    {
        check_two_electron_gradient(create_system(), false);
    }

    void test_two_electron_gradient_skewed()
    {
        check_two_electron_gradient(create_system_skewed(), true);
    }

    void test_two_electron_gradient_g()
    {
        check_two_electron_gradient(create_system_with_g(), true);
        check_two_electron_gradient(
            create_system_with_g(), true, {0.19, 0.46, 0.33});
    }

    // the operators of range-separated hybrid functionals: erf(omega r) / r
    // and its mixture with 1 / r
    void test_two_electron_gradient_attenuated()
    {
        check_two_electron_gradient(
            create_system(),
            false,
            core::TwoElectronOperator::long_range(0.4));
        check_two_electron_gradient(
            create_system_skewed(), true, {0.19, 0.46, 0.33});
    }
}

test_suite* test_integral_gradient_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("integral_gradient");
    ts->add(BOOST_TEST_CASE(&test_one_electron_gradient));
    ts->add(BOOST_TEST_CASE(&test_one_electron_gradient_f));
    ts->add(BOOST_TEST_CASE(&test_one_electron_gradient_g));
    ts->add(BOOST_TEST_CASE(&test_two_electron_gradient));
    ts->add(BOOST_TEST_CASE(&test_two_electron_gradient_g));
    ts->add(BOOST_TEST_CASE(&test_two_electron_gradient_skewed));
    ts->add(BOOST_TEST_CASE(&test_two_electron_gradient_attenuated));
    return ts;
}
