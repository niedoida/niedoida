/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_tensor.hpp"

#include <algorithm>
#include <array>
#include <numeric>
#include <stdexcept>
#include <string>

#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            namespace {
                using RowMatrix = Eigen::Matrix<double,
                                                Eigen::Dynamic,
                                                Eigen::Dynamic,
                                                Eigen::RowMajor>;
                using ConstMatrixMap =
                    Eigen::Map<const RowMatrix, 0, Eigen::OuterStride<>>;
                using MatrixMap =
                    Eigen::Map<RowMatrix, 0, Eigen::OuterStride<>>;

                // below this many elements, don't bother the thread pool
                constexpr std::size_t PARALLEL_SIZE = std::size_t(1) << 16;
                // below this many multiply-adds, gemm runs in one thread
                constexpr double PARALLEL_GEMM_WORK = 4e6;
                // gemm makes several tiles per thread, to even out the
                // threads' speeds, as long as they are at least this wide:
                // dgemm copies its operands for each tile, which pays off
                // only if the copy is used many times
                constexpr std::size_t GEMM_TILES_PER_THREAD = 3;
                constexpr double GEMM_TILE_SIDE = 128;
                // einsum copies operands that are stored in another order for
                // several irreps at a time, up to this many elements
                constexpr std::size_t MAX_COPY = std::size_t(1) << 25;
                // the side of the blocks in which matrices are transposed:
                // a block of the source and of the result fit in the cache
                constexpr std::size_t TRANSPOSE_BLOCK = 16;

                [[noreturn]] void fail(const std::string& what)
                {
                    throw std::logic_error("coupled cluster tensors: " + what);
                }

                void check_labels(std::string_view labels, std::size_t rank)
                {
                    if (labels.size() != rank)
                        fail("labels '" + std::string(labels) +
                             "' do not match a tensor of rank " +
                             std::to_string(rank));
                    for (std::size_t i = 0; i < labels.size(); ++i)
                        if (labels.find(labels[i], i + 1) !=
                            std::string_view::npos)
                            fail("repeated label in '" + std::string(labels) +
                                 "'");
                }

                std::vector<Range> ranges_of(const Layout& t,
                                             std::string_view labels,
                                             std::string_view of)
                {
                    std::vector<Range> r;
                    for (char l : of)
                        r.push_back(t.range(labels.find(l)));
                    return r;
                }

                void gemm_serial(bool trans_a,
                                 bool trans_b,
                                 std::size_t m,
                                 std::size_t n,
                                 std::size_t k,
                                 double alpha,
                                 const double* a,
                                 std::size_t lda,
                                 const double* b,
                                 std::size_t ldb,
                                 double beta,
                                 double* c,
                                 std::size_t ldc)
                {
                    if (m == 0 || n == 0)
                        return;
                    const Eigen::Index M = m, N = n, K = k;
                    MatrixMap C(c, M, N, Eigen::OuterStride<>(ldc));
                    if (beta == 0)
                        C.setZero();
                    else if (beta != 1)
                        C *= beta;
                    if (k == 0 || alpha == 0)
                        return;
                    if (!trans_a) {
                        ConstMatrixMap A(a, M, K, Eigen::OuterStride<>(lda));
                        if (!trans_b) {
                            ConstMatrixMap B(
                                b, K, N, Eigen::OuterStride<>(ldb));
                            C.noalias() += alpha * A * B;
                        } else {
                            ConstMatrixMap B(
                                b, N, K, Eigen::OuterStride<>(ldb));
                            C.noalias() += alpha * A * B.transpose();
                        }
                    } else {
                        ConstMatrixMap A(a, K, M, Eigen::OuterStride<>(lda));
                        if (!trans_b) {
                            ConstMatrixMap B(
                                b, K, N, Eigen::OuterStride<>(ldb));
                            C.noalias() += alpha * A.transpose() * B;
                        } else {
                            ConstMatrixMap B(
                                b, N, K, Eigen::OuterStride<>(ldb));
                            C.noalias() +=
                                alpha * A.transpose() * B.transpose();
                        }
                    }
                }
            }

            Range::Range(std::vector<std::size_t> sizes,
                         std::vector<std::size_t> first) :
                m_sizes(std::move(sizes)),
                m_first(std::move(first)),
                m_offsets(m_sizes.size() + 1, 0)
            {
                const std::size_t n = m_sizes.size();
                if (n == 0 || (n & (n - 1)) != 0)
                    fail("the number of irreps is not a power of 2");
                if (m_first.empty())
                    m_first.assign(n, 0);
                if (m_first.size() != n)
                    fail("sizes and first orbitals of a range do not match");
                std::partial_sum(
                    m_sizes.begin(), m_sizes.end(), m_offsets.begin() + 1);
            }

            namespace {
                // For the tuples of orbitals of consecutive indices, in the
                // order of Layout: the number of the first one with given
                // irreps among those with the same product of the irreps,
                // and the number of tuples for each product.
                void count_tuples(const Range* begin,
                                  const Range* end,
                                  std::size_t no_irreps,
                                  std::vector<std::size_t>& first,
                                  std::vector<std::size_t>& no_tuples)
                {
                    std::size_t no_codes = 1;
                    for (const Range* r = begin; r != end; ++r)
                        no_codes *= no_irreps;
                    first.resize(no_codes);
                    no_tuples.assign(no_irreps, 0);
                    for (std::size_t code = 0; code < no_codes; ++code) {
                        std::size_t h = 0, size = 1, digits = code;
                        for (const Range* r = end; r != begin;) {
                            --r;
                            const std::size_t g = digits % no_irreps;
                            digits /= no_irreps;
                            h ^= g;
                            size *= r->size(g);
                        }
                        first[code] = no_tuples[h];
                        no_tuples[h] += size;
                    }
                }
            }

            Layout::Layout(std::vector<Range> ranges, std::size_t split) :
                m_ranges(std::move(ranges)), m_split(split)
            {
                if (rank() > MAX_RANK || split > rank())
                    fail("rank or split out of range");
                const std::size_t n =
                    rank() == 0 ? 1 : m_ranges.front().no_irreps();
                for (const Range& r : m_ranges)
                    if (r.no_irreps() != n)
                        fail("indices with different numbers of irreps");
                const Range* r = m_ranges.data();
                count_tuples(r, r + split, n, m_first_row, m_rows);
                count_tuples(r + split, r + rank(), n, m_first_col, m_cols);
                m_offsets.assign(n + 1, 0);
                if (rank() > 0)
                    for (std::size_t h = 0; h < n; ++h)
                        m_offsets[h + 1] = m_offsets[h] + m_rows[h] * m_cols[h];
            }

            Layout::Block Layout::block(const std::size_t* irreps) const
            {
                Block b;
                const std::size_t n = no_irreps();
                std::size_t row = 0, col = 0, h = 0;
                for (std::size_t k = 0; k < rank(); ++k) {
                    b.dims[k] = m_ranges[k].size(irreps[k]);
                    if (k < m_split) {
                        row = row * n + irreps[k];
                        b.matrix ^= irreps[k];
                    } else
                        col = col * n + irreps[k];
                    h ^= irreps[k];
                }
                if (h != 0)
                    fail("block of irreps whose product is not symmetric");
                std::size_t stride = 1;
                for (std::size_t k = rank(); k-- > 0;) {
                    if (k + 1 == m_split)
                        stride = m_cols[b.matrix];
                    b.strides[k] = stride;
                    stride *= b.dims[k];
                }
                b.offset =
                    m_first_row[row] * m_cols[b.matrix] + m_first_col[col];
                return b;
            }

            Tensor::Tensor(Layout layout, Uninitialized) :
                m_layout(std::move(layout)), m_data(m_layout.size())
            {
            }

            Tensor::Tensor(std::vector<Range> ranges, Uninitialized) :
                m_layout(std::move(ranges), 0)
            {
                m_layout = Layout(m_layout.ranges(),
                                  Layout::default_split(m_layout.rank()));
                m_data.resize(m_layout.size());
            }

            Tensor::Tensor(std::vector<Range> ranges) :
                Tensor(std::move(ranges), UNINITIALIZED)
            {
                set_zero();
            }

            Tensor::Tensor(std::vector<Range> ranges, std::size_t split) :
                Tensor(Layout(std::move(ranges), split), UNINITIALIZED)
            {
                set_zero();
            }

            void Tensor::set_zero()
            {
                double* x = m_data.data();
                auto body = [=](std::size_t begin, std::size_t end) {
                    std::fill(x + begin, x + end, 0.0);
                };
                if (size() < PARALLEL_SIZE)
                    body(0, size());
                else
                    parallel_for(size(), body);
            }

            void Tensor::axpy(double alpha, const Tensor& x)
            {
                if (x.m_layout != m_layout)
                    fail("axpy of tensors of different shapes");
                double* y = m_data.data();
                const double* px = x.m_data.data();
                auto body = [=](std::size_t begin, std::size_t end) {
                    for (std::size_t i = begin; i < end; ++i)
                        y[i] += alpha * px[i];
                };
                if (size() < PARALLEL_SIZE)
                    body(0, size());
                else
                    parallel_for(size(), body);
            }

            Tensor& Tensor::operator*=(double alpha)
            {
                double* x = m_data.data();
                auto body = [=](std::size_t begin, std::size_t end) {
                    for (std::size_t i = begin; i < end; ++i)
                        x[i] *= alpha;
                };
                if (size() < PARALLEL_SIZE)
                    body(0, size());
                else
                    parallel_for(size(), body);
                return *this;
            }

            double Tensor::dot(const Tensor& x) const
            {
                if (x.m_layout != m_layout)
                    fail("dot of tensors of different shapes");
                const std::size_t n = size();
                const double* px = data();
                const double* py = x.data();
                auto body = [=](std::size_t begin, std::size_t end) {
                    double s = 0;
                    for (std::size_t i = begin; i < end; ++i)
                        s += px[i] * py[i];
                    return s;
                };
                if (n < PARALLEL_SIZE)
                    return body(0, n);
                // summed in the order of the chunks, not of the threads, so
                // that the result is reproducible
                const std::size_t no_chunks = no_threads();
                std::vector<double> sums(no_chunks, 0.0);
                parallel_workers(no_chunks, [&](std::size_t t) {
                    sums[t] = body(n * t / no_chunks, n * (t + 1) / no_chunks);
                });
                return std::accumulate(sums.begin(), sums.end(), 0.0);
            }

            double Tensor::max_abs() const
            {
                double m = 0;
                for (std::size_t i = 0; i < size(); ++i)
                    m = std::max(m, std::abs(m_data[i]));
                return m;
            }

            Tensor permute(const Tensor& in,
                           std::string_view from,
                           std::string_view to)
            {
                check_labels(from, in.rank());
                for (char l : to)
                    if (from.find(l) == std::string_view::npos)
                        fail("label '" + std::string(1, l) + "' missing in '" +
                             std::string(from) + "'");
                Tensor out(ranges_of(in.layout(), from, to), UNINITIALIZED);
                permute_add(1, in, from, out, to, 0);
                return out;
            }

            Tensor part(const Tensor& in, const Range& range)
            {
                std::vector<Range> ranges = in.layout().ranges();
                ranges.at(0) = range;
                Tensor out(Layout(ranges, in.layout().split()), UNINITIALIZED);
                const std::string_view labels =
                    std::string_view("abcd").substr(0, in.rank());
                permute_add(1, in, labels, out, labels, 0);
                return out;
            }

            namespace {
                // calls f with the function that does q = beta * q + alpha * p,
                // one without the superfluous operations for beta = 0 and 1
                template <typename F>
                void with_update(double alpha, double beta, F f)
                {
                    if (beta == 0)
                        f([=](double& q, double p) { q = alpha * p; });
                    else if (beta == 1)
                        f([=](double& q, double p) { q += alpha * p; });
                    else
                        f([=](double& q, double p) {
                            q = beta * q + alpha * p;
                        });
                }
            }

            namespace {
                // A block of a tensor to copy: d[k] orbitals of the output's
                // index k, whose strides in the input and in the output are
                // s[k] and o[k]
                struct Copy {
                    const double* p;
                    double* q;
                    std::array<std::size_t, 4> d, s, o;

                    std::size_t size() const
                    {
                        return d[0] * d[1] * d[2] * d[3];
                    }
                };

                template <typename Update>
                void run_copy(const Copy& c, Update update)
                {
                    const auto& [src, dst, d, s, o] = c;
                    // the output's index that runs fastest in the input
                    std::size_t f = 3;
                    for (std::size_t k = 0; k < 3; ++k)
                        if (d[k] > 1 && s[k] == 1 && d[3] > 1)
                            f = k;

                    if (f == 3) {
                        // both run along the same index
                        const std::size_t n = d[3], sp = s[3], sq = o[3];
                        for (std::size_t x0 = 0; x0 < d[0]; ++x0)
                            for (std::size_t x1 = 0; x1 < d[1]; ++x1)
                                for (std::size_t x2 = 0; x2 < d[2]; ++x2) {
                                    const double* p =
                                        src + x0 * s[0] + x1 * s[1] + x2 * s[2];
                                    double* q =
                                        dst + x0 * o[0] + x1 * o[1] + x2 * o[2];
                                    if (sp == 1 && sq == 1)
                                        for (std::size_t i = 0; i < n; ++i)
                                            update(q[i], p[i]);
                                    else
                                        for (std::size_t i = 0; i < n; ++i)
                                            update(q[i * sq], p[i * sp]);
                                }
                        return;
                    }

                    // transposition of the matrices with indices f and 3, in
                    // blocks, for all values of the other two indices
                    const std::size_t g = f == 0 ? 1 : 0;
                    const std::size_t h = f == 2 ? 1 : 2;
                    const std::size_t B = TRANSPOSE_BLOCK;
                    const std::size_t of = o[f], o3 = o[3], s3 = s[3];
                    for (std::size_t xg = 0; xg < d[g]; ++xg)
                        for (std::size_t xh = 0; xh < d[h]; ++xh) {
                            const double* p = src + xg * s[g] + xh * s[h];
                            double* q = dst + xg * o[g] + xh * o[h];
                            for (std::size_t i0 = 0; i0 < d[f]; i0 += B) {
                                const std::size_t i1 = std::min(d[f], i0 + B);
                                for (std::size_t l0 = 0; l0 < d[3]; l0 += B) {
                                    const std::size_t l1 =
                                        std::min(d[3], l0 + B);
                                    for (std::size_t i = i0; i < i1; ++i)
                                        for (std::size_t l = l0; l < l1; ++l)
                                            update(q[i * of + l * o3],
                                                   p[i + l * s3]);
                                }
                            }
                        }
                }

                // Runs the copies on the global thread pool, the long ones
                // in parts
                void run_copies(double alpha,
                                double beta,
                                const std::vector<Copy>& copies)
                {
                    std::size_t size = 0;
                    for (const Copy& c : copies)
                        size += c.size();
                    const auto run = [=](const Copy& c) {
                        with_update(alpha, beta, [&c](auto update) {
                            run_copy(c, update);
                        });
                    };
                    if (size < PARALLEL_SIZE || no_threads() == 1) {
                        for (const Copy& c : copies)
                            run(c);
                        return;
                    }

                    const std::size_t part = std::max<std::size_t>(
                        size / (4 * no_threads()), PARALLEL_SIZE / 16);
                    std::vector<Copy> parts;
                    for (const Copy& c : copies) {
                        // cut along the longest index
                        const std::size_t k =
                            std::max_element(c.d.begin(), c.d.end()) -
                            c.d.begin();
                        const std::size_t n =
                            std::min(c.d[k], (c.size() + part - 1) / part);
                        for (std::size_t t = 0; t < n; ++t) {
                            Copy x = c;
                            const std::size_t begin = c.d[k] * t / n;
                            x.d[k] = c.d[k] * (t + 1) / n - begin;
                            x.p += begin * c.s[k];
                            x.q += begin * c.o[k];
                            parts.push_back(x);
                        }
                    }
                    parallel_tasks(parts.size(),
                                   [&](std::size_t t) { run(parts[t]); });
                }

                // The matrices of a tensor, by irrep; those that are not in
                // memory are null
                template <typename T>
                std::vector<T*> matrices(const Layout& layout, T* data)
                {
                    std::vector<T*> m;
                    for (std::size_t h = 0; h < layout.no_irreps(); ++h)
                        m.push_back(data + layout.offset(h));
                    return m;
                }

                // permute_add for the blocks whose matrices are in memory in
                // both tensors
                void copy_blocks(double alpha,
                                 const Layout& in,
                                 const std::vector<const double*>& in_data,
                                 std::string_view from,
                                 const Layout& out,
                                 const std::vector<double*>& out_data,
                                 std::string_view to,
                                 double beta)
                {
                    const std::size_t rank = out.rank();
                    check_labels(from, in.rank());
                    check_labels(to, rank);
                    if (in.rank() != rank || in.no_irreps() != out.no_irreps())
                        fail("permutation of tensors of different shapes");
                    if (rank == 0)
                        return;
                    // the indices of the input, by those of the output
                    std::array<std::size_t, Layout::MAX_RANK> of_in = {};
                    for (std::size_t t = 0; t < rank; ++t) {
                        of_in[t] = from.find(to[t]);
                        if (of_in[t] == std::string_view::npos)
                            fail("label '" + std::string(1, to[t]) +
                                 "' missing in '" + std::string(from) + "'");
                    }

                    const std::size_t n = out.no_irreps();
                    std::size_t no_codes = 1; // of the irreps of all indices
                    for (std::size_t t = 1; t < rank; ++t) // but the last
                        no_codes *= n;

                    std::vector<Copy> copies;
                    std::array<std::size_t, Layout::MAX_RANK> g = {}, g_in = {};
                    for (std::size_t code = 0; code < no_codes; ++code) {
                        std::size_t digits = code, h = 0;
                        for (std::size_t t = rank - 1; t-- > 0;) {
                            g[t] = digits % n;
                            digits /= n;
                            h ^= g[t];
                        }
                        g[rank - 1] = h;
                        for (std::size_t t = 0; t < rank; ++t)
                            g_in[of_in[t]] = g[t];

                        const Layout::Block x = in.block(g_in.data());
                        const Layout::Block y = out.block(g.data());
                        if (!in_data[x.matrix] || !out_data[y.matrix])
                            continue;
                        // indices of size 1 in front, up to rank 4
                        Copy c = {in_data[x.matrix] + x.offset,
                                  out_data[y.matrix] + y.offset,
                                  {1, 1, 1, 1},
                                  {0, 0, 0, 0},
                                  {0, 0, 0, 0}};
                        for (std::size_t t = 0; t < rank; ++t) {
                            const std::size_t k = 4 - rank + t;
                            const Range& r_in = in.range(of_in[t]);
                            const Range& r_out = out.range(t);
                            const std::size_t begin =
                                std::max(r_in.first(g[t]), r_out.first(g[t]));
                            const std::size_t end =
                                std::min(r_in.end(g[t]), r_out.end(g[t]));
                            c.d[k] = end > begin ? end - begin : 0;
                            c.s[k] = x.strides[of_in[t]];
                            c.o[k] = y.strides[t];
                            if (c.d[k] > 0) {
                                c.p += (begin - r_in.first(g[t])) * c.s[k];
                                c.q += (begin - r_out.first(g[t])) * c.o[k];
                            }
                        }
                        if (c.size() > 0)
                            copies.push_back(c);
                    }
                    run_copies(alpha, beta, copies);
                }
            }

            void permute_add(double alpha,
                             const Layout& in,
                             const double* in_data,
                             std::string_view from,
                             const Layout& out,
                             double* out_data,
                             std::string_view to,
                             double beta)
            {
                copy_blocks(alpha,
                            in,
                            matrices(in, in_data),
                            from,
                            out,
                            matrices(out, out_data),
                            to,
                            beta);
            }

            void permute_add(double alpha,
                             const Tensor& in,
                             std::string_view from,
                             Tensor& out,
                             std::string_view to,
                             double beta)
            {
                permute_add(alpha,
                            in.layout(),
                            in.data(),
                            from,
                            out.layout(),
                            out.data(),
                            to,
                            beta);
            }

            std::pair<std::size_t, std::size_t>
            gemm_tiles(std::size_t m, std::size_t n, std::size_t no_threads)
            {
                if (m > n) {
                    const auto [pn, pm] = gemm_tiles(n, m, no_threads);
                    return {pm, pn};
                }
                if (m == 0)
                    return {1, 1};
                // square tiles, but a whole number of them per thread
                const double area = double(m) * double(n) / double(no_threads);
                double side = std::sqrt(area / GEMM_TILES_PER_THREAD);
                if (side < GEMM_TILE_SIDE)
                    side = std::sqrt(area);
                const std::size_t pm = std::clamp<std::size_t>(
                    std::size_t(double(m) / side + 0.5), 1, m);
                const std::size_t step = no_threads / std::gcd(pm, no_threads);
                std::size_t pn = std::max<std::size_t>(
                    1, std::size_t(double(n) / side + 0.5));
                pn = (pn + step - 1) / step * step;
                return {pm, std::min(pn, n)};
            }

            namespace {
                // C = ALPHA * op(A) op(B) + BETA * C as in gemm()
                struct Product {
                    bool trans_a, trans_b;
                    std::size_t m, n, k;
                    const double* a;
                    std::size_t lda;
                    const double* b;
                    std::size_t ldb;
                    double beta;
                    double* c;
                    std::size_t ldc;

                    double work() const
                    {
                        return double(m) * double(n) * double(k);
                    }

                    // the rows m0, ..., m1 - 1 and columns n0, ..., n1 - 1
                    Product tile(std::size_t m0,
                                 std::size_t m1,
                                 std::size_t n0,
                                 std::size_t n1) const
                    {
                        Product p = *this;
                        p.m = m1 - m0;
                        p.n = n1 - n0;
                        p.a += trans_a ? m0 : m0 * lda;
                        p.b += trans_b ? n0 * ldb : n0;
                        p.c += m0 * ldc + n0;
                        return p;
                    }

                    void run(double alpha) const
                    {
                        gemm_serial(trans_a,
                                    trans_b,
                                    m,
                                    n,
                                    k,
                                    alpha,
                                    a,
                                    lda,
                                    b,
                                    ldb,
                                    beta,
                                    c,
                                    ldc);
                    }
                };

                // Runs the products at the same time on the global thread
                // pool, the long ones in tiles
                void run_products(double alpha,
                                  const std::vector<Product>& products,
                                  bool parallel = true)
                {
                    double work = 0;
                    for (const Product& p : products)
                        work += p.work();
                    const std::size_t no_threads = cc::no_threads();
                    if (!parallel || no_threads < 2 ||
                        work < PARALLEL_GEMM_WORK) {
                        for (const Product& p : products)
                            p.run(alpha);
                        return;
                    }

                    std::vector<Product> tiles;
                    for (const Product& p : products) {
                        if (p.m == 0 || p.n == 0)
                            continue;
                        // the number of threads whose work this is
                        const double share = no_threads * p.work() / work;
                        std::pair<std::size_t, std::size_t> parts = {1, 1};
                        if (share * GEMM_TILES_PER_THREAD > 1.5)
                            parts = gemm_tiles(
                                p.m,
                                p.n,
                                std::max<std::size_t>(1, share + 0.5));
                        const auto [pm, pn] = parts;
                        for (std::size_t i = 0; i < pm; ++i)
                            for (std::size_t j = 0; j < pn; ++j)
                                tiles.push_back(p.tile(p.m * i / pm,
                                                       p.m * (i + 1) / pm,
                                                       p.n * j / pn,
                                                       p.n * (j + 1) / pn));
                    }
                    std::stable_sort(tiles.begin(),
                                     tiles.end(),
                                     [](const Product& x, const Product& y) {
                                         return x.work() > y.work();
                                     });
                    parallel_tasks(tiles.size(),
                                   [&](std::size_t t) { tiles[t].run(alpha); });
                }
            }

            void gemm(bool trans_a,
                      bool trans_b,
                      std::size_t m,
                      std::size_t n,
                      std::size_t k,
                      double alpha,
                      const double* a,
                      std::size_t lda,
                      const double* b,
                      std::size_t ldb,
                      double beta,
                      double* c,
                      std::size_t ldc,
                      bool parallel)
            {
                const Product p = {
                    trans_a, trans_b, m, n, k, a, lda, b, ldb, beta, c, ldc};
                if (parallel)
                    run_products(alpha, {p});
                else
                    p.run(alpha);
            }

            namespace {
                struct Spec {
                    std::string_view a, b, c;
                };

                Spec parse(std::string_view spec)
                {
                    const std::size_t comma = spec.find(',');
                    const std::size_t arrow = spec.find("->");
                    if (comma == std::string_view::npos ||
                        arrow == std::string_view::npos || arrow < comma)
                        fail("bad contraction '" + std::string(spec) + "'");
                    Spec s;
                    s.a = spec.substr(0, comma);
                    s.b = spec.substr(comma + 1, arrow - comma - 1);
                    s.c = spec.substr(arrow + 2);
                    return s;
                }

                bool contains(std::string_view s, char l)
                {
                    return s.find(l) != std::string_view::npos;
                }
            }

            void einsum(std::string_view spec,
                        double alpha,
                        const Tensor& a,
                        const Tensor& b,
                        double beta,
                        Tensor& c)
            {
                const Spec s = parse(spec);
                check_labels(s.a, a.rank());
                check_labels(s.b, b.rank());
                check_labels(s.c, c.rank());
                if (s.c.empty())
                    fail("no result labels in '" + std::string(spec) + "'");
                const std::size_t no_irreps = c.no_irreps();
                if (a.no_irreps() != no_irreps || b.no_irreps() != no_irreps)
                    fail("operands with different numbers of irreps");

                std::string free_a, free_b, contr_a, contr_b;
                for (char l : s.a) {
                    if (contains(s.c, l))
                        free_a += l;
                    else if (contains(s.b, l))
                        contr_a += l;
                    else
                        fail("label '" + std::string(1, l) +
                             "' summed over in one operand only in '" +
                             std::string(spec) + "'");
                }
                for (char l : s.b) {
                    if (contains(s.c, l)) {
                        if (contains(s.a, l))
                            fail("label '" + std::string(1, l) +
                                 "' in both operands and the result in '" +
                                 std::string(spec) + "'");
                        free_b += l;
                    } else if (contains(s.a, l))
                        contr_b += l;
                    else
                        fail("label '" + std::string(1, l) +
                             "' summed over in one operand only in '" +
                             std::string(spec) + "'");
                }
                for (char l : s.c)
                    if (!contains(s.a, l) && !contains(s.b, l))
                        fail("result label '" + std::string(1, l) +
                             "' in neither operand in '" + std::string(spec) +
                             "'");
                for (char l : contr_a)
                    if (a.range(s.a.find(l)) != b.range(s.b.find(l)))
                        fail("orbitals differ for label '" + std::string(1, l) +
                             "' in '" + std::string(spec) + "'");
                for (std::size_t t = 0; t < s.c.size(); ++t) {
                    const char l = s.c[t];
                    const Range& r = contains(s.a, l) ? a.range(s.a.find(l))
                                                      : b.range(s.b.find(l));
                    if (c.range(t) != r)
                        fail("the result's orbitals differ for label '" +
                             std::string(1, l) + "' in '" + std::string(spec) +
                             "'");
                }

                // whether the matrices of T have the labels X as rows and Y
                // as columns
                const auto fits = [&](const Tensor& t,
                                      std::string_view labels,
                                      const std::string& x,
                                      const std::string& y) {
                    return labels == x + y &&
                           (t.layout().split() == x.size() || no_irreps == 1);
                };

                // pick the order of the summed labels that leaves the larger
                // operand in place
                auto cost = [&](const std::string& contr) {
                    std::size_t w = 0;
                    if (!fits(a, s.a, free_a, contr) &&
                        !fits(a, s.a, contr, free_a))
                        w += a.size();
                    if (!fits(b, s.b, contr, free_b) &&
                        !fits(b, s.b, free_b, contr))
                        w += b.size();
                    return w;
                };
                const std::string contr =
                    cost(contr_b) < cost(contr_a) ? contr_b : contr_a;

                const bool trans_a =
                    !fits(a, s.a, free_a, contr) && fits(a, s.a, contr, free_a);
                const bool copy_a = !trans_a && !fits(a, s.a, free_a, contr);
                const bool trans_b =
                    !fits(b, s.b, contr, free_b) && fits(b, s.b, free_b, contr);
                const bool copy_b = !trans_b && !fits(b, s.b, contr, free_b);
                const bool trans_c = !fits(c, s.c, free_a, free_b) &&
                                     fits(c, s.c, free_b, free_a);
                const bool copy_c = !trans_c && !fits(c, s.c, free_a, free_b);

                // the matrices to multiply, one of each for each irrep of
                // the summed labels: A is [free_a; contr], B [contr; free_b]
                // and C [free_a; free_b]
                std::vector<Range> ranges_a =
                    ranges_of(a.layout(), s.a, free_a + contr);
                std::vector<Range> ranges_b =
                    ranges_of(b.layout(), s.b, contr + free_b);
                std::vector<Range> ranges_c(ranges_a.begin(),
                                            ranges_a.begin() + free_a.size());
                ranges_c.insert(ranges_c.end(),
                                ranges_b.begin() + contr.size(),
                                ranges_b.end());
                const Layout la(std::move(ranges_a), free_a.size());
                const Layout lb(std::move(ranges_b), contr.size());
                const Layout lc(std::move(ranges_c), free_a.size());

                const auto copy_size = [&](std::size_t h) {
                    return (copy_a ? la.rows(h) * la.cols(h) : 0) +
                           (copy_b ? lb.rows(h) * lb.cols(h) : 0) +
                           (copy_c ? lc.rows(h) * lc.cols(h) : 0);
                };
                std::vector<double, UninitializedAllocator<double>> copies;
                for (std::size_t begin = 0, end; begin < no_irreps;
                     begin = end) {
                    std::size_t size = 0;
                    end = begin;
                    do
                        size += copy_size(end++);
                    while (end < no_irreps &&
                           size + copy_size(end) <= MAX_COPY);
                    if (copies.size() < size)
                        copies.resize(size);

                    // the places of the copies
                    double* next = copies.data();
                    const auto place = [&](bool copy, const Layout& l) {
                        std::vector<double*> x(no_irreps, nullptr);
                        if (copy)
                            for (std::size_t h = begin; h < end; ++h) {
                                x[h] = next;
                                next += l.rows(h) * l.cols(h);
                            }
                        return x;
                    };
                    const std::vector<double*> xa = place(copy_a, la);
                    const std::vector<double*> xb = place(copy_b, lb);
                    const std::vector<double*> xc = place(copy_c, lc);
                    if (copy_a)
                        copy_blocks(1,
                                    a.layout(),
                                    matrices(a.layout(), a.data()),
                                    s.a,
                                    la,
                                    xa,
                                    free_a + contr,
                                    0);
                    if (copy_b)
                        copy_blocks(1,
                                    b.layout(),
                                    matrices(b.layout(), b.data()),
                                    s.b,
                                    lb,
                                    xb,
                                    contr + free_b,
                                    0);

                    std::vector<Product> products;
                    for (std::size_t h = begin; h < end; ++h) {
                        const std::size_t M = la.rows(h);
                        const std::size_t N = lb.cols(h);
                        const std::size_t K = la.cols(h);
                        const double* da = copy_a ? xa[h] : a.matrix(h);
                        const double* db = copy_b ? xb[h] : b.matrix(h);
                        double* dc = copy_c ? xc[h] : c.matrix(h);
                        const double beta_c = copy_c ? 0 : beta;
                        const std::size_t lda = trans_a ? M : K;
                        const std::size_t ldb = trans_b ? K : N;
                        if (!trans_c)
                            products.push_back({trans_a,
                                                trans_b,
                                                M,
                                                N,
                                                K,
                                                da,
                                                lda,
                                                db,
                                                ldb,
                                                beta_c,
                                                dc,
                                                N});
                        else
                            // C^T = op(B)^T op(A)^T
                            products.push_back({!trans_b,
                                                !trans_a,
                                                N,
                                                M,
                                                K,
                                                db,
                                                ldb,
                                                da,
                                                lda,
                                                beta_c,
                                                dc,
                                                M});
                    }
                    run_products(alpha, products);

                    if (copy_c)
                        copy_blocks(1,
                                    lc,
                                    {xc.begin(), xc.end()},
                                    free_a + free_b,
                                    c.layout(),
                                    matrices(c.layout(), c.data()),
                                    s.c,
                                    beta);
                }
            }

            Tensor einsum(std::string_view spec,
                          const Tensor& a,
                          const Tensor& b,
                          double alpha)
            {
                const Spec s = parse(spec);
                check_labels(s.a, a.rank());
                check_labels(s.b, b.rank());
                std::vector<Range> r;
                for (char l : s.c) {
                    if (contains(s.a, l))
                        r.push_back(a.range(s.a.find(l)));
                    else if (contains(s.b, l))
                        r.push_back(b.range(s.b.find(l)));
                    else
                        fail("result label '" + std::string(1, l) +
                             "' in neither operand in '" + std::string(spec) +
                             "'");
                }
                Tensor c(std::move(r), UNINITIALIZED);
                einsum(spec, alpha, a, b, 0, c);
                return c;
            }
        }
    }
}
