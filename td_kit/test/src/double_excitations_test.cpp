/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the matrix of single excitations bordered with doubly excited
// configurations (DoublesBorder), on small random matrices:
//
//  - its products, diagonal and starting vectors, solved with
//    davidson_liu_diagonalize as TDKS_LinearDressedTDA does, against
//    diagonalization of the dense matrix;
//  - its states against those of the frequency-dependent matrix which the
//    iterative dressing uses (Dress_matrix): the same energies, and the same
//    weights of the single excitations;
//  - the same border of A + B and A - B, solved with davidson_rpa as
//    TDKS_LinearDressedRPA does, against the dense RPA matrix, and the sum
//    rule of the oscillator strengths;
//  - that subtraction keeps the bordered matrix positive definite and leaves
//    the static response alone;
//  - the derivatives of its quadratic form, for the gradient, against finite
//    differences.
//
// and the couplings of the configurations with the single excitations
// (DoubleCouplings) against one another, for water: rotations among the
// orbitals of the configurations mix the singlets of all kinds.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include <Eigen/Dense>

#include "gto_kit/os1_integral_engine_factory.hpp"
#include "misc_kit/blackbox.hpp"
#include "td_kit/double_excitations.hpp"
#include "td_kit/dress.hpp"
#include "test_systems.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    // a model of A: orbital energy differences and small random couplings
    Eigen::MatrixXd create_a(Eigen::Index n)
    {
        const Eigen::MatrixXd r = Eigen::MatrixXd::Random(n, n);
        Eigen::MatrixXd a = 0.01 * (r + r.transpose());
        for (Eigen::Index i = 0; i < n; ++i)
            a(i, i) += 0.3 + 0.05 * double(i);

        return a;
    }

    std::vector<td::DoubleExcitation>
    create_doubles(Eigen::Index n, const std::vector<double>& energies)
    {
        std::vector<td::DoubleExcitation> doubles;
        for (std::size_t k = 0; k < energies.size(); ++k)
            doubles.push_back(
                {{{k, 0}, {k, 0}}, energies[k], 0.03 * Eigen::VectorXd::Random(n)});

        return doubles;
    }

    Eigen::MatrixXd dense(const Eigen::MatrixXd& a,
                          const std::vector<td::DoubleExcitation>& doubles)
    {
        const Eigen::Index n = a.rows();
        const Eigen::Index m = Eigen::Index(doubles.size());

        Eigen::MatrixXd r = Eigen::MatrixXd::Zero(n + m, n + m);
        r.topLeftCorner(n, n) = a;
        for (Eigen::Index k = 0; k < m; ++k) {
            const td::DoubleExcitation& d = doubles[std::size_t(k)];
            r.col(n + k).head(n) = d.couplings;
            r.row(n + k).head(n) = d.couplings.transpose();
            r(n + k, n + k) = d.energy;
        }

        return r;
    }

    void test_diagonalization()
    {
        std::srand(20261224);

        const Eigen::Index n = 40;
        const unsigned no_states = 6;
        const unsigned no_roots = 8;

        const Eigen::MatrixXd a = create_a(n);
        // among the lowest states, and above them
        auto doubles = create_doubles(n, {0.42, 1.1});
        doubles[1].irrep = 3;
        const td::DoublesBorder border(doubles);

        const std::function<Eigen::MatrixXd(const Eigen::MatrixXd&)> products =
            [&](const Eigen::MatrixXd& b) {
                return border.product(a * border.singles_part(b), b);
            };

        const Eigen::MatrixXd start =
            border.starting_vectors(Eigen::MatrixXd::Identity(n, no_roots));

        BOOST_CHECK_EQUAL(start.rows(), n + 2);
        BOOST_CHECK_EQUAL(start.cols(), no_roots + 2);

        Eigen::VectorXd omega;
        Eigen::MatrixXd vectors;
        const unsigned no_converged =
            misc::davidson_liu_diagonalize(products,
                                           border.diagonal(a.diagonal()),
                                           start,
                                           no_states,
                                           no_roots + 2,
                                           omega,
                                           vectors,
                                           100,
                                           1e-9);

        BOOST_REQUIRE_EQUAL(no_converged, no_states);

        const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(
            dense(a, doubles));
        BOOST_CHECK(border.irreps({}).empty());
        std::vector<std::size_t> expected(std::size_t(n), 1);
        const std::vector<std::size_t> irreps = border.irreps(expected);
        expected.push_back(0);
        expected.push_back(3);
        BOOST_CHECK_EQUAL_COLLECTIONS(
            irreps.begin(), irreps.end(), expected.begin(), expected.end());

        for (unsigned k = 0; k < no_states; ++k) {
            BOOST_CHECK_SMALL(omega(k) - es.eigenvalues()(k), 1e-12);

            const Eigen::MatrixXd v = vectors.col(k);
            const Eigen::VectorXd ref = es.eigenvectors().col(k);
            const double sign = ref.dot(v.col(0)) > 0 ? 1 : -1;
            BOOST_CHECK_SMALL(
                (sign * border.singles_part(v) - ref.head(n)).norm(), 1e-7);
            BOOST_CHECK_SMALL(
                (sign * border.doubles_part(v) - ref.tail(2)).norm(), 1e-7);
        }
    }

    void test_frequency_dependent_matrix()
    {
        std::srand(20261224);

        const Eigen::Index n = 20;
        const Eigen::MatrixXd a = create_a(n);
        const auto doubles = create_doubles(n, {0.42});

        const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> es(
            dense(a, doubles));

        for (Eigen::Index k = 0; k < n + 1; ++k) {
            const double omega = es.eigenvalues()(k);
            const Eigen::VectorXd x = es.eigenvectors().col(k).head(n);

            const td::Dress_matrix dress(doubles[0].couplings,
                                         omega - doubles[0].energy);

            BOOST_CHECK_SMALL((a * x + dress(x) - omega * x).norm(), 1e-10);
            BOOST_CHECK_CLOSE(
                dress.singles_weight(x.normalized()), x.squaredNorm(), 1e-6);
        }
    }

    // all the states of the RPA with A and B, X above Y
    void dense_rpa(const Eigen::MatrixXd& a,
                   const Eigen::MatrixXd& b,
                   Eigen::VectorXd& omega,
                   Eigen::MatrixXd& xy)
    {
        const Eigen::Index n = a.rows();
        Eigen::MatrixXd m(2 * n, 2 * n);
        m << a, b, -b, -a;

        const Eigen::EigenSolver<Eigen::MatrixXd> es(m);
        std::vector<std::pair<double, Eigen::Index>> positive;
        for (Eigen::Index k = 0; k < 2 * n; ++k) {
            BOOST_REQUIRE_SMALL(es.eigenvalues()(k).imag(), 1e-10);
            if (es.eigenvalues()(k).real() > 0)
                positive.emplace_back(es.eigenvalues()(k).real(), k);
        }
        BOOST_REQUIRE_EQUAL(positive.size(), std::size_t(n));
        std::sort(positive.begin(), positive.end());

        omega.resize(n);
        xy.resize(2 * n, n);
        for (Eigen::Index k = 0; k < n; ++k) {
            omega(k) = positive[std::size_t(k)].first;
            const Eigen::VectorXd v =
                es.eigenvectors().col(positive[std::size_t(k)].second).real();
            xy.col(k) = v / std::sqrt(v.head(n).squaredNorm() -
                                      v.tail(n).squaredNorm());
        }
    }

    void test_rpa()
    {
        std::srand(20261224);

        const Eigen::Index n = 40;
        const unsigned no_states = 6;
        const unsigned no_roots = 8;

        const Eigen::MatrixXd a = create_a(n);
        const Eigen::MatrixXd r = Eigen::MatrixXd::Random(n, n);
        const Eigen::MatrixXd b = 0.01 * (r + r.transpose());
        const auto doubles = create_doubles(n, {0.42, 1.1});
        const td::DoublesBorder border(doubles);

        const std::function<void(
            const Eigen::MatrixXd&, Eigen::MatrixXd&, Eigen::MatrixXd&)>
            products = [&](const Eigen::MatrixXd& v,
                           Eigen::MatrixXd& apb,
                           Eigen::MatrixXd& amb) {
                const Eigen::MatrixXd s = border.singles_part(v);
                apb = border.product((a + b) * s, v);
                amb = border.product((a - b) * s, v);
            };

        Eigen::VectorXd omega;
        Eigen::MatrixXd x, y;
        const unsigned no_converged = misc::davidson_rpa(
            products,
            border.diagonal(a.diagonal()),
            border.starting_vectors(Eigen::MatrixXd::Identity(n, no_roots)),
            no_states,
            no_roots + 2,
            omega,
            x,
            y,
            100,
            1e-9);

        BOOST_REQUIRE_EQUAL(no_converged, no_states);

        // the configurations are in A only
        Eigen::MatrixXd b_0 = Eigen::MatrixXd::Zero(n + 2, n + 2);
        b_0.topLeftCorner(n, n) = b;

        Eigen::VectorXd ref_omega;
        Eigen::MatrixXd ref;
        dense_rpa(dense(a, doubles), b_0, ref_omega, ref);

        for (unsigned k = 0; k < no_states; ++k) {
            BOOST_CHECK_SMALL(omega(k) - ref_omega(k), 1e-11);

            Eigen::VectorXd xy(2 * (n + 2));
            xy << x.col(k), y.col(k);
            const double sign = ref.col(k).dot(xy) > 0 ? 1 : -1;
            BOOST_CHECK_SMALL((sign * xy - ref.col(k)).norm(), 1e-7);
        }

        // sum over the states of omega |mu^T (X + Y)|^2 = mu^T (A - B) mu,
        // with and without the configurations
        const Eigen::VectorXd mu = Eigen::VectorXd::Random(n);
        const Eigen::MatrixXd t = ref.topRows(n) + ref.middleRows(n + 2, n);
        const double sum =
            ref_omega.dot((mu.transpose() * t).transpose().cwiseAbs2());
        BOOST_CHECK_CLOSE(sum, mu.dot((a - b) * mu), 1e-8);
    }

    void test_subtraction()
    {
        std::srand(20261224);

        const Eigen::Index n = 20;
        const Eigen::MatrixXd s = create_a(n);

        // couplings too large for the energies
        auto doubles = create_doubles(n, {0.05, 0.1});
        for (td::DoubleExcitation& d : doubles)
            d.couplings *= 5;

        const auto bordered = [&](const td::DoublesBorder& border) {
            const Eigen::MatrixXd unit =
                Eigen::MatrixXd::Identity(n + 2, n + 2);
            return Eigen::MatrixXd(
                border.product(s * border.singles_part(unit), unit));
        };
        const auto lowest = [](const Eigen::MatrixXd& m) {
            return Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd>(m)
                .eigenvalues()(0);
        };

        BOOST_REQUIRE(lowest(s) > 0);
        BOOST_CHECK(lowest(bordered(td::DoublesBorder(doubles))) < 0);

        const td::DoublesBorder border(doubles, true);
        const Eigen::MatrixXd m = bordered(border);

        Eigen::MatrixXd shifted = s;
        for (const td::DoubleExcitation& d : doubles)
            shifted += d.couplings * d.couplings.transpose() / d.energy;

        BOOST_CHECK_SMALL((m - dense(shifted, doubles)).norm(), 1e-12);
        BOOST_CHECK_SMALL((m.diagonal() - border.diagonal(s.diagonal())).norm(),
                          1e-12);
        BOOST_CHECK(lowest(m) > 0);

        // the response of the single excitations at zero frequency
        BOOST_CHECK_SMALL(
            (m.inverse().topLeftCorner(n, n) - s.inverse()).norm(), 1e-9);
    }

    // against central differences, with and without the subtraction
    void test_derivatives()
    {
        std::srand(20261228);

        const Eigen::Index n = 7;
        const Eigen::MatrixXd a = create_a(n);
        const auto doubles = create_doubles(n, {0.42, 0.6, 1.1});
        const Eigen::Index m = Eigen::Index(doubles.size());
        const Eigen::VectorXd b = Eigen::VectorXd::Random(n + m);

        for (const bool subtraction : {false, true}) {
            const auto value = [&](const std::vector<td::DoubleExcitation>& d) {
                const td::DoublesBorder border(d, subtraction);
                return b.dot(Eigen::VectorXd(
                    border.product(a * border.singles_part(b), b)));
            };

            const td::DoublesBorder::Derivatives derivatives =
                td::DoublesBorder(doubles, subtraction).derivatives(b);
            BOOST_REQUIRE_EQUAL(derivatives.couplings.rows(), n);
            BOOST_REQUIRE_EQUAL(derivatives.couplings.cols(), m);
            BOOST_REQUIRE_EQUAL(derivatives.energies.size(), m);

            const double step = 1e-4;

            for (Eigen::Index k = 0; k < m; ++k) {
                auto plus = doubles, minus = doubles;
                plus[std::size_t(k)].energy += step;
                minus[std::size_t(k)].energy -= step;
                BOOST_CHECK_SMALL((value(plus) - value(minus)) / (2 * step) -
                                      derivatives.energies(k),
                                  1e-8);

                for (Eigen::Index q = 0; q < n; ++q) {
                    plus = minus = doubles;
                    plus[std::size_t(k)].couplings(q) += step;
                    minus[std::size_t(k)].couplings(q) -= step;
                    BOOST_CHECK_SMALL(
                        (value(plus) - value(minus)) / (2 * step) -
                            derivatives.couplings(q, k),
                        1e-8);
                }
            }
        }
    }

    void test_couplings()
    {
        using Configuration = td::DoubleCouplings::Configuration;

        const std::shared_ptr<core::System> system = create_system_H2O_3_21G();
        const auto one_electron_integrals =
            gto::OS1OneElectronIntegralEngineFactory(1e-14).make(system);
        const Eigen::MatrixXd S = one_electron_integrals->overlap_matrix();
        system->basis_set.overlap_matrix = std::make_unique<Eigen::MatrixXd>(S);
        system->basis_set.kinetic_matrix = std::make_unique<Eigen::MatrixXd>(
            one_electron_integrals->kinetic_matrix());

        const unsigned no_frozen = 1;
        const unsigned no_deleted = 2;
        const Eigen::Index no_occ = 5;

        // any orthonormal orbitals and any potential of the nuclei will do;
        // these have no symmetry, and the Fock matrix is not diagonal
        std::srand(20261227);
        const Eigen::MatrixXd r = Eigen::MatrixXd::Random(S.rows(), S.rows());
        system->external_potential_matrix =
            std::make_unique<Eigen::MatrixXd>(r + r.transpose());
        const Eigen::MatrixXd C =
            Eigen::GeneralizedSelfAdjointEigenSolver<Eigen::MatrixXd>(
                r + r.transpose(), S)
                .eigenvectors();
        const Eigen::Index no_virt = C.cols() - no_occ - no_deleted;

        const auto couplings =
            [&](const Eigen::MatrixXd& mos,
                const std::vector<Configuration>& configurations) {
                const td::DoubleCouplings h(
                    system,
                    mos,
                    no_frozen,
                    no_deleted,
                    std::make_shared<gto::OS1TwoElectronIntegralEngineFactory>(
                        1e-14),
                    1e-14,
                    configurations);
                std::vector<Eigen::VectorXd> all;
                for (const Configuration& d : configurations)
                    for (const Eigen::VectorXd& c : h(d))
                        all.push_back(c);
                return all;
            };
        const auto square = [](const std::vector<Eigen::VectorXd>& h) {
            Eigen::MatrixXd s =
                Eigen::MatrixXd::Zero(h.front().size(), h.front().size());
            for (const Eigen::VectorXd& c : h)
                s += c * c.transpose();
            return s;
        };

        // all the configurations of two electrons moved from the orbitals 2
        // and 4 to the virtual ones 1 and 3
        const std::vector<Configuration> all = {{{2, 1}, {2, 1}},
                                                {{2, 1}, {2, 3}},
                                                {{2, 3}, {2, 3}},
                                                {{2, 1}, {4, 1}},
                                                {{2, 1}, {4, 3}},
                                                {{2, 3}, {4, 3}},
                                                {{4, 1}, {4, 1}},
                                                {{4, 1}, {4, 3}},
                                                {{4, 3}, {4, 3}}};

        const std::vector<Eigen::VectorXd> h = couplings(C, all);
        // one of them has two singlets
        BOOST_REQUIRE_EQUAL(h.size(), all.size() + 1);
        BOOST_CHECK_EQUAL(h.front().size(), (no_occ - no_frozen) * no_virt);
        for (const Eigen::VectorXd& c : h)
            BOOST_CHECK(c.norm() > 1e-2);

        // the two pairings have the same singlets, and the order of the two
        // excitations does not matter
        const Eigen::MatrixXd two = square(couplings(C, {{{2, 1}, {4, 3}}}));
        BOOST_CHECK_SMALL(
            (square(couplings(C, {{{2, 3}, {4, 1}}})) - two).norm(), 1e-10);
        const auto h1 = couplings(C, {{{2, 1}, {4, 3}}});
        const auto h2 = couplings(C, {{{4, 3}, {2, 1}}});
        for (std::size_t k = 0; k < 2; ++k)
            BOOST_CHECK_SMALL((h1[k] - h2[k]).norm(), 1e-11);

        // rotate the two occupied and the two virtual orbitals
        const auto rotation = [&](Eigen::Index p, Eigen::Index q, double t) {
            Eigen::MatrixXd u = Eigen::MatrixXd::Identity(C.cols(), C.cols());
            u(p, p) = u(q, q) = std::cos(t);
            u(p, q) = std::sin(t);
            u(q, p) = -std::sin(t);
            return u;
        };
        const Eigen::MatrixXd u =
            rotation(2, 4, 0.4) * rotation(no_occ + 1, no_occ + 3, 1.1);

        // the same for the single excitations
        Eigen::MatrixXd w(h.front().size(), h.front().size());
        for (Eigen::Index i = 0; i < no_occ - no_frozen; ++i)
            for (Eigen::Index j = 0; j < no_occ - no_frozen; ++j)
                w.block(i * no_virt, j * no_virt, no_virt, no_virt) =
                    u(i + no_frozen, j + no_frozen) *
                    u.block(no_occ, no_occ, no_virt, no_virt);

        BOOST_CHECK_SMALL((square(couplings(C * u, all)) -
                           w.transpose() * square(h) * w)
                              .norm(),
                          1e-10);
    }

    void test_main_state()
    {
        const auto found = td::main_state(Eigen::Vector3d(0.16, 0.36, 0.01));
        BOOST_REQUIRE(found);
        BOOST_CHECK_EQUAL(found->first, 1);
        BOOST_CHECK_CLOSE(found->second, 0.36, 1e-10);

        // less than half
        BOOST_CHECK(!td::main_state(Eigen::Vector2d(0.25, 0.2)));
        BOOST_CHECK(!td::main_state(Eigen::VectorXd()));
    }
}

test_suite* test_double_excitations_suite()
{
    test_suite* suite = BOOST_TEST_SUITE("double excitations test suite");

    suite->add(BOOST_TEST_CASE(&test_diagonalization));
    suite->add(BOOST_TEST_CASE(&test_frequency_dependent_matrix));
    suite->add(BOOST_TEST_CASE(&test_rpa));
    suite->add(BOOST_TEST_CASE(&test_subtraction));
    suite->add(BOOST_TEST_CASE(&test_derivatives));
    suite->add(BOOST_TEST_CASE(&test_couplings));
    suite->add(BOOST_TEST_CASE(&test_main_state));

    return suite;
}
