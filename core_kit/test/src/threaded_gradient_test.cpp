/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks that the loops over shell quartets of the analytic gradients, which
// share the quartets out among the threads of the global thread pool, give
// the same results with one thread as with four: the two-electron parts of
// the HF, pure and hybrid Kohn-Sham energy gradients and that of an open
// shell, the J, K and combined JK core-gradient generators, calc_all_dS_dFock and
// td::two_electron_gradient; and that for_each_shell_quartet calls its body
// once for each quartet and passes on an exception.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/core_kit.hpp"
#include "core_kit/dFock.hpp"
#include "core_kit/parallel_shell_quartets.hpp"
#include "core_kit/significant_shell_pairs_generator.hpp"
#include "core_kit/significant_shell_quartet_index_generator.hpp"
#include "gto_kit/gto_utils.hpp"
#include "gto_kit/gto_value_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"
#include "gto_kit/xc_integral_engine_factory.hpp"
#include "grid_kit/grid_kit.hpp"
#include "misc_kit/linear_algebra.hpp"
#include "misc_kit/threadpool.hpp"
#include "scf_kit/scf_utils.hpp"
#include "td_kit/excited_state_gradient.hpp"
#include "xc_kit/xc_functionals.hpp"

#include "test_Fock_Matrices.hpp"
#include "test_systems.hpp"

namespace la = niedoida::la;

using namespace boost::unit_test;
using namespace niedoida;

namespace {

    // the numbers of threads compared
    const std::size_t serial = 1;
    const std::size_t parallel = 4;

    // sets the number of threads of the global thread pool, and restores
    // it when it goes
    class ThreadCount {
    public:
        explicit ThreadCount(std::size_t n) : m_saved(misc::GlobalThreadPool::no_threads())
        {
            misc::GlobalThreadPool::no_threads(n);
        }

        ~ThreadCount() { misc::GlobalThreadPool::no_threads(m_saved); }

    private:
        const std::size_t m_saved;
    };

    // four atoms, none on a symmetry element, with s, p and d shells
    std::shared_ptr<core::System> create_system()
    {
        std::vector<std::string> symbols{"N", "C", "O", "H"};
        std::vector<Eigen::VectorXd> coords{Eigen::VectorXd{{0.1, -0.2, 0.3}},
                                            Eigen::VectorXd{{2.6, 0.4, -0.5}},
                                            Eigen::VectorXd{{3.9, 2.3, 0.2}},
                                            Eigen::VectorXd{{-0.9, 1.6, 0.8}}};
        std::vector<std::string> labels{"N1", "C1", "O1", "H1"};
        std::stringstream basis;

        basis << "BASIS=\"test\" \n"
              << "N     0 \n"
              << "S   2   1.00 \n"
              << "     12.0000000              0.4000000 \n"
              << "      2.5000000              0.7000000 \n"
              << "SP   1   1.00 \n"
              << "      0.8000000              1.0000000              1.0000000 \n"
              << "D   1   1.00 \n"
              << "      0.9000000              1.0000000 \n"
              << "****\n"
              << "C     0 \n"
              << "S   2   1.00 \n"
              << "      9.0000000              0.4000000 \n"
              << "      1.5000000              0.7000000 \n"
              << "P   1   1.00 \n"
              << "      0.6000000              1.0000000 \n"
              << "D   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "****\n"
              << "O     0 \n"
              << "S   2   1.00 \n"
              << "     15.0000000              0.4000000 \n"
              << "      3.0000000              0.7000000 \n"
              << "SP   1   1.00 \n"
              << "      0.9000000              1.0000000              1.0000000 \n"
              << "D   1   1.00 \n"
              << "      1.1000000              1.0000000 \n"
              << "****\n"
              << "H     0 \n"
              << "S   1   1.00 \n"
              << "      0.6000000              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      0.7000000              1.0000000 \n"
              << "****\n";

        return create_simple_system(symbols, coords, labels, basis);
    }

    std::vector<unsigned> all_atoms(const core::System& system)
    {
        std::vector<unsigned> atoms(system.atoms.size());
        for (unsigned a = 0; a < atoms.size(); ++a)
            atoms[a] = a;
        return atoms;
    }

    // orbitals for the tests: the orthonormalized basis the factories of
    // test_Fock_Matrices set up, which need be no SCF solution
    Eigen::MatrixXd orbitals(const core::System& system)
    {
        const Eigen::MatrixXd& C = *system.basis_set.the_basis;
        BOOST_REQUIRE_EQUAL(C.rows(), C.cols());
        return C;
    }

    Eigen::VectorXd orbital_energies(const Eigen::MatrixXd& C)
    {
        return Eigen::VectorXd::LinSpaced(C.cols(), -2.0, 1.0);
    }

    // a hybrid Kohn-Sham Fock-matrix generator factory, of Slater exchange
    // and a quarter of Fock exchange, for a system set up by
    // create_simple_HF_Matrix_Generator
    std::shared_ptr<const core::FockMatrixGeneratorFactory> create_hybrid_KS_Matrix_Generator()
    {
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> two_e_ie_factory(
            new gto::OS1TwoElectronIntegralEngineFactory(1e-6));
        std::shared_ptr<const core::AOValueEngineFactory> ao_value_engine_factory(
            new gto::GTOValueEngineFactory);
        const xc::LocalXCFunctional functional = &xc::slater_x_functional;
        std::shared_ptr<const grid::GridFactory> grid_factory(
            new grid::GridFactory(ao_value_engine_factory,
                                  &gto::gto_shell_range,
                                  functional,
                                  grid::GridFactory::PRUNED_GRID,
                                  grid::GridFactory::GAUSS_LEGENDRE_ANGULAR_GRID,
                                  1e-6,
                                  75,
                                  1500));
        std::shared_ptr<const core::QuasiOneElectronIntegralEngineFactory> xc_ie_factory(
            new gto::XCIntegralEngineFactory(grid_factory, ao_value_engine_factory, functional, 64));
        std::shared_ptr<const core::JKMatrixGeneratorFactory> jk_factory(
            new core::CombinedJKMatrixGeneratorFactory(two_e_ie_factory, 1e-6, 64));
        return std::make_shared<core::HybridKSFockMatrixGeneratorFactory>(
            jk_factory, xc_ie_factory, 0.25, 0.75);
    }

    // checks that b is a, but for rounding, and that a is not zero
    void check_same(const Eigen::MatrixXd& a, const Eigen::MatrixXd& b, const std::string& what)
    {
        BOOST_TEST_CONTEXT(what)
        {
            BOOST_REQUIRE_EQUAL(a.rows(), b.rows());
            BOOST_REQUIRE_EQUAL(a.cols(), b.cols());
            const double norm = a.cwiseAbs().maxCoeff();
            BOOST_CHECK_GT(norm, 0.0);
            BOOST_CHECK_LE((a - b).cwiseAbs().maxCoeff(), 1e-12 * norm);
        }
    }

    void check_same(const std::vector<la::Tensor3>& a,
                    const std::vector<la::Tensor3>& b,
                    const std::string& what)
    {
        BOOST_REQUIRE_EQUAL(a.size(), b.size());
        for (std::size_t i = 0; i < a.size(); ++i) {
            BOOST_REQUIRE_EQUAL(a[i].size(), b[i].size());
            check_same(Eigen::Map<const Eigen::MatrixXd>(a[i].data(), a[i].size(), 1),
                       Eigen::Map<const Eigen::MatrixXd>(b[i].data(), b[i].size(), 1),
                       what + " of atom " + std::to_string(i));
        }
    }

    // the energy gradient of the Fock-matrix generators of factory, with
    // n threads
    Eigen::MatrixXd energy_gradient(std::shared_ptr<core::System> system,
                                    std::shared_ptr<const core::FockMatrixGeneratorFactory> factory,
                                    std::size_t n)
    {
        const ThreadCount threads(n);
        const Eigen::MatrixXd C = orbitals(*system);
        return factory->make(system)->energy_gradient(
            system, C, orbital_energies(C), all_atoms(*system));
    }

    void test_for_each_shell_quartet()
    {
        std::shared_ptr<core::System> system = create_system();
        create_simple_HF_Matrix_Generator(system);

        const core::SignificantShellPairsGenerator sspg(
            core::BasisSetInfo(system->basis_set).m_shell_sizes.size(),
            *system->basis_set.schwartz_estimator,
            1e-12);
        const core::SignificantShellQuartetIndexGenerator first(sspg);
        const core::SignificantShellQuartetIndexGenerator last = first.make_end();

        std::vector<core::ShellQuartetIndex> expected(first, last);
        BOOST_REQUIRE_GT(expected.size(), 100u);

        const ThreadCount threads(parallel);
        BOOST_REQUIRE_EQUAL(core::no_shell_quartet_tasks(), parallel);

        // (no Boost.Test checks in the body, which runs in other threads)
        std::vector<std::vector<core::ShellQuartetIndex>> visited(core::no_shell_quartet_tasks());
        core::for_each_shell_quartet(first, last, [&](const core::ShellQuartetIndex& sq, std::size_t t) {
            visited.at(t).push_back(sq);
        });

        std::vector<core::ShellQuartetIndex> all;
        for (const std::vector<core::ShellQuartetIndex>& v : visited)
            all.insert(all.end(), v.begin(), v.end());
        std::sort(expected.begin(), expected.end());
        std::sort(all.begin(), all.end());
        BOOST_CHECK(all == expected);

        std::atomic<std::size_t> count(0);
        BOOST_CHECK_THROW(core::for_each_shell_quartet(first, last, [&](const core::ShellQuartetIndex&, std::size_t) {
                              if (++count == 50)
                                  throw std::runtime_error("test");
                          }),
                          std::runtime_error);
        BOOST_CHECK_LT(count.load(), expected.size());
    }

    // the shares of several processes together hold every quartet once, with
    // one thread each and with several
    void test_shell_quartet_shares()
    {
        std::shared_ptr<core::System> system = create_system();
        create_simple_HF_Matrix_Generator(system);

        const core::SignificantShellPairsGenerator sspg(
            core::BasisSetInfo(system->basis_set).m_shell_sizes.size(),
            *system->basis_set.schwartz_estimator,
            1e-12);
        const core::SignificantShellQuartetIndexGenerator first(sspg);
        const core::SignificantShellQuartetIndexGenerator last = first.make_end();

        const std::vector<core::ShellQuartetIndex> quartets(first, last);
        const std::size_t n = quartets.size();
        BOOST_REQUIRE_GT(n, 100u);

        // operator+= goes where as many increments go, and stops at the end
        for (std::size_t start : {std::size_t(0), std::size_t(1), n / 2, n - 1})
            for (std::size_t step : {std::size_t(0), std::size_t(1), std::size_t(16), n / 3, n - 1, n, 2 * n}) {
                core::SignificantShellQuartetIndexGenerator it = first;
                it += start;
                it += step;
                if (start + step < n)
                    BOOST_CHECK(it != last && *it == quartets[start + step]);
                else
                    BOOST_CHECK(it == last);
            }

        std::vector<core::ShellQuartetIndex> expected = quartets;
        std::sort(expected.begin(), expected.end());

        for (std::size_t no_threads : {serial, parallel})
            // the last with shares that get no quartets
            for (std::size_t no_shares : {std::size_t(1), std::size_t(2), std::size_t(3), std::size_t(7), n / 16 + 3}) {
                const ThreadCount threads(no_threads);
                std::vector<core::ShellQuartetIndex> all;
                for (std::size_t share = 0; share < no_shares; ++share) {
                    std::vector<std::vector<core::ShellQuartetIndex>> visited(core::no_shell_quartet_tasks());
                    core::for_each_shell_quartet(
                        first,
                        last,
                        [&](const core::ShellQuartetIndex& sq, std::size_t t) { visited.at(t).push_back(sq); },
                        core::ShellQuartetShare{share, no_shares});

                    std::size_t size = 0;
                    for (const std::vector<core::ShellQuartetIndex>& v : visited) {
                        all.insert(all.end(), v.begin(), v.end());
                        size += v.size();
                    }
                    // a chunk of 16 more or less than the others
                    BOOST_CHECK_LE(size, n / no_shares + 16);
                    BOOST_CHECK_GE(size + 16, n / no_shares);
                }
                std::sort(all.begin(), all.end());
                BOOST_CHECK(all == expected);
            }
    }

    void test_HF_energy_gradient()
    {
        std::shared_ptr<core::System> system = create_system();
        std::shared_ptr<const core::FockMatrixGeneratorFactory> factory =
            create_simple_HF_Matrix_Generator(system);
        check_same(energy_gradient(system, factory, serial),
                   energy_gradient(system, factory, parallel),
                   "HF energy gradient");
    }

    void test_pure_KS_energy_gradient()
    {
        std::shared_ptr<core::System> system = create_system();
        std::shared_ptr<const core::FockMatrixGeneratorFactory> factory =
            create_simple_LDA_KS_Matrix_Generator(system, SVWN);
        check_same(energy_gradient(system, factory, serial),
                   energy_gradient(system, factory, parallel),
                   "pure KS energy gradient");
    }

    void test_hybrid_KS_energy_gradient()
    {
        std::shared_ptr<core::System> system = create_system();
        create_simple_HF_Matrix_Generator(system);
        std::shared_ptr<const core::FockMatrixGeneratorFactory> factory =
            create_hybrid_KS_Matrix_Generator();
        check_same(energy_gradient(system, factory, serial),
                   energy_gradient(system, factory, parallel),
                   "hybrid KS energy gradient");
    }

    // the two-electron gradient of an open shell, two alpha electrons more
    // than beta ones, with a part of the exchange, with n threads
    Eigen::MatrixXd open_shell_gradient(std::shared_ptr<core::System> system, std::size_t n)
    {
        const ThreadCount threads(n);
        const Eigen::MatrixXd C = orbitals(*system);
        const std::size_t no_occupied = system->no_electrons(core::SPIN_ALPHA);
        return core::two_electron_energy_gradient(
            system,
            scf::density_matrix(C, no_occupied + 1),
            scf::density_matrix(C, no_occupied - 1),
            0.25,
            all_atoms(*system));
    }

    void test_open_shell_gradient()
    {
        std::shared_ptr<core::System> system = create_system();
        create_simple_HF_Matrix_Generator(system);
        check_same(open_shell_gradient(system, serial),
                   open_shell_gradient(system, parallel),
                   "open-shell gradient");
    }

    // dJ (and dK) of a core-gradient generator Generator, with n threads
    template <typename Generator>
    std::vector<std::vector<la::Tensor3>> core_gradient(std::shared_ptr<core::System> system,
                                                        std::size_t n)
    {
        const ThreadCount threads(n);
        const Eigen::MatrixXd C = orbitals(*system);
        const Eigen::MatrixXd P =
            scf::density_matrix(C, system->no_electrons(core::SPIN_ALPHA));
        std::vector<unsigned> atoms = all_atoms(*system);

        Generator generator(system, 1e-10, 64);
        generator.calc_matrix_core_gradient(atoms, P);

        std::vector<std::vector<la::Tensor3>> result;
        if constexpr (std::is_base_of_v<core::JMatrixCoreGradientGenerator, Generator>)
            result.push_back(generator.coulomb_matrix_core_gradient());
        if constexpr (std::is_base_of_v<core::KMatrixCoreGradientGenerator, Generator>)
            result.push_back(generator.exchange_matrix_core_gradient());
        return result;
    }

    template <typename Generator>
    void test_core_gradient(const std::string& name)
    {
        std::shared_ptr<core::System> system = create_system();
        create_simple_HF_Matrix_Generator(system);
        const std::vector<std::vector<la::Tensor3>> a = core_gradient<Generator>(system, serial);
        const std::vector<std::vector<la::Tensor3>> b = core_gradient<Generator>(system, parallel);
        BOOST_REQUIRE_EQUAL(a.size(), b.size());
        for (std::size_t i = 0; i < a.size(); ++i)
            check_same(a[i], b[i], name + " " + std::to_string(i));
    }

    void test_J_core_gradient()
    {
        test_core_gradient<core::StandardJMatrixCoreGradientGenerator>("standard J");
    }

    void test_K_core_gradient()
    {
        test_core_gradient<core::StandardKMatrixCoreGradientGenerator>("standard K");
    }

    void test_JK_core_gradient()
    {
        test_core_gradient<core::CombinedJKMatrixCoreGradientGenerator>("combined JK");
    }

    // the derivatives of the Fock matrix of calc_all_dS_dFock, with n
    // threads, all blocks of all atoms
    std::vector<Eigen::MatrixXd> all_dFock(std::shared_ptr<core::System> system, std::size_t n)
    {
        const ThreadCount threads(n);
        const Eigen::MatrixXd C = orbitals(*system);
        std::vector<Eigen::MatrixXd> m[18];
        core::calc_all_dS_dFock(system, C, orbital_energies(C), all_atoms(*system),
                                m[0], m[1], m[2], m[3], m[4], m[5],
                                m[6], m[7], m[8], m[9], m[10], m[11],
                                m[12], m[13], m[14], m[15], m[16], m[17]);
        std::vector<Eigen::MatrixXd> dFock;
        for (int b : {3, 4, 5, 9, 10, 11, 15, 16, 17})
            dFock.insert(dFock.end(), m[b].begin(), m[b].end());
        return dFock;
    }

    void test_all_dS_dFock()
    {
        std::shared_ptr<core::System> system = create_system();
        create_simple_HF_Matrix_Generator(system);
        const std::vector<Eigen::MatrixXd> a = all_dFock(system, serial);
        const std::vector<Eigen::MatrixXd> b = all_dFock(system, parallel);
        BOOST_REQUIRE_EQUAL(a.size(), b.size());
        for (std::size_t i = 0; i < a.size(); ++i)
            check_same(a[i], b[i], "dFock block " + std::to_string(i));
    }

    Eigen::MatrixXd td_two_electron_gradient(std::shared_ptr<core::System> system, std::size_t n)
    {
        const ThreadCount threads(n);
        const Eigen::MatrixXd C = orbitals(*system);
        const Eigen::MatrixXd P =
            scf::density_matrix(C, system->no_electrons(core::SPIN_ALPHA));
        // a matrix that is not symmetric
        const Eigen::MatrixXd X =
            C.leftCols(3) * C.middleCols(5, 3).transpose();

        std::vector<td::DensityProduct> terms(2);
        terms[0] = {td::DensityProduct::COULOMB, 1.0, P, X};
        terms[1] = {td::DensityProduct::EXCHANGE, -0.5, X, P};
        return td::two_electron_gradient(system, all_atoms(*system), terms, 1e-10);
    }

    void test_td_two_electron_gradient()
    {
        std::shared_ptr<core::System> system = create_system();
        create_simple_HF_Matrix_Generator(system);
        check_same(td_two_electron_gradient(system, serial),
                   td_two_electron_gradient(system, parallel),
                   "td two-electron gradient");
    }
}

test_suite* test_threaded_gradient_suite()
{
    test_suite* suite = BOOST_TEST_SUITE("threaded_gradient");
    suite->add(BOOST_TEST_CASE(&test_for_each_shell_quartet));
    suite->add(BOOST_TEST_CASE(&test_shell_quartet_shares));
    suite->add(BOOST_TEST_CASE(&test_HF_energy_gradient));
    suite->add(BOOST_TEST_CASE(&test_pure_KS_energy_gradient));
    suite->add(BOOST_TEST_CASE(&test_hybrid_KS_energy_gradient));
    suite->add(BOOST_TEST_CASE(&test_open_shell_gradient));
    suite->add(BOOST_TEST_CASE(&test_J_core_gradient));
    suite->add(BOOST_TEST_CASE(&test_K_core_gradient));
    suite->add(BOOST_TEST_CASE(&test_JK_core_gradient));
    suite->add(BOOST_TEST_CASE(&test_all_dS_dFock));
    suite->add(BOOST_TEST_CASE(&test_td_two_electron_gradient));
    return suite;
}
