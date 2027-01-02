/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks core::SymmetryData, the symmetry the SCF uses, on molecules of
// several point groups, each in its standard frame:
// - its elements act on the AOs as a representation, and leave the
//   overlap and kinetic-energy matrices invariant;
// - the SOs form an orthogonal matrix and transform by the characters;
// - core::orthonormal_basis in symmetry blocks is orthonormal;
// - the blocked scf::LinIndDiagonalizeFockMatrix gives the same orbital
//   energies as the plain one for an invariant Fock matrix, and orbitals
//   that each belong to one irrep;
// - the cases where symmetry must not be used are refused;
// - the images of the unique points of a grid are its points, and the
//   exchange-correlation energies and matrices from them those of the whole
//   grid, for densities invariant under G, H or neither.
// - core::restore_symmetry removes the rounding errors of a density, not a
//   broken symmetry.
// - core::SymmetricShellPairs closes the significant shell pairs under the
//   group, and its distinct quartets, with their weights, stand for every
//   quartet of the pairs exactly once.
// - the skeleton J and K of the distinct quartets equal those of all the
//   quartets for invariant densities, and the builders fall back to all
//   the quartets for densities that are not.
// - the whole point group G acts on the AOs (up to g functions) as an
//   orthogonal representation that leaves S and T invariant, and its
//   average by the cosets of H is the plain average;
// - the pairs, the distinct quartets and the skeleton J and K work for G
//   as for H, and the builders reduce with G, H or nothing, as the
//   densities allow.
// - core::ao_rotation turns the overlap and kinetic-energy matrices with
//   the molecule.
// - scf::SCF::mo_irreps gives the irrep of each MO of an SCF.
// - matrices and orbitals are assigned to the irreps of H, and the J and K
//   of densities of any irrep, as those of a linear response, are built
//   from the distinct quartets of H; those of densities with parts in
//   several irreps are not.
// - core::MatrixSymmetry gives the irrep of G of a matrix, also of one of
//   a degenerate irrep.
// - core::GradientSymmetry finds the operations that leave the density of
//   a state unchanged, and gives the gradient on all the atoms.
// - the two-electron gradients of the ground and of excited states from one
//   quartet of each orbit equal those of all the quartets.

#include <boost/test/unit_test.hpp>

#include <array>
#include <cmath>
#include <cstdint>
#include <set>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

#include <Eigen/Geometry>

#include "core_kit/ao_symmetry.hpp"
#include "core_kit/core_kit.hpp"
#include "core_kit/gradient_symmetry.hpp"
#include "core_kit/mo_symmetry.hpp"
#include "core_kit/orthonormal_basis.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "core_kit/symmetric_shell_pairs.hpp"
#include "core_kit/symmetry_data.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/fock_matrix_generator.hpp"
#include "core_kit/significant_shell_quartet_index_generator.hpp"
#include "grid_kit/grid_factory.hpp"
#include "gto_kit/default_integral_engines.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_integral_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "gto_kit/symmetric_xc_integral_engine.hpp"
#include "gto_kit/xc_integral_engine_factory.hpp"
#include "scf_kit/convergence_accelerators.hpp"
#include "scf_kit/diagonalize_fock_matrix.hpp"
#include "scf_kit/rhf.hpp"
#include "scf_kit/uhf.hpp"
#include "symmetry_kit/symmetry_info.hpp"
#include "td_kit/excited_state_gradient.hpp"
#include "test_systems.hpp"
#include "xc_kit/xc_methods.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    // s, sp and d to max_l (f or g) shells on the heavy atoms, s and p
    // on hydrogen
    std::string basis_entry(const std::string& symbol, unsigned max_l = 3)
    {
        std::ostringstream b;
        b << symbol << "     0 \n";
        if (symbol == "H") {
            b << "S   2   1.00 \n"
              << "      5.0000000              0.3000000 \n"
              << "      0.8000000              0.8000000 \n"
              << "S   1   1.00 \n"
              << "      0.2000000              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      0.7000000              1.0000000 \n";
        } else {
            b << "S   3   1.00 \n"
              << "     90.0000000              0.1500000 \n"
              << "     14.0000000              0.5000000 \n"
              << "      3.5000000              0.5000000 \n"
              << "SP   1   1.00 \n"
              << "      0.6000000              1.0000000              1.0000000 \n"
              << "D   1   1.00 \n"
              << "      0.9000000              1.0000000 \n";
            if (max_l >= 3)
                b << "F   1   1.00 \n"
                  << "      1.1000000              1.0000000 \n";
            if (max_l >= 4)
                b << "G   1   1.00 \n"
                  << "      1.3000000              1.0000000 \n";
        }
        b << "****\n";
        return b.str();
    }

    struct Molecule {
        std::string name;
        std::string abelian_subgroup;
        std::vector<std::string> symbols;
        std::vector<Eigen::VectorXd> coords; // bohr
        // the point group the SCF may reduce with
        std::string point_group = "";
    };

    Eigen::VectorXd xyz(double x, double y, double z)
    {
        return Eigen::VectorXd{{x, y, z}};
    }

    // n atoms of one kind on a circle of radius r in the plane z, the
    // first one on the x axis
    void ring(Molecule& m, const std::string& symbol, unsigned n, double r,
              double z = 0, double phase = 0)
    {
        for (unsigned k = 0; k < n; ++k) {
            const double phi = phase + 2 * M_PI * k / n;
            m.symbols.push_back(symbol);
            m.coords.push_back(xyz(r * std::cos(phi), r * std::sin(phi), z));
        }
    }

    std::vector<Molecule> molecules()
    {
        std::vector<Molecule> ms;

        ms.push_back({"water", "C2v", {"O", "H", "H"},
                      {xyz(0, 0, 0), xyz(0, 1.43, 1.11), xyz(0, -1.43, 1.11)}, "C2v"});

        Molecule nh3{"ammonia", "Cs", {"N"}, {xyz(0, 0, 0.13)}, "C3v"};
        ring(nh3, "H", 3, 1.77, -0.6);
        ms.push_back(nh3);

        Molecule bf3{"BF3", "C2v", {"B"}, {xyz(0, 0, 0)}, "D3h"};
        ring(bf3, "F", 3, 2.48);
        ms.push_back(bf3);

        const double a = 1.19;
        ms.push_back({"methane", "D2", {"C", "H", "H", "H", "H"},
                      {xyz(0, 0, 0), xyz(a, a, a), xyz(a, -a, -a),
                       xyz(-a, a, -a), xyz(-a, -a, a)}, "Td"});

        ms.push_back({"ethylene", "D2h", {"C", "C", "H", "H", "H", "H"},
                      {xyz(1.26, 0, 0), xyz(-1.26, 0, 0), xyz(2.33, 1.75, 0),
                       xyz(2.33, -1.75, 0), xyz(-2.33, 1.75, 0),
                       xyz(-2.33, -1.75, 0)}, "D2h"});

        Molecule benzene{"benzene", "D2h", {}, {}, "D6h"};
        ring(benzene, "C", 6, 2.64);
        ring(benzene, "H", 6, 4.68);
        ms.push_back(benzene);

        ms.push_back({"CO2", "D2h", {"C", "O", "O"},
                      {xyz(0, 0, 0), xyz(0, 0, 2.2), xyz(0, 0, -2.2)}, "D4h"});

        return ms;
    }

    // molecules of larger point groups, for G only
    std::vector<Molecule> more_molecules()
    {
        std::vector<Molecule> ms;

        const double f = 2.95;
        ms.push_back({"SF6", "D2h", {"S", "F", "F", "F", "F", "F", "F"},
                      {xyz(0, 0, 0), xyz(f, 0, 0), xyz(-f, 0, 0), xyz(0, f, 0),
                       xyz(0, -f, 0), xyz(0, 0, f), xyz(0, 0, -f)}, "Oh"});

        // staggered
        Molecule ethane{"ethane", "C2h", {"C", "C"}, {xyz(0, 0, 1.445), xyz(0, 0, -1.445)}, "D3d"};
        ring(ethane, "H", 3, 1.92, 2.13);
        ring(ethane, "H", 3, 1.92, -2.13, M_PI / 3);
        ms.push_back(ethane);

        // eclipsed rings about an iron atom
        Molecule fe{"Fe(C5)2", "C2v", {"Fe"}, {xyz(0, 0, 0)}, "D5h"};
        ring(fe, "C", 5, 2.29, 3.14);
        ring(fe, "C", 5, 2.29, -3.14);
        ms.push_back(fe);

        // a dodecahedron
        Molecule c20{"C20", "D2h", {}, {}, "Ih"};
        const double phi = (1 + std::sqrt(5.0)) / 2;
        const double s = 2.217;
        for (int i : {-1, 1})
            for (int j : {-1, 1}) {
                for (int k : {-1, 1})
                    c20.coords.push_back(s * xyz(i, j, k));
                c20.coords.push_back(s * xyz(0, i / phi, j * phi));
                c20.coords.push_back(s * xyz(i / phi, j * phi, 0));
                c20.coords.push_back(s * xyz(i * phi, 0, j / phi));
            }
        c20.symbols.assign(20, "C");
        ms.push_back(c20);

        return ms;
    }

    // the system in the standard frame of its point group, as
    // niedoida::update_symmetry_info leaves it
    std::shared_ptr<core::System> create_system(const Molecule& m, unsigned max_l = 3)
    {
        std::stringstream basis;
        basis << "BASIS=\"test\" \n";
        std::vector<std::string> done;
        for (const std::string& s : m.symbols)
            if (std::find(done.begin(), done.end(), s) == done.end()) {
                basis << basis_entry(s, max_l);
                done.push_back(s);
            }
        std::vector<std::string> labels;
        for (std::size_t a = 0; a < m.symbols.size(); ++a)
            labels.push_back(m.symbols[a] + std::to_string(a + 1));

        std::shared_ptr<core::System> system =
            create_simple_system(m.symbols, m.coords, labels, basis);
        for (std::size_t a = 0; a < system->atoms.size(); ++a)
            for (unsigned j = 0; j < 3; ++j)
                system->atoms[a]->coords[j] =
                    system->symmetry_info->symmetrized_coords()(a, j);
        return system;
    }

    Eigen::MatrixXd random_symmetric(std::size_t n, std::mt19937& rng)
    {
        std::uniform_real_distribution<double> u(-1, 1);
        Eigen::MatrixXd A(n, n);
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j <= i; ++j)
                A(i, j) = A(j, i) = u(rng);
        return A;
    }

    // the SOs of all the irreps, side by side
    Eigen::MatrixXd all_sos(const core::SymmetryData& sd)
    {
        Eigen::MatrixXd U(sd.no_aos(), 0);
        for (std::size_t g = 0; g < sd.no_irreps(); ++g) {
            const Eigen::MatrixXd U_g = sd.so_basis(g).toDense();
            Eigen::MatrixXd V(U.rows(), U.cols() + U_g.cols());
            V << U, U_g;
            U = V;
        }
        return U;
    }

    // The integrals of a molecule turned as a whole, by a rotation with and
    // without an inversion, are those of the molecule with the AOs turned
    void test_ao_rotation()
    {
        const Eigen::Matrix3d turn =
            (Eigen::AngleAxisd(0.7, Eigen::Vector3d(1, -2, 0.5).normalized()) *
             Eigen::AngleAxisd(2.1, Eigen::Vector3d::UnitX())).toRotationMatrix();
        for (const Molecule& m : molecules()) {
            for (const Eigen::Matrix3d& op : {turn, Eigen::Matrix3d(-turn)}) {
                BOOST_TEST_CONTEXT(m.name)
                {
                    const std::shared_ptr<core::System> system = create_system(m);
                    const auto integrals = [&system] {
                        const auto one_e =
                            gto::OS1OneElectronIntegralEngineFactory(1e-14).make(system);
                        return std::array<Eigen::MatrixXd, 2>{one_e->overlap_matrix(),
                                                              one_e->kinetic_matrix()};
                    };
                    const std::array<Eigen::MatrixXd, 2> before = integrals();
                    const Eigen::MatrixXd D = core::ao_rotation(*system, op);
                    for (auto& atom : system->atoms)
                        atom->coords = (op * atom->coords).eval();
                    const std::array<Eigen::MatrixXd, 2> after = integrals();
                    for (std::size_t i = 0; i < 2; ++i)
                        BOOST_TEST((D * before[i] * D.transpose() - after[i])
                                       .cwiseAbs().maxCoeff() < 1e-10);
                }
            }
        }
    }

    void test_representation()
    {
        std::mt19937 rng(7);
        for (const Molecule& m : molecules()) {
            BOOST_TEST_CONTEXT(m.name)
            {
                const std::shared_ptr<core::System> system = create_system(m);
                std::string why;
                const std::shared_ptr<const core::SymmetryData> sd =
                    core::SymmetryData::abelian(*system, &why);
                BOOST_REQUIRE_MESSAGE(sd, why);
                BOOST_TEST(sd->group_name() == m.abelian_subgroup);
                BOOST_TEST((sd->signs(0) == Eigen::Vector3i::Ones()));

                // R(h1) R(h2) = R(h1 h2)
                const Eigen::MatrixXd A = random_symmetric(sd->no_aos(), rng);
                for (std::size_t h1 = 0; h1 < sd->order(); ++h1)
                    for (std::size_t h2 = 0; h2 < sd->order(); ++h2) {
                        const Eigen::Vector3i s = sd->signs(h1).cwiseProduct(sd->signs(h2));
                        std::size_t h3 = 0;
                        while (sd->signs(h3) != s)
                            ++h3;
                        BOOST_REQUIRE(h3 < sd->order());
                        const double d = (sd->apply(h1, sd->apply(h2, A)) -
                                          sd->apply(h3, A)).cwiseAbs().maxCoeff();
                        BOOST_TEST(d == 0.0);
                    }

                // the average is invariant, and a projection
                const Eigen::MatrixXd B = sd->symmetrize(A);
                BOOST_TEST(sd->asymmetry(B) < 1e-15);
                BOOST_TEST(sd->is_invariant(B));
                BOOST_TEST(!sd->is_invariant(A));
                BOOST_TEST((sd->symmetrize(B) - B).cwiseAbs().maxCoeff() < 1e-15);

                // S and T are invariant
                const auto one_e = gto::OS1OneElectronIntegralEngineFactory(1e-14).make(system);
                const Eigen::MatrixXd& S = one_e->overlap_matrix();
                const Eigen::MatrixXd& T = one_e->kinetic_matrix();
                BOOST_TEST(sd->asymmetry(S) < 1e-12);
                BOOST_TEST(sd->asymmetry(T) < 1e-11);
            }
        }
    }

    void test_symmetry_orbitals()
    {
        for (const Molecule& m : molecules()) {
            BOOST_TEST_CONTEXT(m.name)
            {
                const std::shared_ptr<core::System> system = create_system(m);
                const std::shared_ptr<const core::SymmetryData> sd =
                    core::SymmetryData::abelian(*system);
                BOOST_REQUIRE(sd);
                BOOST_TEST(sd->no_irreps() == sd->order());
                BOOST_TEST(sd->irrep_label(0) == "1");

                // orthogonal and complete
                const Eigen::MatrixXd U = all_sos(*sd);
                BOOST_REQUIRE(std::size_t(U.cols()) == sd->no_aos());
                const std::size_t n = sd->no_aos();
                BOOST_TEST((U.transpose() * U - Eigen::MatrixXd::Identity(n, n))
                               .cwiseAbs().maxCoeff() < 1e-14);

                // R(h) U_g = chi_g(h) U_g
                for (std::size_t g = 0; g < sd->no_irreps(); ++g) {
                    const Eigen::MatrixXd U_g = sd->so_basis(g).toDense();
                    for (std::size_t h = 0; h < sd->order(); ++h) {
                        Eigen::MatrixXd RU = Eigen::MatrixXd::Zero(n, U_g.cols());
                        for (std::size_t mu = 0; mu < n; ++mu)
                            RU.row(sd->ao_image(h, mu)) = sd->ao_sign(h, mu) * U_g.row(mu);
                        BOOST_TEST((RU - sd->character(g, h) * U_g).cwiseAbs().maxCoeff() == 0.0);
                    }
                }
            }
        }
    }

    // The same for another basis set, with the symmetry data of the first one
    void test_other_basis_set()
    {
        for (const Molecule& m : molecules()) {
            BOOST_TEST_CONTEXT(m.name)
            {
                const std::shared_ptr<core::System> system = create_system(m);
                const std::shared_ptr<const core::SymmetryData> sd =
                    core::SymmetryData::abelian(*system);
                BOOST_REQUIRE(sd);
                BOOST_TEST(sd->subgroup().same_shells_on_images(system->basis_set));
                // with g shells
                const std::shared_ptr<core::System> other = create_system(m, 4);
                BOOST_TEST(sd->subgroup().same_shells_on_images(other->basis_set));
                const std::optional<core::BasisSetSymmetry> s =
                    sd->basis_set_symmetry(*system, other->basis_set);
                BOOST_REQUIRE(s.has_value());
                const Eigen::MatrixXd S =
                    gto::OS1OneElectronIntegralEngineFactory(1e-14).make(other)->overlap_matrix();
                const std::size_t n = S.rows();
                BOOST_TEST(n > sd->no_aos());

                // the overlap matrix is invariant
                for (std::size_t h = 0; h < sd->order(); ++h) {
                    double max = 0;
                    for (std::size_t mu = 0; mu < n; ++mu)
                        for (std::size_t nu = 0; nu < n; ++nu)
                            max = std::max(max,
                                           std::abs(s->sign[h][mu] * s->sign[h][nu] *
                                                        S(s->image[h][mu], s->image[h][nu]) -
                                                    S(mu, nu)));
                    BOOST_TEST(max < 1e-12);
                }

                // the SOs are orthogonal and complete, and the overlap
                // matrix does not mix the irreps
                std::size_t no_sos = 0;
                for (std::size_t g = 0; g < sd->no_irreps(); ++g) {
                    const Eigen::MatrixXd U = s->so_basis[g].toDense();
                    no_sos += U.cols();
                    if (U.cols() == 0)
                        continue;
                    BOOST_TEST((U.transpose() * U - Eigen::MatrixXd::Identity(U.cols(), U.cols()))
                                   .cwiseAbs().maxCoeff() < 1e-14);
                    for (std::size_t h = 0; h < g; ++h) {
                        const Eigen::MatrixXd V = s->so_basis[h].toDense();
                        if (V.cols() == 0)
                            continue;
                        BOOST_TEST((U.transpose() * V).cwiseAbs().maxCoeff() < 1e-14);
                        BOOST_TEST((U.transpose() * S * V).cwiseAbs().maxCoeff() < 1e-11);
                    }
                }
                BOOST_TEST(no_sos == n);

                // atoms related by symmetry with different shells
                if (m.name == "water") {
                    other->basis_set.atomic_basis_sets()[1]->add_valence_shell().fill(
                        {0}, Eigen::VectorXd::Constant(1, 0.1),
                        Eigen::MatrixXd::Constant(1, 1, 1.0));
                    BOOST_TEST(!sd->basis_set_symmetry(*system, other->basis_set).has_value());
                    BOOST_TEST(!sd->subgroup().same_shells_on_images(other->basis_set));
                }
            }
        }
    }

    void test_blocked_diagonalization()
    {
        std::mt19937 rng(11);
        for (const Molecule& m : molecules()) {
            BOOST_TEST_CONTEXT(m.name)
            {
                const std::shared_ptr<core::System> system = create_system(m);
                const std::shared_ptr<const core::SymmetryData> sd =
                    core::SymmetryData::abelian(*system);
                BOOST_REQUIRE(sd);
                const auto one_e = gto::OS1OneElectronIntegralEngineFactory(1e-14).make(system);
                const Eigen::MatrixXd S = sd->symmetrize(one_e->overlap_matrix());
                const std::size_t n = S.rows();

                const core::OrthonormalBasis plain = core::orthonormal_basis(S, 1e-8);
                const core::OrthonormalBasis blocked = core::orthonormal_basis(S, 1e-8, sd.get());
                BOOST_TEST(plain.block_sizes.empty());
                BOOST_TEST(blocked.block_sizes.size() == sd->no_irreps());
                BOOST_TEST(blocked.vectors.cols() == plain.vectors.cols());
                const Eigen::MatrixXd& B = blocked.vectors;
                BOOST_TEST((B.transpose() * S * B -
                            Eigen::MatrixXd::Identity(B.cols(), B.cols()))
                               .cwiseAbs().maxCoeff() < 1e-10);

                // an invariant Fock matrix: kinetic energy plus a random
                // invariant part
                const Eigen::MatrixXd F =
                    sd->symmetrize(one_e->kinetic_matrix() + 0.1 * random_symmetric(n, rng));

                Eigen::MatrixXd C1, C2;
                Eigen::VectorXd e1, e2;
                scf::LinIndDiagonalizeFockMatrix(plain.vectors)(F, C1, e1);
                const scf::LinIndDiagonalizeFockMatrix d(B, blocked.block_sizes);
                d(F, C2, e2);
                BOOST_REQUIRE(e1.size() == e2.size());
                BOOST_TEST((e1 - e2).cwiseAbs().maxCoeff() < 1e-10 * e1.cwiseAbs().maxCoeff());
                for (Eigen::Index k = 1; k < e2.size(); ++k)
                    BOOST_TEST(e2(k - 1) <= e2(k));
                BOOST_TEST((C2.transpose() * S * C2 -
                            Eigen::MatrixXd::Identity(C2.cols(), C2.cols()))
                               .cwiseAbs().maxCoeff() < 1e-10);
                BOOST_TEST((C2.transpose() * F * C2 - Eigen::MatrixXd(e2.asDiagonal()))
                               .cwiseAbs().maxCoeff() < 1e-9 * e2.cwiseAbs().maxCoeff());

                // each orbital belongs to the irrep of its block: the
                // density of any set of orbitals is invariant
                BOOST_REQUIRE(d.mo_blocks().size() == std::size_t(C2.cols()));
                for (std::size_t no_occ : {std::size_t(1), std::size_t(5), std::size_t(n / 2)}) {
                    const Eigen::MatrixXd C_occ = C2.leftCols(no_occ);
                    const Eigen::MatrixXd P = C_occ * C_occ.transpose();
                    BOOST_TEST(sd->asymmetry(P) < 1e-13 * std::max(1.0, P.cwiseAbs().maxCoeff()));
                }
                for (Eigen::Index k = 0; k < C2.cols(); ++k) {
                    const std::size_t g = d.mo_blocks()[k];
                    BOOST_REQUIRE(g < sd->no_irreps());
                    for (std::size_t h = 0; h < sd->order(); ++h) {
                        Eigen::VectorXd Rc = Eigen::VectorXd::Zero(n);
                        for (std::size_t mu = 0; mu < n; ++mu)
                            Rc(sd->ao_image(h, mu)) = sd->ao_sign(h, mu) * C2(mu, k);
                        BOOST_TEST((Rc - sd->character(g, h) * C2.col(k)).cwiseAbs().maxCoeff() < 1e-12);
                    }
                }
            }
        }
    }

    void test_refusals()
    {
        const std::vector<Molecule> ms = molecules();
        std::string why;

        // no element besides E in the standard frame
        // (three atoms always lie in a mirror plane: four, not coplanar)
        Molecule c1{"C1", "", {"N", "C", "H", "H"},
                    {xyz(0.1, -0.2, 0.3), xyz(2.2, 0.4, -0.5), xyz(-0.9, 1.3, 0.8),
                     xyz(0.7, -1.6, -1.1)}};
        BOOST_TEST(!core::SymmetryData::abelian(*create_system(c1), &why));
        BOOST_TEST(why.find("besides E") != std::string::npos);

        // a uniform field
        std::shared_ptr<core::System> s = create_system(ms[0]);
        s->uniform_electric_field = xyz(0, 0, 0.01);
        why.clear();
        BOOST_TEST(!core::SymmetryData::abelian(*s, &why));
        BOOST_TEST(why.find("field") != std::string::npos);

        // external charges
        s = create_system(ms[0]);
        s->ext_chrgs.push_back(new core::Charge(Eigen::Vector3d(0, 0, 5), 1.0));
        why.clear();
        BOOST_TEST(!core::SymmetryData::abelian(*s, &why));
        BOOST_TEST(why.find("charges") != std::string::npos);

        // the input frame (use_input_coords)
        s = create_system(ms[0]);
        Eigen::MatrixXd coords(3, s->atoms.size());
        for (std::size_t a = 0; a < s->atoms.size(); ++a)
            coords.col(a) = s->atoms[a]->coords;
        s->symmetry_info.reset(new symmetry::NoneSymmetryInfo(coords));
        why.clear();
        BOOST_TEST(!core::SymmetryData::abelian(*s, &why));
        BOOST_TEST(why.find("input frame") != std::string::npos);
    }

    std::shared_ptr<const grid::GridFactory>
    grid_factory(grid::GridFactory::AngularGridType angular_grid_type,
                 const std::string& method = "svwn",
                 grid::GridFactory::GridType type = grid::GridFactory::PRUNED_GRID,
                 unsigned no_radial_points = 20)
    {
        return std::make_shared<const grid::GridFactory>(
            std::make_shared<gto::GTOValueEngineFactory>(),
            &gto::gto_shell_range,
            xc::find_xc_method(method)->functional,
            type,
            angular_grid_type,
            1e-4,
            no_radial_points,
            200);
    }

    // The points of grids, found by their coordinates.
    class PointFinder {
    public:
        explicit PointFinder(const core::Grid& grid)
        {
            for (std::size_t b = 0; b < grid.no_blocks(); ++b) {
                const std::shared_ptr<const core::Grid::Block> block = grid.get_block(b);
                for (std::size_t p = 0; p < block->size; ++p) {
                    const Eigen::Vector3d r = block->coords.col(p);
                    m_cells[cell(r)].push_back({r, block->weights(p), block->atom,
                                                block->no_atom_points});
                    m_size += 1;
                }
            }
        }

        struct Point {
            Eigen::Vector3d r;
            double w;
            std::size_t atom;
            std::size_t no_atom_points;
        };

        std::size_t size() const { return m_size; }

        // the points of the atom within 1e-9 of r
        std::vector<Point> find(const Eigen::Vector3d& r, std::size_t atom) const
        {
            std::vector<Point> found;
            const std::array<long, 3> c = cell(r);
            for (long x = c[0] - 1; x <= c[0] + 1; ++x)
                for (long y = c[1] - 1; y <= c[1] + 1; ++y)
                    for (long z = c[2] - 1; z <= c[2] + 1; ++z) {
                        const auto i = m_cells.find({x, y, z});
                        if (i == m_cells.end())
                            continue;
                        for (const Point& q : i->second)
                            if (q.atom == atom && (q.r - r).norm() < 1e-9)
                                found.push_back(q);
                    }
            return found;
        }

    private:
        static std::array<long, 3> cell(const Eigen::Vector3d& r)
        {
            return {std::lround(r(0) * 1e6), std::lround(r(1) * 1e6),
                    std::lround(r(2) * 1e6)};
        }

        std::map<std::array<long, 3>, std::vector<Point>> m_cells;
        std::size_t m_size = 0;
    };

    // The images of the unique points of a grid under the operations of its
    // symmetry are the points of the whole grid, each once, with an equal
    // share of the weight.
    void test_unique_points()
    {
        using core::Reduction;
        std::vector<Molecule> ms = molecules();
        for (const Molecule& m : more_molecules())
            ms.push_back(m);
        // the operations of G that permute the axes and reverse them
        const std::map<std::string, std::size_t> orders = {
            {"water", 4}, {"ammonia", 2}, {"BF3", 4}, {"methane", 24}, {"ethylene", 8},
            {"benzene", 8}, {"CO2", 16}, {"SF6", 48}, {"ethane", 4}, {"Fe(C5)2", 4},
            {"C20", 24}};

        for (const Molecule& m : ms) {
            const std::shared_ptr<core::System> system = create_system(m);
            system->scf_symmetry =
                core::SymmetryData::create(*system, core::SymmetryData::Level::full);
            BOOST_REQUIRE(system->scf_symmetry);
            const std::size_t h = system->scf_symmetry->order();

            for (const bool lebedev : {true, false}) {
                const std::shared_ptr<const grid::GridFactory> factory = grid_factory(
                    lebedev ? grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID
                            : grid::GridFactory::GAUSS_LEGENDRE_ANGULAR_GRID);
                BOOST_TEST(!factory->symmetry(*system, Reduction::none));
                const std::unique_ptr<core::Grid> whole = factory->make(system);
                const PointFinder points(*whole);

                for (const Reduction r : {Reduction::subgroup, Reduction::full}) {
                    // no G where it is H
                    if (!core::reduction_group(system->scf_symmetry.get(), r))
                        continue;
                    BOOST_TEST_CONTEXT(m.name << (lebedev ? ", Lebedev" : ", Gauss-Legendre")
                                              << (r == Reduction::full ? ", G" : ", H"))
                    {
                        const std::shared_ptr<const grid::GridSymmetry> symmetry =
                            factory->symmetry(*system, r);
                        BOOST_REQUIRE(symmetry);
                        const std::size_t order = symmetry->order();
                        BOOST_TEST(order == (r == Reduction::full && lebedev
                                                 ? orders.at(m.name)
                                                 : h));

                        const std::unique_ptr<core::Grid> unique =
                            factory->make(system, symmetry);
                        std::size_t no_images = 0, no_unique = 0, no_wrong = 0;
                        for (std::size_t b = 0; b < unique->no_blocks(); ++b) {
                            const auto block = unique->get_block(b);
                            for (std::size_t p = 0; p < block->size; ++p) {
                                no_unique += 1;
                                // the distinct images
                                std::vector<std::pair<Eigen::Vector3d, std::size_t>> images;
                                for (const auto& o : symmetry->operations()) {
                                    const Eigen::Vector3d x = o.matrix * block->coords.col(p);
                                    const std::size_t a = o.atom_image[block->atom];
                                    if (std::none_of(images.begin(), images.end(),
                                                     [&](const auto& i) {
                                                         return i.second == a &&
                                                                (i.first - x).norm() < 1e-9;
                                                     }))
                                        images.emplace_back(x, a);
                                }
                                no_images += images.size();
                                const std::vector<Eigen::Vector3d> others =
                                    symmetry->other_images(block->atom, block->coords.col(p));
                                no_wrong += others.size() + 1 != images.size();
                                for (const auto& [x, a] : images)
                                    no_wrong +=
                                        std::count_if(others.begin(), others.end(),
                                                      [&x](const Eigen::Vector3d& y) {
                                                          return (x - y).norm() < 1e-9;
                                                      }) !=
                                        ((x - block->coords.col(p)).norm() < 1e-9 ? 0 : 1);
                                const double w = block->weights(p) / double(images.size());
                                for (const auto& [x, a] : images) {
                                    const auto found = points.find(x, a);
                                    no_wrong += found.size() != 1 ||
                                                // small ones by cancellation in the partitioning
                                                std::abs(found[0].w - w) > 1e-10 * w + 1e-14 ||
                                                found[0].no_atom_points !=
                                                    block->no_atom_points;
                                }
                            }
                        }
                        BOOST_TEST(no_wrong == 0u);
                        BOOST_TEST(no_images == points.size());
                        BOOST_TEST_MESSAGE(m.name << ": " << order << " operations, "
                                                  << points.size() << " points, "
                                                  << no_unique << " unique");
                        BOOST_TEST(no_unique < 1.6 * points.size() / order);
                    }
                }
            }
        }
    }

    // a density matrix with the symmetry of the group, or none if it is
    // null, that gives a positive density: S^-1 and a random part
    Eigen::MatrixXd positive_density(const core::System& system,
                                     const Eigen::MatrixXd& S,
                                     const core::AOGroupAction* group,
                                     std::mt19937& rng)
    {
        const double n = 0.5 * system.no_electrons();
        const Eigen::MatrixXd R = 0.02 * random_symmetric(S.rows(), rng);
        return n / double(S.rows()) *
               (Eigen::MatrixXd(S.inverse()) + (group ? group->symmetrize(R) : R));
    }

    // The energies, matrices and gradients from the unique points are those
    // of the whole grid: with densities invariant under G (then the average
    // of the matrix over G), under H, and under neither, in turn with one
    // engine.
    void test_symmetric_xc()
    {
        std::mt19937 rng(3);
        const auto difference = [](const Eigen::MatrixXd& X, const Eigen::MatrixXd& Y) {
            return (X - Y).cwiseAbs().maxCoeff();
        };
        const std::vector<Molecule> ms = molecules();

        const auto lebedev = grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID;
        const auto gauss = grid::GridFactory::GAUSS_LEGENDRE_ANGULAR_GRID;
        // the last two: the grid of VV10 has fewer operations of G than that
        // of the functional, and more, so that only one of the two changes
        // when the densities lose the symmetry of G
        const std::vector<std::tuple<std::string,
                                     grid::GridFactory::AngularGridType,
                                     grid::GridFactory::AngularGridType>>
            methods = {{"svwn", lebedev, lebedev},
                       {"blyp", lebedev, lebedev},
                       {"tpss", lebedev, lebedev},
                       {"wb97x-v", lebedev, lebedev},
                       {"wb97x-v", lebedev, gauss},
                       {"wb97x-v", gauss, lebedev}};

        // ammonia (C3v, whose threefold axis the grid does not have),
        // methane (Td, all of which it has) and CO2 (D4h)
        for (const std::size_t i : {std::size_t(1), std::size_t(3), std::size_t(6)})
            for (const auto& [method, angular_grid, vv10_angular_grid] : methods) {
                BOOST_TEST_CONTEXT(ms[i].name << ", " << method << ", grids "
                                              << angular_grid << " " << vv10_angular_grid)
                {
                    const std::shared_ptr<core::System> plain = create_system(ms[i]);
                    const std::shared_ptr<core::System> system = create_system(ms[i]);
                    system->scf_symmetry =
                        core::SymmetryData::create(*system, core::SymmetryData::Level::full);
                    BOOST_REQUIRE(system->scf_symmetry->full_group());
                    const core::AOGroupAction& G = *system->scf_symmetry->full_group();
                    const core::AOGroupAction& H = system->scf_symmetry->subgroup();
                    const Eigen::MatrixXd S =
                        gto::OS1OneElectronIntegralEngineFactory(1e-14).make(system)->overlap_matrix();

                    const auto grids = grid_factory(angular_grid, method);
                    std::optional<gto::XCIntegralEngineFactory::NonLocalCorrelation> vv10;
                    if (xc::find_xc_method(method)->vv10)
                        vv10 = {*xc::find_xc_method(method)->vv10,
                                vv10_angular_grid == angular_grid
                                    ? grids
                                    : grid_factory(vv10_angular_grid, method)};
                    const xc::XCFunctional functional =
                        xc::find_xc_method(method)->functional;
                    const auto factory = [&](bool grid_response) {
                        return gto::XCIntegralEngineFactory(
                            grids, std::make_shared<gto::GTOValueEngineFactory>(),
                            functional, 64 << 20, grid_response, vv10);
                    };
                    const auto whole = factory(true).make(plain);
                    const auto unique = factory(true).make(system);
                    BOOST_TEST(!dynamic_cast<gto::SymmetricXCIntegralEngine*>(whole.get()));
                    BOOST_TEST(dynamic_cast<gto::SymmetricXCIntegralEngine*>(unique.get()));

                    const Eigen::MatrixXd PG = positive_density(*system, S, &G, rng);
                    const Eigen::MatrixXd PH = positive_density(*system, S, &H, rng);
                    const Eigen::MatrixXd PN = positive_density(*system, S, nullptr, rng);

                    struct Case {
                        Eigen::MatrixXd a, b;
                        const core::AOGroupAction* group;
                    };
                    for (const Case& c : {Case{PG, PG, &G}, Case{PG, 0.5 * PG, &G},
                                          Case{PH, PH, &H}, Case{PG, 0.5 * PH, &H},
                                          Case{PN, PN, nullptr}, Case{PG, PN, nullptr},
                                          Case{PG, PG, &G}}) {
                        whole->set_density_matrix(c.a, c.b);
                        unique->set_density_matrix(c.a, c.b);
                        BOOST_TEST(std::abs(whole->energy() - unique->energy()) < 1e-10);
                        for (const core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA}) {
                            const Eigen::MatrixXd& V = whole->integrals(s);
                            // the whole grid has all of H
                            BOOST_TEST(difference(V, c.group ? H.symmetrize(V) : V) < 1e-10);
                            BOOST_TEST(difference(c.group ? c.group->symmetrize(V) : V,
                                                  unique->integrals(s)) < 1e-10);
                        }
                    }

                    // the gradient on all the atoms and on some of them,
                    // which leaves what the last densities gave as it is
                    std::vector<unsigned> atoms(system->atoms.size());
                    std::iota(atoms.begin(), atoms.end(), 0);
                    const std::vector<unsigned> some = {unsigned(atoms.size() - 1), 0};
                    const double energy = unique->energy();
                    const Eigen::MatrixXd V = unique->integrals(core::SPIN_ALPHA);
                    // on a grid that stays in place, for two functionals
                    std::unique_ptr<core::QuasiOneElectronIntegralEngine> whole_fixed,
                        unique_fixed;
                    if (method == "blyp" || method == "wb97x-v") {
                        whole_fixed = factory(false).make(plain);
                        unique_fixed = factory(false).make(system);
                    }
                    for (const Case& c : {Case{PG, PG, &G}, Case{PG, 0.5 * PG, &G},
                                          Case{PG, 0.5 * PH, &H}, Case{PH, PH, &H},
                                          Case{PG, PN, nullptr}}) {
                        const Eigen::MatrixXd g = whole->energy_gradient(c.a, c.b, atoms);
                        BOOST_TEST(g.cwiseAbs().maxCoeff() > 1e-3);
                        BOOST_TEST(difference(g, unique->energy_gradient(c.a, c.b, atoms)) < 1e-10);
                        BOOST_TEST(difference(g(Eigen::all, some),
                                              unique->energy_gradient(c.a, c.b, some)) < 1e-10);
                        if (whole_fixed) {
                            const Eigen::MatrixXd f = whole_fixed->energy_gradient(c.a, c.b, atoms);
                            BOOST_TEST(difference(f, g) > 1e-8);
                            BOOST_TEST(difference(f, unique_fixed->energy_gradient(c.a, c.b, atoms)) <
                                       1e-10);
                        }
                    }
                    BOOST_TEST(unique->energy() == energy);
                    BOOST_TEST(difference(unique->integrals(core::SPIN_ALPHA), V) == 0);
                    unique->set_density_matrix(PG, PG);
                    BOOST_TEST(std::abs(whole->energy() - unique->energy()) < 1e-10);
                }
            }
    }

    // The angular grids of the first geometry, which later geometries use
    // again: those of the atoms that have no unique points are recorded as
    // well, and if they do not have the symmetry of a later geometry, its
    // grid has only the operations that they have.
    void test_symmetry_of_frozen_grids()
    {
        using core::Reduction;
        const Molecule co2 = molecules()[6];
        const auto symmetric = [&co2] {
            const std::shared_ptr<core::System> system = create_system(co2);
            system->scf_symmetry =
                core::SymmetryData::create(*system, core::SymmetryData::Level::full);
            return system;
        };
        // one oxygen atom moved along its bond
        const auto displaced = [&co2](double d) {
            const std::shared_ptr<core::System> system = create_system(co2);
            system->atoms[1]->coords *= 1 + d;
            return system;
        };
        const auto sum_of_weights = [](const core::Grid& grid) {
            double sum = 0;
            std::size_t n = 0;
            for (std::size_t b = 0; b < grid.no_blocks(); ++b) {
                sum += grid.get_block(b)->weights.sum();
                n += grid.get_block(b)->size;
            }
            return std::make_pair(n, sum);
        };

        // unique points first: the whole grid of the next geometry is that
        // after a whole grid
        const auto lebedev = grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID;
        const auto f1 = grid_factory(lebedev), f2 = grid_factory(lebedev);
        const std::shared_ptr<core::System> s = symmetric(), moved = displaced(1e-3);
        const auto symmetry = f1->symmetry(*s, Reduction::full);
        BOOST_REQUIRE(symmetry);
        BOOST_TEST(symmetry->order() == 16u);
        f1->make(s, symmetry)->no_blocks();
        f2->make(s)->no_blocks();
        const auto w1 = sum_of_weights(*f1->make(moved));
        const auto w2 = sum_of_weights(*f2->make(moved));
        BOOST_TEST(w1.first == w2.first);
        BOOST_TEST(std::abs(w1.second / w2.second - 1) < 1e-14);

        // The symmetric geometry later: the operations that leave the
        // oxygen atoms in their places are left. The grids that adapt to
        // the overlap have no known symmetry before the first is made.
        const auto f3 = grid_factory(
            lebedev, "svwn", grid::GridFactory::ANGULAR_S_ADAPTIVE_GRID, 30);
        const std::shared_ptr<core::System> t = symmetric();
        BOOST_TEST(!f3->symmetry(*t, Reduction::full));
        f3->make(displaced(0.4))->no_blocks();
        const auto left = f3->symmetry(*t, Reduction::full);
        const auto left_h = f3->symmetry(*t, Reduction::subgroup);
        BOOST_REQUIRE(left);
        BOOST_REQUIRE(left_h);
        BOOST_TEST(left->order() == 8u);
        BOOST_TEST(left_h->order() == 4u);
        for (const auto& o : left->operations())
            BOOST_TEST(o.atom_image[1] == 1u);
        const auto whole = sum_of_weights(*f3->make(t));
        for (const auto& l : {left, left_h}) {
            const auto unique = sum_of_weights(*f3->make(t, l));
            // many points lie on the planes through the axis
            BOOST_TEST(unique.first < 2.5 * whole.first / l->order());
            BOOST_TEST(std::abs(unique.second / whole.second - 1) < 1e-12);
        }
    }

    // The rounding errors of a density are averaged out over the largest
    // group it is invariant under up to them, G or H, after which the test
    // of the J and K builders finds that group; a density that is not
    // invariant stays as it is.
    void test_restore_symmetry()
    {
        using core::Reduction;
        std::mt19937 rng(11);
        const boost::mpi::communicator comm;
        // methane: G = Td, H = D2
        const std::shared_ptr<core::System> system = create_system(molecules()[3]);
        const std::shared_ptr<const core::SymmetryData> sd =
            core::SymmetryData::create(*system, core::SymmetryData::Level::full);
        BOOST_REQUIRE(sd);
        BOOST_REQUIRE(sd->full_group());
        const core::AOGroupAction& G = *sd->full_group();
        const std::size_t n = sd->no_aos();
        const Eigen::MatrixXd A = random_symmetric(n, rng);
        const Eigen::MatrixXd P = G.symmetrize(random_symmetric(n, rng));
        const Eigen::MatrixXd Q = sd->symmetrize(random_symmetric(n, rng));
        // not even symmetric, as the product of matrices is
        const double noise = 1e-7;
        const Eigen::MatrixXd N = noise * Eigen::MatrixXd::Random(n, n);
        const auto difference = [](const Eigen::MatrixXd& X, const Eigen::MatrixXd& Y) {
            return (X - Y).cwiseAbs().maxCoeff();
        };

        // both spins under G
        Eigen::MatrixXd a = P + N, b = 2 * P - N;
        BOOST_TEST((core::choose_reduction(sd.get(), {&a, &b}, comm) == Reduction::none));
        BOOST_TEST((core::restore_symmetry(sd.get(), {&a, &b}, comm) == Reduction::full));
        BOOST_TEST((core::choose_reduction(sd.get(), {&a, &b}, comm, 1e-14) == Reduction::full));
        BOOST_TEST(difference(a, P) <= noise);
        BOOST_TEST(difference(b, 2 * P) <= noise);
        BOOST_TEST(difference(a, a.transpose()) == 0.0);

        // one of them under H only
        Eigen::MatrixXd c = P + N, d = Q + N;
        BOOST_TEST((core::restore_symmetry(sd.get(), {&c, &d}, comm) == Reduction::subgroup));
        BOOST_TEST((core::choose_reduction(sd.get(), {&c, &d}, comm, 1e-14) == Reduction::subgroup));
        BOOST_TEST(difference(c, P) <= noise);
        BOOST_TEST(difference(d, Q) <= noise);
        BOOST_TEST(G.generator_asymmetry(d) > 1e-3);

        // one of them under neither, and no symmetry at all: unchanged
        Eigen::MatrixXd e = P + N, f = A;
        BOOST_TEST((core::restore_symmetry(sd.get(), {&e, &f}, comm) == Reduction::none));
        BOOST_TEST(difference(e, P + N) == 0.0);
        BOOST_TEST(difference(f, A) == 0.0);
        BOOST_TEST((core::restore_symmetry(nullptr, {&e}, comm) == Reduction::none));
        BOOST_TEST(difference(e, P + N) == 0.0);

        // the abelian level knows H only
        const std::shared_ptr<const core::SymmetryData> sh = core::SymmetryData::abelian(*system);
        Eigen::MatrixXd g = P + N;
        BOOST_TEST((core::restore_symmetry(sh.get(), {&g}, comm) == Reduction::subgroup));
        BOOST_TEST(sh->asymmetry(g) < 1e-14);
        BOOST_TEST(difference(g, P) <= noise);
    }

    std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory()
    {
        return std::make_shared<gto::OS1TwoElectronIntegralEngineFactory>(1e-15);
    }

    // the system of m with its Schwarz estimates, and with the symmetry of
    // the SCF if symmetric
    std::shared_ptr<core::System> create_scf_system(const Molecule& m,
                                                    bool symmetric,
                                                    unsigned max_l = 3)
    {
        std::shared_ptr<core::System> system = create_system(m, max_l);
        system->basis_set.schwartz_estimator.reset(new core::SchwartzEstimator(
            *system, *ie_factory()->make(system)));
        if (symmetric)
            system->scf_symmetry =
                core::SymmetryData::create(*system, core::SymmetryData::Level::full);
        return system;
    }

    std::uint64_t pair_key(unsigned a, unsigned b)
    {
        return (std::uint64_t(std::min(a, b)) << 32) | std::max(a, b);
    }

    // the quartet (ab|cd) as an unordered pair of pairs
    std::pair<std::uint64_t, std::uint64_t> quartet_key(const core::ShellQuartetIndex& q)
    {
        const std::uint64_t x = pair_key(q[0], q[1]);
        const std::uint64_t y = pair_key(q[2], q[3]);
        return {std::min(x, y), std::max(x, y)};
    }

    // The pairs are closed under the group and sorted into orbits, and the
    // distinct quartets, with their weights, stand for every quartet of the
    // closed list exactly once.
    void check_pairs(const core::System& system, const core::AOGroupAction& group)
    {
        const core::BasisSetInfo bs(system.basis_set);
        const core::SchwartzEstimator& se = *system.basis_set.schwartz_estimator;
        const double threshold = 1e-12;
        const core::SymmetricShellPairs pairs(bs, se, threshold, &group);
        const std::size_t n = pairs.size();
        const std::size_t order = pairs.order();
        BOOST_TEST(order == group.order());

        // closed, in orbits whose first pair comes first
        std::set<std::uint64_t> keys;
        for (std::size_t p = 0; p < n; ++p) {
            const auto [a, b] = pairs.pair(p);
            BOOST_TEST(a <= b);
            keys.insert(pair_key(a, b));
            const std::uint32_t first = pairs.representatives()[pairs.orbit(p)];
            BOOST_TEST(pairs.image(pairs.transporter(p), first) == p);
            for (std::size_t h = 0; h < order; ++h) {
                const auto [c, d] = pairs.pair(pairs.image(h, p));
                BOOST_TEST(pair_key(c, d) == pair_key(pairs.shell_image(h, a),
                                                     pairs.shell_image(h, b)));
                BOOST_TEST(pairs.orbit(pairs.image(h, p)) == pairs.orbit(p));
                BOOST_TEST(pairs.schwarz(pairs.image(h, p)) == pairs.schwarz(p));
                BOOST_TEST(pairs.stabilizer(p).test(h) == (pairs.image(h, p) == p));
                BOOST_TEST(pairs.image(h, p) >= first);
            }
            if (p > 0)
                BOOST_TEST((pairs.orbit(p) == pairs.orbit(p - 1) ||
                            pairs.orbit(p) == pairs.orbit(p - 1) + 1));
        }
        BOOST_TEST(keys.size() == n);
        // every significant pair is there
        const core::SignificantShellPairsGenerator sspg(bs.m_shell_sizes.size(), se, threshold);
        for (const auto& [a, b] : sspg.shell_pairs())
            BOOST_TEST(keys.count(pair_key(a, b)) == 1u);
        BOOST_TEST(n >= sspg.shell_pairs().size());

        // each distinct quartet stands for its whole orbit (its weight),
        // and no two for the same one (the smallest quartets of their
        // orbits differ); with the weights adding up to the number of
        // quartets, they stand for each exactly once
        std::set<std::pair<std::uint64_t, std::uint64_t>> smallest;
        double sum_weights = 0;
        std::size_t no_distinct = 0;
        core::DistinctShellQuartetIndexGenerator g(pairs, true);
        const core::DistinctShellQuartetIndexGenerator end = g.make_end();
        for (; g != end; ++g) {
            const core::ShellQuartetIndex& q = *g;
            BOOST_TEST(q[0] <= q[1]);
            BOOST_TEST(q[2] <= q[3]);
            BOOST_TEST(pair_key(q[0], q[1]) <= pair_key(q[2], q[3]));
            std::set<std::pair<std::uint64_t, std::uint64_t>> orbit;
            for (std::size_t h = 0; h < order; ++h) {
                core::ShellQuartetIndex hq;
                for (int c = 0; c < 4; ++c)
                    hq[c] = pairs.shell_image(h, q[c]);
                orbit.insert(quartet_key(hq));
            }
            BOOST_TEST(g.weight() == double(orbit.size()));
            BOOST_TEST(smallest.insert(*orbit.begin()).second);
            // the largest bound of the orbit
            BOOST_TEST(g.max_integral() >= se.max_integral(q));
            sum_weights += g.weight();
            no_distinct += 1;
        }
        BOOST_TEST(no_distinct == pairs.no_quartets(true));
        BOOST_TEST(sum_weights == double(n * (n + 1) / 2));
        // Burnside: the number of orbits is the mean number of the
        // quartets an element leaves as they are, those of two fixed
        // pairs and those of two pairs it swaps
        std::size_t fixed = 0;
        for (std::size_t h = 0; h < order; ++h) {
            std::size_t no_fixed = 0, no_swapped = 0;
            for (std::size_t p = 0; p < n; ++p) {
                const std::size_t q = pairs.image(h, p);
                if (q == p)
                    no_fixed += 1;
                else if (q > p && pairs.image(h, q) == p)
                    no_swapped += 1;
            }
            fixed += no_fixed * (no_fixed + 1) / 2 + no_swapped;
        }
        BOOST_TEST(fixed == order * no_distinct);

        // operator+= goes where as many increments go, and stops at the end
        for (const bool distinct : {true, false}) {
            std::vector<core::ShellQuartetIndex> quartets;
            const core::DistinctShellQuartetIndexGenerator first(pairs, distinct);
            const core::DistinctShellQuartetIndexGenerator last = first.make_end();
            for (core::DistinctShellQuartetIndexGenerator a = first; a != last; ++a)
                quartets.push_back(*a);
            const std::size_t n = quartets.size();
            BOOST_TEST(n == first.count());
            for (std::size_t start : {std::size_t(0), n / 2, n - 1})
                for (std::size_t step : {std::size_t(0), std::size_t(1), n / 3, n, 2 * n}) {
                    core::DistinctShellQuartetIndexGenerator a = first;
                    a += start;
                    a += step;
                    if (start + step < n)
                        BOOST_TEST((a != last && *a == quartets[start + step]));
                    else
                        BOOST_TEST((a == last));
                }
        }

        // all the quartets of the list, with weight 1
        std::size_t no_all = 0;
        for (core::DistinctShellQuartetIndexGenerator a(pairs, false); a != a.make_end(); ++a) {
            BOOST_TEST(a.weight() == 1.0);
            BOOST_TEST(pair_key((*a)[0], (*a)[1]) <= pair_key((*a)[2], (*a)[3]));
            no_all += 1;
        }
        BOOST_TEST(no_all == pairs.no_quartets(false));
    }

    // check_pairs with H and G; without symmetry, the quartets are those
    // of SignificantShellQuartetIndexGenerator
    void test_symmetric_shell_pairs()
    {
        std::vector<Molecule> ms = molecules();
        for (const Molecule& m : more_molecules())
            ms.push_back(m);
        for (const Molecule& m : ms) {
            BOOST_TEST_CONTEXT(m.name)
            {
                const auto system = create_scf_system(m, true);
                BOOST_REQUIRE(system->scf_symmetry);
                const core::SymmetryData& sd = *system->scf_symmetry;
                BOOST_TEST_CONTEXT("H") check_pairs(*system, sd.subgroup());
                BOOST_TEST((sd.full_group() != nullptr) == (m.point_group != m.abelian_subgroup));
                if (sd.full_group())
                    BOOST_TEST_CONTEXT("G") check_pairs(*system, *sd.full_group());

                const core::BasisSetInfo bs(system->basis_set);
                const core::SchwartzEstimator& se = *system->basis_set.schwartz_estimator;
                const double threshold = 1e-12;
                const core::SignificantShellPairsGenerator sspg(bs.m_shell_sizes.size(), se, threshold);
                const core::SymmetricShellPairs plain(bs, se, threshold);
                BOOST_TEST(plain.order() == 1u);
                BOOST_TEST(plain.size() == sspg.shell_pairs().size());
                core::SignificantShellQuartetIndexGenerator s(sspg);
                const core::SignificantShellQuartetIndexGenerator s_end = s.make_end();
                core::DistinctShellQuartetIndexGenerator d(plain, true);
                std::size_t no_plain = 0;
                for (; s != s_end; ++s, ++d) {
                    BOOST_TEST((*s == *d));
                    BOOST_TEST(d.weight() == 1.0);
                    BOOST_TEST(d.max_integral() == se.max_integral(*s));
                    no_plain += 1;
                }
                BOOST_TEST((d == d.make_end()));
                BOOST_TEST(no_plain == plain.no_quartets(true));
            }
        }
    }

    double max_difference(const Eigen::MatrixXd& a, const Eigen::MatrixXd& b)
    {
        return (a - b).cwiseAbs().maxCoeff() / std::max(1.0, b.cwiseAbs().maxCoeff());
    }

    // J and K of the distinct quartets against those of all the quartets,
    // of CombinedJK, StandardJ and StandardK (also with an erf operator),
    // for densities invariant under G, under H only, and under neither: the
    // builders reduce with the largest group the densities (and their
    // changes, in an incremental build) are invariant under
    void test_skeleton_jk()
    {
        const double threshold = 1e-14;
        const std::size_t cache_size = 64 << 20;
        const core::TwoElectronOperator cam(0.19, 0.46, 0.33);

        std::vector<Molecule> ms = molecules();
        ms.push_back(more_molecules()[1]); // ethane
        for (const Molecule& m : ms) {
            if (m.name == "benzene" || m.name == "CO2")
                continue;
            BOOST_TEST_CONTEXT(m.name)
            {
                const auto sys = create_scf_system(m, true);
                const auto sys_c1 = create_scf_system(m, false);
                const core::SymmetryData& sd = *sys->scf_symmetry;
                const std::size_t n = sys->basis_set.real_size();

                core::CombinedJKMatrixGenerator jk(sys, ie_factory(), threshold, cache_size,
                                                   std::make_unique<core::NoSymmetryPetiteList>());
                core::CombinedJKMatrixGenerator jk_c1(sys_c1, ie_factory(), threshold, cache_size,
                                                      std::make_unique<core::NoSymmetryPetiteList>());
                core::StandardJMatrixGenerator j(sys, ie_factory(), threshold, cache_size,
                                                 std::make_unique<core::NoSymmetryPetiteList>());
                core::StandardJMatrixGenerator j_c1(sys_c1, ie_factory(), threshold, cache_size,
                                                    std::make_unique<core::NoSymmetryPetiteList>());
                core::StandardKMatrixGenerator k(sys, ie_factory(), threshold, cache_size,
                                                 std::make_unique<core::NoSymmetryPetiteList>());
                core::StandardKMatrixGenerator k_c1(sys_c1, ie_factory(), threshold, cache_size,
                                                    std::make_unique<core::NoSymmetryPetiteList>());
                core::StandardKMatrixGenerator kr(sys, ie_factory(), threshold, cache_size,
                                                  std::make_unique<core::NoSymmetryPetiteList>(), cam);
                core::StandardKMatrixGenerator kr_c1(sys_c1, ie_factory(), threshold, cache_size,
                                                     std::make_unique<core::NoSymmetryPetiteList>(), cam);

                using core::Reduction;
                // the densities: averaged over this group (none: not at all)
                struct Step {
                    Reduction invariance;
                    bool closed_shell;
                    bool incremental;
                };
                const Step steps[] = {{Reduction::full, false, false},
                                      {Reduction::full, false, true},
                                      {Reduction::subgroup, true, true},
                                      {Reduction::full, false, true},
                                      {Reduction::full, false, true},
                                      {Reduction::none, false, true},
                                      {Reduction::full, false, true},
                                      {Reduction::full, false, false},
                                      {Reduction::subgroup, false, false}};
                // without G, the densities averaged over G are those of H
                const auto group_of = [&sd](Reduction r) {
                    return r == Reduction::full && !sd.full_group() ? Reduction::subgroup : r;
                };
                std::mt19937 rng(17);
                for (std::size_t i = 0; i < std::size(steps); ++i) {
                    const Step& step = steps[i];
                    Eigen::MatrixXd Pa = 0.1 * random_symmetric(n, rng);
                    Eigen::MatrixXd Pb = 0.1 * random_symmetric(n, rng);
                    if (const core::AOGroupAction* group =
                            core::reduction_group(&sd, group_of(step.invariance))) {
                        Pa = group->symmetrize(Pa);
                        Pb = group->symmetrize(Pb);
                    }
                    if (step.closed_shell)
                        Pb = Pa;

                    jk.set_density_matrix(Pa, Pb, step.incremental);
                    jk_c1.set_density_matrix(Pa, Pb, step.incremental);
                    j.set_density_matrix(Pa, Pb, step.incremental);
                    j_c1.set_density_matrix(Pa, Pb, step.incremental);
                    k.set_density_matrix(Pa, Pb, step.incremental);
                    k_c1.set_density_matrix(Pa, Pb, step.incremental);
                    kr.set_density_matrix(Pa, Pb, step.incremental);
                    kr_c1.set_density_matrix(Pa, Pb, step.incremental);

                    // an incremental build needs the change of the density
                    // invariant too, so the smaller group of the two
                    Reduction expected = group_of(step.invariance);
                    if (step.incremental && i > 0)
                        expected = std::min(expected, group_of(steps[i - 1].invariance));
                    BOOST_TEST_CONTEXT("step " << i)
                    {
                        BOOST_TEST((jk.reduction() == expected));
                        BOOST_TEST((j.reduction() == expected));
                        BOOST_TEST((k.reduction() == expected));
                        BOOST_TEST((kr.reduction() == expected));
                        BOOST_TEST((jk_c1.reduction() == Reduction::none));

                        const double tol = 1e-11;
                        BOOST_TEST(max_difference(jk.coulomb_matrix(), jk_c1.coulomb_matrix()) < tol);
                        BOOST_TEST(max_difference(j.coulomb_matrix(), j_c1.coulomb_matrix()) < tol);
                        for (core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA}) {
                            BOOST_TEST(max_difference(jk.exchange_matrix(s), jk_c1.exchange_matrix(s)) < tol);
                            BOOST_TEST(max_difference(k.exchange_matrix(s), k_c1.exchange_matrix(s)) < tol);
                            BOOST_TEST(max_difference(kr.exchange_matrix(s), kr_c1.exchange_matrix(s)) < tol);
                        }
                        // the results of the symmetric densities are
                        // symmetric
                        if (const core::AOGroupAction* group = core::reduction_group(&sd, expected)) {
                            const Eigen::MatrixXd& J = jk.coulomb_matrix();
                            const Eigen::MatrixXd& K = k.exchange_matrix(core::SPIN_BETA);
                            BOOST_TEST(group->asymmetry(J) < 1e-13 * std::max(1.0, J.cwiseAbs().maxCoeff()));
                            BOOST_TEST(group->asymmetry(K) < 1e-13 * std::max(1.0, K.cwiseAbs().maxCoeff()));
                        }
                    }
                }
            }
        }
    }

    // The irreps of H of products, matrices and orbitals
    void test_irreps()
    {
        std::mt19937 rng(29);
        for (const Molecule& m : molecules()) {
            BOOST_TEST_CONTEXT(m.name)
            {
                const std::shared_ptr<core::System> system = create_system(m);
                const auto symmetry = core::SymmetryData::abelian(*system);
                BOOST_REQUIRE(symmetry);
                const core::SymmetryData& sd = *symmetry;
                const std::size_t n = sd.no_aos();

                for (std::size_t a = 0; a < sd.no_irreps(); ++a)
                    for (std::size_t b = 0; b < sd.no_irreps(); ++b)
                        for (std::size_t h = 0; h < sd.order(); ++h)
                            BOOST_TEST(sd.character(sd.irrep_product(a, b), h) ==
                                       sd.character(a, h) * sd.character(b, h));

                // not symmetric, as a transition density
                const Eigen::MatrixXd A =
                    random_symmetric(n, rng).triangularView<Eigen::Upper>();
                std::vector<Eigen::MatrixXd> parts;
                Eigen::MatrixXd sum = Eigen::MatrixXd::Zero(n, n);
                for (std::size_t g = 0; g < sd.no_irreps(); ++g) {
                    parts.push_back(sd.project(g, A));
                    sum += parts[g];
                    for (std::size_t h = 0; h < sd.order(); ++h)
                        BOOST_TEST(max_difference(sd.apply(h, parts[g]),
                                                  sd.character(g, h) * parts[g]) < 1e-14);
                }
                BOOST_TEST(max_difference(sum, A) < 1e-13);
                BOOST_TEST(max_difference(parts[0], sd.symmetrize(A)) < 1e-14);

                const Eigen::MatrixXd zero = Eigen::MatrixXd::Zero(n, n);
                const Eigen::MatrixXd empty;
                BOOST_TEST((sd.common_irrep({&zero, nullptr, &empty}) == std::optional<std::size_t>(0)));
                BOOST_TEST(!sd.common_irrep({&A}));
                for (std::size_t g = 0; g < sd.no_irreps(); ++g) {
                    const Eigen::MatrixXd other = -0.3 * parts[g].transpose();
                    BOOST_TEST((sd.common_irrep({&parts[g]}) == std::optional<std::size_t>(g)));
                    BOOST_TEST((sd.common_irrep({nullptr, &other, &zero, &empty, &parts[g]}) ==
                                std::optional<std::size_t>(g)));
                    const Eigen::MatrixXd& next = parts[(g + 1) % sd.no_irreps()];
                    BOOST_TEST(!sd.common_irrep({&parts[g], &next}));
                    const Eigen::MatrixXd nearly = parts[g] + 1e-7 * next;
                    BOOST_TEST(!sd.common_irrep({&nearly}));
                }

                // orbitals: the SOs, mixed within each irrep
                Eigen::MatrixXd C(n, 0);
                std::vector<std::size_t> irreps;
                for (std::size_t g = sd.no_irreps(); g-- > 0;) {
                    const Eigen::MatrixXd U = sd.so_basis(g).toDense();
                    Eigen::MatrixXd D(n, C.cols() + U.cols());
                    D << C, U * random_symmetric(U.cols(), rng);
                    C = D;
                    irreps.insert(irreps.end(), U.cols(), g);
                }
                BOOST_TEST((sd.orbital_irreps(C) == irreps));
                C.col(0) += 1e-5 * C.col(n - 1);
                BOOST_TEST(sd.orbital_irreps(C).empty());
            }
        }
    }

    // J and K of densities of the irreps of H, from the distinct quartets of
    // H, against those of all the quartets
    void test_response_jk()
    {
        const double threshold = 1e-14;
        const double tol = 1e-11;
        const std::size_t cache_size = 64 << 20;
        const core::TwoElectronOperator cam(0.19, 0.46, 0.33);
        using core::Reduction;

        for (const Molecule& m : molecules()) {
            if (m.name == "benzene" || m.name == "CO2")
                continue;
            BOOST_TEST_CONTEXT(m.name)
            {
                const auto sys = create_scf_system(m, true);
                const auto sys_c1 = create_scf_system(m, false);
                const core::SymmetryData& sd = *sys->scf_symmetry;
                const std::size_t n = sys->basis_set.real_size();
                std::mt19937 rng(31);

                // symmetric densities, as those of the CPHF
                const auto petite_list = [] {
                    return std::make_unique<core::NoSymmetryPetiteList>();
                };
                core::CombinedJKMatrixGenerator jk(
                    sys, ie_factory(), threshold, cache_size, petite_list());
                core::CombinedJKMatrixGenerator jk_c1(
                    sys_c1, ie_factory(), threshold, cache_size, petite_list());
                core::StandardJMatrixGenerator j(
                    sys, ie_factory(), threshold, cache_size, petite_list());
                core::StandardKMatrixGenerator k(
                    sys, ie_factory(), threshold, cache_size, petite_list());
                for (std::size_t g = 0; g <= sd.no_irreps(); ++g) {
                    // the last ones have parts in two irreps, or the two
                    // spins are of different irreps
                    const bool mixed = g == sd.no_irreps();
                    BOOST_TEST_CONTEXT((mixed ? "mixed" : sd.irrep_label(g)))
                    {
                        Eigen::MatrixXd P[2];
                        for (std::size_t s = 0; s < 2; ++s)
                            P[s] = sd.project(mixed ? s : g, 0.1 * random_symmetric(n, rng));
                        jk.set_density_matrix(P[0], P[1], false);
                        jk_c1.set_density_matrix(P[0], P[1], false);
                        j.set_density_matrix(P[0], P[1], false);
                        k.set_density_matrix(P[0], P[1], false);
                        const Reduction expected = mixed ? Reduction::none : Reduction::subgroup;
                        BOOST_TEST((jk.reduction() == expected));
                        BOOST_TEST((j.reduction() == expected));
                        BOOST_TEST((k.reduction() == expected));
                        BOOST_TEST(max_difference(jk.coulomb_matrix(), jk_c1.coulomb_matrix()) < tol);
                        BOOST_TEST(max_difference(j.coulomb_matrix(), jk_c1.coulomb_matrix()) < tol);
                        for (const core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA}) {
                            BOOST_TEST(max_difference(jk.exchange_matrix(s), jk_c1.exchange_matrix(s)) < tol);
                            BOOST_TEST(max_difference(k.exchange_matrix(s), jk_c1.exchange_matrix(s)) < tol);
                        }
                    }
                }

                // several transition densities at a time, which are not
                // symmetric matrices: one of each irrep, and then also one
                // with parts in all of them
                for (const core::TwoElectronOperator& op : {core::TwoElectronOperator(), cam}) {
                    core::PseudoFockMultiMatrixGenerator f(sys, ie_factory(), threshold, op);
                    core::PseudoFockMultiMatrixGenerator f_c1(sys_c1, ie_factory(), threshold, op);
                    for (const bool with_mixed : {false, true}) {
                        for (const bool polarized : {false, true}) {
                            const std::size_t no_densities = sd.no_irreps() + (with_mixed ? 1 : 0);
                            std::vector<la::Tensor3> P;
                            for (int s = 0; s < 2; ++s) {
                                if (s == 1 && !polarized) {
                                    P.push_back(P.front());
                                    continue;
                                }
                                P.push_back(la::zeros(n, n, no_densities));
                                for (std::size_t g = 0; g < no_densities; ++g) {
                                    Eigen::MatrixXd D =
                                        0.1 * random_symmetric(n, rng).triangularView<Eigen::Upper>().toDenseMatrix();
                                    if (g < sd.no_irreps())
                                        D = sd.project(g, D);
                                    la::slice(P.back(), g) = D;
                                }
                            }
                            f.set_density_matrix(P);
                            f_c1.set_density_matrix(P);
                            BOOST_TEST(f.used_distinct_quartets() == !with_mixed);
                            BOOST_TEST(!f_c1.used_distinct_quartets());
                            for (std::size_t g = 0; g < no_densities; ++g) {
                                BOOST_TEST(max_difference(f.coulomb_matrix(g), f_c1.coulomb_matrix(g)) < tol);
                                for (int s = 0; s < 2; ++s)
                                    BOOST_TEST(max_difference(f.exchange_matrix(g, core::Spin(s)),
                                                              f_c1.exchange_matrix(g, core::Spin(s))) < tol);
                            }
                        }
                    }
                }
            }
        }
    }

    // the irreps of G of the matrices s x^T, s y^T and s z^T of the s and p
    // functions, sums over all atoms: those of x, y and z
    void test_matrix_symmetry()
    {
        const std::map<std::string, std::array<std::string, 3>> expected = {
            {"water", {"B1", "B2", "A1"}},
            {"ammonia", {"E", "E", "A1"}},
            {"BF3", {"E'", "E'", "A2\""}},
            {"methane", {"T2", "T2", "T2"}},
            {"ethylene", {"B3u", "B2u", "B1u"}},
            {"benzene", {"E1u", "E1u", "A2u"}}};
        for (const Molecule& m : molecules()) {
            if (!expected.count(m.name))
                continue;
            BOOST_TEST_CONTEXT(m.name)
            {
                const std::shared_ptr<core::System> system = create_system(m);
                const auto one_e = gto::OS1OneElectronIntegralEngineFactory(1e-14).make(system);
                system->basis_set.overlap_matrix.reset(
                    new Eigen::MatrixXd(one_e->overlap_matrix()));
                const core::MatrixSymmetry symmetry(*system);
                const std::vector<Eigen::MatrixXd> r =
                    gto::OS1MultipoleIntegralEngine(*system).dipole_matrices();
                const Eigen::MatrixXd S_inv = system->basis_set.overlap_matrix->inverse();
                const symmetry::FiniteSymmetryGroup& fsg =
                    system->symmetry_info->finite_symmetry_group();

                // the matrices of functions of r in the AO basis transform
                // with the inverse of R(g), densities with R(g) itself
                std::vector<Eigen::MatrixXd> T;
                std::set<std::size_t> vector_irreps;
                for (std::size_t i = 0; i < 3; ++i) {
                    T.push_back(S_inv * r[i] * S_inv);
                    const std::size_t irrep = symmetry.irrep({T[i]});
                    BOOST_REQUIRE(irrep != std::size_t(-1));
                    vector_irreps.insert(irrep);
                    BOOST_TEST(fsg.real_character_labels()[irrep] == expected.at(m.name)[i]);
                }
                // together they are the representation of the vectors
                for (std::size_t c = 0; c < fsg.conjugacy_classes().size(); ++c) {
                    double chi = 0;
                    for (const std::size_t irrep : vector_irreps)
                        chi += fsg.real_character_table()(irrep, c);
                    BOOST_TEST(std::abs(
                        chi - fsg.elements()[fsg.conjugacy_classes()[c][0]].trace()) < 1e-10);
                }

                // opposite densities of the two spins, any component of a
                // degenerate irrep, and a sum of two irreps
                BOOST_TEST(symmetry.irrep({T[0], -T[0]}) == symmetry.irrep({T[0]}));
                const Eigen::MatrixXd xy = 0.6 * T[0] - 0.8 * T[1];
                BOOST_TEST(symmetry.irrep({xy}) ==
                           (expected.at(m.name)[0] == expected.at(m.name)[1]
                                ? symmetry.irrep({T[0]})
                                : std::size_t(-1)));
                const Eigen::MatrixXd P = T[2] + S_inv;
                const std::size_t symmetric = symmetry.irrep({S_inv});
                BOOST_REQUIRE(symmetric != std::size_t(-1));
                BOOST_TEST((fsg.real_character_table().row(symmetric).array() - 1).abs().maxCoeff() < 1e-10);
                BOOST_TEST(symmetry.irrep({P}) ==
                           (vector_irreps.count(symmetric) ? symmetric : std::size_t(-1)));
                BOOST_TEST(symmetry.irrep({0 * P}) == std::size_t(-1));
            }
        }
    }

    // a sparse R(g): column mu is the image of AO mu
    Eigen::SparseMatrix<double> ao_matrix(const core::System& system,
                                          const core::AOGroupAction& G, std::size_t g)
    {
        const core::BasisSetInfo bs(system.basis_set);
        std::vector<Eigen::Triplet<double>> t;
        for (std::size_t s = 0; s < bs.m_no_shells; ++s) {
            const Eigen::MatrixXd D = G.shell_block(g, s);
            const std::size_t from = bs.m_first_contraction_in_shell[s];
            const std::size_t to = bs.m_first_contraction_in_shell[G.shell_image(g, s)];
            for (Eigen::Index j = 0; j < D.cols(); ++j)
                for (Eigen::Index i = 0; i < D.rows(); ++i)
                    if (D(i, j) != 0)
                        t.emplace_back(to + i, from + j, D(i, j));
        }
        Eigen::SparseMatrix<double> R(bs.m_no_contractions, bs.m_no_contractions);
        R.setFromTriplets(t.begin(), t.end());
        return R;
    }

    // G acts on the AOs (with g functions) as an orthogonal representation
    // that leaves S and T invariant; its average by the cosets of H is
    // the plain one, and its asymmetry by the generators beyond H vanishes
    // exactly with the plain one
    void test_full_group()
    {
        std::mt19937 rng(5);
        std::vector<Molecule> ms = molecules();
        for (const Molecule& m : more_molecules())
            ms.push_back(m);
        for (const Molecule& m : ms) {
            BOOST_TEST_CONTEXT(m.name)
            {
                const std::shared_ptr<core::System> system = create_system(m, 4);
                std::string why;
                const std::shared_ptr<const core::SymmetryData> sd =
                    core::SymmetryData::create(*system, core::SymmetryData::Level::full, &why);
                BOOST_REQUIRE_MESSAGE(sd, why);
                BOOST_TEST(sd->group_name() == m.abelian_subgroup);
                BOOST_TEST(sd->why_no_full_group().empty());
                const core::AOGroupAction& H = sd->subgroup();
                BOOST_TEST(H.signed_permutation());
                BOOST_TEST(H.name() == m.abelian_subgroup);
                // the abelian level has no G
                BOOST_TEST(!core::SymmetryData::abelian(*system)->full_group());
                if (m.point_group == m.abelian_subgroup) {
                    BOOST_TEST(!sd->full_group());
                    continue;
                }
                BOOST_REQUIRE(sd->full_group());
                const core::AOGroupAction& G = *sd->full_group();
                BOOST_TEST(G.name() == m.point_group);
                BOOST_TEST(G.order() ==
                           system->symmetry_info->finite_symmetry_group().elements().size());
                BOOST_TEST(!G.signed_permutation());
                BOOST_TEST(G.subgroup() == &H);
                const std::size_t order = G.order();
                const std::size_t n = G.no_aos();

                // the group: products, inverses, the elements of H, cosets
                for (std::size_t g = 0; g < order; ++g) {
                    BOOST_TEST(G.product(0, g) == g);
                    BOOST_TEST(G.product(g, 0) == g);
                    BOOST_TEST(G.product(g, G.inverse(g)) == 0u);
                }
                std::vector<int> coset(order, -1);
                for (std::size_t c = 0; c < G.coset_representatives().size(); ++c)
                    for (std::size_t h = 0; h < H.order(); ++h) {
                        std::size_t hh = 0;
                        while (G.element(hh) != H.element(h))
                            ++hh;
                        const std::size_t x = G.product(G.coset_representatives()[c], hh);
                        BOOST_TEST(coset[x] == -1);
                        coset[x] = c;
                    }
                BOOST_TEST(G.coset_representatives().size() * H.order() == order);
                BOOST_TEST(G.coset_representatives().front() == 0u);
                BOOST_TEST(!G.generators().empty());
                BOOST_TEST(G.generators().size() <= 2u);

                // an orthogonal representation: R(g) R(h) = R(gh) for every
                // g and every h of a generating set (H and the generators)
                std::vector<Eigen::SparseMatrix<double>> R;
                for (std::size_t g = 0; g < order; ++g)
                    R.push_back(ao_matrix(*system, G, g));
                Eigen::SparseMatrix<double> I(n, n);
                I.setIdentity();
                BOOST_TEST(Eigen::MatrixXd(R[0] - I).cwiseAbs().maxCoeff() < 1e-14);
                std::vector<std::size_t> generating = G.generators();
                for (std::size_t g = 0; g < order; ++g)
                    if (coset[g] == 0)
                        generating.push_back(g);
                for (std::size_t g = 0; g < order; ++g) {
                    BOOST_TEST(Eigen::MatrixXd(R[g].transpose() * R[g] - I).cwiseAbs().maxCoeff() < 1e-12);
                    for (std::size_t h : generating)
                        BOOST_TEST(Eigen::MatrixXd(R[g] * R[h] - R[G.product(g, h)])
                                       .cwiseAbs().maxCoeff() < 1e-12);
                }

                // transform is R C
                const Eigen::MatrixXd orbitals = random_symmetric(n, rng).leftCols(3);
                for (std::size_t g = 0; g < order; ++g)
                    BOOST_TEST((G.transform(g, orbitals) - R[g] * orbitals).cwiseAbs().maxCoeff() < 1e-12);

                // apply is R A R^T, and S and T are invariant
                const Eigen::MatrixXd A = random_symmetric(n, rng);
                for (std::size_t g : {std::size_t(1), order / 2, order - 1})
                    BOOST_TEST((G.apply(g, A) - R[g] * A * R[g].transpose())
                                   .cwiseAbs().maxCoeff() < 1e-12);
                const auto one_e = gto::OS1OneElectronIntegralEngineFactory(1e-14).make(system);
                const Eigen::MatrixXd& S = one_e->overlap_matrix();
                const Eigen::MatrixXd& T = one_e->kinetic_matrix();
                double max_S = 0, max_T = 0;
                for (std::size_t g = 0; g < order; ++g) {
                    max_S = std::max(max_S, (G.apply(g, S) - S).cwiseAbs().maxCoeff());
                    max_T = std::max(max_T, (G.apply(g, T) - T).cwiseAbs().maxCoeff());
                }
                BOOST_TEST(max_S < 1e-11);
                BOOST_TEST(max_T < 1e-10);
                BOOST_TEST(G.asymmetry(S) < 1e-11);

                // the average by the cosets is the plain one, and a
                // projection
                Eigen::MatrixXd plain = Eigen::MatrixXd::Zero(n, n);
                for (std::size_t g = 0; g < order; ++g)
                    plain += G.apply(g, A);
                plain /= double(order);
                const Eigen::MatrixXd B = G.symmetrize(A);
                BOOST_TEST((B - plain).cwiseAbs().maxCoeff() < 1e-13);
                BOOST_TEST((G.symmetrize(B) - B).cwiseAbs().maxCoeff() < 1e-13);
                BOOST_TEST(G.asymmetry(B) < 1e-13);
                BOOST_TEST(G.is_invariant(B));

                // invariant under H only: the generators see it
                const Eigen::MatrixXd C = H.symmetrize(A);
                double max_all = 0;
                for (std::size_t g = 0; g < order; ++g)
                    max_all = std::max(max_all, (G.apply(g, C) - C).cwiseAbs().maxCoeff());
                BOOST_TEST(H.asymmetry(C) < 1e-15);
                BOOST_TEST(G.generator_asymmetry(C) > 1e-3);
                BOOST_TEST(G.asymmetry(C) <= max_all + 1e-14);
                BOOST_TEST(!G.is_invariant(C));
            }
        }
    }

    // R(h) C_k = chi(h) C_k for the irrep of each MO k
    void check_mo_irreps(const core::SymmetryData& sd,
                         const Eigen::MatrixXd& C,
                         const std::vector<std::size_t>& irreps)
    {
        BOOST_REQUIRE(irreps.size() == std::size_t(C.cols()));
        double max = 0;
        for (Eigen::Index k = 0; k < C.cols(); ++k) {
            BOOST_REQUIRE(irreps[k] < sd.no_irreps());
            for (std::size_t h = 0; h < sd.order(); ++h)
                for (std::size_t mu = 0; mu < sd.no_aos(); ++mu)
                    max = std::max(max,
                                   std::abs(sd.ao_sign(h, mu) * C(mu, k) -
                                            sd.character(irreps[k], h) *
                                                C(sd.ao_image(h, mu), k)));
        }
        BOOST_TEST(max < 1e-12);
    }

    // The irreps of the MOs after some iterations of an SCF, which orders
    // the MOs of all the irreps by energy
    void test_mo_irreps()
    {
        const std::vector<Molecule> ms = molecules();
        for (const Molecule& m : {ms[0], ms[1], ms[3]}) { // water, ammonia, methane
            for (const bool symmetric : {true, false}) {
                BOOST_TEST_CONTEXT(m.name << (symmetric ? "" : " without symmetry"))
                {
                    const std::shared_ptr<core::System> system = create_scf_system(m, symmetric);
                    const core::SymmetryData* sd = system->scf_symmetry.get();
                    const auto one_e = gto::OS1OneElectronIntegralEngineFactory(1e-14).make(system);
                    core::BasisSet& bs = system->basis_set;
                    bs.overlap_matrix.reset(new Eigen::MatrixXd(one_e->overlap_matrix()));
                    bs.kinetic_matrix.reset(new Eigen::MatrixXd(one_e->kinetic_matrix()));
                    system->external_potential_matrix.reset(new Eigen::MatrixXd(
                        gto::DefaultNucPotentialFactory().make(system)->potential_matrix()));
                    system->efield_energy.reset(new double(0));
                    core::OrthonormalBasis basis =
                        core::orthonormal_basis(*bs.overlap_matrix, 1e-8, sd);
                    const std::vector<std::size_t> blocks = basis.block_sizes;
                    const Eigen::MatrixXd B = basis.vectors;
                    bs.the_basis.reset(new Eigen::MatrixXd(B));
                    const std::size_t n = bs.real_size();

                    const auto occupations = [&] {
                        return std::make_unique<core::AufbauOccupations>(
                            n, system->no_electrons(), 1, std::nullopt);
                    };
                    const auto fock = [&] {
                        return std::make_unique<core::HFFockMatrixGenerator>(
                            system,
                            std::make_unique<core::CombinedJKMatrixGenerator>(
                                system, ie_factory(), 1e-12, 64 << 20,
                                std::make_unique<core::NoSymmetryPetiteList>()));
                    };
                    const auto diagonalize = [&] {
                        return std::make_unique<scf::LinIndDiagonalizeFockMatrix>(B, blocks);
                    };

                    scf::RHF rhf(system, occupations(), fock(), diagonalize(),
                                 std::make_unique<scf::NullConvergenceAccelerator>(),
                                 false, std::nullopt, 1e-8, 1e-8);
                    scf::UHF uhf(system, occupations(), fock(), diagonalize(),
                                 std::make_unique<scf::NullConvergenceAccelerator>(),
                                 false, std::nullopt, std::nullopt, 1e-8, 1e-8);
                    BOOST_TEST(rhf.mo_irreps(core::SPIN_ALPHA).empty());
                    for (scf::SCF* scf : {static_cast<scf::SCF*>(&rhf),
                                          static_cast<scf::SCF*>(&uhf)}) {
                        // from the orbitals of the core Hamiltonian
                        const Eigen::MatrixXd zero = Eigen::MatrixXd::Zero(n, n);
                        scf->set_initial_density_matrix(zero, zero);
                        for (int i = 0; i < 3; ++i)
                            scf->next_iteration();
                        for (const core::Spin s : {core::SPIN_ALPHA, core::SPIN_BETA}) {
                            const std::vector<std::size_t>& irreps = scf->mo_irreps(s);
                            if (symmetric) {
                                check_mo_irreps(*sd, scf->mo_coefficients(s), irreps);
                                // each irrep has the MOs of its block
                                for (std::size_t g = 0; g < sd->no_irreps(); ++g)
                                    BOOST_TEST(std::size_t(std::count(
                                                   irreps.begin(), irreps.end(), g)) == blocks[g]);
                            } else
                                BOOST_TEST((irreps == std::vector<std::size_t>(n, 0)));
                        }
                    }
                }
            }
        }
    }

    // the average of the gradient over some elements of the group
    Eigen::MatrixXd average_gradient(const core::System& system,
                                     const core::AOGroupAction& G,
                                     const std::vector<std::size_t>& elements,
                                     const Eigen::MatrixXd& gradient)
    {
        const std::vector<Eigen::MatrixXd>& M =
            system.symmetry_info->finite_symmetry_group().elements();
        Eigen::MatrixXd result = Eigen::MatrixXd::Zero(gradient.rows(), 3);
        for (std::size_t g : elements)
            for (Eigen::Index a = 0; a < gradient.rows(); ++a)
                result.row(G.atom_image(g, a)) +=
                    (M[G.element(g)] * gradient.row(a).transpose()).transpose();
        return result / double(elements.size());
    }

    // The operations expected to leave a density unchanged are found; from
    // the rows of a gradient with their symmetry on the unique atoms, the
    // whole gradient comes out, and its average over G
    void check_gradient_symmetry(const core::System& system,
                                 const core::AOGroupAction& G,
                                 const core::GradientSymmetry& gs,
                                 const std::vector<std::size_t>& expected,
                                 std::mt19937& rng)
    {
        const std::size_t no_atoms = system.atoms.size();
        BOOST_TEST(gs.order() == G.order());
        BOOST_TEST(gs.state_order() == expected.size());
        BOOST_TEST(gs.is_complete() == (expected.size() == G.order()));

        // the unique atoms: the first of each orbit
        std::vector<unsigned> unique;
        for (std::size_t a = 0; a < no_atoms; ++a) {
            bool first = true;
            for (std::size_t g : expected)
                first = first && G.atom_image(g, a) >= a;
            if (first)
                unique.push_back(a);
        }
        BOOST_TEST(gs.unique_atoms() == unique, boost::test_tools::per_element());

        std::uniform_real_distribution<double> u(-1, 1);
        Eigen::MatrixXd random(no_atoms, 3);
        for (Eigen::Index i = 0; i < random.size(); ++i)
            random(i) = u(rng);
        const Eigen::MatrixXd gradient = average_gradient(system, G, expected, random);
        Eigen::MatrixXd rows(unique.size(), 3);
        for (std::size_t i = 0; i < unique.size(); ++i)
            rows.row(i) = gradient.row(unique[i]);
        std::vector<std::size_t> all(G.order());
        for (std::size_t g = 0; g < all.size(); ++g)
            all[g] = g;
        BOOST_TEST((gs.all_atoms(rows) - gradient).cwiseAbs().maxCoeff() < 1e-12);
        BOOST_TEST((gs.average(gradient) - average_gradient(system, G, all, random))
                       .cwiseAbs().maxCoeff() < 1e-12);
    }

    // The two-electron gradients of the ground state and of excited states
    // from one quartet of each orbit against those of all the quartets: for
    // densities invariant under G, under H and under neither, and for those
    // of a state like one component of a degenerate one, whose transition
    // densities change like z under the operations that take the z axis to
    // itself.
    void test_symmetric_two_electron_gradient()
    {
        const core::TwoElectronOperator cam(0.19, 0.46, 0.33);
        std::mt19937 rng(23);

        std::vector<Molecule> ms = molecules();
        ms.push_back(more_molecules()[0]); // SF6
        ms.push_back(more_molecules()[1]); // ethane
        for (const Molecule& m : ms) {
            if (m.name == "benzene" || m.name == "BF3")
                continue;
            BOOST_TEST_CONTEXT(m.name)
            {
                // f functions only on the small molecules, for the time it
                // takes without symmetry
                const bool large = m.name == "SF6" || m.name == "ethane";
                const unsigned max_l = large ? 2 : 3;
                const auto sys = create_scf_system(m, true, max_l);
                const auto sys_c1 = create_scf_system(m, false, max_l);
                // (kept when that of the system changes below)
                const std::shared_ptr<const core::SymmetryData> full = sys->scf_symmetry;
                const core::SymmetryData& sd = *full;
                const core::AOGroupAction& H = sd.subgroup();
                const core::AOGroupAction& G = sd.full_group() ? *sd.full_group() : H;
                const std::size_t n = sys->basis_set.real_size();

                std::vector<unsigned> all(sys->atoms.size());
                std::iota(all.begin(), all.end(), 0u);
                const std::vector<unsigned> some = {unsigned(all.size() - 1), 0u};
                const auto rows = [](const Eigen::MatrixXd& g, const std::vector<unsigned>& atoms) {
                    return Eigen::MatrixXd(g(atoms, Eigen::all));
                };

                for (const core::AOGroupAction* group :
                     {&G, &H, static_cast<const core::AOGroupAction*>(nullptr)}) {
                    Eigen::MatrixXd Pa = 0.1 * random_symmetric(n, rng);
                    Eigen::MatrixXd Pb = 0.1 * random_symmetric(n, rng);
                    if (group) {
                        Pa = group->symmetrize(Pa);
                        Pb = group->symmetrize(Pb);
                    }
                    BOOST_TEST((core::reduction_group(
                                    &sd, core::choose_reduction(
                                             &sd, {&Pa, &Pb}, boost::mpi::communicator())) ==
                                group));
                    BOOST_TEST_CONTEXT((group ? group->name() : "C1"))
                        for (const core::TwoElectronOperator& op :
                             {core::TwoElectronOperator(0.25), cam}) {
                            const Eigen::MatrixXd g =
                                core::two_electron_energy_gradient(sys_c1, Pa, Pb, op, all);
                            BOOST_TEST(max_difference(core::two_electron_energy_gradient(
                                                          sys, Pa, Pb, op, all),
                                                      g) < 1e-8);
                            BOOST_TEST(max_difference(core::two_electron_energy_gradient(
                                                          sys, Pa, Pb, op, some),
                                                      rows(g, some)) < 1e-8);
                        }
                }

                // the operations that take the z axis to itself, and what
                // they do to z
                const std::vector<Eigen::MatrixXd>& M =
                    sys->symmetry_info->finite_symmetry_group().elements();
                std::vector<std::pair<std::size_t, double>> axial;
                for (std::size_t g = 0; g < G.order(); ++g) {
                    const double zz = M[G.element(g)](2, 2);
                    if (std::abs(std::abs(zz) - 1) < 1e-8)
                        axial.emplace_back(g, zz);
                }
                const auto average = [&](const Eigen::MatrixXd& A, bool like_z) {
                    Eigen::MatrixXd sum = Eigen::MatrixXd::Zero(n, n);
                    for (const auto& [g, zz] : axial)
                        sum += (like_z ? zz : 1) * G.apply(g, A);
                    return Eigen::MatrixXd(sum / double(axial.size()));
                };
                const Eigen::MatrixXd D = average(random_symmetric(n, rng), false);
                const Eigen::MatrixXd P = average(random_symmetric(n, rng), false);
                // not symmetric
                const Eigen::MatrixXd X = average(Eigen::MatrixXd::Random(n, n), true);
                const Eigen::MatrixXd Y = average(Eigen::MatrixXd::Random(n, n), true);

                const core::GradientSymmetry gs(*sys, {&D, &P}, {{&X, &Y}});
                const auto group = gs.scf_group(*sys);
                BOOST_REQUIRE(group);
                BOOST_TEST(group->order() == axial.size());
                BOOST_TEST((group->name() == G.name()) == (axial.size() == G.order()));

                using td::DensityProduct;
                const std::vector<DensityProduct> terms = {
                    {DensityProduct::COULOMB, 1, D, P},
                    {DensityProduct::EXCHANGE, -0.5, D, P},
                    {DensityProduct::COULOMB, 2, X, X},
                    {DensityProduct::EXCHANGE, -0.7, X, Y}};
                for (const core::TwoElectronOperator& op :
                     {core::TwoElectronOperator(), core::TwoElectronOperator::long_range(0.33)}) {
                    const Eigen::MatrixXd g =
                        td::two_electron_gradient(sys, all, terms, 1e-13, op);
                    BOOST_TEST(g.cwiseAbs().maxCoeff() > 1e-3);
                    BOOST_TEST(max_difference(td::two_electron_gradient(
                                                  sys, all, terms, 1e-13, op, group.get()),
                                              g) < 1e-10);
                    BOOST_TEST(max_difference(td::two_electron_gradient(
                                                  sys, some, terms, 1e-13, op, group.get()),
                                              rows(g, some)) < 1e-10);
                }

                // only the operations of the symmetry of the SCF
                BOOST_TEST(!gs.scf_group(*sys_c1));
                sys->scf_symmetry =
                    core::SymmetryData::create(*sys, core::SymmetryData::Level::abelian);
                const auto abelian = gs.scf_group(*sys);
                BOOST_REQUIRE(abelian);
                BOOST_TEST(abelian->order() == sys->scf_symmetry->order());
                BOOST_TEST(abelian->name() == m.abelian_subgroup);
                const Eigen::MatrixXd R = random_symmetric(n, rng);
                BOOST_TEST(!core::GradientSymmetry(*sys, {&R}).scf_group(*sys));

                // the errors of matrices with the symmetry, or that change
                // their signs, are removed
                const Eigen::MatrixXd noise = 1e-6 * Eigen::MatrixXd::Random(n, n);
                Eigen::MatrixXd X1 = X + noise;
                Eigen::MatrixXd Y1 = Y - noise;
                core::restore_symmetry(*group, {&X1, &Y1});
                BOOST_TEST(max_difference(X1, X + average(noise, true)) < 1e-13);
                BOOST_TEST(max_difference(Y1, Y - average(noise, true)) < 1e-13);
                Eigen::MatrixXd D1 = D + noise;
                core::restore_symmetry(*group, {&D1});
                BOOST_TEST(max_difference(D1, D + average(noise, false)) < 1e-13);
            }
        }
    }

    void test_gradient_symmetry()
    {
        std::mt19937 rng(17);
        std::vector<Molecule> ms = molecules();
        for (const Molecule& m : more_molecules())
            ms.push_back(m);
        for (const Molecule& m : ms) {
            BOOST_TEST_CONTEXT(m.name)
            {
                const std::shared_ptr<core::System> system = create_system(m);
                const std::shared_ptr<const core::SymmetryData> sd =
                    core::SymmetryData::create(*system, core::SymmetryData::Level::full);
                BOOST_REQUIRE(sd);
                const core::AOGroupAction& H = sd->subgroup();
                const core::AOGroupAction& G = sd->full_group() ? *sd->full_group() : H;
                const std::size_t n = sd->no_aos();

                // the elements of H among those of G, and those of a
                // subgroup of H: the kernel of its irrep chi
                const std::size_t chi = sd->no_irreps() - 1;
                std::vector<std::size_t> all, sub, kernel;
                for (std::size_t g = 0; g < G.order(); ++g) {
                    all.push_back(g);
                    for (std::size_t h = 0; h < sd->order(); ++h)
                        if (sd->element(h) == G.element(g)) {
                            sub.push_back(g);
                            if (sd->character(chi, h) == 1)
                                kernel.push_back(g);
                        }
                }

                const Eigen::MatrixXd P = G.symmetrize(random_symmetric(n, rng));
                const Eigen::MatrixXd Q = H.symmetrize(random_symmetric(n, rng));
                const Eigen::MatrixXd none;
                // transition densities of the irreps 1 and chi of H, not
                // symmetric
                const Eigen::MatrixXd A = Eigen::MatrixXd::Random(n, n);
                const Eigen::MatrixXd X = H.symmetrize(A);
                Eigen::MatrixXd Y = Eigen::MatrixXd::Zero(n, n);
                for (std::size_t h = 0; h < sd->order(); ++h)
                    Y += sd->character(chi, h) * sd->apply(h, A);

                BOOST_TEST_CONTEXT("a density invariant under G")
                    check_gradient_symmetry(
                        *system, G, core::GradientSymmetry(*system, {&P, &P}, {{&none, &none}}),
                        all, rng);
                BOOST_TEST_CONTEXT("one spin invariant under H only")
                    check_gradient_symmetry(
                        *system, G, core::GradientSymmetry(*system, {&P, &Q}), sub, rng);
                // up to its sign
                BOOST_TEST_CONTEXT("a transition density")
                    check_gradient_symmetry(
                        *system, G, core::GradientSymmetry(*system, {&P}, {{&Y, &none}}), sub, rng);
                // the sign has to be that of both
                BOOST_TEST_CONTEXT("two transition densities of different irreps")
                    check_gradient_symmetry(
                        *system, G, core::GradientSymmetry(*system, {&P}, {{&X, &Y}}), kernel, rng);
                // unless they are of different states
                BOOST_TEST_CONTEXT("transition densities of two states")
                    check_gradient_symmetry(
                        *system, G, core::GradientSymmetry(*system, {&P}, {{&X}, {&Y}}), sub, rng);
                BOOST_TEST_CONTEXT("no symmetry")
                {
                    const Eigen::MatrixXd D = random_symmetric(n, rng);
                    check_gradient_symmetry(
                        *system, G, core::GradientSymmetry(*system, {&P, &D}), {0}, rng);
                }
            }
        }

        // atoms related by symmetry with different basis sets: only the
        // plane of the molecule is left of C2v
        const std::shared_ptr<core::System> water = create_system(molecules()[0]);
        water->basis_set.atomic_basis_sets()[1]->add_valence_shell().fill(
            {0}, Eigen::VectorXd::Constant(1, 0.1), Eigen::MatrixXd::Constant(1, 1, 1.0));
        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngineFactory(1e-14).make(water)->overlap_matrix();
        const core::GradientSymmetry gs(*water, {&S});
        BOOST_TEST(gs.order() == 2u);
        BOOST_TEST(gs.is_complete());
        BOOST_TEST(gs.unique_atoms().size() == 3u);

        BOOST_CHECK_THROW(gs.all_atoms(Eigen::MatrixXd::Zero(2, 3)), std::invalid_argument);
        BOOST_CHECK_THROW(gs.average(Eigen::MatrixXd::Zero(2, 3)), std::invalid_argument);
    }
}

test_suite* test_symmetry_data_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("symmetry_data");
    ts->add(BOOST_TEST_CASE(&test_ao_rotation));
    ts->add(BOOST_TEST_CASE(&test_representation));
    ts->add(BOOST_TEST_CASE(&test_symmetry_orbitals));
    ts->add(BOOST_TEST_CASE(&test_other_basis_set));
    ts->add(BOOST_TEST_CASE(&test_blocked_diagonalization));
    ts->add(BOOST_TEST_CASE(&test_refusals));
    ts->add(BOOST_TEST_CASE(&test_unique_points));
    ts->add(BOOST_TEST_CASE(&test_symmetric_xc));
    ts->add(BOOST_TEST_CASE(&test_symmetry_of_frozen_grids));
    ts->add(BOOST_TEST_CASE(&test_restore_symmetry));
    ts->add(BOOST_TEST_CASE(&test_symmetric_shell_pairs));
    ts->add(BOOST_TEST_CASE(&test_skeleton_jk));
    ts->add(BOOST_TEST_CASE(&test_symmetric_two_electron_gradient));
    ts->add(BOOST_TEST_CASE(&test_full_group));
    ts->add(BOOST_TEST_CASE(&test_mo_irreps));
    ts->add(BOOST_TEST_CASE(&test_irreps));
    ts->add(BOOST_TEST_CASE(&test_response_jk));
    ts->add(BOOST_TEST_CASE(&test_matrix_symmetry));
    ts->add(BOOST_TEST_CASE(&test_gradient_symmetry));
    return ts;
}
