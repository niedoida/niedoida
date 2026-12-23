/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks core::IntegralCache and core::ACDIntegralCache: the integrals have to
// be those of the integral engine to the last bit, whether the cache holds
// none, some or all of them, also when several threads fill and read it; and
// the memory has to stay below the limit.

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/core_kit.hpp"
#include "core_kit/integral_cache.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"

#include "test_systems.hpp"

using namespace boost::unit_test;
using namespace niedoida;

namespace {
    const double threshold = 1e-14;

    // s, sp, p and d shells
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
              << "S   1   1.00 \n"
              << "      0.3000000              1.0000000 \n"
              << "P   1   1.00 \n"
              << "      0.4000000              1.0000000 \n"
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

        // the same shells do for the auxiliary basis set
        system->aux_basis_set.reset(new core::BasisSet);
        for (std::size_t a = 0; a < system->atoms.size(); ++a) {
            core::AtomicBasisSet& abs =
                system->aux_basis_set->add_atomic_basis_set(*system->atoms[a]);
            for (const core::Shell* s :
                 system->basis_set.atomic_basis_sets()[a]->valence_shells())
                abs.add_valence_shell().fill(
                    s->l(), s->primitive_exps(), s->contraction_coeffs());
        }

        return system;
    }

    // Requests for all the integrals, in batches as those of the generators
    // of matrices, with a place for the results
    template <class Request>
    struct Batches {
        static constexpr std::size_t batch_size = 100;

        Batches(const std::vector<decltype(Request::shells)>& shells,
                std::size_t max_block_size) :
            results(shells.size() * max_block_size)
        {
            for (std::size_t i = 0; i < shells.size(); ++i) {
                if (i % batch_size == 0)
                    requests.emplace_back();
                requests.back().push_back(
                    {shells[i], false, &results[i * max_block_size]});
            }
        }

        std::vector<double> results;
        std::vector<std::vector<Request>> requests;
    };

    // calc(requests, engine) with batches shared out to threads
    template <class Request, class MakeEngine, class Calc>
    std::vector<double>
    run(const std::vector<decltype(Request::shells)>& shells,
        std::size_t max_block_size,
        unsigned no_threads,
        const MakeEngine& make_engine,
        const Calc& calc)
    {
        Batches<Request> b(shells, max_block_size);
        std::vector<std::thread> threads;
        for (unsigned t = 0; t < no_threads; ++t)
            threads.emplace_back([&, t, engine = make_engine()] {
                for (std::size_t i = t; i < b.requests.size(); i += no_threads)
                    calc(*engine, b.requests[i]);
            });
        for (std::thread& t : threads)
            t.join();

        BOOST_CHECK(std::all_of(
            b.requests.begin(), b.requests.end(), [](const auto& requests) {
                return std::all_of(requests.begin(),
                                   requests.end(),
                                   [](const Request& r) { return r.done; });
            }));
        return b.results;
    }

    template <class Request, class MakeEngine, class MakeCache, class Calc, class CalcCached>
    void check_cache(const std::vector<decltype(Request::shells)>& shells,
                     std::size_t max_block_size,
                     const MakeEngine& make_engine,
                     const MakeCache& make_cache,
                     const Calc& calc,
                     const CalcCached& calc_cached)
    {
        const std::vector<double> reference = run<Request>(
            shells, max_block_size, 1, make_engine, calc);

        // what all of them take
        std::size_t full_size = 0;

        for (const unsigned no_threads : {1u, 4u}) {
            const std::size_t enough = std::size_t(1) << 30;
            const auto check = [&](std::size_t max_size) {
                const auto cache = make_cache(max_size);
                BOOST_CHECK_EQUAL(cache->max_size(), max_size);
                BOOST_CHECK_EQUAL(cache->size(), 0);

                for (unsigned cycle = 0; cycle < 3; ++cycle) {
                    const auto results = run<Request>(
                        shells,
                        max_block_size,
                        no_threads,
                        make_engine,
                        [&](const auto& engine, std::vector<Request>& r) {
                            calc_cached(*cache, engine, r);
                        });
                    BOOST_CHECK(results == reference);
                    BOOST_CHECK_LE(cache->size(), max_size);
                    BOOST_CHECK_EQUAL(cache->no_hits() + cache->no_misses(),
                                      (cycle + 1) * shells.size());
                }

                const unsigned long hits = cache->no_hits();
                BOOST_TEST_MESSAGE(no_threads << " threads, " << max_size
                                              << " bytes: " << cache->size()
                                              << " bytes used, " << hits
                                              << " hits");
                if (max_size == enough) {
                    full_size = cache->size();
                    BOOST_CHECK_EQUAL(hits, 2 * shells.size());
                } else if (max_size <= 64)
                    BOOST_CHECK_EQUAL(hits, 0);
                else {
                    BOOST_CHECK_GT(hits, 0);
                    BOOST_CHECK_LT(hits, 2 * shells.size());
                }
            };

            check(enough);
            check(0);
            check(64);
            check(full_size / 2);
        }
    }

    void test_integral_cache()
    {
        const auto system = create_system();
        const core::BasisSetInfo bs(system->basis_set);
        const unsigned n = bs.m_no_shells;

        std::vector<core::ShellQuartetIndex> shells;
        for (unsigned a = 0; a < n; ++a)
            for (unsigned b = 0; b < n; ++b)
                for (unsigned c = 0; c < n; ++c)
                    for (unsigned d = 0; d < n; ++d)
                        shells.push_back({a, b, c, d});

        const gto::OS1TwoElectronIntegralEngineFactory factory(threshold);

        for (const core::TwoElectronOperator& op :
             {core::TwoElectronOperator(),
              core::TwoElectronOperator(0.25, -0.25, 0.11)})
            check_cache<core::Request>(
                shells,
                bs.m_max_shell_size * bs.m_max_shell_size *
                    bs.m_max_shell_size * bs.m_max_shell_size,
                [&] { return factory.make(system, op); },
                [&](std::size_t max_size) {
                    return std::make_unique<core::IntegralCache>(
                        system, max_size, op);
                },
                [](const core::TwoElectronIntegralEngine& engine,
                   std::vector<core::Request>& r) { engine.calc(r); },
                [](core::IntegralCache& cache,
                   const core::TwoElectronIntegralEngine& engine,
                   std::vector<core::Request>& r) { cache.calc(engine, r); });
    }

    void test_ACD_integral_cache()
    {
        const auto system = create_system();
        const core::BasisSetInfo bs(system->basis_set);
        const core::BasisSetInfo aux_bs(*system->aux_basis_set);

        std::vector<core::ShellACDIndex> shells;
        for (unsigned a = 0; a < aux_bs.m_no_shells; ++a)
            for (unsigned c = 0; c < bs.m_no_shells; ++c)
                for (unsigned d = 0; d < bs.m_no_shells; ++d)
                    shells.push_back({a, c, d});

        const gto::OS1QuasiTwoElectronIntegralEngineFactory factory(threshold);

        check_cache<core::ACDRequest>(
            shells,
            aux_bs.m_max_shell_size * bs.m_max_shell_size *
                bs.m_max_shell_size,
            [&] { return factory.make(system); },
            [&](std::size_t max_size) {
                return std::make_unique<core::ACDIntegralCache>(system,
                                                                max_size);
            },
            [](const core::QuasiTwoElectronIntegralEngine& engine,
               std::vector<core::ACDRequest>& r) { engine.calc_ACD(r); },
            [](core::ACDIntegralCache& cache,
               const core::QuasiTwoElectronIntegralEngine& engine,
               std::vector<core::ACDRequest>& r) {
                cache.calc_ACD(engine, r);
            });
    }
}

test_suite* test_integral_cache_suite()
{
    test_suite* ts = BOOST_TEST_SUITE("integral_cache");
    ts->add(BOOST_TEST_CASE(&test_integral_cache));
    ts->add(BOOST_TEST_CASE(&test_ACD_integral_cache));
    return ts;
}
