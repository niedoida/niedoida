/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the exchange-correlation terms of the excited-state code against
// central finite differences of the ground-state XC potential matrices
// V_alpha and V_beta of the SCF (gto::XCIntegralEngine), on the same grid:
//
//  - the closed-shell kernel of XCMultiKernelGenerator, f_aa + f_ab
//    (singlets) and f_aa - f_ab (triplets), against the change of V_alpha
//    when both spin densities change by the same matrix or by opposite
//    ones;
//  - its spin-resolved response potentials, against the change of V_alpha
//    and V_beta for independent alpha and beta perturbations, of an
//    open-shell and of a closed-shell ground state;
//  - its response to densities between occupied and virtual orbitals,
//    against the matrix elements of the same potentials;
//  - kernel_damping and kernel_variables, the changes the kernel makes where
//    the density is low;
//  - excitation_potential, against central differences of the singlet
//    kernel along the transition density;
//  - excitation_gradient, against central differences in the nuclear
//    coordinates of the XC terms of the excitation energy, evaluated with
//    the kernel and V on a grid that stays in place.
//
// V itself is checked first as the derivative of the XC energy. The
// system is water with d functions on O and p functions on H, and the
// densities are built from the orbitals of the core Hamiltonian; the
// functionals are SVWN, PBE, the XC part of B3LYP and, but for the last
// two, the meta-GGA TPSS and r2SCAN and the XC part of M06-2X.

#include <boost/test/unit_test.hpp>

#include <array>
#include <cmath>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/symmetry_data.hpp"
#include "core_kit/system.hpp"
#include "grid_kit/grid_factory.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_efield.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "gto_kit/xc_integral_engine_factory.hpp"
#include "misc_kit/linear_algebra.hpp"
#include "td_kit/xc_kernel_generator.hpp"
#include "xc_kit/xc_methods.hpp"

#include "test_systems.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    struct Functional {
        std::string name;
        xc::XCFunctional xc_functional;
        // of the largest error relative to the largest element
        double tolerance;
    };

    // The errors are below 2e-8, except for excitation_potential, whose
    // third derivatives are themselves finite differences (8e-8 with PBE,
    // 1.3e-7 with B3LYP).
    std::vector<Functional> functionals()
    {
        std::vector<Functional> f;
        for (const char* const name :
             {"svwn", "pbe", "b3lyp", "tpss", "r2scan", "m06-2x"}) {
            const xc::XCMethod* const m = xc::find_xc_method(name);
            BOOST_REQUIRE(m);
            f.push_back({m->display_name, m->functional, 1e-6});
        }
        return f;
    }

    // the LDA and GGA functionals among them, the only ones with the terms of
    // excited-state gradients
    std::vector<Functional> functionals_with_excitation_terms()
    {
        std::vector<Functional> f = functionals();
        std::erase_if(f, [](const Functional& x) {
            return x.xc_functional.needs_tau();
        });
        return f;
    }

    // water (bohr), with no atom on a symmetry element; 3-21G with a d
    // shell on O and a p shell on each H
    std::shared_ptr<core::System> create_system()
    {
        std::vector<std::string> symbols{"O", "H", "H"};
        std::vector<Eigen::VectorXd> coords{
            Eigen::VectorXd{{0.05, -0.10, 0.12}},
            Eigen::VectorXd{{1.45, 0.08, -0.95}},
            Eigen::VectorXd{{-1.38, 0.21, -1.02}}};
        std::vector<std::string> labels{"O1", "H1", "H2"};
        std::stringstream basis;

        basis << "BASIS=\"test\" \n"
              << "O     0 \n"
              << "S   3   1.00 \n"
              << "    322.0370000              0.0592394 \n"
              << "     48.4308000              0.3515000 \n"
              << "     10.4206000              0.7076580 \n"
              << "SP   2   1.00 \n"
              << "      7.4029400             -0.4044530              "
                 "0.2445860 \n"
              << "      1.5762000              1.2215600              "
                 "0.8539550 \n"
              << "SP   1   1.00 \n"
              << "      0.3736840              1.0000000              "
                 "1.0000000 \n"
              << "D   1   1.00 \n"
              << "      0.8000000              1.0000000 \n"
              << "****\n"
              << "H     0 \n"
              << "S   2   1.00 \n"
              << "      5.4471780              0.1562850 \n"
              << "      0.8245470              0.9046910 \n"
              << "S   1   1.00 \n"
              << "      0.1831920              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      1.1000000              1.0000000 \n"
              << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    // ethylene (bohr), D2h, with the symmetry of the SCF
    std::shared_ptr<core::System> create_symmetric_system()
    {
        std::stringstream basis("BASIS=\"test\" \n"
                                "C     0 \n"
                                "S   1   1.00 \n"
                                "      3.5000000              1.0000000 \n"
                                "SP   1   1.00 \n"
                                "      0.6000000              1.0000000 "
                                "             1.0000000 \n"
                                "D   1   1.00 \n"
                                "      0.9000000              1.0000000 \n"
                                "****\n"
                                "H     0 \n"
                                "S   1   1.00 \n"
                                "      0.6000000              1.0000000 \n"
                                "P   1   1.00 \n"
                                "      0.7000000              1.0000000 \n"
                                "****\n");
        const auto system = create_simple_system(
            {"C", "C", "H", "H", "H", "H"},
            {Eigen::VectorXd{{0, 0, 1.26}},
             Eigen::VectorXd{{0, 0, -1.26}},
             Eigen::VectorXd{{0, 1.75, 2.33}},
             Eigen::VectorXd{{0, -1.75, 2.33}},
             Eigen::VectorXd{{0, 1.75, -2.33}},
             Eigen::VectorXd{{0, -1.75, -2.33}}},
            {"C1", "C2", "H1", "H2", "H3", "H4"},
            basis);
        for (std::size_t a = 0; a < system->atoms.size(); ++a)
            for (unsigned j = 0; j < 3; ++j)
                system->atoms[a]->coords[j] =
                    system->symmetry_info->symmetrized_coords()(a, j);
        system->scf_symmetry = core::SymmetryData::abelian(*system);
        return system;
    }

    // irregular numbers in [-1, 1]
    Eigen::MatrixXd pseudo_random(Eigen::Index rows, Eigen::Index cols,
                                  double seed)
    {
        Eigen::MatrixXd m(rows, cols);
        for (Eigen::Index i = 0; i < rows; ++i)
            for (Eigen::Index j = 0; j < cols; ++j)
                m(i, j) = std::sin(seed + 1.7 * double(i) + 3.1 * double(j) +
                                   0.37 * double(i * j));
        return m;
    }

    // one perturbation per slice, the same for both spins
    std::vector<la::Tensor3>
    perturbations(const std::vector<Eigen::MatrixXd>& alpha,
                  const std::vector<Eigen::MatrixXd>& beta)
    {
        const Eigen::Index n = alpha.front().rows();
        const Eigen::Index k = Eigen::Index(alpha.size());

        std::vector<la::Tensor3> P(2);
        P[core::SPIN_ALPHA] = la::zeros(n, n, k);
        P[core::SPIN_BETA] = la::zeros(n, n, k);
        for (Eigen::Index i = 0; i < k; ++i) {
            la::slice(P[core::SPIN_ALPHA], i) = alpha[std::size_t(i)];
            la::slice(P[core::SPIN_BETA], i) = beta[std::size_t(i)];
        }

        return P;
    }

    class Setup {
    public:
        // grid_response: that of the kernel generators, i.e. of
        // excitation_gradient
        explicit Setup(const xc::XCFunctional& xc_functional,
                       bool grid_response = false,
                       std::shared_ptr<core::System> molecule = create_system()):
            system(std::move(molecule)),
            m_aove_factory(std::make_shared<gto::GTOValueEngineFactory>()),
            m_xc_functional(xc_functional),
            m_grid_response(grid_response)
        {
            // GridFactory keeps the grid it made for a System object, so
            // the grid made here, at the starting geometry, stays where it
            // is when the atoms of `system` move: the finite differences in
            // the nuclear coordinates then leave out the grid response,
            // unless make_grids() is called at every geometry
            make_grids();

            const auto one_e_ie =
                gto::OS1OneElectronIntegralEngineFactory(1e-12).make(system);
            const Eigen::MatrixXd H =
                one_e_ie->kinetic_matrix() +
                gto::OS1NucPotentialFactory().make(system)->potential_matrix();
            const Eigen::GeneralizedSelfAdjointEigenSolver<Eigen::MatrixXd> es(
                H, one_e_ie->overlap_matrix());
            orbitals = es.eigenvectors();
        }

        // new factories, and a grid at the present positions of the atoms
        void make_grids()
        {
            const xc::XCFunctional& xc_functional = m_xc_functional;
            const auto grid_type = grid::GridFactory::PRUNED_GRID;
            const auto angular_grid_type =
                grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID;

            using XCIEFactory = gto::XCIntegralEngineFactory;
            using KernelFactory = td::XCMultiKernelGeneratorFactory;

            m_grid_factory = std::make_shared<grid::GridFactory>(
                m_aove_factory, &gto::gto_shell_range, xc_functional,
                grid_type, angular_grid_type, 1e-6, 50, 302);
            m_xc_ie_factory = std::make_shared<XCIEFactory>(
                m_grid_factory, m_aove_factory, xc_functional, 64);

            m_kernel_factory = std::make_shared<KernelFactory>(
                m_grid_factory, m_aove_factory, xc_functional, 64,
                m_grid_response);

            m_grid_factory->make(system);
        }

        // the density matrix of one spin with the lowest no_occ orbitals
        // occupied and the others occupied by 0.02: the density of any
        // perturbation C Q C^T is then at most 50 |Q| times this one, so
        // that the displaced densities of the finite differences stay
        // positive, also far from the nuclei, where the virtual orbitals
        // reach further than the occupied ones
        Eigen::MatrixXd density(Eigen::Index no_occ) const
        {
            Eigen::VectorXd n =
                Eigen::VectorXd::Constant(orbitals.cols(), 0.02);
            n.head(no_occ).setOnes();
            return orbitals * n.asDiagonal() * orbitals.transpose();
        }

        // a symmetrized transition density sym(C_o M C_v^T), |M| = 1/sqrt(2)
        Eigen::MatrixXd transition_density(Eigen::Index no_occ,
                                           double seed) const
        {
            const Eigen::Index no_virt = orbitals.cols() - no_occ;
            Eigen::MatrixXd M = pseudo_random(no_occ, no_virt, seed);
            M /= std::sqrt(2.0) * M.norm();
            const Eigen::MatrixXd X = orbitals.leftCols(no_occ) * M *
                                      orbitals.rightCols(no_virt).transpose();
            return 0.5 * (X + X.transpose());
        }

        // a symmetric matrix over all the orbitals, like a difference density
        Eigen::MatrixXd difference_density(double seed) const
        {
            const Eigen::Index n = orbitals.cols();
            const Eigen::MatrixXd R = pseudo_random(n, n, seed);
            Eigen::MatrixXd Q = R + R.transpose();
            Q *= 0.5 / Q.norm();
            return orbitals * Q * orbitals.transpose();
        }

        double energy(const Eigen::MatrixXd& P_alpha,
                      const Eigen::MatrixXd& P_beta) const
        {
            const auto xc_ie = m_xc_ie_factory->make(system);
            xc_ie->set_density_matrix(P_alpha, P_beta);
            return xc_ie->energy();
        }

        // V_alpha and V_beta
        std::array<Eigen::MatrixXd, 2>
        potentials(const Eigen::MatrixXd& P_alpha,
                   const Eigen::MatrixXd& P_beta) const
        {
            const auto xc_ie = m_xc_ie_factory->make(system);
            xc_ie->set_density_matrix(P_alpha, P_beta);
            return {xc_ie->integrals(core::SPIN_ALPHA),
                    xc_ie->integrals(core::SPIN_BETA)};
        }

        // a new generator, for the present positions of the atoms
        std::unique_ptr<td::XCMultiKernelGenerator> kernel_generator() const
        {
            return m_kernel_factory->make(system);
        }

        // One that takes the system for unsymmetric. It looks for the
        // symmetry of the grid when it is made.
        std::unique_ptr<td::XCMultiKernelGenerator>
        kernel_generator_without_symmetry() const
        {
            const auto symmetry = std::exchange(system->scf_symmetry, nullptr);
            auto kernel = m_kernel_factory->make(system);
            system->scf_symmetry = symmetry;
            return kernel;
        }

        std::shared_ptr<core::System> system;
        Eigen::MatrixXd orbitals;

    private:
        std::shared_ptr<const core::AOValueEngineFactory> m_aove_factory;
        xc::XCFunctional m_xc_functional;
        bool m_grid_response;
        std::shared_ptr<grid::GridFactory> m_grid_factory;
        std::shared_ptr<const core::QuasiOneElectronIntegralEngineFactory>
            m_xc_ie_factory;
        std::shared_ptr<const td::XCMultiKernelGeneratorFactory>
            m_kernel_factory;
    };

    // max |a - b| / max |b|
    double relative_error(const Eigen::MatrixXd& a, const Eigen::MatrixXd& b)
    {
        return (a - b).cwiseAbs().maxCoeff() / b.cwiseAbs().maxCoeff();
    }

    void check(const std::string& what, const Eigen::MatrixXd& analytic,
               const Eigen::MatrixXd& fd, double tolerance)
    {
        const double e = relative_error(analytic, fd);
        BOOST_TEST_MESSAGE(what << ": relative error " << e);
        BOOST_CHECK_MESSAGE(e < tolerance, what << ": relative error " << e
                                                << " above " << tolerance);
    }

    const Eigen::Index no_occ = 5;

    using Perturbation = td::XCMultiKernelGenerator::Perturbation;

    // dE_xc/dP_s = V_s, the reference of the tests below; with a closed-
    // shell ground state, V at the centre comes from the unpolarized
    // integrator and the energies from the polarized one
    void test_potential()
    {
        const double h = 1e-5;

        for (const auto& f : functionals()) {
            const Setup s(f.xc_functional);

            for (const Eigen::Index no_beta : {no_occ, no_occ - 1}) {
                const Eigen::MatrixXd Pa = s.density(no_occ);
                const Eigen::MatrixXd Pb = s.density(no_beta);
                const Eigen::MatrixXd da = s.difference_density(0.3);
                const Eigen::MatrixXd db = s.difference_density(1.9);

                const auto V = s.potentials(Pa, Pb);
                const double analytic = da.cwiseProduct(V[0]).sum() +
                                        db.cwiseProduct(V[1]).sum();
                const double fd = (s.energy(Pa + h * da, Pb + h * db) -
                                   s.energy(Pa - h * da, Pb - h * db)) /
                                  (2 * h);

                check(f.name + " potential, " + std::to_string(no_occ) +
                          " alpha and " + std::to_string(no_beta) +
                          " beta electrons",
                      Eigen::MatrixXd::Constant(1, 1, analytic),
                      Eigen::MatrixXd::Constant(1, 1, fd), f.tolerance);
            }
        }
    }

    // f_aa + f_ab and f_aa - f_ab of a closed-shell ground state
    void test_closed_shell_kernel()
    {
        const double h = 1e-5;

        for (const auto& f : functionals()) {
            const Setup s(f.xc_functional);
            const Eigen::MatrixXd P = s.density(no_occ);
            const std::vector<Eigen::MatrixXd> d = {
                s.transition_density(no_occ, 0.7), s.difference_density(2.3)};

            const auto kernel = s.kernel_generator();

            for (const auto perturbation :
                 {Perturbation::SINGLET, Perturbation::TRIPLET,
                  Perturbation::GROUND_STATE}) {
                kernel->set_density_matrix(P, P, perturbations(d, d),
                                           perturbation);

                const bool singlet = perturbation != Perturbation::TRIPLET;

                for (std::size_t k = 0; k < d.size(); ++k) {
                    const Eigen::MatrixXd da = h * d[k];
                    const Eigen::MatrixXd db = singlet ? da : -da;
                    const Eigen::MatrixXd fd =
                        (s.potentials(P + da, P + db)[0] -
                         s.potentials(P - da, P - db)[0]) /
                        (2 * h);

                    check(f.name + " perturbation " + std::to_string(k) +
                              (singlet ? ", f_aa + f_ab" : ", f_aa - f_ab"),
                          kernel->response_potential(k, core::SPIN_ALPHA), fd,
                          f.tolerance);
                }
            }
        }
    }

    // The response to X between no_occ[s] occupied orbitals of each spin and
    // the others, against the elements of the potentials of the matrices
    // C_o X C_v^T + C_v X^T C_o^T; irreps[n], if any, is that of the density
    // n, and X and the response have elements in it only. With symmetry, both
    // against the potentials integrated without it, over the whole grid.
    // dP_ground is added to the densities of the ground state.
    void check_response(const std::string& what,
                        const Setup& s,
                        const std::vector<Eigen::Index>& no_occ,
                        Eigen::Index no_densities,
                        const std::vector<std::size_t>& irreps,
                        Perturbation perturbation,
                        const Eigen::MatrixXd* dP_ground = nullptr)
    {
        const Eigen::Index n = s.orbitals.rows();

        std::vector<td::OrbitalSpaces> orbitals;
        std::vector<la::Tensor3> X, dP;
        // 1 for the elements in the irrep of the density, 0 for the others
        std::vector<la::Tensor3> mask;

        for (std::size_t spin = 0; spin < no_occ.size(); ++spin) {
            const Eigen::Index no = no_occ[spin];
            const Eigen::Index nv = s.orbitals.cols() - no;
            const Eigen::MatrixXd Co = s.orbitals.leftCols(no);
            const Eigen::MatrixXd Cv = s.orbitals.rightCols(nv);
            orbitals.push_back({Co, Cv});
            X.emplace_back(no, nv, no_densities);
            mask.emplace_back(no, nv, no_densities);
            mask.back().setConstant(1);
            dP.emplace_back(n, n, no_densities);

            if (!irreps.empty()) {
                const core::SymmetryData& sd = *s.system->scf_symmetry;
                const auto mo = sd.orbital_irreps(s.orbitals);
                BOOST_REQUIRE_EQUAL(mo.size(), std::size_t(no + nv));
                for (Eigen::Index k = 0; k < no_densities; ++k)
                    for (Eigen::Index i = 0; i < no; ++i)
                        for (Eigen::Index a = 0; a < nv; ++a)
                            mask.back()(i, a, k) =
                                sd.irrep_product(mo[std::size_t(i)],
                                                 mo[std::size_t(no + a)]) ==
                                irreps[std::size_t(k)];
            }

            for (Eigen::Index k = 0; k < no_densities; ++k) {
                la::slice(X.back(), k) =
                    pseudo_random(no, nv, 0.7 * double(k) + 2.1 * double(spin))
                        .cwiseProduct(la::slice(mask.back(), k));
                const Eigen::MatrixXd p =
                    Co * la::slice(X.back(), k) * Cv.transpose();
                la::slice(dP.back(), k) = p + p.transpose();
            }
        }

        Eigen::MatrixXd Pa = s.density(no_occ.front());
        Eigen::MatrixXd Pb = s.density(no_occ.back());
        if (dP_ground) {
            Pa += *dP_ground;
            Pb += *dP_ground;
        }

        const bool unique_points = !irreps.empty() && !dP_ground;

        const auto kernel = s.kernel_generator();
        const std::vector<la::Tensor3> r =
            kernel->response(Pa, Pb, orbitals, X, perturbation);
        BOOST_REQUIRE_EQUAL(r.size(), no_occ.size());
        BOOST_CHECK_EQUAL(kernel->used_unique_points(), unique_points);

        kernel->set_density_matrix(Pa, Pb, dP, perturbation);
        BOOST_CHECK_EQUAL(kernel->used_unique_points(), unique_points);

        const auto reference = s.kernel_generator_without_symmetry();
        if (s.system->scf_symmetry) {
            reference->set_density_matrix(Pa, Pb, dP, perturbation);
            BOOST_CHECK(!reference->used_unique_points());
        }

        for (std::size_t spin = 0; spin < no_occ.size(); ++spin)
            for (Eigen::Index k = 0; k < no_densities; ++k) {
                if (no_occ[spin] == 0) {
                    BOOST_CHECK_EQUAL(r[spin].dimension(0), 0);
                    continue;
                }
                const std::string density = what + ", density " +
                                            std::to_string(k) + ", spin " +
                                            std::to_string(spin);
                const Eigen::MatrixXd V = kernel->response_potential(
                    std::size_t(k), core::Spin(spin));
                const Eigen::MatrixXd V_ov = orbitals[spin].occ.transpose() * V *
                                             orbitals[spin].virt;
                check(density,
                      la::slice(r[spin], k),
                      V_ov.cwiseProduct(la::slice(mask[spin], k)),
                      1e-11);

                if (!s.system->scf_symmetry)
                    continue;

                // All the elements are the same, except those in other
                // irreps, which the unique points give as zero. The blocks
                // of the unique points have fewer points and drop more of
                // the functions as negligible (xc_kernel_ao_error), which
                // changes the elements by up to 4e-8; with nothing dropped
                // they are the same to 1e-11.
                const Eigen::MatrixXd V_whole = reference->response_potential(
                    std::size_t(k), core::Spin(spin));
                check(density + ", matrix from the whole grid",
                      V,
                      unique_points
                          ? s.system->scf_symmetry->project(
                                irreps[std::size_t(k)], V_whole)
                          : V_whole,
                      unique_points ? 1e-7 : 1e-11);
                check(density + ", from the whole grid",
                      la::slice(r[spin], k),
                      (orbitals[spin].occ.transpose() * V_whole *
                       orbitals[spin].virt)
                          .cwiseProduct(la::slice(mask[spin], k)),
                      unique_points ? 1e-7 : 1e-11);
            }
    }

    // The numbers of occupied orbitals are such that each of the ways to
    // integrate a block is used: with the gradients of the half-transformed
    // orbitals (few of them, or a meta-GGA functional), without (5), and with
    // the matrices (half of the orbitals).
    void test_response()
    {
        for (const auto& f : functionals()) {
            const Setup s(f.xc_functional);

            for (const Eigen::Index no : {1, 5, 15})
                for (const auto perturbation :
                     {Perturbation::SINGLET, Perturbation::TRIPLET,
                      Perturbation::GROUND_STATE})
                    check_response(f.name + ", " + std::to_string(no) +
                                       " occupied orbitals",
                                   s, {no}, 5, {}, perturbation);

            for (const std::vector<Eigen::Index>& no :
                 {std::vector<Eigen::Index>{5, 4}, {1, 0}})
                for (const auto perturbation :
                     {Perturbation::SPIN_RESOLVED,
                      Perturbation::GROUND_STATE_SPIN_RESOLVED})
                    check_response(f.name + ", " + std::to_string(no[0]) +
                                       " alpha and " + std::to_string(no[1]) +
                                       " beta electrons",
                                   s, no, 3, {}, perturbation);
        }
    }

    // By the irreps of the symmetry of the SCF, from the unique points of the
    // grid: densities of all of the irreps, in no order, one alone, and one
    // with so many occupied orbitals that blocks are integrated with the
    // matrices. Then from the whole grid: densities that belong to no irrep,
    // and a ground state without the symmetry.
    void test_response_with_symmetry()
    {
        const auto system = create_symmetric_system();
        BOOST_REQUIRE(system->scf_symmetry);
        const std::size_t no_irreps = system->scf_symmetry->no_irreps();
        BOOST_REQUIRE_EQUAL(no_irreps, 8);

        std::vector<std::size_t> irreps;
        for (std::size_t k = 0; k < 11; ++k)
            irreps.push_back((3 * k + 1) % no_irreps);

        for (const auto& f : functionals()) {
            const Setup s(f.xc_functional, false, system);
            const std::string what = f.name + ", ethylene";
            check_response(what, s, {8}, 11, irreps, Perturbation::SINGLET);
            check_response(what + ", one irrep", s, {8}, 1, {5},
                           Perturbation::TRIPLET);
            check_response(what + ", 20 occupied orbitals", s, {20}, 1, {3},
                           Perturbation::GROUND_STATE);
            check_response(what + ", no irreps", s, {8}, 2, {},
                           Perturbation::SINGLET);
            check_response(what + ", 9 alpha and 7 beta electrons", s, {9, 7},
                           11, irreps, Perturbation::SPIN_RESOLVED);

            // it is so small that the density stays positive
            const Eigen::MatrixXd dP = 1e-4 * s.difference_density(0.4);
            check_response(what + ", ground state without symmetry", s, {8}, 2,
                           {5, 2}, Perturbation::SINGLET, &dP);
        }
    }

    // The factor of the terms of a spin in the kernel: a smooth step between
    // the two limits of the density, for GGA and meta-GGA functionals only
    void test_kernel_damping()
    {
        const auto damping = [](const char* name, double rho) {
            return td::kernel_damping(xc::find_xc_method(name)->functional,
                                      rho);
        };

        const double low = 0.5 * td::xc_kernel_min_density;
        const double high = 0.5 * td::xc_kernel_full_density;

        for (const double rho : {0.0, 0.5 * low, low, 2 * low, high, 1.0})
            BOOST_CHECK_EQUAL(damping("svwn", rho), 1);

        for (const char* const name : {"pbe", "blyp", "tpss"}) {
            for (const double rho : {0.0, 0.5 * low, low})
                BOOST_CHECK_EQUAL(damping(name, rho), 0);
            for (const double rho : {high, 2 * high, 1.0})
                BOOST_CHECK_EQUAL(damping(name, rho), 1);

            BOOST_CHECK_CLOSE(damping(name, std::sqrt(low * high)), 0.5, 1e-8);

            // no jumps, and no decrease
            double last = 0;
            for (int i = 1; i <= 100; ++i) {
                const double d =
                    damping(name, low * std::pow(high / low, i / 100.0));
                BOOST_CHECK_GE(d, last);
                BOOST_CHECK_LE(d - last, 0.02);
                last = d;
            }
        }
    }

    // Where the kernel takes the derivatives of the functional: for GGA and
    // meta-GGA functionals without the spins below half of the density
    // limit, and for GGA ones with gradients not below a fraction of the
    // density where that is low; everything else as it is
    void test_kernel_variables()
    {
        const auto check_variables = [](const char* name,
                                        const xc::XCVariables& x,
                                        const xc::XCVariables& expected) {
            const auto a =
                td::kernel_variables(xc::find_xc_method(name)->functional, x);
            for (const auto m :
                 {&xc::XCVariables::rhoa, &xc::XCVariables::rhob,
                  &xc::XCVariables::gammaaa, &xc::XCVariables::gammaab,
                  &xc::XCVariables::gammabb, &xc::XCVariables::taua,
                  &xc::XCVariables::taub})
                BOOST_CHECK_CLOSE(a.*m, expected.*m, 1e-10);
        };

        const double low = 0.49 * td::xc_kernel_min_density;
        // the shortest gradient of a spin density of 1e-8
        const double g = td::xc_kernel_min_gradient * 1e-8 *
                         (1 - 1e-8 / td::xc_kernel_normal_density);

        // the tail of a molecule, |grad rho| / rho = 1.5 and 2, and a point
        // with a high density
        const xc::XCVariables tail{1e-7, 1e-8, 2.25e-14, 2e-15, 4e-16, 1e-7, 1e-8};
        const xc::XCVariables high{0.3, 0.2, 0.1, 0.05, 0.08, 0.4, 0.3};
        // critical points between atoms
        const xc::XCVariables bond{0.1, 0.1, 0, 0, 0, 0.1, 0.1};
        const xc::XCVariables weak{1e-5, 1e-5, 1e-14, 1e-14, 1e-14, 1e-5, 1e-5};
        // hardly any density of one spin, and of both
        const xc::XCVariables alpha{1e-7, low, 2.25e-14, 1e-16, 1e-18, 1e-7, 1e-9};
        const xc::XCVariables none{low, low, 1e-18, 1e-18, 1e-18, 1e-9, 1e-9};
        // an extremum of the alpha density, with a gradient 100 times
        // shorter than the shortest and at 60 degrees to that of beta, which
        // is 4 times as long as the shortest
        const xc::XCVariables extremum{
            1e-8, 1e-8, 1e-4 * g * g, 0.5 * 1e-2 * g * 4 * g, 16 * g * g,
            1e-12, 1e-8};

        for (const char* const name : {"svwn", "pbe", "blyp", "tpss"}) {
            check_variables(name, tail, tail);
            check_variables(name, high, high);
            check_variables(name, bond, bond);
            check_variables(name, weak, weak);
        }

        for (const char* const name : {"pbe", "blyp", "tpss"}) {
            check_variables(name, alpha,
                            {1e-7, 0, 2.25e-14, 0, 0, 1e-7, 0});
            check_variables(name, none, {});
        }

        for (const auto& x : {alpha, none, extremum})
            check_variables("svwn", x, x);
        check_variables("tpss", extremum, extremum);

        for (const char* const name : {"pbe", "blyp"}) {
            check_variables(name, extremum,
                            {1e-8, 1e-8, g * g, 0.5 * g * 4 * g, 16 * g * g,
                             1e-12, 1e-8});

            // the gradients of a closed shell stay parallel, also at the
            // extremum itself
            for (const double gamma : {0.0, 1e-6 * g * g})
                check_variables(name, {1e-8, 1e-8, gamma, gamma, gamma, 0, 0},
                                {1e-8, 1e-8, g * g, g * g, g * g, 0, 0});
        }
    }

    // the spin-resolved response potentials, for independent alpha and
    // beta perturbations
    void test_spin_resolved_kernel()
    {
        const double h = 1e-5;

        for (const auto& f : functionals()) {
            const Setup s(f.xc_functional);

            for (const Eigen::Index no_beta : {no_occ - 1, no_occ}) {
                const Eigen::MatrixXd Pa = s.density(no_occ);
                const Eigen::MatrixXd Pb = s.density(no_beta);
                const std::vector<Eigen::MatrixXd> da = {
                    s.transition_density(no_occ, 0.4),
                    s.difference_density(2.9)};
                const std::vector<Eigen::MatrixXd> db = {
                    s.transition_density(no_beta, 1.1),
                    s.difference_density(3.7)};

                const auto kernel = s.kernel_generator();

                for (const auto perturbation :
                     {Perturbation::SPIN_RESOLVED,
                      Perturbation::GROUND_STATE_SPIN_RESOLVED}) {
                    kernel->set_density_matrix(Pa, Pb, perturbations(da, db),
                                               perturbation);

                    for (std::size_t k = 0; k < da.size(); ++k) {
                        const auto plus = s.potentials(Pa + h * da[k],
                                                       Pb + h * db[k]);
                        const auto minus = s.potentials(Pa - h * da[k],
                                                        Pb - h * db[k]);

                        for (const core::Spin spin :
                             {core::SPIN_ALPHA, core::SPIN_BETA})
                            check(f.name + ", " + std::to_string(no_occ) +
                                      " alpha and " + std::to_string(no_beta) +
                                      " beta electrons, perturbation " +
                                      std::to_string(k) +
                                      (spin == core::SPIN_ALPHA ? ", dV_alpha"
                                                                : ", dV_beta"),
                                  kernel->response_potential(k, spin),
                                  (plus[spin] - minus[spin]) / (2 * h),
                                  f.tolerance);
                    }
                }
            }
        }
    }

    // The solvers of the excited states call one generator many times.  It
    // keeps what it computed for the ground state until the ground state or
    // the kind of the perturbations changes: every call must give the same
    // as a new generator.
    void test_repeated_calls()
    {
        for (const auto& f : functionals()) {
            const Setup s(f.xc_functional);
            const Eigen::MatrixXd P5 = s.density(no_occ);
            const Eigen::MatrixXd P4 = s.density(no_occ - 1);

            const auto matrices = [](td::XCMultiKernelGenerator& kernel,
                                     const Eigen::MatrixXd& Pa,
                                     const Eigen::MatrixXd& Pb,
                                     Perturbation perturbation,
                                     const std::vector<la::Tensor3>& d) {
                kernel.set_density_matrix(Pa, Pb, d, perturbation);

                std::vector<Eigen::MatrixXd> r;
                for (Eigen::Index k = 0; k < d[0].dimension(2); ++k) {
                    r.push_back(kernel.response_potential(std::size_t(k),
                                                          core::SPIN_ALPHA));
                    if (td::XCMultiKernelGenerator::is_spin_resolved(
                            perturbation))
                        r.push_back(kernel.response_potential(
                            std::size_t(k), core::SPIN_BETA));
                }
                return r;
            };

            struct Call {
                const Eigen::MatrixXd& Pa;
                const Eigen::MatrixXd& Pb;
                Perturbation perturbation;
            };
            const Perturbation singlet = Perturbation::SINGLET;
            const Perturbation triplet = Perturbation::TRIPLET;
            const Perturbation resolved = Perturbation::SPIN_RESOLVED;
            const Perturbation ground = Perturbation::GROUND_STATE;
            const Perturbation ground_resolved =
                Perturbation::GROUND_STATE_SPIN_RESOLVED;
            const std::vector<Call> calls = {
                {P5, P5, singlet},  {P5, P5, singlet},  {P5, P5, triplet},
                {P4, P4, triplet},  {P4, P4, singlet},  {P4, P4, resolved},
                {P5, P4, resolved}, {P5, P4, resolved}, {P4, P5, resolved},
                {P5, P5, resolved}, {P5, P5, triplet},  {P5, P5, ground},
                {P5, P4, ground_resolved}, {P5, P4, resolved},
                {P5, P5, singlet}};

            const auto kept = s.kernel_generator();

            for (std::size_t c = 0; c < calls.size(); ++c) {
                // 1 or 2 perturbations, different in every call
                std::vector<Eigen::MatrixXd> da, db;
                for (std::size_t k = 0; k <= c % 2; ++k) {
                    da.push_back(s.difference_density(0.3 + double(2 * c + k)));
                    db.push_back(s.difference_density(0.8 + double(2 * c + k)));
                }
                const auto d = perturbations(da, db);

                const Call& x = calls[c];
                const auto fresh = s.kernel_generator();
                const auto r =
                    matrices(*kept, x.Pa, x.Pb, x.perturbation, d);
                const auto reference =
                    matrices(*fresh, x.Pa, x.Pb, x.perturbation, d);

                // the order in which the threads add the blocks varies
                for (std::size_t i = 0; i < r.size(); ++i)
                    check(f.name + ", call " + std::to_string(c) +
                              ", matrix " + std::to_string(i),
                          r[i], reference[i], 1e-12);
            }
        }
    }

    // the singlet kernel K_M[X] = f_aa + f_ab of the spin densities M/2,
    // M/2 and the perturbation X
    Eigen::MatrixXd singlet_kernel(const Setup& s, const Eigen::MatrixXd& M,
                                   const Eigen::MatrixXd& X)
    {
        const auto kernel = s.kernel_generator();
        kernel->set_density_matrix(0.5 * M, 0.5 * M, perturbations({X}, {X}),
                                   Perturbation::SINGLET);
        return kernel->response_potential(0, core::SPIN_ALPHA);
    }

    // With E(M) the XC energy of the spin densities M/2, M/2, the second
    // derivative of E along X is d^2E[., X] = K_M[X] / 2, so that
    // excitation_potential(D, X), the derivative with respect to D of
    // w = 2 d^2E(D + e X)/de^2, is dK_(D + e X)[X]/de
    void test_excitation_potential()
    {
        const double h = 1e-5;

        for (const auto& f : functionals_with_excitation_terms()) {
            const Setup s(f.xc_functional);
            const Eigen::MatrixXd D = 2 * s.density(no_occ);
            const Eigen::MatrixXd X = s.transition_density(no_occ, 0.9);

            const Eigen::MatrixXd fd = (singlet_kernel(s, D + h * X, X) -
                                        singlet_kernel(s, D - h * X, X)) /
                                       (2 * h);

            check(f.name + " excitation_potential",
                  s.kernel_generator()->excitation_potential(D, X), fd,
                  f.tolerance);
        }
    }

    // the same from the unique points of the grid as from the whole grid, for
    // a transition density of an irrep, and exactly symmetric
    void test_excitation_potential_with_symmetry()
    {
        const auto system = create_symmetric_system();
        const core::SymmetryData& symmetry = *system->scf_symmetry;

        for (const auto& f : functionals_with_excitation_terms()) {
            const Setup s(f.xc_functional, false, system);
            const Eigen::MatrixXd D = 2 * s.density(8);
            const Eigen::MatrixXd X = s.transition_density(8, 0.9);

            const auto kernel = s.kernel_generator();
            const auto reference = s.kernel_generator_without_symmetry();

            for (const std::size_t irrep : {0, 3, 6}) {
                const Eigen::MatrixXd Xi = symmetry.project(irrep, X);
                const Eigen::MatrixXd V = kernel->excitation_potential(D, Xi);
                // the tolerance is that of check_response, for third
                // derivatives that are differences of second ones
                check(f.name + " excitation_potential, irrep " +
                          std::to_string(irrep),
                      V, reference->excitation_potential(D, Xi), 1e-6);
                BOOST_CHECK_SMALL(symmetry.asymmetry(V),
                                  1e-14 * V.cwiseAbs().maxCoeff());
            }

            // a density of several irreps, over the whole grid
            check(f.name + " excitation_potential, no irrep",
                  kernel->excitation_potential(D, X),
                  reference->excitation_potential(D, X), 1e-11);
        }
    }

    // The gradient of ethylene from the unique points of the grid, on all
    // the atoms and on some of them, against the whole grid, which it takes
    // when a density has not the symmetry
    void test_excitation_gradient_with_symmetry()
    {
        const auto system = create_symmetric_system();
        const core::SymmetryData& symmetry = *system->scf_symmetry;
        const std::vector<unsigned> atoms = {0, 1, 2, 3, 4, 5};
        const std::vector<unsigned> some = {4, 0};

        for (const auto& f : functionals_with_excitation_terms())
            for (const bool grid_response : {false, true}) {
                const Setup s(f.xc_functional, grid_response, system);
                const std::string what =
                    f.name + " excitation_gradient" +
                    (grid_response ? " with the grid response, " : ", ");
                const Eigen::MatrixXd D = 2 * s.density(8);
                const Eigen::MatrixXd P = s.difference_density(0.6);
                const Eigen::MatrixXd PH = symmetry.symmetrize(P);
                const Eigen::MatrixXd X = s.transition_density(8, 1.3);

                const auto kernel = s.kernel_generator();
                const auto reference = s.kernel_generator_without_symmetry();
                const auto compare = [&](const std::string& densities,
                                         const Eigen::MatrixXd& P,
                                         const Eigen::MatrixXd& X,
                                         bool unique_points) {
                    const Eigen::MatrixXd g =
                        kernel->excitation_gradient(D, P, X, atoms);
                    BOOST_CHECK_EQUAL(kernel->used_unique_points(), unique_points);
                    check(what + densities, g,
                          reference->excitation_gradient(D, P, X, atoms),
                          unique_points ? 1e-8 : 1e-11);
                    BOOST_CHECK(!reference->used_unique_points());
                    check(what + densities + ", two atoms",
                          kernel->excitation_gradient(D, P, X, some),
                          g(some, Eigen::all), 1e-13);
                };

                for (const std::size_t irrep : {0, 3, 6})
                    compare("irrep " + std::to_string(irrep), PH,
                            symmetry.project(irrep, X), true);
                compare("no irrep", PH, X, false);
                compare("asymmetric difference density", P,
                        symmetry.project(3, X), false);
            }
    }

    // excitation_gradient(D, P, X) is the derivative in the nuclear
    // coordinates, with D, P and X fixed, of w + dE(D + e P)/de, that is
    // tr(X K_D[X]) + tr(P V_alpha(D/2, D/2)); with the grid response, on
    // a grid made anew at every geometry, else on one that stays in place
    void check_excitation_gradient(bool grid_response)
    {
        const double h = 1e-4;
        const std::vector<unsigned> atoms = {0, 1, 2};

        for (const auto& f : functionals_with_excitation_terms()) {
            Setup s(f.xc_functional, grid_response);
            const Eigen::MatrixXd D = 2 * s.density(no_occ);
            const Eigen::MatrixXd X = s.transition_density(no_occ, 1.3);
            const Eigen::MatrixXd P = s.difference_density(0.6);

            const auto terms = [&]() {
                const Eigen::MatrixXd K = singlet_kernel(s, D, X);
                const Eigen::MatrixXd V =
                    s.potentials(0.5 * D, 0.5 * D)[core::SPIN_ALPHA];
                return X.cwiseProduct(K).sum() + P.cwiseProduct(V).sum();
            };

            const Eigen::MatrixXd analytic =
                s.kernel_generator()->excitation_gradient(D, P, X, atoms);

            const auto moved = [&](unsigned a, unsigned k, double d) {
                perturb_system(s.system, a, k, d);
                if (grid_response)
                    s.make_grids();
            };

            Eigen::MatrixXd fd(Eigen::Index(atoms.size()), 3);
            for (std::size_t a = 0; a < atoms.size(); ++a)
                for (unsigned k = 0; k < 3; ++k) {
                    moved(atoms[a], k, h);
                    const double plus = terms();
                    moved(atoms[a], k, -2 * h);
                    const double minus = terms();
                    moved(atoms[a], k, h);

                    fd(Eigen::Index(a), Eigen::Index(k)) =
                        (plus - minus) / (2 * h);
                }

            check(f.name + " excitation_gradient" +
                      (grid_response ? " with the grid response" : ""),
                  analytic, fd, f.tolerance);

            // the terms on a grid that moves with the molecule do not
            // change when it is translated
            if (grid_response) {
                const double drift = analytic.colwise().sum().norm() /
                                     analytic.cwiseAbs().maxCoeff();
                BOOST_TEST_MESSAGE(f.name << ": |sum over the atoms| "
                                          << drift << " relative");
                BOOST_CHECK_SMALL(drift, f.tolerance);
            }
        }
    }

    void test_excitation_gradient() { check_excitation_gradient(false); }

    // there are no such terms for meta-GGA functionals
    void test_excitation_terms_of_mgga()
    {
        const Setup s(xc::find_xc_method("tpss")->functional);
        const Eigen::MatrixXd D = 2 * s.density(no_occ);
        const Eigen::MatrixXd X = s.transition_density(no_occ, 0.9);
        BOOST_CHECK_THROW(s.kernel_generator()->excitation_potential(D, X),
                          std::logic_error);
        BOOST_CHECK_THROW(
            s.kernel_generator()->excitation_gradient(D, D, X, {0}),
            std::logic_error);
    }

    void test_excitation_gradient_grid_response()
    {
        check_excitation_gradient(true);
    }

    // What the kernel and excitation_potential leave out does not grow with
    // the number of points.  On a sphere around the only atom the densities
    // of s functions are constant, so every angular grid integrates the
    // terms exactly, and their values on the same radial grid differ by the
    // cut-offs alone.  With a fixed threshold of 1e-10 the terms with 5810
    // points were up to 3e-8 hartree off, and those with 974 up to 2e-9;
    // now they are within 4e-10.
    void test_cutoffs_and_number_of_points()
    {
        // the s functions of the 6-31G basis set of Cl
        std::stringstream basis;
        basis << "BASIS=\"test\" \n"
              << "Cl     0 \n"
              << "S   6   1.00 \n"
              << "  25180.1000000              0.0018330 \n"
              << "   3780.3500000              0.0140340 \n"
              << "    860.4740000              0.0690970 \n"
              << "    242.1450000              0.2374520 \n"
              << "     77.3349000              0.4830340 \n"
              << "     26.2470000              0.3398560 \n"
              << "S   6   1.00 \n"
              << "    491.7650000             -0.0022974 \n"
              << "    116.9840000             -0.0307140 \n"
              << "     37.4153000             -0.1125280 \n"
              << "     13.7834000              0.0450160 \n"
              << "      5.4521500              0.5893530 \n"
              << "      2.2258800              0.4652060 \n"
              << "S   3   1.00 \n"
              << "      3.1864900             -0.2518300 \n"
              << "      1.1442700              0.0615890 \n"
              << "      0.4203770              1.0601800 \n"
              << "S   1   1.00 \n"
              << "      0.1426570              1.0000000 \n"
              << "****\n";
        const std::shared_ptr<const core::System> atom = create_simple_system(
            {"Cl"}, {Eigen::VectorXd{{0.0, 0.0, 0.0}}}, {"Cl1"}, basis);

        const auto one_e_ie =
            gto::OS1OneElectronIntegralEngineFactory(1e-12).make(atom);
        const Eigen::MatrixXd H =
            one_e_ie->kinetic_matrix() +
            gto::OS1NucPotentialFactory().make(atom)->potential_matrix();
        const Eigen::GeneralizedSelfAdjointEigenSolver<Eigen::MatrixXd> es(
            H, one_e_ie->overlap_matrix());
        const Eigen::MatrixXd C = es.eigenvectors();

        // three occupied orbitals and one virtual, occupied by 0.02 as in
        // Setup::density
        const Eigen::MatrixXd P =
            C * Eigen::Vector4d(1, 1, 1, 0.02).asDiagonal() * C.transpose();
        const Eigen::MatrixXd Y =
            C.leftCols(3) * Eigen::Vector3d::Constant(1 / std::sqrt(6.0)) *
            C.col(3).transpose();
        const Eigen::MatrixXd X = 0.5 * (Y + Y.transpose());

        const xc::XCFunctional functional =
            xc::find_xc_method("blyp")->functional;
        const auto aove_factory = std::make_shared<gto::GTOValueEngineFactory>();

        // the kernel terms of a singlet and of a triplet, and the third
        // derivative term along the ground-state density
        auto terms = [&](unsigned no_radial_points,
                         unsigned no_angular_points) -> Eigen::Vector3d {
            const auto factory = std::make_shared<grid::GridFactory>(
                aove_factory, &gto::gto_shell_range, functional,
                grid::GridFactory::SIMPLE_GRID,
                grid::GridFactory::LEBEDEV_LAIKOV_ANGULAR_GRID, 1e-6,
                no_radial_points, no_angular_points);
            td::XCMultiKernelGenerator kernel(atom, factory, aove_factory,
                                              functional, 0);
            const auto term = [&](Perturbation perturbation) {
                kernel.set_density_matrix(P, P, perturbations({X}, {X}),
                                          perturbation);
                return X
                    .cwiseProduct(kernel.response_potential(0, core::SPIN_ALPHA))
                    .sum();
            };
            return {term(Perturbation::SINGLET),
                    term(Perturbation::TRIPLET),
                    P.cwiseProduct(kernel.excitation_potential(2 * P, X))
                        .sum()};
        };

        for (const unsigned no_radial_points : {50, 200}) {
            const Eigen::Vector3d reference = terms(no_radial_points, 110);
            for (const unsigned no_angular_points : {974, 5810}) {
                const Eigen::Vector3d d =
                    terms(no_radial_points, no_angular_points) - reference;
                BOOST_TEST_MESSAGE(no_radial_points
                                   << " radial shells: "
                                   << reference.transpose()
                                   << " with 110 points, change with "
                                   << no_angular_points << ": "
                                   << d.transpose());
                BOOST_CHECK_SMALL(d.cwiseAbs().maxCoeff(), 2e-9);
            }
        }
    }
}

test_suite* test_xc_kernel_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("xc_kernel");
    ts->add(BOOST_TEST_CASE(&test_potential));
    ts->add(BOOST_TEST_CASE(&test_kernel_damping));
    ts->add(BOOST_TEST_CASE(&test_kernel_variables));
    ts->add(BOOST_TEST_CASE(&test_closed_shell_kernel));
    ts->add(BOOST_TEST_CASE(&test_spin_resolved_kernel));
    ts->add(BOOST_TEST_CASE(&test_response));
    ts->add(BOOST_TEST_CASE(&test_response_with_symmetry));
    ts->add(BOOST_TEST_CASE(&test_repeated_calls));
    ts->add(BOOST_TEST_CASE(&test_excitation_potential));
    ts->add(BOOST_TEST_CASE(&test_excitation_potential_with_symmetry));
    ts->add(BOOST_TEST_CASE(&test_excitation_gradient));
    ts->add(BOOST_TEST_CASE(&test_excitation_gradient_with_symmetry));
    ts->add(BOOST_TEST_CASE(&test_excitation_terms_of_mgga));
    ts->add(BOOST_TEST_CASE(&test_excitation_gradient_grid_response));
    ts->add(BOOST_TEST_CASE(&test_cutoffs_and_number_of_points));
    return ts;
}
