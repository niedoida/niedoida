/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <boost/test/unit_test.hpp>

#include "cc_tensor.hpp"
#include "cc_test_tensors.hpp"
#include "misc_kit/threadpool.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <string>

using namespace niedoida::posthf;
using namespace niedoida::posthf::cc;
using namespace cc_test;

namespace {
    // the labels of the operands and of the result
    struct Labels {
        std::string a, b, c;
        explicit Labels(const std::string& spec)
        {
            const std::size_t comma = spec.find(',');
            const std::size_t arrow = spec.find("->");
            a = spec.substr(0, comma);
            b = spec.substr(comma + 1, arrow - comma - 1);
            c = spec.substr(arrow + 2);
        }
    };

    // the orbitals of every label: "occupied" ones o, the others v
    std::vector<Range>
    ranges_of(const std::string& labels, const Range& o, const Range& v)
    {
        std::vector<Range> r;
        for (char l : labels)
            r.push_back(std::string("ijklmn").find(l) != std::string::npos ? o
                                                                           : v);
        return r;
    }

    // C = alpha * contraction + beta * C by brute force over all labels
    void naive_einsum(const Labels& l,
                      double alpha,
                      const Dense& a,
                      const Dense& b,
                      double beta,
                      Dense& c)
    {
        std::string all = l.c;
        for (char x : l.a + l.b)
            if (all.find(x) == std::string::npos)
                all += x;
        // the dimension of each label and its stride in the tensors
        const std::size_t n = all.size();
        std::vector<std::size_t> dims(n), sa(n, 0), sb(n, 0), sc(n, 0);
        const auto strides = [&](const std::string& labels,
                                 const Dense& t,
                                 std::vector<std::size_t>& s) {
            std::size_t stride = 1;
            for (std::size_t k = labels.size(); k-- > 0;) {
                const std::size_t x = all.find(labels[k]);
                dims[x] = t.dims[k];
                s[x] = stride;
                stride *= t.dims[k];
            }
        };
        strides(l.a, a, sa);
        strides(l.b, b, sb);
        strides(l.c, c, sc);

        for (double& x : c.x)
            x *= beta;
        std::vector<std::size_t> index(n, 0);
        for (;;) {
            std::size_t oa = 0, ob = 0, oc = 0;
            for (std::size_t k = 0; k < n; ++k) {
                oa += index[k] * sa[k];
                ob += index[k] * sb[k];
                oc += index[k] * sc[k];
            }
            c.x[oc] += alpha * a.x[oa] * b.x[ob];
            std::size_t k = n;
            while (k > 0) {
                --k;
                if (++index[k] < dims[k])
                    break;
                index[k] = 0;
                if (k == 0)
                    return;
            }
        }
    }

    // SPLITS: how the operands and the result are stored, see Layout
    void check_einsum(const std::string& spec,
                      const Range& o,
                      const Range& v,
                      const std::array<std::size_t, 3>& splits)
    {
        const Labels l(spec);
        const std::vector<Range> ra = ranges_of(l.a, o, v);
        const std::vector<Range> rb = ranges_of(l.b, o, v);
        const std::vector<Range> rc = ranges_of(l.c, o, v);
        const auto layout = [](const std::vector<Range>& r, std::size_t split) {
            return Layout(r, std::min(split, r.size()));
        };
        const Tensor a = random_tensor(layout(ra, splits[0]), 1);
        const Tensor b = random_tensor(layout(rb, splits[1]), 2);
        const Dense da = to_dense(a, ra), db = to_dense(b, rb);

        // new tensor
        Tensor c = random_tensor(layout(rc, splits[2]), 3);
        const Dense c0 = to_dense(c, rc);
        Dense expected = c0;
        naive_einsum(l, 1, da, db, 0, expected);
        BOOST_TEST_INFO(spec);
        BOOST_CHECK_SMALL(
            max_difference(to_dense(einsum(spec, a, b), rc), expected), 1e-11);

        // accumulation with alpha and beta
        expected = c0;
        naive_einsum(l, -0.7, da, db, 0.3, expected);
        einsum(spec, -0.7, a, b, 0.3, c);
        BOOST_TEST_INFO(spec << " with alpha and beta, " << o.no_irreps()
                             << " irreps");
        BOOST_CHECK_SMALL(max_difference(to_dense(c, rc), expected), 1e-11);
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

BOOST_AUTO_TEST_CASE(layouts)
{
    for (std::size_t no_irreps : {1, 2, 4, 8})
        for (std::size_t rank : {1, 2, 3, 4})
            for (std::size_t split = 0; split <= rank; ++split) {
                std::vector<Range> all;
                for (std::size_t k = 0; k < rank; ++k)
                    all.push_back(random_range(3 + 2 * k, no_irreps, k));
                Tensor t(all, split);
                BOOST_TEST_INFO(no_irreps << " irreps, rank " << rank
                                          << ", split " << split);

                // every stored element is in one block, and the others are
                // those with a product of the irreps that is not symmetric
                for_elements(
                    t, all, [](double& x, const std::vector<std::size_t>&) {
                        x += 1;
                    });
                bool once = true;
                for (std::size_t i = 0; i < t.size(); ++i)
                    once = once && t.data()[i] == 1;
                BOOST_TEST(once);
                std::vector<std::size_t> n(no_irreps, 0); // by the product
                n[0] = 1;
                for (const Range& r : all) {
                    std::vector<std::size_t> m(no_irreps, 0);
                    for (std::size_t g = 0; g < no_irreps; ++g)
                        for (std::size_t h = 0; h < no_irreps; ++h)
                            m[g ^ h] += n[g] * r.size(h);
                    n = m;
                }
                BOOST_TEST(t.size() == n[0]);
            }
    BOOST_CHECK_THROW(Range(std::vector<std::size_t>{1, 2, 3}),
                      std::logic_error);
    BOOST_CHECK_THROW(Layout({Range(3), Range({1, 2})}, 1), std::logic_error);
    BOOST_CHECK_THROW(Layout({Range({1, 2}), Range({1, 2})}, 1).block(0, 1),
                      std::logic_error);
}

BOOST_AUTO_TEST_CASE(dense_tensor)
{
    // without symmetry, row-major whatever the split
    Tensor x({Range(2), Range(3), Range(4)}, 2);
    for (std::size_t i = 0; i < x.size(); ++i)
        x.data()[i] = i;
    BOOST_TEST(x.size() == 24u);
    BOOST_TEST(x(1, 2, 3) == 23);
    BOOST_TEST(x(1, 0, 2) == 14);
    BOOST_TEST((x.layout() == Layout({Range(2), Range(3), Range(4)}, 1)));
}

BOOST_AUTO_TEST_CASE(einsum_small_serial)
{
    Threads threads(1);
    for (const char* spec : SPECS)
        check_einsum(spec, 3, 4, {2, 2, 2});
}

BOOST_AUTO_TEST_CASE(einsum_by_irrep)
{
    for (std::size_t no_threads : {1, 4}) {
        Threads threads(no_threads);
        for (std::size_t no_irreps : {2, 4, 8}) {
            const Range o = random_range(5, no_irreps, 1);
            const Range v = random_range(7, no_irreps, 2);
            std::size_t split = 0;
            for (const char* spec : SPECS) {
                check_einsum(spec, o, v, {2, 2, 2});
                // other ways to store the tensors
                split = (split + 1) % 27;
                check_einsum(spec,
                             o,
                             v,
                             {1 + split % 3, 1 + split / 3 % 3, 1 + split / 9});
            }
        }
    }
}

BOOST_AUTO_TEST_CASE(einsum_threaded)
{
    // large enough for the threaded gemm and permutations
    Threads threads(4);
    for (std::size_t no_irreps : {1, 2}) {
        const Range o = random_range(7, no_irreps, 1);
        const Range v = random_range(20, no_irreps, 2);
        check_einsum("abcd,ijcd->ijab", o, v, {2, 2, 2});
        check_einsum("klij,klab->ijab", o, v, {2, 2, 2});
        check_einsum("akic,kjbc->ijab", o, v, {2, 2, 2});
        check_einsum("kdac,ijcd->kaij", o, v, {2, 2, 2});
    }
}

BOOST_AUTO_TEST_CASE(all_permutations)
{
    // longer than the blocks of the transpositions, and large enough for
    // the threads
    for (std::size_t no_irreps : {1, 4}) {
        std::vector<Range> all;
        for (std::size_t n : {19, 7, 33, 18})
            all.push_back(random_range(n, no_irreps, n));
        const Tensor x = random_tensor(all, 10);
        const Dense dx = to_dense(x, all);
        for (std::size_t no_threads : {1, 4}) {
            Threads threads(no_threads);
            std::string to = "abcd";
            std::size_t split = 0;
            do {
                std::vector<Range> r;
                for (char l : to)
                    r.push_back(all[l - 'a']);
                split = split % 3 + 1;
                const Tensor y0 = random_tensor(Layout(r, split), 11);
                for (double beta : {0.0, 1.0, 0.5}) {
                    Tensor y = y0;
                    permute_add(3, x, "abcd", y, to, beta);
                    const Dense before = to_dense(y0, r);
                    double error = 0;
                    for_elements(
                        y, r, [&](double v, const std::vector<std::size_t>& i) {
                            std::vector<std::size_t> j(4);
                            for (std::size_t k = 0; k < 4; ++k)
                                j[to[k] - 'a'] = i[k];
                            error = std::max(
                                error,
                                std::abs(v - beta * before.x[before.offset(i)] -
                                         3 * dx.x[dx.offset(j)]));
                        });
                    BOOST_TEST_INFO("abcd -> " << to << ", beta " << beta
                                               << ", " << no_irreps
                                               << " irreps");
                    BOOST_CHECK_SMALL(error, 1e-14);
                }
            } while (std::next_permutation(to.begin(), to.end()));
        }
    }

    const Tensor x = random_tensor({Range(5), Range(18), Range(17)}, 4);
    const Tensor y = permute(x, "iab", "bia");
    BOOST_TEST(y.dim(0) == 17u);
    BOOST_TEST(y(16, 3, 11) == x(3, 11, 16));
}

BOOST_AUTO_TEST_CASE(parts_of_tensors)
{
    Threads threads(4);
    for (std::size_t no_irreps : {1, 4}) {
        // the parts of 9 orbitals, one of them empty
        std::vector<Range> parts;
        Range a, i = random_range(6, no_irreps, 2);
        if (no_irreps == 1) {
            a = Range(9);
            parts = {Range({4}, {0}), Range({0}, {4}), Range({5}, {4})};
        } else {
            a = Range({3, 0, 2, 4});
            parts = {Range({1, 0, 0, 2}, {0, 0, 0, 0}),
                     Range({0, 0, 0, 0}, {1, 0, 0, 2}),
                     Range({2, 0, 2, 2}, {1, 0, 0, 2})};
        }
        const Tensor x = random_tensor({a, i, a}, 12);
        const Tensor y = random_tensor({a, i}, 13);
        const Tensor all = einsum("aic,cj->aij", x, y);

        // the rows of the result from those of the operand, and sums over a
        // contracted index in parts
        Tensor from_parts({a, i, i}), sum_of_parts({a, a});
        for (const Range& r : parts) {
            const Tensor x_part = part(x, r);
            BOOST_TEST((x_part.range(0) == r));
            permute_add(
                1, einsum("aic,cj->aij", x_part, y), "aij", from_parts, "aij");
            sum_of_parts += einsum("aic,aid->cd", x_part, x_part);
        }
        from_parts -= all;
        BOOST_CHECK_SMALL(from_parts.max_abs(), 1e-13);
        sum_of_parts -= einsum("aic,aid->cd", x, x);
        BOOST_CHECK_SMALL(sum_of_parts.max_abs(), 1e-13);

        // copying to a part leaves the elements of the others as they are
        Tensor z = part(x, parts[2]);
        const Tensor z0 = z;
        permute_add(1, part(x, parts[0]), "aic", z, "aic", 0);
        z -= z0;
        BOOST_TEST(z.max_abs() == 0);
    }
}

BOOST_AUTO_TEST_CASE(dot_products)
{
    for (std::size_t no_irreps : {1, 2}) {
        const std::vector<Range> r = {random_range(300, no_irreps, 1),
                                      random_range(301, no_irreps, 2)};
        const Tensor x = random_tensor(r, 6);
        const Tensor y = random_tensor(r, 7);
        double expected = 0, max = 0;
        for (std::size_t i = 0; i < x.size(); ++i) {
            expected += x.data()[i] * y.data()[i];
            max = std::max(max, std::abs(x.data()[i]));
        }
        BOOST_TEST(x.max_abs() == max);
        for (std::size_t no_threads : {1, 4}) {
            Threads threads(no_threads);
            BOOST_CHECK_SMALL(x.dot(y) - expected, 1e-10);
            Tensor z = x;
            z.axpy(-2, y);
            BOOST_CHECK_SMALL(z.dot(z) - x.dot(x) - 4 * y.dot(y) + 4 * expected,
                              1e-9);
        }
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
    const Tensor a = random_tensor({Range(3), Range(4)}, 8);
    const Tensor b = random_tensor({Range(4), Range(5)}, 9);
    // summed label in one operand only
    BOOST_CHECK_THROW(einsum("ia,bc->ic", a, b), std::logic_error);
    // label in both operands and the result
    BOOST_CHECK_THROW(einsum("ia,ac->iac", a, b), std::logic_error);
    // rank mismatch
    BOOST_CHECK_THROW(einsum("iab,bc->ic", a, b), std::logic_error);
    // different orbitals of a summed label
    BOOST_CHECK_THROW(einsum("ia,ca->ic", a, b), std::logic_error);
    const Tensor c = random_tensor({Range({4}, {2}), Range(5)}, 9);
    BOOST_CHECK_THROW(einsum("ia,ac->ic", a, c), std::logic_error);
    // different numbers of irreps
    const Tensor d = random_tensor({Range({2, 2}), Range({4, 1})}, 9);
    BOOST_CHECK_THROW(einsum("ia,ac->ic", a, d), std::logic_error);
}

BOOST_AUTO_TEST_SUITE_END()
