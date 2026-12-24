/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "cc_distribution.hpp"

#include <algorithm>
#include <cmath>
#include <set>
#include <stdexcept>
#include <utility>

#include <boost/mpi/communicator.hpp>

using namespace niedoida::posthf::cc;

namespace {
    double element(std::size_t a, std::size_t i, std::size_t b, std::size_t j)
    {
        return std::sin(1.0 + a + 31.0 * i + 57.0 * b + 91.0 * j);
    }
}

// With mpirun, the tests of the functions with a communicator check the
// exchange between the processes.
BOOST_AUTO_TEST_SUITE(cc_distribution)

BOOST_AUTO_TEST_CASE(shares)
{
    for (std::size_t n : {0, 1, 2, 7, 93, 146})
        for (std::size_t p : {1, 2, 3, 8, 24}) {
            const Shares shares(n, p);
            BOOST_TEST_INFO(n << " items, " << p << " processes");
            BOOST_TEST(shares.begin(0) == 0u);
            BOOST_TEST(shares.end(p - 1) == n);
            std::size_t min = n, max = 0;
            for (std::size_t r = 0; r < p; ++r) {
                if (r > 0)
                    BOOST_TEST(shares.begin(r) == shares.end(r - 1));
                min = std::min(min, shares.size(r));
                max = std::max(max, shares.size(r));
            }
            BOOST_TEST(max - min <= 1);
        }
}

BOOST_AUTO_TEST_CASE(pair_rows)
{
    for (std::size_t n : {1, 2, 3, 8, 9, 20})
        for (std::size_t p : {1, 2, 3, 24}) {
            BOOST_TEST_INFO(n << " orbitals, " << p << " processes");
            const Shares shares(n, p);
            std::set<std::pair<std::size_t, std::size_t>> seen;
            for (std::size_t r = 0; r < p; ++r) {
                const PairRows pairs(n, shares.begin(r), shares.end(r));
                std::size_t row = 0;
                for (std::size_t a = shares.begin(r); a < shares.end(r); ++a) {
                    BOOST_TEST(pairs.first_row(a) == row);
                    BOOST_TEST(pairs.partner(a, 0) == a);
                    for (std::size_t t = 0; t < pairs.no_partners(a); ++t) {
                        const std::size_t b = pairs.partner(a, t);
                        BOOST_TEST(b < n);
                        // each pair once
                        BOOST_TEST(seen.emplace(std::min(a, b), std::max(a, b))
                                       .second);
                        ++row;
                    }
                }
                BOOST_TEST(pairs.no_rows() == row);
            }
            BOOST_TEST(seen.size() == n * (n + 1) / 2);
        }
}

BOOST_AUTO_TEST_CASE(sums)
{
    const boost::mpi::communicator comm;
    Tensor x({3, 2});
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
    const std::size_t no = 3;
    // more and, with several processes, fewer orbitals than processes
    for (std::size_t nv : {1, 2, 40}) {
        const Shares shares(nv, comm.size());
        const std::size_t begin = shares.begin(comm.rank());
        const std::size_t end = shares.end(comm.rank());

        // The elements are computed once, and only compared below: with
        // -ffast-math two loops that call element() may get values with
        // different last digits, as GCC 15 calls the vector sin of libmvec
        // in the one and the scalar sin in the other.
        Tensor all({nv, no, nv, no});
        for (std::size_t a = 0; a < nv; ++a)
            for (std::size_t i = 0; i < no; ++i)
                for (std::size_t b = 0; b < nv; ++b)
                    for (std::size_t j = 0; j < no; ++j)
                        all(a, i, b, j) = element(a, i, b, j);

        Tensor x({nv, no, nv, no});
        for (std::size_t a = begin; a < end; ++a)
            for (std::size_t i = 0; i < no; ++i)
                for (std::size_t b = 0; b < nv; ++b)
                    for (std::size_t j = 0; j < no; ++j)
                        x(a, i, b, j) = all(a, i, b, j);
        Tensor y = x;
        add_transposed(comm, shares, rows(x, begin, end), rows(y, begin, end));
        gather_rows(comm, shares, x);
        gather_rows(comm, shares, y);

        double error_x = 0, error_y = 0;
        for (std::size_t a = 0; a < nv; ++a)
            for (std::size_t i = 0; i < no; ++i)
                for (std::size_t b = 0; b < nv; ++b)
                    for (std::size_t j = 0; j < no; ++j) {
                        const double e = all(a, i, b, j);
                        error_x =
                            std::max(error_x, std::abs(x(a, i, b, j) - e));
                        error_y = std::max(
                            error_y,
                            std::abs(y(a, i, b, j) - e - all(b, j, a, i)));
                    }
        BOOST_TEST_INFO(nv << " orbitals");
        BOOST_TEST(error_x == 0);
        BOOST_TEST_INFO(nv << " orbitals");
        BOOST_CHECK_SMALL(error_y, 1e-15);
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
