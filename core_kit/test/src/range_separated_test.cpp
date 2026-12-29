/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the exact exchange of range-separated hybrid functionals: the
// exchange matrices of core::StandardKMatrixGenerator and
// core::PseudoFockMultiMatrixGenerator with a range-separated
// core::TwoElectronOperator against the contraction of all the integrals,
// also when the integrals of 1 / r are in the integral cache of the system,
// which must not be taken for those of the other operator; and
// core::two_electron_energy_gradient and td::two_electron_gradient against
// finite differences of the energy at fixed density matrices.

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/core_kit.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "misc_kit/linear_algebra.hpp"
#include "td_kit/excited_state_gradient.hpp"

#include "test_systems.hpp"

namespace la = niedoida::la;

using namespace boost::unit_test;
using namespace niedoida;
using core::TwoElectronOperator;

namespace {
    const TwoElectronOperator cam(0.19, 0.46, 0.33);
    const TwoElectronOperator hse(0.25, -0.25, 0.11);
    const TwoElectronOperator lc = TwoElectronOperator::long_range(0.4);

    const double threshold = 1e-14;

    std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory()
    {
        return std::make_shared<gto::OS1TwoElectronIntegralEngineFactory>(
            threshold);
    }

    // three atoms, none on a symmetry element, with s, sp, p and d shells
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
              << "SP   1   1.00 \n"
              << "      0.8000000              1.0000000              1.0000000 \n"
              << "****\n"
              << "C     0 \n"
              << "S   2   1.00 \n"
              << "      9.0000000              0.4000000 \n"
              << "      0.3000000              0.7000000 \n"
              << "D   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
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
        return system;
    }

    // all the integrals (ij|kl) of an operator
    class Integrals {
    public:
        Integrals(std::shared_ptr<const core::System> system,
                  const TwoElectronOperator& op) :
            n(system->basis_set.real_size()),
            m_values(n * n * n * n)
        {
            const core::BasisSetInfo bs(system->basis_set);
            const unsigned ns = bs.m_shell_sizes.size();
            const auto engine = ie_factory()->make(system, op);
            std::vector<double> buf;
            for (unsigned a = 0; a < ns; ++a)
                for (unsigned b = 0; b < ns; ++b)
                    for (unsigned c = 0; c < ns; ++c)
                        for (unsigned d = 0; d < ns; ++d) {
                            const std::size_t na = bs.m_shell_sizes[a];
                            const std::size_t nb = bs.m_shell_sizes[b];
                            const std::size_t nc = bs.m_shell_sizes[c];
                            const std::size_t nd = bs.m_shell_sizes[d];
                            buf.assign(na * nb * nc * nd, 0);
                            std::vector<core::Request> r{
                                {{a, b, c, d}, false, buf.data()}};
                            engine->calc(r);
                            const double* v = buf.data();
                            for (std::size_t i = 0; i < na; ++i)
                                for (std::size_t j = 0; j < nb; ++j)
                                    for (std::size_t k = 0; k < nc; ++k)
                                        for (std::size_t l = 0; l < nd; ++l)
                                            m_values[index(
                                                bs.m_first_contraction_in_shell
                                                        [a] + i,
                                                bs.m_first_contraction_in_shell
                                                        [b] + j,
                                                bs.m_first_contraction_in_shell
                                                        [c] + k,
                                                bs.m_first_contraction_in_shell
                                                        [d] + l)] = *v++;
                        }
        }

        // sum_kl (ij|kl) P_kl
        Eigen::MatrixXd J(const Eigen::MatrixXd& P) const
        {
            return contract(P, false);
        }

        // sum_kl (ik|jl) P_kl
        Eigen::MatrixXd K(const Eigen::MatrixXd& P) const
        {
            return contract(P, true);
        }

        const std::size_t n;

    private:
        std::size_t
        index(std::size_t i, std::size_t j, std::size_t k, std::size_t l) const
        {
            return ((i * n + j) * n + k) * n + l;
        }

        Eigen::MatrixXd contract(const Eigen::MatrixXd& P, bool exchange) const
        {
            Eigen::MatrixXd m = Eigen::MatrixXd::Zero(n, n);
            for (std::size_t i = 0; i < n; ++i)
                for (std::size_t j = 0; j < n; ++j)
                    for (std::size_t k = 0; k < n; ++k)
                        for (std::size_t l = 0; l < n; ++l)
                            m(i, j) += P(k, l) *
                                m_values[exchange ? index(i, k, j, l)
                                                  : index(i, j, k, l)];
            return m;
        }

        std::vector<double> m_values;
    };

    Eigen::MatrixXd random_matrix(std::size_t n, unsigned seed, bool symmetric)
    {
        std::mt19937 generator(seed);
        std::uniform_real_distribution<double> d(-0.5, 0.5);
        Eigen::MatrixXd m(n, n);
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j)
                m(i, j) = d(generator);
        return symmetric ? Eigen::MatrixXd(0.5 * (m + m.transpose())) : m;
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

    const std::size_t cache_size = 1 << 26;

    void test_standard_k()
    {
        const auto system = create_system();
        const std::size_t n = system->basis_set.real_size();
        const Integrals coulomb(system, {});

        // stores the integrals of 1 / r in the cache of the system
        core::StandardJMatrixGenerator j(
            system,
            ie_factory(),
            threshold,
            cache_size,
            std::make_unique<core::NoSymmetryPetiteList>());

        for (const TwoElectronOperator& op : {TwoElectronOperator(), cam, hse, lc}) {
            const Integrals integrals(system, op);
            core::StandardKMatrixGenerator k(
                system,
                ie_factory(),
                threshold,
                cache_size,
                std::make_unique<core::NoSymmetryPetiteList>(),
                op);

            // from the second density matrix on, the integrals are from the
            // caches; the last one is closed-shell
            for (unsigned cycle = 0; cycle < 3; ++cycle) {
                const Eigen::MatrixXd Pa = random_matrix(n, 2 * cycle, true);
                const Eigen::MatrixXd Pb =
                    cycle == 2 ? Pa : random_matrix(n, 2 * cycle + 1, true);
                j.set_density_matrix(Pa, Pb);
                k.set_density_matrix(Pa, Pb);

                check_close(
                    j.coulomb_matrix(), coulomb.J(Pa + Pb), 1e-10, "J");
                check_close(k.exchange_matrix(core::SPIN_ALPHA),
                            -integrals.K(Pa),
                            1e-10,
                            "K alpha");
                check_close(k.exchange_matrix(core::SPIN_BETA),
                            -integrals.K(Pb),
                            1e-10,
                            "K beta");
            }
        }
    }

    void test_pseudo_fock()
    {
        const auto system = create_system();
        const std::size_t n = system->basis_set.real_size();
        const Integrals coulomb(system, {});

        system->integral_cache =
            std::make_shared<core::IntegralCache>(system, cache_size);

        for (const TwoElectronOperator& op : {TwoElectronOperator(), cam, hse, lc}) {
            const Integrals integrals(system, op);
            core::PseudoFockMultiMatrixGenerator g(
                system, ie_factory(), threshold, op);

            // not symmetric, as the transition density matrices, or a
            // symmetric and an antisymmetric one, which have a code of
            // their own
            for (const bool parities : {false, true})
                for (unsigned cycle = 0; cycle < 3; ++cycle) {
                    const bool closed_shell = cycle == 2;
                    std::vector<la::Tensor3> P(2);
                    std::vector<Eigen::MatrixXd> p[2];
                    for (int s = 0; s < 2; ++s) {
                        P[s].resize(la::idx(n), la::idx(n), 2);
                        for (unsigned m = 0; m < 2; ++m) {
                            Eigen::MatrixXd D = random_matrix(
                                n,
                                10 * cycle + 2 * m + (closed_shell ? 0 : s),
                                false);
                            if (parities) {
                                const Eigen::MatrixXd T = D.transpose();
                                D += (m == 0 ? 1 : -1) * T;
                            }
                            p[s].push_back(D);
                            la::slice(P[s], m) = D;
                        }
                    }
                    g.set_density_matrix(P);

                    for (unsigned m = 0; m < 2; ++m) {
                        if (parities && m == 1)
                            BOOST_CHECK_SMALL(
                                g.coulomb_matrix(m).cwiseAbs().maxCoeff(),
                                1e-10);
                        else
                            check_close(g.coulomb_matrix(m),
                                        coulomb.J(p[0][m] + p[1][m]),
                                        1e-10,
                                        "pseudo-Fock J");
                        for (int s = 0; s < 2; ++s)
                            check_close(g.exchange_matrix(m, core::Spin(s)),
                                        -integrals.K(p[s][m]),
                                        1e-10,
                                        "pseudo-Fock K");
                    }
                }
        }
    }

    // the derivatives of energy(system) with respect to the coordinates of
    // all the atoms by central differences
    template <typename Energy>
    Eigen::MatrixXd finite_differences(std::shared_ptr<core::System> system,
                                       const Energy& energy)
    {
        const double h = 1e-3;
        Eigen::MatrixXd g(system->atoms.size(), 3);
        for (unsigned a = 0; a < system->atoms.size(); ++a)
            for (unsigned x = 0; x < 3; ++x) {
                const auto at = [&](double d) {
                    perturb_system(system, a, x, d);
                    const double e = energy(system);
                    perturb_system(system, a, x, -d);
                    return e;
                };
                g(a, x) = (8 * (at(h) - at(-h)) - (at(2 * h) - at(-2 * h))) /
                    (12 * h);
            }
        return g;
    }

    void test_energy_gradient()
    {
        const auto system = create_system();
        const std::size_t n = system->basis_set.real_size();
        const Eigen::MatrixXd Pa = random_matrix(n, 1, true);
        const Eigen::MatrixXd Pb = random_matrix(n, 2, true);
        const Eigen::MatrixXd P = Pa + Pb;
        const std::vector<unsigned> atoms{0, 1, 2};

        for (const TwoElectronOperator& op : {TwoElectronOperator(0.2), cam, hse, lc}) {
            const auto energy = [&](std::shared_ptr<const core::System> s) {
                const Integrals x(s, op);
                return 0.5 * P.cwiseProduct(Integrals(s, {}).J(P)).sum() -
                    0.5 * Pa.cwiseProduct(x.K(Pa)).sum() -
                    0.5 * Pb.cwiseProduct(x.K(Pb)).sum();
            };
            check_close(
                core::two_electron_energy_gradient(system, Pa, Pb, op, atoms),
                finite_differences(system, energy),
                1e-7,
                "energy gradient");
        }
    }

    void test_td_gradient()
    {
        const auto system = create_system();
        const std::size_t n = system->basis_set.real_size();
        const Eigen::MatrixXd a = random_matrix(n, 3, false);
        const Eigen::MatrixXd b = random_matrix(n, 4, false);
        const std::vector<unsigned> atoms{0, 1, 2};

        for (const TwoElectronOperator& op : {TwoElectronOperator(), cam, lc}) {
            const auto energy = [&](std::shared_ptr<const core::System> s) {
                const Integrals x(s, op);
                return 0.7 * a.cwiseProduct(x.J(b)).sum() -
                    0.4 * a.cwiseProduct(x.K(b)).sum();
            };
            check_close(td::two_electron_gradient(
                            system,
                            atoms,
                            {{td::DensityProduct::COULOMB, 0.7, a, b},
                             {td::DensityProduct::EXCHANGE, -0.4, a, b}},
                            1e-12,
                            op),
                        finite_differences(system, energy),
                        1e-7,
                        "td gradient");
        }
    }
}

test_suite* test_range_separated_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("range_separated");
    ts->add(BOOST_TEST_CASE(&test_standard_k));
    ts->add(BOOST_TEST_CASE(&test_pseudo_fock));
    ts->add(BOOST_TEST_CASE(&test_energy_gradient));
    ts->add(BOOST_TEST_CASE(&test_td_gradient));
    return ts;
}
