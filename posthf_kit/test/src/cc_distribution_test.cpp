/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "cc_distribution.hpp"
#include "cc_test_tensors.hpp"

#include <algorithm>
#include <cmath>
#include <set>
#include <stdexcept>
#include <utility>

#include <boost/mpi/communicator.hpp>

using namespace niedoida::posthf;
using namespace niedoida::posthf::cc;
using namespace cc_test;

// With mpirun, the tests of the functions with a communicator check the
// exchange between the processes.
BOOST_AUTO_TEST_SUITE(cc_distribution)

BOOST_AUTO_TEST_CASE(shares)
{
    for (std::size_t no_irreps : {1, 2, 8})
        for (std::size_t n : {0, 1, 2, 7, 93, 146})
            for (std::size_t p : {1, 2, 3, 8, 24}) {
                const Range all = random_range(n, no_irreps, n);
                const std::vector<Range> shares = share_orbitals(all, p);
                BOOST_TEST_INFO(n << " orbitals, " << no_irreps << " irreps, "
                                  << p << " processes");
                BOOST_TEST(shares.size() == p);
                const auto check = [&](const auto& size) {
                    std::size_t min = n, max = 0;
                    for (const Range& share : shares) {
                        min = std::min(min, size(share));
                        max = std::max(max, size(share));
                    }
                    BOOST_TEST(max - min <= 1);
                };
                check([](const Range& r) { return r.total(); });
                for (std::size_t g = 0; g < no_irreps; ++g) {
                    check([g](const Range& r) { return r.size(g); });
                    std::size_t end = 0;
                    for (const Range& share : shares) {
                        BOOST_TEST(share.first(g) == end);
                        end = share.end(g);
                    }
                    BOOST_TEST(end == all.size(g));
                }
            }
}

BOOST_AUTO_TEST_CASE(pairs)
{
    for (std::size_t no_irreps : {1, 2, 8})
        for (std::size_t n : {1, 2, 3, 8, 9, 20})
            for (std::size_t p : {1, 2, 3, 24}) {
                BOOST_TEST_INFO(n << " orbitals, " << no_irreps << " irreps, "
                                  << p << " processes");
                const Range all = random_range(n, no_irreps, n);
                std::set<std::pair<std::size_t, std::size_t>> seen;
                for (const Range& share : share_orbitals(all, p)) {
                    const Pairs pairs(all, share);
                    std::vector<std::size_t> no_rows(no_irreps, 0);
                    std::size_t k = 0; // of the orbitals of the share
                    for (std::size_t g = 0; g < no_irreps; ++g)
                        for (std::size_t a = share.first(g); a < share.end(g);
                             ++a, ++k) {
                            const std::size_t no_partners =
                                pairs.end(k) - pairs.begin(k);
                            BOOST_TEST((no_partners == n / 2 ||
                                        no_partners == n / 2 + 1));
                            for (const Pairs::Pair* ab = pairs.begin(k);
                                 ab != pairs.end(k);
                                 ++ab) {
                                BOOST_TEST(ab->irrep_a == g);
                                BOOST_TEST(ab->a == a);
                                BOOST_TEST(ab->b < all.size(ab->irrep_b));
                                BOOST_TEST(ab->row == no_rows[ab->irrep()]++);
                                // each pair once
                                const std::size_t x = all.offset(g) + a;
                                const std::size_t y =
                                    all.offset(ab->irrep_b) + ab->b;
                                BOOST_TEST(ab->same() == (x == y));
                                BOOST_TEST(
                                    seen.emplace(std::min(x, y), std::max(x, y))
                                        .second);
                            }
                        }
                    BOOST_TEST((pairs.range() == Range(no_rows)));
                }
                BOOST_TEST(seen.size() == n * (n + 1) / 2);
            }
}

BOOST_AUTO_TEST_CASE(sums)
{
    const boost::mpi::communicator comm;
    Tensor x({Range(3), Range(2)});
    for (std::size_t i = 0; i < x.size(); ++i)
        x.data()[i] = double(i) + comm.rank();
    sum_over_processes(comm, x);
    const double p = comm.size();
    for (std::size_t i = 0; i < x.size(); ++i)
        BOOST_CHECK_SMALL(x.data()[i] - (p * i + p * (p - 1) / 2), 1e-12);
    BOOST_CHECK_SMALL(sum_over_processes(comm, 0.5) - 0.5 * p, 1e-14);
}

BOOST_AUTO_TEST_CASE(gather_and_transpose)
{
    const boost::mpi::communicator comm;
    // more and, with several processes, fewer orbitals than processes
    for (std::size_t no_irreps : {1, 2, 8})
        for (std::size_t nv : {1, 2, 40}) {
            const Range o = random_range(3, no_irreps, 1);
            const Range v = random_range(nv, no_irreps, 2);
            const std::vector<Range> shares = share_orbitals(v, comm.size());
            const Range& mine = shares[comm.rank()];
            BOOST_TEST_INFO(nv << " orbitals, " << no_irreps << " irreps");

            // the same elements in all processes, of which each keeps its
            // rows
            const Tensor all = random_tensor({v, o, v, o}, 3);
            const Tensor x = part(all, mine);
            Tensor y = x;
            add_transposed(comm, shares, x, y);

            Tensor all_x({v, o, v, o}), all_y({v, o, v, o});
            gather_rows(comm, shares, x, all_x);
            gather_rows(comm, shares, y, all_y);
            all_x -= all;
            BOOST_TEST(all_x.max_abs() == 0);
            all_y -= all;
            all_y -= permute(all, "aibj", "bjai");
            BOOST_CHECK_SMALL(all_y.max_abs(), 1e-15);

            // a tensor of another shape
            const Tensor t = random_tensor({v, o}, 4);
            Tensor all_t({v, o});
            gather_rows(comm, shares, part(t, mine), all_t);
            all_t -= t;
            BOOST_TEST(all_t.max_abs() == 0);
        }
}

BOOST_AUTO_TEST_CASE(failures)
{
    const boost::mpi::communicator comm;
    BOOST_CHECK_NO_THROW(require_in_all(comm, true, "no"));
    // one process fails, all throw
    BOOST_CHECK_THROW(
        require_in_all(comm, comm.rank() != comm.size() - 1, "yes"),
        std::runtime_error);
}

BOOST_AUTO_TEST_SUITE_END()
