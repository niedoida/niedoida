/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// The atoms of a promolecule: the convergence of their SCF calculations to
// the thresholds, the same density in every run, and the spherical symmetry;
// and the DIIS extrapolation with linearly dependent error vectors, and ADIIS
// where DIIS does not converge.

#include <boost/test/unit_test.hpp>

#include "core_kit/atomic_fragment.hpp"
#include "core_kit/core_kit.hpp"
#include "grid_kit/grid_kit.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_efield.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "gto_kit/xc_integral_engine_factory.hpp"
#include "scf_kit/scf_kit.hpp"
#include "xc_kit/xc_methods.hpp"

#include "test_systems.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    std::shared_ptr<core::System> atom(const std::string& symbol,
                                       const std::string& basis_set)
    {
        std::ifstream file(std::string(NIEDOIDA_BASIS_SETS_DIR) + "/" +
                           basis_set);
        BOOST_REQUIRE_MESSAGE(file.good(), "cannot open " << basis_set);
        std::stringstream basis;
        basis << file.rdbuf();

        std::vector<std::string> symbols{symbol};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.0, 0.0, 0.0}}};
        std::vector<std::string> labels{symbol};
        std::shared_ptr<core::System> system =
            create_simple_system(symbols, coords, labels, basis);
        system->atomic_fragment = true;
        return system;
    }

    // Hartree-Fock and B3LYP atoms, with the default grid
    struct Method {
        explicit Method(const std::string& theory) :
            one_e(new gto::OS1OneElectronIntegralEngineFactory(1e-12)),
            two_e(new gto::OS1TwoElectronIntegralEngineFactory(1e-12)),
            potential(new core::TotalEFieldPotentialFactory),
            energy(new core::TotalEFieldEnergyFactory)
        {
            potential->contributions.push_back(
                std::make_shared<gto::OS1NucPotentialFactory>());
            energy->contributions.push_back(
                std::make_shared<core::Nuc2EnergyFactory>());

            const std::shared_ptr<const core::JKMatrixGeneratorFactory> jk(
                new core::CombinedJKMatrixGeneratorFactory(two_e, 1e-12, 64));
            const xc::XCMethod& method = *xc::find_xc_method(theory);
            if (!method.functional) {
                fock.reset(new core::HFFockMatrixGeneratorFactory(jk));
                return;
            }

            const std::shared_ptr<const core::AOValueEngineFactory> aove(
                new gto::GTOValueEngineFactory);
            const std::shared_ptr<const grid::GridFactory> grid(
                new grid::GridFactory(
                    aove,
                    &gto::gto_shell_range,
                    method.functional,
                    grid::GridFactory::ANGULAR_RHO0_ADAPTIVE_GRID,
                    grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID,
                    1e-7,
                    75,
                    974));
            const std::shared_ptr<
                const core::QuasiOneElectronIntegralEngineFactory>
                xc_factory(new gto::XCIntegralEngineFactory(
                    grid, aove, method.functional, 64 << 20));
            fock.reset(new core::HybridKSFockMatrixGeneratorFactory(
                jk, xc_factory, method.exact_exchange, 1));
        }

        std::unique_ptr<core::AtomicFragment>
        fragment(std::shared_ptr<const core::System> system) const
        {
            return std::make_unique<core::AtomicFragment>(
                system, 0, one_e, two_e, potential, energy, fock);
        }

        std::shared_ptr<const core::OneElectronIntegralEngineFactory> one_e;
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e;
        std::shared_ptr<core::TotalEFieldPotentialFactory> potential;
        std::shared_ptr<core::TotalEFieldEnergyFactory> energy;
        std::shared_ptr<const core::FockMatrixGeneratorFactory> fock;
    };

    Eigen::MatrixXd total_density(const core::AtomicFragment& f)
    {
        return f.average_density_matrix(core::SPIN_ALPHA) +
               f.average_density_matrix(core::SPIN_BETA);
    }

    // The largest element of FPS - SPF for the density matrix P of the
    // fragment and its own Fock matrix F, that of the average potential of
    // both spins: 0 for the solution of the SCF equations, whatever the
    // sequence of iterations that led to P.
    double commutator(const Method& method,
                      std::shared_ptr<core::System> system,
                      const core::AtomicFragment& f)
    {
        const Eigen::MatrixXd S = method.one_e->make(system)->overlap_matrix();
        const Eigen::MatrixXd h =
            method.one_e->make(system)->kinetic_matrix() +
            method.potential->make(system)->potential_matrix();
        system->external_potential_matrix.reset(new Eigen::MatrixXd(
            method.potential->make(system)->potential_matrix()));
        system->basis_set.overlap_matrix.reset(new Eigen::MatrixXd(S));
        system->basis_set.kinetic_matrix.reset(
            new Eigen::MatrixXd(method.one_e->make(system)->kinetic_matrix()));
        system->basis_set.schwartz_estimator.reset(
            new core::SchwartzEstimator(*system, *method.two_e->make(system)));

        const std::unique_ptr<core::FockMatrixGenerator> g =
            method.fock->make(system);
        g->set_density_matrix(f.average_density_matrix(core::SPIN_ALPHA),
                              f.average_density_matrix(core::SPIN_BETA));
        const Eigen::MatrixXd F = h + g->coulomb_matrix() +
                                  0.5 * (g->exchange_matrix(core::SPIN_ALPHA) +
                                         g->exchange_matrix(core::SPIN_BETA));
        const Eigen::MatrixXd FPS = F * total_density(f) * S;
        return (FPS - FPS.transpose()).cwiseAbs().maxCoeff();
    }

    // The largest deviation of a density matrix from that of a spherical
    // atom, whose block for two sets of 2l + 1 functions is a multiple of
    // the unit matrix, and 0 for different l.
    double asphericity(const core::System& system, const Eigen::MatrixXd& P)
    {
        std::vector<std::pair<unsigned, std::size_t>> sets;
        std::size_t n = 0;
        for (const core::Shell* shell :
             system.basis_set.atomic_basis_sets()[0]->valence_shells())
            for (const unsigned l : shell->l()) {
                sets.emplace_back(l, n);
                n += 2 * l + 1;
            }

        double result = 0;
        for (const auto& [l1, i] : sets)
            for (const auto& [l2, j] : sets) {
                Eigen::MatrixXd B = P.block(i, j, 2 * l1 + 1, 2 * l2 + 1);
                if (l1 == l2)
                    B.diagonal().array() -= B.trace() / (2 * l1 + 1);
                result = std::max(result, B.cwiseAbs().maxCoeff());
            }
        return result;
    }

    // The atoms converge to the thresholds, to a solution of the SCF
    // equations, and to the same one in every run.  H has a single degree
    // of freedom in this basis set, so that three error vectors of DIIS are
    // always linearly dependent; the 3d orbitals of Fe, Ni and Cu, which are
    // partly occupied, have a lower energy than 4s.
    //
    // The rounding errors differ between the runs, as the threads add up
    // their parts of the Fock matrix in any order.  In C, errors of 1e-13
    // are enough to change the density by up to 6e-8, and now and then the
    // number of iterations, also with Hartree-Fock.  So the densities have
    // to agree to the threshold of the SCF calculation only.
    void test_convergence()
    {
        for (const std::string theory : {"hf", "b3lyp"}) {
            const Method method(theory);
            for (const auto& [symbol, basis_set] :
                 std::vector<std::pair<std::string, std::string>>{
                     {"H", "g94-def2-svp.base"},
                     {"He", "g94-def2-svp.base"},
                     {"C", "g94-def2-svp.base"},
                     {"O", "g94-def2-svp.base"},
                     {"Ne", "g94-def2-svp.base"},
                     {"Cl", "g94-def2-svp.base"},
                     {"Sc", "g94-3-21g.base"},
                     {"Fe", "g94-3-21g.base"},
                     {"Ni", "g94-3-21g.base"},
                     {"Cu", "g94-3-21g.base"},
                     {"Br", "g94-3-21g.base"},
                     {"Ag", "g94-3-21g.base"}}) {
                BOOST_TEST_CONTEXT(symbol << ", " << theory)
                {
                    const std::shared_ptr<core::System> system =
                        atom(symbol, basis_set);
                    const std::unique_ptr<core::AtomicFragment> f =
                        method.fragment(system);
                    const Eigen::MatrixXd P = total_density(*f);

                    BOOST_CHECK(!f->hartree_fock());
                    BOOST_CHECK(f->no_iterations() < 25);
                    BOOST_CHECK_SMALL(
                        (P * method.one_e->make(system)->overlap_matrix())
                                .trace() -
                            system->no_electrons(),
                        1e-8);
                    BOOST_CHECK_SMALL(asphericity(*system, P), 1e-10);
                    BOOST_CHECK_SMALL(commutator(method, system, *f), 1e-6);

                    for (int run = 0; run < 3; ++run) {
                        const std::unique_ptr<core::AtomicFragment> g =
                            method.fragment(system);
                        BOOST_CHECK(!g->hartree_fock());
                        BOOST_CHECK(g->no_iterations() < 25);
                        BOOST_CHECK_SMALL(
                            (total_density(*g) - P).cwiseAbs().maxCoeff(),
                            core::AtomicFragment::density_threshold);
                    }
                }
            }
        }
    }

    // The 1s orbital of Li has a node at 5.76 bohr in the cc-pVTZ basis set,
    // where a radial shell of the grid lies.  The B3LYP potential of the
    // spin with this orbital only jumps there, and with it the Fock matrix,
    // so there is no density to converge to.  DIIS then wanders, and in some
    // runs ends at a density 19 millihartree above the right one.  The atom
    // has to be the Hartree-Fock one, in every run.
    void test_no_solution()
    {
        const Method method("b3lyp");
        // the functions of LITHIUM in molcas-cc-pVTZ.base, without d and f,
        // which the atom does not use
        std::vector<std::string> symbols{"Li"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.0, 0.0, 0.0}}};
        std::vector<std::string> labels{"Li"};
        std::stringstream basis;
        basis << "BASIS=\"cc-pVTZ\" \n"
              << "Li     0 \n"
              << "S  11   1.00 \n"
              << "   5988.0000000      0.0001330 \n"
              << "    898.9000000      0.0010250 \n"
              << "    205.9000000      0.0052720 \n"
              << "     59.2400000      0.0209290 \n"
              << "     19.8700000      0.0663400 \n"
              << "      7.4060000      0.1657750 \n"
              << "      2.9300000      0.3150380 \n"
              << "      1.1890000      0.3935230 \n"
              << "      0.4798000      0.1908700 \n"
              << "      0.0750900      0.0054140 \n"
              << "      0.0283200     -0.0013280 \n"
              << "S  11   1.00 \n"
              << "   5988.0000000     -0.0000210 \n"
              << "    898.9000000     -0.0001610 \n"
              << "    205.9000000     -0.0008200 \n"
              << "     59.2400000     -0.0033260 \n"
              << "     19.8700000     -0.0105190 \n"
              << "      7.4060000     -0.0280970 \n"
              << "      2.9300000     -0.0559360 \n"
              << "      1.1890000     -0.0992370 \n"
              << "      0.4798000     -0.1121890 \n"
              << "      0.0750900      0.5678890 \n"
              << "      0.0283200      0.5303820 \n"
              << "S   1   1.00 \n"
              << "      0.0750900      1.0000000 \n"
              << "S   1   1.00 \n"
              << "      0.0283200      1.0000000 \n"
              << "****\n";
        const std::shared_ptr<core::System> system =
            create_simple_system(symbols, coords, labels, basis);
        system->atomic_fragment = true;

        const std::unique_ptr<core::AtomicFragment> f = method.fragment(system);
        BOOST_CHECK(f->hartree_fock());
        const Eigen::MatrixXd P = total_density(*f);
        BOOST_CHECK_SMALL(
            (P * method.one_e->make(system)->overlap_matrix()).trace() - 3.0,
            1e-8);
        BOOST_CHECK_SMALL(asphericity(*system, P), 1e-10);
        BOOST_CHECK_SMALL(commutator(Method("hf"), system, *f), 1e-6);
        for (unsigned i = 0; i < 4; ++i)
            BOOST_CHECK_SMALL((total_density(*method.fragment(system)) - P)
                                  .cwiseAbs()
                                  .maxCoeff(),
                              1e-8);
    }

    // With two orbitals, one of them occupied, the error vectors have a
    // single degree of freedom, the element F(0, 1).  Two of them determine
    // the extrapolation to 0, and the newest two have to be used.
    void test_diis_dependent_vectors()
    {
        const Eigen::MatrixXd S = Eigen::MatrixXd::Identity(2, 2);
        const Eigen::MatrixXd h = Eigen::MatrixXd::Zero(2, 2);
        Eigen::MatrixXd P = Eigen::MatrixXd::Zero(2, 2);
        P(0, 0) = 1;

        scf::DIIS diis(0.5);
        auto apply = [&](double diagonal, double coupling) {
            const Eigen::MatrixXd F{{diagonal, coupling},
                                    {coupling, 2 * diagonal}};
            return diis.apply(S, h, F, P, F, P, 0).first;
        };

        double last_diagonal = 1, last_coupling = 0.3;
        const Eigen::MatrixXd first = apply(last_diagonal, last_coupling);
        BOOST_CHECK_SMALL(first(0, 0) - last_diagonal, 1e-12);

        for (const auto& [diagonal, coupling] :
             std::vector<std::pair<double, double>>{{2, 0.1},
                                                    {4, -0.05},
                                                    {5, 0.01},
                                                    {5.5, 0.002},
                                                    {5.6, 3e-5},
                                                    {5.61, -4e-8}}) {
            const Eigen::MatrixXd F = apply(diagonal, coupling);
            const double c = -last_coupling / (coupling - last_coupling);
            const double expected = c * diagonal + (1 - c) * last_diagonal;
            BOOST_CHECK_SMALL(F(0, 1), 1e-10);
            BOOST_CHECK_SMALL(F(0, 0) - expected, 1e-7);
            BOOST_CHECK_SMALL(F(1, 1) - 2 * expected, 1e-7);
            last_diagonal = diagonal;
            last_coupling = coupling;
        }

        // the same error vector again: the newest matrix replaces the
        // previous one, instead of leaving the result as it was
        const double c = 3e-5 / (3e-5 + 4e-8);
        BOOST_CHECK_SMALL(
            apply(7, last_coupling)(0, 0) - (c * 7 + (1 - c) * 5.6), 1e-7);
    }

    // DIIS that stays above the lowest energy goes on with ADIIS, from the
    // density of this energy.  Here F = h + k P for one electron of each spin
    // in two orbitals, so that the energy is known for every P.
    void test_adiis()
    {
        const Eigen::MatrixXd S = Eigen::MatrixXd::Identity(2, 2);
        const Eigen::MatrixXd h{{0.0, 0.3}, {0.3, 1.0}};
        const double k = 2;

        const auto density = [](double angle) -> Eigen::MatrixXd {
            const Eigen::Vector2d c(std::cos(angle), std::sin(angle));
            return c * c.transpose();
        };
        const auto fock = [&](const Eigen::MatrixXd& P) -> Eigen::MatrixXd {
            return h + k * P;
        };
        const auto apply = [&](scf::DIIS& diis, double angle, double E) {
            const Eigen::MatrixXd P = density(angle);
            const Eigen::MatrixXd g = k * P;
            return diis.apply(S, h, g, P, g, P, E).first;
        };

        const double lowest = 0.6;
        const auto wander = [&](scf::DIIS& diis, unsigned n, double E) {
            for (unsigned i = 0; i < n; ++i)
                apply(diis, 0.8 + 0.1 * i, E);
        };

        // not without being asked to, nor for energies that are hardly higher
        for (const bool adiis : {false, true}) {
            scf::DIIS diis(0.5, Eigen::MatrixXd(), adiis);
            apply(diis, lowest, -1);
            wander(diis,
                   2 * scf::DIIS::max_no_high,
                   adiis ? -1 + 0.5 * scf::DIIS::high : -0.9);
            BOOST_CHECK(!diis.adiis_active());
        }

        scf::DIIS diis(0.5, Eigen::MatrixXd(), true);
        apply(diis, 1.1, -0.5);
        apply(diis, lowest, -1);
        wander(diis, scf::DIIS::max_no_high - 1, -0.9);
        BOOST_CHECK(!diis.adiis_active());

        const Eigen::MatrixXd P_0 = density(lowest);
        BOOST_CHECK_SMALL(
            (apply(diis, 0.2, -0.9) - fock(P_0)).cwiseAbs().maxCoeff(), 1e-12);
        BOOST_CHECK(diis.adiis_active());

        // the lowest energy on the line between two density matrices
        const double angle = -1.0;
        const Eigen::MatrixXd dP = density(angle) - P_0;
        const double c =
            -dP.cwiseProduct(fock(P_0)).sum() / (k * dP.squaredNorm());
        BOOST_REQUIRE(c > 0.1 && c < 0.9);
        BOOST_CHECK_SMALL((apply(diis, angle, -0.9) - fock(P_0 + c * dP))
                              .cwiseAbs()
                              .maxCoeff(),
                          1e-12);
        BOOST_CHECK(diis.adiis_active());

        // the lowest orbital of h is one of F, too
        apply(diis, 0.5 * std::atan2(0.6, -1.0) - std::acos(-1.0) / 2, -1.1);
        BOOST_CHECK(!diis.adiis_active());

        diis.reset();
        apply(diis, lowest, -1);
        wander(diis, scf::DIIS::max_no_high - 1, -0.9);
        BOOST_CHECK(!diis.adiis_active());
    }
}

test_suite* test_atomic_fragment_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("atomic_fragment");

    ts->add(BOOST_TEST_CASE(&test_diis_dependent_vectors));
    ts->add(BOOST_TEST_CASE(&test_adiis));
    ts->add(BOOST_TEST_CASE(&test_convergence));
    ts->add(BOOST_TEST_CASE(&test_no_solution));

    return ts;
}
