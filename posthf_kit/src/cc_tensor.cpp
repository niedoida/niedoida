/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_tensor.hpp"

#include <array>
#include <functional>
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
                // the side of the blocks in which matrices are transposed:
                // a block of the source and of the result fit in the cache
                constexpr std::size_t TRANSPOSE_BLOCK = 16;

                std::size_t product(const std::vector<std::size_t>& dims)
                {
                    return std::accumulate(dims.begin(),
                                           dims.end(),
                                           std::size_t(1),
                                           std::multiplies<std::size_t>());
                }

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

                std::size_t product(const std::vector<std::size_t>& dims,
                                    std::string_view labels,
                                    std::string_view of)
                {
                    std::size_t p = 1;
                    for (char l : of)
                        p *= dims[labels.find(l)];
                    return p;
                }

                std::vector<std::size_t> dims_of(const ConstView& t,
                                                 std::string_view labels,
                                                 std::string_view of)
                {
                    std::vector<std::size_t> d;
                    for (char l : of)
                        d.push_back(t.dim(labels.find(l)));
                    return d;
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

            Tensor::Tensor(std::vector<std::size_t> dims, Uninitialized) :
                m_dims(std::move(dims)), m_data(product(m_dims))
            {
            }

            Tensor::Tensor(std::vector<std::size_t> dims) :
                Tensor(std::move(dims), UNINITIALIZED)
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
                if (x.m_dims != m_dims)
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
                return cc::dot(*this, x);
            }

            std::size_t ConstView::size() const
            {
                return product(m_dims);
            }

            namespace {
                std::size_t row_size(const Tensor& t)
                {
                    return product(t.dims()) /
                           std::max<std::size_t>(1, t.dim(0));
                }

                std::vector<std::size_t> dims_of_rows(const Tensor& t,
                                                      std::size_t begin,
                                                      std::size_t end)
                {
                    if (begin > end || end > t.dim(0))
                        fail("rows out of range");
                    std::vector<std::size_t> d = t.dims();
                    d[0] = end - begin;
                    return d;
                }
            }

            ConstView rows(const Tensor& t, std::size_t begin, std::size_t end)
            {
                return ConstView(dims_of_rows(t, begin, end),
                                 t.data() + begin * row_size(t));
            }

            View rows(Tensor& t, std::size_t begin, std::size_t end)
            {
                return View(dims_of_rows(t, begin, end),
                            t.data() + begin * row_size(t));
            }

            double dot(const ConstView& x, const ConstView& y)
            {
                if (x.dims() != y.dims())
                    fail("dot of tensors of different shapes");
                const std::size_t n = x.size();
                const double* px = x.data();
                const double* py = y.data();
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

            Tensor permute(const ConstView& in,
                           std::string_view from,
                           std::string_view to)
            {
                check_labels(from, in.rank());
                Tensor out(dims_of(in, from, to), UNINITIALIZED);
                permute_add(1, in, from, out, to, 0);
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

            void permute_add(double alpha,
                             const ConstView& in,
                             std::string_view from,
                             const View& out,
                             std::string_view to,
                             double beta,
                             bool parallel)
            {
                check_labels(from, in.rank());
                check_labels(to, out.rank());
                if (in.rank() > 4)
                    fail("permutations of rank > 4");

                // the output's dimensions, padded in front to rank 4, and
                // the strides of the input and of the output along them
                std::array<std::size_t, 4> d = {1, 1, 1, 1};
                std::array<std::size_t, 4> s = {0, 0, 0, 0};
                std::array<std::size_t, 4> o = {0, 0, 0, 0};
                std::vector<std::size_t> in_strides(in.rank(), 1);
                for (std::size_t k = in.rank(); k-- > 1;)
                    in_strides[k - 1] = in_strides[k] * in.dim(k);
                const std::size_t pad = 4 - to.size();
                for (std::size_t t = 0; t < to.size(); ++t) {
                    const std::size_t p = from.find(to[t]);
                    if (p == std::string_view::npos)
                        fail("label '" + std::string(1, to[t]) +
                             "' missing in '" + std::string(from) + "'");
                    if (in.dim(p) != out.dim(t))
                        fail("dimensions differ for label '" +
                             std::string(1, to[t]) + "'");
                    d[pad + t] = out.dim(t);
                    s[pad + t] = in_strides[p];
                }
                o[3] = 1;
                for (std::size_t k = 3; k-- > 0;)
                    o[k] = o[k + 1] * d[k + 1];
                if (out.size() == 0)
                    return;

                const double* src = in.data();
                double* dst = out.data();
                const auto run = [&](std::size_t n, auto body) {
                    if (!parallel || out.size() < PARALLEL_SIZE)
                        body(0, n);
                    else
                        parallel_for(n, body);
                };

                // the output's index that runs fastest in the input
                std::size_t f = 3;
                for (std::size_t k = 0; k < 4; ++k)
                    if (d[k] > 1 && s[k] == 1)
                        f = k;

                if (f == 3) {
                    // both run along the same index
                    run(d[0] * d[1] * d[2],
                        [=](std::size_t begin, std::size_t end) {
                            with_update(alpha, beta, [=](auto update) {
                                for (std::size_t x = begin; x < end; ++x) {
                                    const std::size_t x2 = x % d[2];
                                    const std::size_t x1 = x / d[2] % d[1];
                                    const std::size_t x0 = x / d[2] / d[1];
                                    const double* p =
                                        src + x0 * s[0] + x1 * s[1] + x2 * s[2];
                                    double* q = dst + x * d[3];
                                    const std::size_t stride = s[3];
                                    if (stride == 1)
                                        for (std::size_t i = 0; i < d[3]; ++i)
                                            update(q[i], p[i]);
                                    else
                                        for (std::size_t i = 0; i < d[3]; ++i)
                                            update(q[i], p[i * stride]);
                                }
                            });
                        });
                    return;
                }

                // transposition of the matrices with indices f and 3, in
                // blocks, for all values of the other two indices, g and h
                const std::size_t g = f == 0 ? 1 : 0;
                const std::size_t h = f == 2 ? 1 : 2;
                const std::size_t B = TRANSPOSE_BLOCK;
                const std::size_t no_blocks = (d[f] + B - 1) / B;
                run(d[g] * d[h] * no_blocks,
                    [=](std::size_t begin, std::size_t end) {
                        with_update(alpha, beta, [=](auto update) {
                            for (std::size_t x = begin; x < end; ++x) {
                                const std::size_t block = x % no_blocks;
                                const std::size_t xh = x / no_blocks % d[h];
                                const std::size_t xg = x / no_blocks / d[h];
                                const double* p = src + xg * s[g] + xh * s[h];
                                double* q = dst + xg * o[g] + xh * o[h];
                                const std::size_t f0 = block * B;
                                const std::size_t f1 = std::min(d[f], f0 + B);
                                for (std::size_t l0 = 0; l0 < d[3]; l0 += B) {
                                    const std::size_t l1 =
                                        std::min(d[3], l0 + B);
                                    for (std::size_t i = f0; i < f1; ++i)
                                        for (std::size_t l = l0; l < l1; ++l)
                                            update(q[i * o[f] + l],
                                                   p[i + l * s[3]]);
                                }
                            }
                        });
                    });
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
                if (m == 0 || n == 0)
                    return;
                const std::size_t no_threads = cc::no_threads();
                if (!parallel || no_threads < 2 ||
                    double(m) * double(n) * double(k) < PARALLEL_GEMM_WORK) {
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
                    return;
                }

                const auto [no_rows, no_cols] = gemm_tiles(m, n, no_threads);
                const std::size_t pm = no_rows, pn = no_cols;
                parallel_tasks(pm * pn, [=](std::size_t tile) {
                    const std::size_t i = tile / pn, j = tile % pn;
                    const std::size_t m0 = m * i / pm, m1 = m * (i + 1) / pm;
                    const std::size_t n0 = n * j / pn, n1 = n * (j + 1) / pn;
                    gemm_serial(trans_a,
                                trans_b,
                                m1 - m0,
                                n1 - n0,
                                k,
                                alpha,
                                trans_a ? a + m0 : a + m0 * lda,
                                lda,
                                trans_b ? b + n0 * ldb : b + n0,
                                ldb,
                                beta,
                                c + m0 * ldc + n0,
                                ldc);
                });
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
                        const ConstView& a,
                        const ConstView& b,
                        double beta,
                        const View& c)
            {
                const Spec s = parse(spec);
                check_labels(s.a, a.rank());
                check_labels(s.b, b.rank());
                check_labels(s.c, c.rank());
                if (s.c.empty())
                    fail("no result labels in '" + std::string(spec) + "'");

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
                    if (a.dim(s.a.find(l)) != b.dim(s.b.find(l)))
                        fail("dimensions differ for label '" +
                             std::string(1, l) + "' in '" + std::string(spec) +
                             "'");
                for (std::size_t t = 0; t < s.c.size(); ++t) {
                    const char l = s.c[t];
                    const std::size_t d = contains(s.a, l) ? a.dim(s.a.find(l))
                                                           : b.dim(s.b.find(l));
                    if (c.dim(t) != d)
                        fail("result dimension differs for label '" +
                             std::string(1, l) + "' in '" + std::string(spec) +
                             "'");
                }

                const std::size_t M = product(a.dims(), s.a, free_a);
                const std::size_t N = product(b.dims(), s.b, free_b);
                const std::size_t K = product(a.dims(), s.a, contr_a);

                // pick the order of the summed labels that leaves the larger
                // operand in place
                auto cost = [&](const std::string& contr) {
                    std::size_t w = 0;
                    if (s.a != free_a + contr && s.a != contr + free_a)
                        w += a.size();
                    if (s.b != contr + free_b && s.b != free_b + contr)
                        w += b.size();
                    return w;
                };
                const std::string contr =
                    cost(contr_b) < cost(contr_a) ? contr_b : contr_a;

                Tensor pa, pb;
                const double* da = a.data();
                const double* db = b.data();
                bool trans_a = false, trans_b = false;
                if (s.a == free_a + contr)
                    trans_a = false;
                else if (s.a == contr + free_a)
                    trans_a = true;
                else {
                    pa = permute(a, s.a, free_a + contr);
                    da = pa.data();
                }
                if (s.b == contr + free_b)
                    trans_b = false;
                else if (s.b == free_b + contr)
                    trans_b = true;
                else {
                    pb = permute(b, s.b, contr + free_b);
                    db = pb.data();
                }
                const std::size_t lda = trans_a ? M : K;
                const std::size_t ldb = trans_b ? K : N;

                if (s.c == free_a + free_b)
                    gemm(trans_a,
                         trans_b,
                         M,
                         N,
                         K,
                         alpha,
                         da,
                         lda,
                         db,
                         ldb,
                         beta,
                         c.data(),
                         N);
                else if (s.c == free_b + free_a)
                    // C^T = op(B)^T op(A)^T
                    gemm(!trans_b,
                         !trans_a,
                         N,
                         M,
                         K,
                         alpha,
                         db,
                         ldb,
                         da,
                         lda,
                         beta,
                         c.data(),
                         M);
                else {
                    std::vector<std::size_t> d = dims_of(a, s.a, free_a);
                    for (std::size_t x : dims_of(b, s.b, free_b))
                        d.push_back(x);
                    Tensor r(d, UNINITIALIZED);
                    gemm(trans_a,
                         trans_b,
                         M,
                         N,
                         K,
                         alpha,
                         da,
                         lda,
                         db,
                         ldb,
                         0,
                         r.data(),
                         N);
                    permute_add(1, r, free_a + free_b, c, s.c, beta);
                }
            }

            Tensor einsum(std::string_view spec,
                          const ConstView& a,
                          const ConstView& b,
                          double alpha)
            {
                const Spec s = parse(spec);
                check_labels(s.a, a.rank());
                check_labels(s.b, b.rank());
                std::vector<std::size_t> d;
                for (char l : s.c) {
                    if (contains(s.a, l))
                        d.push_back(a.dim(s.a.find(l)));
                    else if (contains(s.b, l))
                        d.push_back(b.dim(s.b.find(l)));
                    else
                        fail("result label '" + std::string(1, l) +
                             "' in neither operand in '" + std::string(spec) +
                             "'");
                }
                Tensor c(d, UNINITIALIZED);
                einsum(spec, alpha, a, b, 0, c);
                return c;
            }
        }
    }
}
