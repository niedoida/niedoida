/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_TEST_CC_TEST_TENSORS_HPP
#define NIEDOIDA_POSTHF_KIT_TEST_CC_TEST_TENSORS_HPP

#include "cc_tensor.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <random>
#include <vector>

// Tensors with all elements, to compare those of cc::Tensor with
namespace cc_test {
    using namespace niedoida::posthf;
    using namespace niedoida::posthf::cc;

    struct Dense {
        std::vector<std::size_t> dims;
        std::vector<double> x;

        explicit Dense(std::vector<std::size_t> d) : dims(std::move(d))
        {
            std::size_t n = 1;
            for (const std::size_t k : dims)
                n *= k;
            x.assign(n, 0.0);
        }
        std::size_t offset(const std::vector<std::size_t>& index) const
        {
            std::size_t o = 0;
            for (std::size_t k = 0; k < dims.size(); ++k)
                o = o * dims[k] + index[k];
            return o;
        }
    };

    // Calls f(x, index) for every element x of T; index[k] is the number of
    // its orbital k among the orbitals ALL[k], which T's are some of
    template <typename T, typename F>
    void for_elements(T& t, const std::vector<Range>& all, F f)
    {
        const std::size_t rank = t.rank(), n = t.no_irreps();
        std::vector<std::size_t> g(rank, 0), i(rank), index(rank);
        const auto next = [](std::vector<std::size_t>& x, const auto& end) {
            for (std::size_t k = x.size(); k-- > 0;) {
                if (++x[k] < end(k))
                    return true;
                x[k] = 0;
            }
            return false;
        };
        do {
            std::size_t product = 0;
            for (const std::size_t h : g)
                product ^= h;
            if (product != 0)
                continue;
            const Layout::Block b = t.layout().block(g.data());
            if (b.size() == 0)
                continue;
            std::fill(i.begin(), i.end(), 0);
            do {
                std::size_t o = b.offset;
                for (std::size_t k = 0; k < rank; ++k) {
                    o += i[k] * b.strides[k];
                    index[k] =
                        all[k].offset(g[k]) + t.range(k).first(g[k]) + i[k];
                }
                f(t.matrix(b.matrix)[o], index);
            } while (next(i, [&](std::size_t k) { return b.dims[k]; }));
        } while (next(g, [n](std::size_t) { return n; }));
    }

    inline Dense to_dense(const Tensor& t, const std::vector<Range>& all)
    {
        std::vector<std::size_t> dims;
        for (const Range& r : all)
            dims.push_back(r.total());
        Dense d(std::move(dims));
        for_elements(
            t, all, [&](const double& x, const std::vector<std::size_t>& i) {
                d.x[d.offset(i)] = x;
            });
        return d;
    }

    inline Tensor random_tensor(Layout layout, unsigned seed)
    {
        Tensor t(std::move(layout), UNINITIALIZED);
        std::mt19937 gen(seed);
        std::uniform_real_distribution<double> dist(-1, 1);
        for (std::size_t i = 0; i < t.size(); ++i)
            t.data()[i] = dist(gen);
        return t;
    }

    inline Tensor random_tensor(std::vector<Range> ranges, unsigned seed)
    {
        const std::size_t split = Layout::default_split(ranges.size());
        return random_tensor(Layout(std::move(ranges), split), seed);
    }

    // N orbitals in NO_IRREPS irreps, unevenly, some irreps without any if
    // there are few orbitals
    inline Range
    random_range(std::size_t n, std::size_t no_irreps, unsigned seed)
    {
        std::vector<std::size_t> sizes(no_irreps, 0);
        std::mt19937 gen(seed);
        for (std::size_t i = 0; i < n; ++i)
            ++sizes[gen() % no_irreps];
        return Range(std::move(sizes));
    }

    inline double max_difference(const Dense& x, const Dense& y)
    {
        double d = x.dims == y.dims ? 0 : 1e100;
        for (std::size_t i = 0; i < std::min(x.x.size(), y.x.size()); ++i)
            d = std::max(d, std::abs(x.x[i] - y.x[i]));
        return d;
    }
}

#endif
