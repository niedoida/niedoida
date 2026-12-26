/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the pairs and triples that stand for all those of degenerate levels:
// - for energies made of random invariants of the group Oh, the distinct
//   pairs and triples give the sum over all of them, whatever orthonormal
//   orbitals the levels have;
// - occupied_levels finds the levels of molecules, those that are not
//   irreducible, and orbitals that do not have the symmetry of the molecule.

#include <boost/test/unit_test.hpp>

#include "levels.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <numeric>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include <Eigen/Dense>

#include "../../../core_kit/test/src/test_systems.hpp"
#include "core_kit/symmetry_data.hpp"
#include "gto_kit/os1_integral_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "symmetry_kit/symmetry_info.hpp"

using namespace niedoida;
using namespace niedoida::posthf;

namespace {
    Eigen::MatrixXd random_matrix(std::size_t n, std::size_t m, std::mt19937& rng)
    {
        std::uniform_real_distribution<double> u(-1, 1);
        return Eigen::MatrixXd::NullaryExpr(n, m, [&] { return u(rng); });
    }

    Eigen::MatrixXd random_rotation(std::size_t n, std::mt19937& rng)
    {
        return Eigen::HouseholderQR<Eigen::MatrixXd>(random_matrix(n, n, rng))
            .householderQ();
    }

    // the 48 elements of Oh: the signed permutations of x, y and z
    std::vector<Eigen::Matrix3d> octahedral_group()
    {
        std::vector<Eigen::Matrix3d> group;
        std::array<int, 3> p = {0, 1, 2};
        do
            for (int s = 0; s < 8; ++s) {
                Eigen::Matrix3d g = Eigen::Matrix3d::Zero();
                for (int i = 0; i < 3; ++i)
                    g(p[i], i) = (s >> i) & 1 ? -1 : 1;
                group.push_back(g);
            }
        while (std::next_permutation(p.begin(), p.end()));
        return group;
    }

    // its irreps of dimension 1, 2, 3 and 3: A1g, Eg, T1u and T2g
    Eigen::MatrixXd irrep(int which, const Eigen::Matrix3d& g)
    {
        if (which == 0)
            return Eigen::MatrixXd::Identity(1, 1);
        if (which == 2)
            return g;
        // by its action on some symmetric matrices
        std::vector<Eigen::Matrix3d> basis;
        if (which == 1) {
            basis.push_back(Eigen::Vector3d(-1, -1, 2).asDiagonal());
            basis.push_back(Eigen::Vector3d(1, -1, 0).asDiagonal());
        } else
            for (int i = 0; i < 3; ++i) {
                Eigen::Matrix3d x = Eigen::Matrix3d::Zero();
                x((i + 1) % 3, (i + 2) % 3) = x((i + 2) % 3, (i + 1) % 3) = 1;
                basis.push_back(x);
            }
        for (Eigen::Matrix3d& x : basis)
            x.normalize();
        Eigen::MatrixXd D(basis.size(), basis.size());
        for (std::size_t i = 0; i < basis.size(); ++i)
            for (std::size_t j = 0; j < basis.size(); ++j)
                D(i, j) =
                    basis[i].cwiseProduct(g * basis[j] * g.transpose()).sum();
        return D;
    }

    // Orbitals of the levels, each the sum of some irreps, and their
    // representation: any orthonormal orbitals of each level, in any order
    struct Representation {
        std::vector<Level> levels;
        std::vector<Eigen::MatrixXd> D; // of each element

        std::size_t n() const { return D.front().rows(); }
    };

    Representation make_representation(const std::vector<std::vector<int>>& levels,
                                       std::mt19937& rng)
    {
        const std::vector<Eigen::Matrix3d> group = octahedral_group();
        const std::array<std::size_t, 4> dim = {1, 2, 3, 3};
        std::size_t n = 0;
        for (const std::vector<int>& level : levels)
            for (const int x : level)
                n += dim[x];

        Representation r;
        r.D.assign(group.size(), Eigen::MatrixXd::Zero(n, n));
        std::vector<std::size_t> order(n);
        std::iota(order.begin(), order.end(), std::size_t(0));
        std::shuffle(order.begin(), order.end(), rng);

        Eigen::MatrixXd U = Eigen::MatrixXd::Zero(n, n);
        std::size_t first = 0;
        for (const std::vector<int>& level : levels) {
            std::size_t d = 0;
            for (const int x : level) {
                for (std::size_t g = 0; g < group.size(); ++g)
                    r.D[g].block(first + d, first + d, dim[x], dim[x]) =
                        irrep(x, group[g]);
                d += dim[x];
            }
            const Eigen::MatrixXd turn = random_rotation(d, rng);
            Level l{{}, level.size() == 1};
            for (std::size_t i = 0; i < d; ++i) {
                U.block(first, order[first + i], d, 1) = turn.col(i);
                l.orbitals.push_back(order[first + i]);
            }
            std::sort(l.orbitals.begin(), l.orbitals.end());
            r.levels.push_back(l);
            first += d;
        }
        for (Eigen::MatrixXd& D : r.D)
            D = (U.transpose() * D * U).eval();
        return r;
    }

    // Diagonal elements F(i,j,k) at i + n (j + n k) of an invariant matrix
    // of the products of orbitals of A, B and C
    Eigen::VectorXd random_invariant(const Representation& a,
                                     const Representation& b,
                                     const Representation& c,
                                     std::mt19937& rng)
    {
        const std::size_t na = a.n(), nb = b.n(), nc = c.n();
        const std::array<Eigen::MatrixXd, 2> x = {
            random_matrix(na, nb * nc, rng), random_matrix(na, nb * nc, rng)};
        Eigen::VectorXd F = Eigen::VectorXd::Zero(na * nb * nc);
        for (std::size_t g = 0; g < a.D.size(); ++g) {
            std::array<Eigen::MatrixXd, 2> y;
            for (std::size_t s = 0; s < 2; ++s) {
                y[s] = a.D[g] * x[s];
                for (std::size_t k = 0; k < nc; ++k)
                    y[s].middleCols(k * nb, nb) =
                        (y[s].middleCols(k * nb, nb) * b.D[g].transpose()).eval();
                y[s] = (y[s].reshaped(na * nb, nc) * c.D[g].transpose())
                           .eval()
                           .reshaped(na, nb * nc)
                           .eval();
            }
            F += y[0].cwiseProduct(y[1]).reshaped();
        }
        return F / double(a.D.size());
    }

    const Representation& scalar()
    {
        static const Representation x = [] {
            std::mt19937 rng(1);
            return make_representation({{0}}, rng);
        }();
        return x;
    }

    // all levels of any use in a test
    const std::vector<std::vector<int>> LEVELS = {
        {0}, {2}, {1}, {3}, {0}, {2}, {1, 0}, {3}};
}

BOOST_AUTO_TEST_SUITE(levels)

BOOST_AUTO_TEST_CASE(single)
{
    const std::vector<Level> levels = single_orbitals(5);
    BOOST_TEST(levels.size() == 5);
    const std::vector<OccupiedPair> pairs = distinct_pairs({levels});
    BOOST_TEST(pairs.size() == 15);
    std::set<std::pair<std::size_t, std::size_t>> found;
    for (const OccupiedPair& p : pairs) {
        BOOST_TEST(p.weight == 1);
        found.insert(std::minmax(p.i, p.j));
    }
    BOOST_TEST(found.size() == 15);

    std::set<std::array<std::size_t, 3>> triples;
    for (const OccupiedTriple& t : distinct_triples(levels)) {
        BOOST_TEST((t.i >= t.j && t.j >= t.k));
        BOOST_TEST(t.weight == (t.i == t.k                 ? 1
                                : t.i == t.j || t.j == t.k ? 3
                                                           : 6));
        triples.insert({t.i, t.j, t.k});
    }
    BOOST_TEST(triples.size() == 35);
}

BOOST_AUTO_TEST_CASE(pairs)
{
    std::mt19937 rng(2);
    const std::array<Representation, 2> r = {
        make_representation(LEVELS, rng),
        make_representation({{3}, {0}, {1}, {0, 2}, {2}}, rng)};

    // one kind of orbitals, and two
    for (std::size_t no_kinds = 1; no_kinds <= 2; ++no_kinds) {
        double expected = 0, all = 0;
        Eigen::MatrixXd F[2][2];
        std::vector<std::vector<Level>> levels;
        for (std::size_t a = 0; a < no_kinds; ++a) {
            levels.push_back(r[a].levels);
            for (std::size_t b = 0; b <= a; ++b) {
                F[a][b] = random_invariant(r[a], r[b], scalar(), rng)
                              .reshaped(r[a].n(), r[b].n());
                if (a == b)
                    F[a][a] = (F[a][a] + F[a][a].transpose()).eval();
                F[b][a] = F[a][b].transpose();
                expected += F[a][b].sum();
                all += a == b ? r[a].n() * (r[a].n() + 1) / 2 : r[a].n() * r[b].n();
            }
        }

        const std::vector<OccupiedPair> pairs = distinct_pairs(levels);
        double sum = 0, weight = 0, largest = 0;
        std::set<std::pair<std::size_t, std::size_t>> first;
        for (std::size_t n = 0; n < pairs.size(); ++n) {
            const OccupiedPair& p = pairs[n];
            // ij and ji are one pair
            const bool both = p.kind_i == p.kind_j && p.i != p.j;
            sum += p.weight * (both ? 2 : 1) * F[p.kind_i][p.kind_j](p.i, p.j);
            weight += p.weight;
            largest = std::max(largest, p.weight);
            // the same i, and then the same kind of j, are together
            const bool new_i = n == 0 || pairs[n - 1].kind_i != p.kind_i ||
                               pairs[n - 1].i != p.i;
            if (new_i)
                BOOST_TEST(first.insert({p.kind_i, p.i}).second);
            else
                BOOST_TEST(pairs[n - 1].kind_j <= p.kind_j);
        }
        BOOST_TEST(sum == expected, boost::test_tools::tolerance(1e-11));
        BOOST_TEST(weight == all);
        BOOST_TEST(largest == 3);

        // each two levels need as many pairs as the less degenerate has
        // orbitals, or all if they are not irreducible
        std::vector<const Level*> x;
        for (const std::vector<Level>& l : levels)
            for (const Level& y : l)
                x.push_back(&y);
        std::size_t expected_no_pairs = 0;
        for (std::size_t a = 0; a < x.size(); ++a)
            for (std::size_t b = 0; b <= a; ++b) {
                const std::size_t na = x[a]->orbitals.size();
                const std::size_t nb = x[b]->orbitals.size();
                expected_no_pairs +=
                    a == b && !x[a]->irreducible
                        ? na * (na + 1) / 2
                        : na * nb / std::max(x[a]->multiplicity(),
                                             x[b]->multiplicity());
            }
        BOOST_TEST(pairs.size() == expected_no_pairs);
    }
}

BOOST_AUTO_TEST_CASE(triples)
{
    std::mt19937 rng(3);
    const Representation r = make_representation(LEVELS, rng);
    const std::size_t n = r.n();
    const Eigen::VectorXd x = random_invariant(r, r, r, rng);
    const auto F = [&](std::size_t i, std::size_t j, std::size_t k) {
        return x(i + n * (j + n * k));
    };
    double sum = 0, weight = 0;
    std::set<std::array<std::size_t, 3>> found;
    const std::vector<OccupiedTriple> triples = distinct_triples(r.levels);
    for (const OccupiedTriple& t : triples) {
        const auto& [i, j, k, w] = t;
        BOOST_TEST((i >= j && j >= k));
        BOOST_TEST(found.insert({i, j, k}).second);
        weight += w;
        sum += w * (F(i, j, k) + F(j, k, i) + F(k, i, j) + F(j, i, k) +
                    F(i, k, j) + F(k, j, i));
    }
    BOOST_TEST(sum == 6 * x.sum(), boost::test_tools::tolerance(1e-11));
    BOOST_TEST(weight == double(n * n * n));
    BOOST_TEST(triples.size() < 0.6 * n * (n + 1) * (n + 2) / 6);
}

namespace {
    typedef std::vector<Eigen::VectorXd> Coordinates;

    Eigen::VectorXd xyz(double x, double y, double z)
    {
        return Eigen::VectorXd{{x, y, z}};
    }

    std::shared_ptr<core::System> make_system(const std::vector<std::string>& symbols,
                                              const Coordinates& coords)
    {
        std::stringstream basis("BASIS=\"test\" \n"
                                "C     0 \n"
                                "S   1   1.00 \n"
                                "      3.5000000              1.0000000 \n"
                                "SP   1   1.00 \n"
                                "      0.6000000              1.0000000              1.0000000 \n"
                                "D   1   1.00 \n"
                                "      0.9000000              1.0000000 \n"
                                "****\n"
                                "H     0 \n"
                                "S   1   1.00 \n"
                                "      0.6000000              1.0000000 \n"
                                "P   1   1.00 \n"
                                "      0.7000000              1.0000000 \n"
                                "****\n");
        std::vector<std::string> labels;
        for (std::size_t a = 0; a < symbols.size(); ++a)
            labels.push_back(symbols[a] + std::to_string(a + 1));
        const std::shared_ptr<core::System> system =
            create_simple_system(symbols, coords, labels, basis);
        for (std::size_t a = 0; a < system->atoms.size(); ++a)
            for (unsigned j = 0; j < 3; ++j)
                system->atoms[a]->coords[j] =
                    system->symmetry_info->symmetrized_coords()(a, j);
        system->basis_set.overlap_matrix = std::make_unique<Eigen::MatrixXd>(
            gto::OS1OneElectronIntegralEngineFactory(1e-14)
                .make(system)
                ->overlap_matrix());
        system->scf_symmetry =
            core::SymmetryData::create(*system, core::SymmetryData::Level::full);
        return system;
    }

    // Orthonormal orbitals with the symmetry of the molecule: the
    // eigenvectors of the overlap matrix, by irrep of the abelian subgroup,
    // with some function of the eigenvalues as their energies
    struct Molecule {
        std::shared_ptr<core::System> system;
        Eigen::VectorXd e;
        Eigen::MatrixXd C;
        std::vector<std::size_t> sizes; // of the levels, the lowest first
    };

    Molecule make_molecule(const std::vector<std::string>& symbols,
                           const Coordinates& coords)
    {
        Molecule m;
        m.system = make_system(symbols, coords);
        const core::SymmetryData& sd = *m.system->scf_symmetry;
        const Eigen::MatrixXd& S = *m.system->basis_set.overlap_matrix;
        std::vector<std::pair<double, Eigen::VectorXd>> all;
        for (std::size_t g = 0; g < sd.no_irreps(); ++g) {
            const Eigen::MatrixXd U = sd.so_basis(g).toDense();
            const Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> solver(
                U.transpose() * S * U);
            for (Eigen::Index k = 0; k < U.cols(); ++k) {
                const double s = solver.eigenvalues()(k);
                all.emplace_back(-s, U * solver.eigenvectors().col(k) / std::sqrt(s));
            }
        }
        std::sort(all.begin(), all.end(), [](const auto& x, const auto& y) {
            return x.first < y.first;
        });
        m.e.resize(all.size());
        m.C.resize(S.rows(), all.size());
        for (std::size_t k = 0; k < all.size(); ++k) {
            m.e(k) = all[k].first;
            m.C.col(k) = all[k].second;
            if (k > 0 && m.e(k) - m.e(k - 1) < 1e-9)
                m.sizes.back() += 1;
            else
                m.sizes.push_back(1);
        }
        return m;
    }

    std::optional<std::vector<Level>> find_levels(const Molecule& m,
                                                  std::size_t no_occ,
                                                  std::size_t no_frozen = 0,
                                                  std::size_t no_deleted = 0)
    {
        const boost::mpi::communicator comm;
        const Orbitals orbitals = make_orbitals(
            comm, *m.system, m.e, m.C, no_occ, no_frozen, no_deleted);
        BOOST_TEST(orbitals.symmetry == m.system->scf_symmetry.get());
        const auto levels = occupied_levels(comm, *m.system, orbitals);
        if (levels) {
            // each orbital is in one level, with those of its energy
            std::set<std::size_t> found;
            for (const Level& l : *levels)
                for (const std::size_t i : l.orbitals) {
                    BOOST_TEST(found.insert(i).second);
                    BOOST_TEST(std::abs(orbitals.e_occupied(i) -
                                        orbitals.e_occupied(l.orbitals[0])) < 1e-9);
                }
            BOOST_TEST(found.size() == no_occ - no_frozen);
        }
        return levels;
    }

    std::vector<std::size_t> sorted_sizes(const std::vector<Level>& levels)
    {
        std::vector<std::size_t> x;
        for (const Level& l : levels)
            x.push_back(l.orbitals.size());
        std::sort(x.begin(), x.end());
        return x;
    }
}

BOOST_AUTO_TEST_CASE(molecules)
{
    const double a = 1.19;
    std::vector<Molecule> ms;
    // Td and D6h, the largest degeneracies of which are 3 and 2
    ms.push_back(make_molecule({"C", "H", "H", "H", "H"},
                               {xyz(0, 0, 0), xyz(a, a, a), xyz(a, -a, -a),
                                xyz(-a, a, -a), xyz(-a, -a, a)}));
    std::vector<std::string> symbols;
    Coordinates ring;
    for (const double r : {2.64, 4.68})
        for (int k = 0; k < 6; ++k) {
            symbols.push_back(r < 3 ? "C" : "H");
            ring.push_back(xyz(r * std::cos(k * M_PI / 3), r * std::sin(k * M_PI / 3), 0));
        }
    ms.push_back(make_molecule(symbols, ring));

    for (std::size_t n = 0; n < ms.size(); ++n) {
        const Molecule& m = ms[n];
        BOOST_TEST_CONTEXT("molecule " << n)
        {
            BOOST_REQUIRE(m.system->scf_symmetry->full_group());
            const std::size_t max_size = n == 0 ? 3 : 2;
            BOOST_TEST(*std::max_element(m.sizes.begin(), m.sizes.end()) == max_size);

            // the first few levels are occupied, the last two deleted
            std::size_t no_occ = 0, no_levels = 0;
            while (no_levels < m.sizes.size() / 2)
                no_occ += m.sizes[no_levels++];
            const std::size_t last = m.sizes.back() + m.sizes[m.sizes.size() - 2];
            for (const std::size_t no_frozen_levels : {0, 1, 3}) {
                std::size_t no_frozen = 0;
                for (std::size_t l = 0; l < no_frozen_levels; ++l)
                    no_frozen += m.sizes[l];
                const auto levels = find_levels(m, no_occ, no_frozen, last);
                BOOST_REQUIRE(bool(levels));
                std::vector<std::size_t> expected(m.sizes.begin() + no_frozen_levels,
                                                  m.sizes.begin() + no_levels);
                std::sort(expected.begin(), expected.end());
                BOOST_TEST(sorted_sizes(*levels) == expected,
                           boost::test_tools::per_element());
                for (const Level& l : *levels)
                    BOOST_TEST(l.irreducible);
            }

            // a level that is only partly occupied, frozen or deleted
            std::size_t first = 0, level = 0;
            while (m.sizes[level] == 1)
                first += m.sizes[level++];
            BOOST_TEST(!find_levels(m, first + 1));
            BOOST_TEST(!find_levels(m, no_occ, first + 1));
            first = m.e.size();
            level = m.sizes.size();
            while (m.sizes[level - 1] == 1)
                first -= m.sizes[--level];
            BOOST_TEST(!find_levels(m, no_occ, 0, m.e.size() - first + 1));

            // without the whole point group
            Molecule m1 = m;
            m1.system->scf_symmetry = core::SymmetryData::abelian(*m.system);
            BOOST_TEST(!find_levels(m1, no_occ));
            m1.system->scf_symmetry = core::SymmetryData::create(
                *m.system, core::SymmetryData::Level::full);
        }
    }

    // Orbitals of the same irrep of the abelian subgroup, but of different
    // levels, are mixed: a little, or completely, with the same energy
    const Molecule& m = ms[1];
    const std::vector<std::size_t> irreps =
        m.system->scf_symmetry->orbital_irreps(m.C);
    std::size_t p = 0, q = 0, no_occ = 0;
    std::vector<std::size_t> level_of;
    for (std::size_t l = 0; l < m.sizes.size(); ++l)
        level_of.insert(level_of.end(), m.sizes[l], l);
    const auto degenerate = [&](std::size_t i) { return m.sizes[level_of[i]] > 1; };
    [&] {
        for (p = 0; p < irreps.size(); ++p)
            for (q = 0; q < p; ++q)
                if (irreps[p] == irreps[q] && degenerate(p) && !degenerate(q))
                    return;
    }();
    BOOST_REQUIRE(p < irreps.size());
    while (no_occ <= p || level_of[no_occ] == level_of[no_occ - 1])
        ++no_occ;
    for (const bool same_energy : {false, true}) {
        Molecule x = m;
        const double angle = same_energy ? 0.7 : 1e-4;
        x.C.col(p) = std::cos(angle) * m.C.col(p) + std::sin(angle) * m.C.col(q);
        x.C.col(q) = std::cos(angle) * m.C.col(q) - std::sin(angle) * m.C.col(p);
        if (same_energy)
            for (std::size_t i = 0; i < irreps.size(); ++i)
                if (level_of[i] == level_of[p])
                    x.e(i) = m.e(q);
        const auto levels = find_levels(x, no_occ);
        BOOST_TEST(bool(levels) == same_energy);
        if (levels) {
            std::size_t no_reducible = 0;
            for (const Level& l : *levels)
                if (!l.irreducible) {
                    ++no_reducible;
                    BOOST_TEST(l.orbitals.size() == 3);
                    BOOST_TEST(l.multiplicity() == 1);
                }
            BOOST_TEST(no_reducible == 1);
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()
