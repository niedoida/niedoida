/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "cc_test_tensors.hpp"
#include "half_transformation.hpp"
#include "mp2_pair_energy.hpp"

#include <cmath>
#include <random>
#include <utility>
#include <vector>

#include "core_kit/basis_set.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/periodic_table.hpp"

using namespace niedoida;
using namespace niedoida::posthf;

namespace {
    Eigen::MatrixXd random_matrix(std::size_t n, std::size_t m, std::mt19937& rng)
    {
        std::uniform_real_distribution<double> u(-1, 1);
        return Eigen::MatrixXd::NullaryExpr(n, m, [&] { return u(rng); });
    }

    // The combinations of the functions p and n - 1 - p, in two irreps, or
    // without symmetry the functions; and the matrix of them all
    SymmetryOrbitals
    make_sos(std::size_t n, bool symmetry, Eigen::MatrixXd& U)
    {
        U = Eigen::MatrixXd::Identity(n, n);
        if (!symmetry)
            return SymmetryOrbitals(n);
        std::vector<Eigen::SparseMatrix<double>> so_basis;
        const std::size_t no_even = (n + 1) / 2;
        so_basis.emplace_back(n, no_even);
        so_basis.emplace_back(n, n - no_even);
        for (std::size_t p = 0; p < no_even; ++p) {
            const std::size_t q = n - 1 - p;
            const double c = p == q ? 1 : std::sqrt(0.5);
            so_basis[0].insert(p, p) = c;
            if (p != q) {
                so_basis[0].insert(q, p) = c;
                so_basis[1].insert(p, p) = c;
                so_basis[1].insert(q, p) = -c;
            }
        }
        U << so_basis[0].toDense(), so_basis[1].toDense();
        return SymmetryOrbitals(so_basis, {0, 1});
    }

    // N_OCC and N_VIRT orbitals of random coefficients in the SOs
    Orbitals make_orbitals(const SymmetryOrbitals& sos,
                           std::size_t n_occ,
                           std::size_t n_virt,
                           std::mt19937& rng)
    {
        Orbitals x;
        x.occupied = cc_test::random_range(n_occ, sos.no_irreps(), 3);
        x.virtuals = cc_test::random_range(n_virt, sos.no_irreps(), 4);
        x.e_occupied = random_matrix(n_occ, 1, rng).array() - 3;
        x.e_virtual = random_matrix(n_virt, 1, rng).array() + 3;
        for (std::size_t g = 0; g < sos.no_irreps(); ++g)
            x.C.push_back(
                random_matrix(sos.size(g),
                              x.occupied.size(g) + x.virtuals.size(g),
                              rng));
        return x;
    }
}

BOOST_AUTO_TEST_SUITE(mp2)

BOOST_AUTO_TEST_CASE(half_transformation)
{
    // shells of all sizes, more functions than a tile has
    core::Atom atom(core::get_isotope_by_symbol("H"), {0, 0, 0}, "H");
    core::BasisSet basis_set;
    core::AtomicBasisSet& abs = basis_set.add_atomic_basis_set(atom);
    const std::vector<std::vector<unsigned>> types = {
        {0}, {1}, {0, 1}, {2}, {3}, {1}};
    for (unsigned x = 0; x < 35; ++x) {
        const std::vector<unsigned>& l = types[x % types.size()];
        abs.add_valence_shell().fill(l,
                                     Eigen::VectorXd::Constant(1, 1.0),
                                     Eigen::MatrixXd::Constant(1, l.size(), 1.0));
    }
    const core::BasisSetInfo bsi(basis_set);
    const std::size_t n = bsi.m_no_contractions;
    BOOST_REQUIRE(n > 100);

    std::mt19937 rng(5);
    for (const bool symmetry : {false, true}) {
        BOOST_TEST_CONTEXT((symmetry ? "two irreps" : "no symmetry"))
        {
            Eigen::MatrixXd U;
            const SymmetryOrbitals sos = make_sos(n, symmetry, U);
            const Orbitals alpha = make_orbitals(sos, 9, 30, rng);
            const Orbitals beta = make_orbitals(sos, 7, 32, rng);
            const KetSpace space(bsi, sos, {{&alpha, 2, 8}, {&beta, 0, 3}});
            BOOST_REQUIRE(space.size() == 6 * 30 + 3 * 32);

            // the integrals of 5 functions, 3 of which are transformed;
            // some shell pairs are left out
            const std::size_t no_x = 5;
            const std::vector<std::size_t> chosen = {0, 3, 4};
            std::vector<Eigen::MatrixXd> g(no_x);
            for (Eigen::MatrixXd& x : g) {
                x = random_matrix(n, n, rng);
                x = (x + x.transpose()).eval();
            }
            KetTransformer transformer(space, no_x);
            for (int repeat = 0; repeat < 2; ++repeat) {
                transformer.start(chosen);
                BOOST_TEST(transformer.empty());
                for (unsigned Q = 0; Q < bsi.m_no_shells; ++Q)
                    for (unsigned S = Q; S < bsi.m_no_shells; ++S) {
                        const std::size_t q0 = bsi.m_first_contraction_in_shell[Q];
                        const std::size_t s0 = bsi.m_first_contraction_in_shell[S];
                        const std::size_t nQ = bsi.m_shell_sizes[Q];
                        const std::size_t nS = bsi.m_shell_sizes[S];
                        if ((Q + 3 * S) % 7 == 0) {
                            for (Eigen::MatrixXd& x : g) {
                                x.block(q0, s0, nQ, nS).setZero();
                                x.block(s0, q0, nS, nQ).setZero();
                            }
                            continue;
                        }
                        std::vector<double> buffer;
                        for (const Eigen::MatrixXd& x : g)
                            for (std::size_t q = 0; q < nQ; ++q)
                                for (std::size_t s = 0; s < nS; ++s)
                                    buffer.push_back(x(q0 + q, s0 + s));
                        transformer.add(Q, S, buffer.data());
                    }
                BOOST_TEST(!transformer.empty());

                const std::size_t ldy = space.size() + 3;
                std::vector<double> y(chosen.size() * ldy, 17.0);
                transformer.finish(y.data(), ldy);
                for (std::size_t m = 0; m < chosen.size(); ++m) {
                    for (std::size_t k = 0; k < 2; ++k) {
                        const KetSpace::Kind& kind = space.kinds()[k];
                        const Orbitals& x = *kind.orbitals;
                        const Eigen::MatrixXd C_i =
                            occupied_in_aos(x, sos)
                                .middleCols(kind.first_i, kind.no_i());
                        Eigen::MatrixXd C_a(n, x.virtuals.total());
                        for (std::size_t h = 0; h < sos.no_irreps(); ++h)
                            C_a.middleCols(x.virtuals.offset(h), x.virtuals.size(h)) =
                                U.middleCols(sos.offset(h), sos.size(h)) *
                                x.C[h].rightCols(x.virtuals.size(h));
                        const Eigen::Map<const Eigen::MatrixXd> result(
                            y.data() + m * ldy + space.offset(k),
                            kind.no_a(),
                            kind.no_i());
                        const Eigen::MatrixXd expected =
                            C_a.transpose() * g[chosen[m]] * C_i;
                        BOOST_TEST((result - expected).cwiseAbs().maxCoeff() < 1e-11);
                    }
                    // nothing else is written
                    BOOST_TEST(y[m * ldy + space.size()] == 17.0);
                }
            }
        }
    }
}

BOOST_AUTO_TEST_CASE(occupied_orbitals_in_aos)
{
    std::mt19937 rng(6);
    for (const bool symmetry : {false, true}) {
        Eigen::MatrixXd U;
        const SymmetryOrbitals sos = make_sos(11, symmetry, U);
        const Orbitals x = make_orbitals(sos, 5, 6, rng);
        const Eigen::MatrixXd C = occupied_in_aos(x, sos);
        for (std::size_t g = 0; g < sos.no_irreps(); ++g)
            BOOST_TEST((C.middleCols(x.occupied.offset(g), x.occupied.size(g)) -
                        U.middleCols(sos.offset(g), sos.size(g)) *
                            x.C[g].leftCols(x.occupied.size(g)))
                           .norm() < 1e-14);
    }
}

// The energies follow from the elements that are not zero by symmetry
BOOST_AUTO_TEST_CASE(pair_energies)
{
    std::mt19937 rng(7);
    for (const std::size_t no_irreps : {1, 2, 8}) {
        Orbitals a, b;
        a.virtuals = cc_test::random_range(13, no_irreps, 8);
        b.virtuals = cc_test::random_range(12, no_irreps, 9);
        a.e_virtual = random_matrix(13, 1, rng).array() + 3;
        b.e_virtual = random_matrix(12, 1, rng).array() + 3;
        const double e_ij = -4.7;

        const auto irrep = [](const Range& r, std::size_t i) {
            std::size_t g = 0;
            while (i >= r.offset(g) + r.size(g))
                ++g;
            return g;
        };
        for (std::size_t h = 0; h < no_irreps; ++h)
            for (const PairType type : {PairType::CLOSED_SHELL,
                                        PairType::DEGENERACY_CORRECTED,
                                        PairType::SAME_SPIN,
                                        PairType::OPPOSITE_SPIN}) {
                const Orbitals& c = type == PairType::OPPOSITE_SPIN ? b : a;
                // zero by symmetry in K0; K has something else there
                Eigen::MatrixXd K =
                    random_matrix(a.virtuals.total(), c.virtuals.total(), rng);
                Eigen::MatrixXd K0 = K;
                for (std::size_t p = 0; p < std::size_t(K.rows()); ++p)
                    for (std::size_t q = 0; q < std::size_t(K.cols()); ++q)
                        if ((irrep(a.virtuals, p) ^ irrep(c.virtuals, q)) != h)
                            K0(p, q) = 0;

                double expected = 0;
                for (std::size_t p = 0; p < std::size_t(K.rows()); ++p)
                    for (std::size_t q = 0; q < std::size_t(K.cols()); ++q) {
                        const double d =
                            e_ij - a.e_virtual(p) - c.e_virtual(q);
                        const double k = K0(p, q);
                        if (type == PairType::OPPOSITE_SPIN) {
                            expected += k * k / d;
                            continue;
                        }
                        const double x = K0(q, p);
                        if (type == PairType::CLOSED_SHELL)
                            expected += k * (2 * k - x) / d;
                        else if (type == PairType::SAME_SPIN)
                            expected += q < p ? (k - x) * (k - x) / d : 0;
                        else
                            expected +=
                                0.5 * (-d - std::sqrt(d * d + 4 * k * k)) +
                                0.25 * (-d - std::sqrt(d * d +
                                                       4 * (k - x) * (k - x)));
                    }

                Eigen::MatrixXd scratch;
                const double e =
                    pair_energy(type, e_ij, true, h, a, c, K, scratch);
                BOOST_TEST(e == expected, boost::test_tools::tolerance(1e-12));
                const bool twice = type == PairType::CLOSED_SHELL ||
                                   type == PairType::DEGENERACY_CORRECTED;
                BOOST_TEST(pair_energy(type, e_ij, false, h, a, c, K, scratch) ==
                               (twice ? 2 : 1) * expected,
                           boost::test_tools::tolerance(1e-12));
            }
    }
}

BOOST_AUTO_TEST_SUITE_END()
