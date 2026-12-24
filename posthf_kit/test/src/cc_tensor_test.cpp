/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "cc_tensor.hpp"
#include "misc_kit/threadpool.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <random>
#include <stdexcept>
#include <string>

using namespace niedoida::posthf::cc;

namespace {
    Tensor random_tensor(std::vector<std::size_t> dims, unsigned seed)
    {
        Tensor t(std::move(dims));
        std::mt19937 gen(seed);
        std::uniform_real_distribution<double> dist(-1, 1);
        for (std::size_t i = 0; i < t.size(); ++i)
            t.data()[i] = dist(gen);
        return t;
    }

    // dimension of every label: o labels have size no, the others nv
    std::size_t label_dim(char l, std::size_t no, std::size_t nv)
    {
        return std::string("ijklmn").find(l) != std::string::npos ? no : nv;
    }

    std::vector<std::size_t>
    dims_of(const std::string& labels, std::size_t no, std::size_t nv)
    {
        std::vector<std::size_t> d;
        for (char l : labels)
            d.push_back(label_dim(l, no, nv));
        return d;
    }

    std::size_t offset(const Tensor& t,
                       const std::string& labels,
                       const std::map<char, std::size_t>& index)
    {
        std::size_t o = 0;
        for (std::size_t k = 0; k < labels.size(); ++k)
            o = o * t.dim(k) + index.at(labels[k]);
        return o;
    }

    // C = alpha * contraction + beta * C by brute force over all labels
    void naive_einsum(const std::string& spec,
                      double alpha,
                      const Tensor& a,
                      const Tensor& b,
                      double beta,
                      Tensor& c)
    {
        const std::size_t comma = spec.find(',');
        const std::size_t arrow = spec.find("->");
        const std::string la = spec.substr(0, comma);
        const std::string lb = spec.substr(comma + 1, arrow - comma - 1);
        const std::string lc = spec.substr(arrow + 2);
        std::string all = lc;
        for (char l : la + lb)
            if (all.find(l) == std::string::npos)
                all += l;
        std::map<char, std::size_t> dims;
        for (std::size_t k = 0; k < la.size(); ++k)
            dims[la[k]] = a.dim(k);
        for (std::size_t k = 0; k < lb.size(); ++k)
            dims[lb[k]] = b.dim(k);

        c *= beta;
        std::map<char, std::size_t> index;
        for (char l : all)
            index[l] = 0;
        for (;;) {
            c.data()[offset(c, lc, index)] += alpha *
                                              a.data()[offset(a, la, index)] *
                                              b.data()[offset(b, lb, index)];
            std::size_t k = all.size();
            while (k > 0) {
                --k;
                if (++index[all[k]] < dims[all[k]])
                    break;
                index[all[k]] = 0;
                if (k == 0)
                    return;
            }
        }
    }

    double max_difference(const Tensor& x, const Tensor& y)
    {
        BOOST_REQUIRE(x.dims() == y.dims());
        double d = 0;
        for (std::size_t i = 0; i < x.size(); ++i)
            d = std::max(d, std::abs(x.data()[i] - y.data()[i]));
        return d;
    }

    void check_einsum(const std::string& spec, std::size_t no, std::size_t nv)
    {
        const std::size_t comma = spec.find(',');
        const std::size_t arrow = spec.find("->");
        const Tensor a =
            random_tensor(dims_of(spec.substr(0, comma), no, nv), 1);
        const Tensor b = random_tensor(
            dims_of(spec.substr(comma + 1, arrow - comma - 1), no, nv), 2);
        const std::vector<std::size_t> dc =
            dims_of(spec.substr(arrow + 2), no, nv);

        // new tensor
        Tensor expected(dc);
        naive_einsum(spec, 1, a, b, 0, expected);
        BOOST_TEST_INFO(spec);
        BOOST_CHECK_SMALL(max_difference(einsum(spec, a, b), expected), 1e-11);

        // accumulation with alpha and beta
        const Tensor c0 = random_tensor(dc, 3);
        Tensor c = c0;
        expected = c0;
        naive_einsum(spec, -0.7, a, b, 0.3, expected);
        einsum(spec, -0.7, a, b, 0.3, c);
        BOOST_TEST_INFO(spec << " with alpha and beta");
        BOOST_CHECK_SMALL(max_difference(c, expected), 1e-11);
    }

    // contractions covering every layout case of einsum (operands in place
    // or transposed or permuted, result in place, transposed or permuted),
    // most of them from the CCSD equations
    const char* const SPECS[] = {
        "klij,klab->ijab", "abcd,ijcd->ijab", "kdac,ijcd->kaij",
        "kcld,ilcd->ki",   "kcld,klad->ac",   "kcld,ld->kc",
        "ia,jb->ijab",     "kc,kica->ia",     "kc,ikca->ia",
        "kcia,kc->ia",     "kibc,ka->abic",   "abic,jc->ijab",
        "akij,kb->ijab",   "ldkc,ilda->akic", "lckd,ilad->akic",
        "akic,kjcb->ijab", "akic,kjbc->ijab", "bkci,kjac->ijab",
        "lcki,klac->ia",   "ckdl,cidl->ki",   "cdkl,cdij->klij",
        "akdl,ckdl->ac",   "akdc,kdci->ai",   "akdc,dcji->akji",
        "akji,bk->aibj",   "ajbc,ci->aibj",   "ac,cibj->aibj",
        "ki,akbj->aibj",   "akcd,di->aick",   "al,di->aidl",
        "aidl,dlck->aick"};

    struct Threads {
        explicit Threads(std::size_t n) :
            m_old(niedoida::misc::GlobalThreadPool::no_threads())
        {
            niedoida::misc::GlobalThreadPool::no_threads(n);
        }
        ~Threads() { niedoida::misc::GlobalThreadPool::no_threads(m_old); }

    private:
        std::size_t m_old;
    };
}

BOOST_AUTO_TEST_SUITE(cc_tensor)

BOOST_AUTO_TEST_CASE(einsum_small_serial)
{
    Threads threads(1);
    for (const char* spec : SPECS)
        check_einsum(spec, 3, 4);
}

BOOST_AUTO_TEST_CASE(einsum_threaded)
{
    // large enough for the threaded gemm and permutations
    Threads threads(4);
    check_einsum("abcd,ijcd->ijab", 8, 20);
    check_einsum("klij,klab->ijab", 8, 20);
    check_einsum("akic,kjbc->ijab", 6, 16);
    check_einsum("kdac,ijcd->kaij", 6, 16);
    for (const char* spec : SPECS)
        check_einsum(spec, 3, 5);
}

BOOST_AUTO_TEST_CASE(permutations)
{
    for (std::size_t no_threads : {1, 4}) {
        Threads threads(no_threads);
        const Tensor x = random_tensor({5, 18, 17, 16}, 4);
        const Tensor y = permute(x, "iabc", "cbia");
        BOOST_TEST(y.dims() == std::vector<std::size_t>({16, 17, 5, 18}),
                   boost::test_tools::per_element());
        double d = 0;
        for (std::size_t i = 0; i < 5; ++i)
            for (std::size_t a = 0; a < 18; ++a)
                for (std::size_t b = 0; b < 17; ++b)
                    for (std::size_t c = 0; c < 16; ++c)
                        d = std::max(d,
                                     std::abs(y(c, b, i, a) - x(i, a, b, c)));
        BOOST_TEST(d == 0);

        // permute_add with alpha and beta
        Tensor z = random_tensor({16, 17, 5, 18}, 5);
        const Tensor z0 = z;
        permute_add(2, x, "iabc", z, "cbia", -1);
        d = 0;
        for (std::size_t i = 0; i < 5; ++i)
            for (std::size_t a = 0; a < 18; ++a)
                for (std::size_t b = 0; b < 17; ++b)
                    for (std::size_t c = 0; c < 16; ++c)
                        d = std::max(
                            d,
                            std::abs(z(c, b, i, a) -
                                     (2 * x(i, a, b, c) - z0(c, b, i, a))));
        BOOST_CHECK_SMALL(d, 1e-14);
    }
}

BOOST_AUTO_TEST_CASE(all_permutations)
{
    // longer than the blocks of the transpositions, and large enough for
    // the threads
    const std::vector<std::size_t> dims = {19, 7, 33, 18};
    const Tensor x = random_tensor(dims, 10);
    for (std::size_t no_threads : {1, 4}) {
        Threads threads(no_threads);
        std::string to = "abcd";
        do {
            std::vector<std::size_t> d;
            for (char l : to)
                d.push_back(dims[l - 'a']);
            const Tensor y0 = random_tensor(d, 11);
            for (double beta : {0.0, 1.0, 0.5}) {
                Tensor y = y0;
                permute_add(3, x, "abcd", y, to, beta);
                double error = 0;
                std::map<char, std::size_t> i;
                for (i['a'] = 0; i['a'] < dims[0]; ++i['a'])
                    for (i['b'] = 0; i['b'] < dims[1]; ++i['b'])
                        for (i['c'] = 0; i['c'] < dims[2]; ++i['c'])
                            for (i['d'] = 0; i['d'] < dims[3]; ++i['d']) {
                                const std::size_t o = offset(y, to, i);
                                const double expected =
                                    beta * y0.data()[o] +
                                    3 * x.data()[offset(x, "abcd", i)];
                                error = std::max(
                                    error, std::abs(y.data()[o] - expected));
                            }
                BOOST_TEST_INFO("abcd -> " << to << ", beta " << beta);
                BOOST_CHECK_SMALL(error, 1e-14);
            }
        } while (std::next_permutation(to.begin(), to.end()));
    }
}

BOOST_AUTO_TEST_CASE(views_of_rows)
{
    Threads threads(4);
    const Tensor a = random_tensor({9, 4, 5}, 12);
    const Tensor b = random_tensor({5, 3}, 13);
    const Tensor all = einsum("aic,cj->aij", a, b);

    // the rows of the result from those of the operand
    Tensor parts({9, 4, 3});
    for (const auto& [begin, end] :
         {std::pair<std::size_t, std::size_t>(0, 4), {4, 4}, {4, 9}})
        einsum("aic,cj->aij",
               1,
               rows(a, begin, end),
               b,
               0,
               rows(parts, begin, end));
    BOOST_CHECK_SMALL(max_difference(parts, all), 1e-13);

    // sums over a contracted index in parts, one of them empty
    const Tensor sum = einsum("aic,aid->cd", a, a);
    Tensor sum_of_parts({5, 5});
    for (const auto& [begin, end] :
         {std::pair<std::size_t, std::size_t>(0, 4), {4, 4}, {4, 9}})
        sum_of_parts +=
            einsum("aic,aid->cd", rows(a, begin, end), rows(a, begin, end));
    BOOST_CHECK_SMALL(max_difference(sum_of_parts, sum), 1e-13);

    BOOST_CHECK_THROW(rows(a, 5, 10), std::logic_error);
}

BOOST_AUTO_TEST_CASE(dot_products)
{
    const Tensor x = random_tensor({300, 301}, 6);
    const Tensor y = random_tensor({300, 301}, 7);
    double expected = 0;
    for (std::size_t i = 0; i < x.size(); ++i)
        expected += x.data()[i] * y.data()[i];
    for (std::size_t no_threads : {1, 4}) {
        Threads threads(no_threads);
        BOOST_CHECK_SMALL(x.dot(y) - expected, 1e-10);
        BOOST_CHECK_SMALL(dot(rows(x, 0, 100), rows(y, 0, 100)) +
                              dot(rows(x, 100, 300), rows(y, 100, 300)) -
                              expected,
                          1e-10);
    }
}

BOOST_AUTO_TEST_CASE(tiles_of_products)
{
    for (std::size_t no_threads : {1, 2, 3, 4, 8, 24})
        for (std::size_t m : {1, 5, 180, 1395, 8000})
            for (std::size_t n : {1, 15, 225, 1395, 8000}) {
                const auto [pm, pn] = gemm_tiles(m, n, no_threads);
                BOOST_TEST_INFO(m << " x " << n << " for " << no_threads
                                  << " threads: " << pm << " x " << pn);
                BOOST_TEST((pm >= 1 && pm <= m && pn >= 1 && pn <= n));
                // enough for the threads, and evenly shared
                if (std::max(m, n) >= 8 * no_threads)
                    BOOST_TEST((pm * pn) % no_threads == 0);
            }
}

BOOST_AUTO_TEST_CASE(exceptions_in_threads)
{
    for (std::size_t no_threads : {1, 4}) {
        Threads threads(no_threads);
        BOOST_CHECK_THROW(parallel_tasks(100,
                                         [](std::size_t i) {
                                             if (i == 42)
                                                 throw std::runtime_error("42");
                                         }),
                          std::runtime_error);
    }
}

BOOST_AUTO_TEST_CASE(bad_specs)
{
    const Tensor a = random_tensor({3, 4}, 8);
    const Tensor b = random_tensor({4, 5}, 9);
    // summed label in one operand only
    BOOST_CHECK_THROW(einsum("ia,bc->ic", a, b), std::logic_error);
    // label in both operands and the result
    BOOST_CHECK_THROW(einsum("ia,ac->iac", a, b), std::logic_error);
    // rank mismatch
    BOOST_CHECK_THROW(einsum("iab,bc->ic", a, b), std::logic_error);
    // dimension mismatch of a summed label
    BOOST_CHECK_THROW(einsum("ia,ca->ic", a, b), std::logic_error);
}

BOOST_AUTO_TEST_SUITE_END()
