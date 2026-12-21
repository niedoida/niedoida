/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "cc_tensor.hpp"
#include "misc_kit/threadpool.hpp"

#include <cmath>
#include <map>
#include <random>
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

    // the contractions of the CCSD equations, covering every layout case
    // of einsum (operands in place or transposed or permuted, result in
    // place, transposed or permuted)
    const char* const SPECS[] = {"klij,klab->ijab",
                                 "abcd,ijcd->ijab",
                                 "kdac,ijcd->kaij",
                                 "kcld,ilcd->ki",
                                 "kcld,klad->ac",
                                 "kcld,ld->kc",
                                 "ia,jb->ijab",
                                 "kc,kica->ia",
                                 "kc,ikca->ia",
                                 "kcia,kc->ia",
                                 "kibc,ka->abic",
                                 "abic,jc->ijab",
                                 "akij,kb->ijab",
                                 "ldkc,ilda->akic",
                                 "lckd,ilad->akic",
                                 "akic,kjcb->ijab",
                                 "akic,kjbc->ijab",
                                 "bkci,kjac->ijab",
                                 "lcki,klac->ia"};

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

BOOST_AUTO_TEST_CASE(full_contraction)
{
    const Tensor a = random_tensor({3, 4, 3, 4}, 6);
    const Tensor b = random_tensor({3, 3, 4, 4}, 7);
    double expected = 0;
    for (std::size_t i = 0; i < 3; ++i)
        for (std::size_t a_ = 0; a_ < 4; ++a_)
            for (std::size_t j = 0; j < 3; ++j)
                for (std::size_t b_ = 0; b_ < 4; ++b_)
                    expected += a(i, a_, j, b_) * b(i, j, a_, b_);
    BOOST_CHECK_SMALL(contract_all("iajb,ijab", a, b) - expected, 1e-12);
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
