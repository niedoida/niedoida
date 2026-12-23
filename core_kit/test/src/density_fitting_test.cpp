/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks density fitting in the SCF: the Coulomb matrix of
// core::DenFitJMatrixGenerator against the contraction of all the two- and
// three-centre integrals, core::fitted_coulomb_gradient against finite
// differences of its energy at fixed density matrix and fitting
// coefficients, and the gradient of the two-electron energy with the fitted
// Coulomb energy against finite differences at fixed density matrices.

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <functional>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/core_kit.hpp"
#include "core_kit/fitted_coulomb_gradient.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"

#include "test_systems.hpp"

using namespace boost::unit_test;
using namespace niedoida;
using core::TwoElectronOperator;

namespace {
    const double threshold = 1e-14;
    const std::size_t cache_size = 1 << 26;

    std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory()
    {
        return std::make_shared<gto::OS1TwoElectronIntegralEngineFactory>(
            threshold);
    }

    std::shared_ptr<const core::QuasiTwoElectronIntegralEngineFactory>
    quasi_ie_factory()
    {
        return std::make_shared<gto::OS1QuasiTwoElectronIntegralEngineFactory>(
            threshold);
    }

    void add_shell(core::AtomicBasisSet& abs,
                   const std::vector<unsigned>& l,
                   const Eigen::VectorXd& exps,
                   const Eigen::MatrixXd& coeffs)
    {
        abs.add_valence_shell().fill(l, exps, coeffs);
    }

    // three atoms, none on a symmetry element, with contracted s, p and d
    // shells and an sp shell, and with s to g shells, some with a common
    // exponent, in the auxiliary basis set
    std::shared_ptr<core::System> create_system()
    {
        std::vector<std::string> symbols{"N", "C", "H"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.1, -0.2, 0.3}},
                                            Eigen::VectorXd{{2.2, 0.4, -0.5}},
                                            Eigen::VectorXd{{-0.9, 1.3, 0.8}}};
        std::vector<std::string> labels{"N1", "C1", "H1"};
        std::stringstream basis;

        basis << "BASIS=\"test\" \n"
              << "N     0 \n"
              << "S   2   1.00 \n"
              << "     12.0000000              0.4000000 \n"
              << "      2.5000000              0.7000000 \n"
              << "SP   2   1.00 \n"
              << "      1.8000000              0.4000000              0.3000000 \n"
              << "      0.5000000              0.7000000              0.8000000 \n"
              << "****\n"
              << "C     0 \n"
              << "S   1   1.00 \n"
              << "      0.3000000              1.0000000 \n"
              << "D   2   1.00 \n"
              << "      1.2000000              0.5000000 \n"
              << "      0.4000000              0.6000000 \n"
              << "****\n"
              << "H     0 \n"
              << "S   1   1.00 \n"
              << "      0.6000000              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "****\n";

        std::shared_ptr<core::System> system =
            create_simple_system(symbols, coords, labels, basis);
        system->basis_set.schwartz_estimator.reset(
            new core::SchwartzEstimator(*system, *ie_factory()->make(system)));

        const Eigen::MatrixXd one = Eigen::MatrixXd::Ones(1, 1);
        system->aux_basis_set.reset(new core::BasisSet);

        core::AtomicBasisSet& n =
            system->aux_basis_set->add_atomic_basis_set(*system->atoms[0]);
        add_shell(n,
                  {0},
                  Eigen::VectorXd{{20.0, 3.0}},
                  Eigen::MatrixXd{{0.5, 0.6}});
        add_shell(n,
                  {0, 1, 2},
                  Eigen::VectorXd{{0.9}},
                  Eigen::MatrixXd{{1.0}, {1.0}, {1.0}});
        add_shell(n, {3}, Eigen::VectorXd{{1.1}}, one);

        core::AtomicBasisSet& c =
            system->aux_basis_set->add_atomic_basis_set(*system->atoms[1]);
        add_shell(c, {0}, Eigen::VectorXd{{0.5}}, one);
        add_shell(c,
                  {2},
                  Eigen::VectorXd{{2.0, 0.6}},
                  Eigen::MatrixXd{{0.3, 0.8}});
        add_shell(c, {4}, Eigen::VectorXd{{1.3}}, one);

        core::AtomicBasisSet& h =
            system->aux_basis_set->add_atomic_basis_set(*system->atoms[2]);
        add_shell(h, {0}, Eigen::VectorXd{{0.8}}, one);
        add_shell(h, {1}, Eigen::VectorXd{{1.0}}, one);

        return system;
    }

    // all the integrals (A|ij) and (A|B)
    struct Integrals {
        explicit Integrals(std::shared_ptr<const core::System> system)
        {
            const core::BasisSetInfo bs(system->basis_set);
            const core::BasisSetInfo aux(*system->aux_basis_set);
            const auto engine = quasi_ie_factory()->make(system);
            std::vector<double> buf;

            three_centre.assign(
                aux.m_no_contractions,
                Eigen::MatrixXd::Zero(bs.m_no_contractions,
                                      bs.m_no_contractions));
            for (unsigned a = 0; a < aux.m_no_shells; ++a)
                for (unsigned c = 0; c < bs.m_no_shells; ++c)
                    for (unsigned d = 0; d < bs.m_no_shells; ++d) {
                        const std::size_t na = aux.m_shell_sizes[a];
                        const std::size_t nc = bs.m_shell_sizes[c];
                        const std::size_t nd = bs.m_shell_sizes[d];
                        buf.assign(na * nc * nd, 0);
                        std::vector<core::ACDRequest> r{
                            {{a, c, d}, false, buf.data()}};
                        engine->calc_ACD(r);
                        const double* v = buf.data();
                        for (std::size_t i = 0; i < na; ++i)
                            for (std::size_t j = 0; j < nc; ++j)
                                for (std::size_t k = 0; k < nd; ++k)
                                    three_centre
                                        [aux.m_first_contraction_in_shell[a] +
                                         i](bs.m_first_contraction_in_shell[c] +
                                                j,
                                            bs.m_first_contraction_in_shell[d] +
                                                k) = *v++;
                    }

            two_centre = Eigen::MatrixXd::Zero(aux.m_no_contractions,
                                               aux.m_no_contractions);
            for (unsigned a = 0; a < aux.m_no_shells; ++a)
                for (unsigned c = 0; c < aux.m_no_shells; ++c) {
                    const std::size_t na = aux.m_shell_sizes[a];
                    const std::size_t nc = aux.m_shell_sizes[c];
                    buf.assign(na * nc, 0);
                    std::vector<core::PairRequest> r{
                        {{a, c}, false, buf.data()}};
                    engine->calc_AC(r);
                    const double* v = buf.data();
                    for (std::size_t i = 0; i < na; ++i)
                        for (std::size_t j = 0; j < nc; ++j)
                            two_centre(aux.m_first_contraction_in_shell[a] + i,
                                       aux.m_first_contraction_in_shell[c] +
                                           j) = *v++;
                }
        }

        // sum_ij (A|ij) P_ij
        Eigen::VectorXd c(const Eigen::MatrixXd& P) const
        {
            Eigen::VectorXd c(three_centre.size());
            for (std::size_t a = 0; a < three_centre.size(); ++a)
                c[a] = three_centre[a].cwiseProduct(P).sum();
            return c;
        }

        // the fitting coefficients
        Eigen::VectorXd d(const Eigen::MatrixXd& P) const
        {
            return two_centre.ldlt().solve(c(P));
        }

        Eigen::MatrixXd J(const Eigen::MatrixXd& P) const
        {
            const Eigen::VectorXd x = d(P);
            Eigen::MatrixXd J = Eigen::MatrixXd::Zero(P.rows(), P.cols());
            for (std::size_t a = 0; a < three_centre.size(); ++a)
                J += x[a] * three_centre[a];
            return J;
        }

        std::vector<Eigen::MatrixXd> three_centre;
        Eigen::MatrixXd two_centre;
    };

    Eigen::MatrixXd random_symmetric_matrix(std::size_t n, unsigned seed)
    {
        std::mt19937 generator(seed);
        std::uniform_real_distribution<double> d(-0.5, 0.5);
        Eigen::MatrixXd m(n, n);
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j <= i; ++j)
                m(i, j) = m(j, i) = d(generator);
        return m;
    }

    void check_close(const Eigen::MatrixXd& a,
                     const Eigen::MatrixXd& b,
                     double tolerance,
                     const std::string& what)
    {
        BOOST_REQUIRE_EQUAL(a.rows(), b.rows());
        BOOST_REQUIRE_EQUAL(a.cols(), b.cols());
        BOOST_CHECK_GT(b.cwiseAbs().maxCoeff(), 1e-3);
        const double d = (a - b).cwiseAbs().maxCoeff();
        BOOST_TEST_MESSAGE(what << ": " << d);
        BOOST_CHECK_MESSAGE(d < tolerance, what << ": " << d);
    }

    std::unique_ptr<core::DenFitJMatrixGenerator>
    make_generator(std::shared_ptr<const core::System> system)
    {
        return std::make_unique<core::DenFitJMatrixGenerator>(
            system, quasi_ie_factory(), threshold, cache_size);
    }

    void test_coulomb_matrix()
    {
        const auto system = create_system();
        const std::size_t n = system->basis_set.real_size();
        const Integrals integrals(system);
        const auto generator = make_generator(system);

        // from the second density matrix on, the integrals are from the
        // cache; the last one is closed-shell
        for (unsigned cycle = 0; cycle < 3; ++cycle) {
            const Eigen::MatrixXd Pa = random_symmetric_matrix(n, 2 * cycle);
            const Eigen::MatrixXd Pb =
                cycle == 2 ? Pa : random_symmetric_matrix(n, 2 * cycle + 1);
            generator->set_density_matrix(Pa, Pb, false);

            check_close(generator->coulomb_matrix(),
                        integrals.J(Pa + Pb),
                        1e-10,
                        "J");
            check_close(generator->d_alpha(), integrals.d(Pa), 1e-9, "d alpha");
            check_close(generator->d_beta(), integrals.d(Pb), 1e-9, "d beta");
        }
    }

    // the derivatives of energy(system) with respect to the coordinates of
    // the atoms by central differences
    Eigen::MatrixXd finite_differences(
        std::shared_ptr<core::System> system,
        const std::vector<unsigned>& atoms,
        const std::function<double(std::shared_ptr<const core::System>)>&
            energy)
    {
        const double h = 1e-3;
        Eigen::MatrixXd g(atoms.size(), 3);
        for (std::size_t a = 0; a < atoms.size(); ++a)
            for (unsigned x = 0; x < 3; ++x) {
                const auto at = [&](double d) {
                    perturb_system(system, atoms[a], x, d);
                    const double e = energy(system);
                    perturb_system(system, atoms[a], x, -d);
                    return e;
                };
                g(a, x) = (8 * (at(h) - at(-h)) - (at(2 * h) - at(-2 * h))) /
                    (12 * h);
            }
        return g;
    }

    void test_fitted_coulomb_gradient()
    {
        const auto system = create_system();
        const Eigen::MatrixXd P =
            random_symmetric_matrix(system->basis_set.real_size(), 1);
        // not the fitting coefficients: the integrals of each kind of shell
        // count
        const Eigen::VectorXd d =
            random_symmetric_matrix(system->aux_basis_set->real_size(), 2)
                .col(0);

        const auto energy = [&](std::shared_ptr<const core::System> s) {
            const Integrals integrals(s);
            return d.dot(integrals.c(P)) -
                0.5 * d.dot(integrals.two_centre * d);
        };

        for (const std::vector<unsigned>& atoms :
             {std::vector<unsigned>{0, 1, 2}, std::vector<unsigned>{2, 0}})
            check_close(
                core::fitted_coulomb_gradient(system, P, d, 1e3, atoms),
                finite_differences(system, atoms, energy),
                1e-8,
                "fitted Coulomb gradient");
    }

    void test_two_electron_energy_gradient()
    {
        const auto system = create_system();
        const std::size_t n = system->basis_set.real_size();
        const Eigen::MatrixXd Pa = random_symmetric_matrix(n, 3);
        const Eigen::MatrixXd Pb = random_symmetric_matrix(n, 4);
        const std::vector<unsigned> atoms{0, 1, 2};

        const auto coulomb_energy =
            [&](std::shared_ptr<const core::System> s) {
                const Integrals integrals(s);
                return 0.5 * integrals.c(Pa + Pb).dot(integrals.d(Pa + Pb));
            };
        const Eigen::MatrixXd coulomb =
            finite_differences(system, atoms, coulomb_energy);

        const auto j = make_generator(system);
        check_close(j->two_electron_energy_gradient(system, Pa, Pb, 0, atoms),
                    coulomb,
                    1e-7,
                    "pure functional");

        // the exact exchange, tested in range_separated_test.cpp
        core::AggregateJKMatrixGenerator jk(
            make_generator(system),
            std::make_unique<core::StandardKMatrixGenerator>(
                system,
                ie_factory(),
                threshold,
                cache_size,
                std::make_unique<core::NoSymmetryPetiteList>()));
        for (const TwoElectronOperator& op :
             {TwoElectronOperator(1), TwoElectronOperator(0.19, 0.46, 0.33)})
            check_close(
                jk.two_electron_energy_gradient(system, Pa, Pb, op, atoms),
                coulomb +
                    core::two_electron_energy_gradient(
                        system, Pa, Pb, op, atoms) -
                    core::two_electron_energy_gradient(
                        system, Pa, Pb, 0, atoms),
                1e-7,
                "with exact exchange");
    }
}

test_suite* test_density_fitting_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("density_fitting");
    ts->add(BOOST_TEST_CASE(&test_coulomb_matrix));
    ts->add(BOOST_TEST_CASE(&test_fitted_coulomb_gradient));
    ts->add(BOOST_TEST_CASE(&test_two_electron_energy_gradient));
    return ts;
}
