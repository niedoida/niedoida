/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The level shift of the SCF, and its removal from the converged orbitals,
// for a made-up Fock matrix with known orbitals.  tests/niedoida has the same
// for whole calculations (smoke-scf-level-shift).

#include <boost/test/unit_test.hpp>

#include "core_kit/orthonormal_basis.hpp"
#include "misc_kit/linear_algebra.hpp"
#include "scf_kit/diagonalize_fock_matrix.hpp"
#include "scf_kit/scf_utils.hpp"

#include <algorithm>
#include <cmath>
#include <random>
#include <vector>

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    Eigen::MatrixXd random_matrix(Eigen::Index n, std::mt19937& rng)
    {
        std::uniform_real_distribution<double> u(-1, 1);
        return Eigen::MatrixXd::NullaryExpr(n, n, [&]() { return u(rng); });
    }

    Eigen::MatrixXd random_rotation(Eigen::Index n, std::mt19937& rng)
    {
        const Eigen::MatrixXd A = random_matrix(n, rng);
        Eigen::VectorXd e;
        Eigen::MatrixXd Q;
        la::eig_sym(e, Q, A + A.transpose());
        return Q;
    }

    double max_abs(const Eigen::MatrixXd& A)
    {
        return A.cwiseAbs().maxCoeff();
    }

    // Orbitals of two symmetry blocks in 9 basis functions, one of them a
    // combination of the others, with the energies e; F has these orbitals.
    struct Model {
        static constexpr Eigen::Index no_aos = 9;
        const std::vector<std::size_t> blocks = {5, 3};
        // the irrep of each orbital
        const std::vector<std::size_t> irreps = {0, 1, 0, 0, 1, 0, 1, 0};
        // the first four are occupied.  The last of them is above the
        // lowest virtual orbital, and the next one is almost degenerate with
        // it, both without a shift
        const Eigen::VectorXd e{
            {-20.0, -1.0, -0.6, -0.2, -0.25, -0.2 + 1e-9, 0.3, 1.5}};
        static constexpr unsigned no_occ = 4;

        Eigen::MatrixXd S, B, C, F;

        explicit Model(std::mt19937& rng)
        {
            const Eigen::Index m = e.size();

            // S = A diag(lambda) A^T, and B = A lambda^-1/2 Q for the
            // functions that are not linearly dependent
            const Eigen::MatrixXd A = random_rotation(no_aos, rng);
            Eigen::VectorXd lambda = Eigen::VectorXd::LinSpaced(no_aos, 0, 2);
            S = A * lambda.asDiagonal() * A.transpose();
            B = A.rightCols(m) *
                lambda.tail(m).cwiseSqrt().cwiseInverse().asDiagonal() *
                random_rotation(m, rng);

            // the orbitals mix the functions of their own block only
            C.resize(no_aos, m);
            Eigen::Index o = 0;
            for (std::size_t b = 0; b < blocks.size(); ++b) {
                const Eigen::MatrixXd D =
                    B.middleCols(o, blocks[b]) * random_rotation(blocks[b], rng);
                o += blocks[b];
                Eigen::Index k = 0;
                for (Eigen::Index i = 0; i < m; ++i)
                    if (irreps[i] == b)
                        C.col(i) = D.col(k++);
            }

            const Eigen::MatrixXd SC = S * C;
            F = SC * e.asDiagonal() * SC.transpose();
        }

        Eigen::VectorXd occupations(const std::vector<Eigen::Index>& occupied) const
        {
            // the occupation numbers of the SCF have the size of the basis
            Eigen::VectorXd n = Eigen::VectorXd::Zero(no_aos);
            for (const Eigen::Index i : occupied)
                n(i) = 1;
            return n;
        }
    };

    // the largest overlap of an orbital of C with those of the other blocks
    double block_mixing(const Model& m, const Eigen::MatrixXd& C)
    {
        const Eigen::MatrixXd beta = m.B.transpose() * m.S * C;
        double mixing = 0;
        for (Eigen::Index i = 0; i < C.cols(); ++i)
            mixing = std::max(mixing,
                              std::min(beta.col(i).head(m.blocks[0]).norm(),
                                       beta.col(i).tail(m.blocks[1]).norm()));
        return mixing;
    }

    // the block of each orbital of C
    std::vector<std::size_t> irreps_of(const Model& m, const Eigen::MatrixXd& C)
    {
        const Eigen::MatrixXd beta = m.B.transpose() * m.S * C;
        std::vector<std::size_t> irreps;
        for (Eigen::Index i = 0; i < C.cols(); ++i)
            irreps.push_back(beta.col(i).head(m.blocks[0]).norm() <
                             beta.col(i).tail(m.blocks[1]).norm());
        return irreps;
    }

    // the shift raises the orbitals from no_electrons on, and changes no
    // orbital, also when the orbitals are fewer than the basis functions
    void test_shift()
    {
        std::mt19937 rng(1);
        const Model m(rng);
        const double shift = 0.5;

        Eigen::MatrixXd F = m.F;
        scf::shift_fock_matrix(F, m.S, m.C, shift, m.no_occ);

        Eigen::VectorXd e = m.e;
        e.tail(e.size() - m.no_occ).array() += shift;
        BOOST_TEST(max_abs(m.C.transpose() * F * m.C -
                           Eigen::MatrixXd(e.asDiagonal())) < 1e-12);
    }

    // The orbitals of the shifted matrix become those of F.  The occupied
    // ones stay the first, although a virtual one is below them, and the
    // density matrix stays the same.
    void test_unshift()
    {
        std::mt19937 rng(2);
        for (const bool blocked : {false, true}) {
            BOOST_TEST_CONTEXT("blocks: " << blocked)
            {
                const Model m(rng);
                const scf::LinIndDiagonalizeFockMatrix diagonalize(
                    m.B, blocked ? m.blocks : std::vector<std::size_t>());
                const Eigen::VectorXd n = m.occupations({0, 1, 2, 3});

                Eigen::MatrixXd F = m.F;
                scf::shift_fock_matrix(F, m.S, m.C, 0.5, m.no_occ);
                Eigen::MatrixXd C;
                Eigen::VectorXd e;
                diagonalize(F, C, e);
                BOOST_TEST(std::abs(e(4) - (-0.25 + 0.5)) < 1e-10);
                const Eigen::MatrixXd P = scf::density_matrix(C, n);

                // The last Fock matrix of an SCF differs a little from the
                // one its orbitals come from.  The change couples the
                // blocks, too, as the noise of an integration grid does, and
                // much more strongly than the two orbitals at -0.2 differ.
                const Eigen::MatrixXd noise = random_matrix(m.no_aos, rng);
                F = m.F + 1e-7 * (noise + noise.transpose());

                std::vector<std::size_t> irreps = diagonalize.mo_blocks();
                scf::unshift_orbitals(
                    diagonalize, F, m.S, {n}, C, e, irreps);

                BOOST_TEST(max_abs(e - m.e) < 1e-6);
                BOOST_TEST(max_abs(scf::density_matrix(C, n) - P) < 1e-12);
                BOOST_TEST(max_abs(C.transpose() * m.S * C -
                                   Eigen::MatrixXd::Identity(8, 8)) < 1e-12);

                // F is diagonal within the occupied and the virtual
                // orbitals, but for the noise between the blocks
                const Eigen::MatrixXd rest =
                    C.transpose() * F * C - Eigen::MatrixXd(e.asDiagonal());
                const double tol = blocked ? 1e-5 : 1e-12;
                BOOST_TEST(max_abs(rest.topLeftCorner(4, 4)) < tol);
                BOOST_TEST(max_abs(rest.bottomRightCorner(4, 4)) < tol);
                BOOST_TEST(max_abs(rest.diagonal()) < 1e-12);

                if (blocked)
                    BOOST_TEST(block_mixing(m, C) < 1e-12);
                BOOST_TEST(irreps == (blocked ? irreps_of(m, C)
                                              : std::vector<std::size_t>(8, 0)),
                           boost::test_tools::per_element());
            }
        }
    }

    // Two almost degenerate virtual orbitals of different blocks, which the
    // last Fock matrix orders in another way than the one before: their irreps
    // change places with them.
    void test_unshift_irreps()
    {
        std::mt19937 rng(5);
        const Model m(rng);
        const scf::LinIndDiagonalizeFockMatrix diagonalize(m.B, m.blocks);
        const Eigen::VectorXd n = m.occupations({0, 1, 2, 3});
        const Eigen::MatrixXd SC = m.S * m.C;

        // the orbitals 6 and 7 at 0.3 and 0.3 + d
        const auto fock_matrix = [&](double d) -> Eigen::MatrixXd {
            Eigen::VectorXd e = m.e;
            e(7) = e(6) + d;
            return SC * e.asDiagonal() * SC.transpose();
        };

        Eigen::MatrixXd F = fock_matrix(1e-8);
        scf::shift_fock_matrix(F, m.S, m.C, 0.5, m.no_occ);
        Eigen::MatrixXd C;
        Eigen::VectorXd e;
        diagonalize(F, C, e);
        std::vector<std::size_t> irreps = diagonalize.mo_blocks();
        BOOST_TEST(irreps[6] == 1);
        BOOST_TEST(irreps[7] == 0);

        scf::unshift_orbitals(
            diagonalize, fock_matrix(-1e-8), m.S, {n}, C, e, irreps);
        BOOST_TEST(irreps[6] == 0);
        BOOST_TEST(irreps[7] == 1);
        BOOST_TEST(irreps == irreps_of(m, C), boost::test_tools::per_element());
    }

    // ROHF: doubly, singly and not occupied orbitals, raised by different
    // shifts.  The orbitals within each of the three sets are rotated first,
    // so they are not those of F.
    void test_unshift_open_shell()
    {
        std::mt19937 rng(3);
        const Model m(rng);
        const scf::LinIndDiagonalizeFockMatrix diagonalize(m.B);
        const Eigen::VectorXd n_alpha = m.occupations({0, 1, 2, 3});
        const Eigen::VectorXd n_beta = m.occupations({0, 1});

        Eigen::MatrixXd C(m.no_aos, 8);
        C << m.C.leftCols(2) * random_rotation(2, rng),
            m.C.middleCols(2, 2) * random_rotation(2, rng),
            m.C.rightCols(4) * random_rotation(4, rng);
        Eigen::VectorXd e = Eigen::VectorXd::Zero(8);

        std::vector<std::size_t> irreps;
        scf::unshift_orbitals(
            diagonalize, m.F, m.S, {n_alpha, n_beta}, C, e, irreps);

        BOOST_TEST(max_abs(e - m.e) < 1e-12);
        BOOST_TEST(max_abs(scf::density_matrix(C, n_alpha) -
                           scf::density_matrix(m.C, n_alpha)) < 1e-12);
        BOOST_TEST(max_abs(scf::density_matrix(C, n_beta) -
                           scf::density_matrix(m.C, n_beta)) < 1e-12);
    }

    // The occupied orbitals need not be the first ones, and the occupation
    // numbers may be fractional (scf: occupations: maximum_overlap, fermi):
    // each orbital keeps its occupation number.
    void test_unshift_other_occupations()
    {
        std::mt19937 rng(4);
        const Model m(rng);
        const scf::LinIndDiagonalizeFockMatrix diagonalize(m.B);

        Eigen::VectorXd n = m.occupations({0, 1, 2, 5});
        n(3) = 0.25;
        n(4) = 0.75;

        Eigen::MatrixXd C = m.C;
        Eigen::VectorXd e = m.e;
        e.tail(4).array() += 0.5;
        std::vector<std::size_t> irreps;
        scf::unshift_orbitals(diagonalize, m.F, m.S, {n}, C, e, irreps);

        BOOST_TEST(max_abs(e - m.e) < 1e-12);
        BOOST_TEST(max_abs(scf::density_matrix(C, n) -
                           scf::density_matrix(m.C, n)) < 1e-12);
    }
}

test_suite* test_level_shift_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("level_shift");
    ts->add(BOOST_TEST_CASE(&test_shift));
    ts->add(BOOST_TEST_CASE(&test_unshift));
    ts->add(BOOST_TEST_CASE(&test_unshift_irreps));
    ts->add(BOOST_TEST_CASE(&test_unshift_open_shell));
    ts->add(BOOST_TEST_CASE(&test_unshift_other_occupations));
    return ts;
}
