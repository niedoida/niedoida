/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_tensor.hpp"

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

                std::vector<std::size_t> dims_of(const Tensor& t,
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

            Tensor::Tensor(std::vector<std::size_t> dims) :
                m_dims(std::move(dims)),
                m_data(std::accumulate(m_dims.begin(),
                                       m_dims.end(),
                                       std::size_t(1),
                                       std::multiplies<std::size_t>()),
                       0.0)
            {
            }

            void Tensor::set_zero()
            {
                std::fill(m_data.begin(), m_data.end(), 0.0);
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
                for (double& x : m_data)
                    x *= alpha;
                return *this;
            }

            double Tensor::dot(const Tensor& x) const
            {
                if (x.m_dims != m_dims)
                    fail("dot of tensors of different shapes");
                double s = 0;
                for (std::size_t i = 0; i < m_data.size(); ++i)
                    s += m_data[i] * x.m_data[i];
                return s;
            }

            Tensor permute(const Tensor& in,
                           std::string_view from,
                           std::string_view to)
            {
                check_labels(from, in.rank());
                Tensor out(dims_of(in, from, to));
                permute_add(1, in, from, out, to, 0);
                return out;
            }

            void permute_add(double alpha,
                             const Tensor& in,
                             std::string_view from,
                             Tensor& out,
                             std::string_view to,
                             double beta)
            {
                check_labels(from, in.rank());
                check_labels(to, out.rank());
                if (in.rank() > 4)
                    fail("permutations of rank > 4");

                // the output's dimensions and the input's strides along
                // them, padded in front to rank 4
                std::array<std::size_t, 4> d = {1, 1, 1, 1};
                std::array<std::size_t, 4> s = {0, 0, 0, 0};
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

                const double* src = in.data();
                double* dst = out.data();
                auto body = [=](std::size_t begin, std::size_t end) {
                    for (std::size_t x01 = begin; x01 < end; ++x01) {
                        const std::size_t x0 = x01 / d[1];
                        const std::size_t x1 = x01 % d[1];
                        const double* p = src + x0 * s[0] + x1 * s[1];
                        double* q = dst + x01 * d[2] * d[3];
                        for (std::size_t x2 = 0; x2 < d[2]; ++x2)
                            for (std::size_t x3 = 0; x3 < d[3]; ++x3, ++q) {
                                const double v = p[x2 * s[2] + x3 * s[3]];
                                *q = beta == 0 ? alpha * v
                                               : beta * *q + alpha * v;
                            }
                    }
                };
                if (out.size() < PARALLEL_SIZE)
                    body(0, d[0] * d[1]);
                else
                    parallel_for(d[0] * d[1], body);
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
                const std::size_t no_threads =
                    misc::GlobalThreadPool::no_threads();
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

                if (m >= n || m >= 4 * no_threads) {
                    // split the rows of C (and of op(A))
                    parallel_for(m, [=](std::size_t begin, std::size_t end) {
                        gemm_serial(trans_a,
                                    trans_b,
                                    end - begin,
                                    n,
                                    k,
                                    alpha,
                                    trans_a ? a + begin : a + begin * lda,
                                    lda,
                                    b,
                                    ldb,
                                    beta,
                                    c + begin * ldc,
                                    ldc);
                    });
                } else {
                    // split the columns of C (and of op(B))
                    parallel_for(n, [=](std::size_t begin, std::size_t end) {
                        gemm_serial(trans_a,
                                    trans_b,
                                    m,
                                    end - begin,
                                    k,
                                    alpha,
                                    a,
                                    lda,
                                    trans_b ? b + begin * ldb : b + begin,
                                    ldb,
                                    beta,
                                    c + begin,
                                    ldc);
                    });
                }
            }

            namespace {
                struct Spec {
                    std::string_view a, b, c;
                };

                Spec parse(std::string_view spec, bool with_output)
                {
                    const std::size_t comma = spec.find(',');
                    const std::size_t arrow = spec.find("->");
                    if (comma == std::string_view::npos ||
                        (with_output && arrow == std::string_view::npos) ||
                        (!with_output && arrow != std::string_view::npos) ||
                        (with_output && arrow < comma))
                        fail("bad contraction '" + std::string(spec) + "'");
                    Spec s;
                    s.a = spec.substr(0, comma);
                    s.b = with_output
                              ? spec.substr(comma + 1, arrow - comma - 1)
                              : spec.substr(comma + 1);
                    s.c = with_output ? spec.substr(arrow + 2)
                                      : std::string_view();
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
                const Spec s = parse(spec, true);
                check_labels(s.a, a.rank());
                check_labels(s.b, b.rank());
                check_labels(s.c, c.rank());
                if (s.c.empty())
                    fail("use contract_all for '" + std::string(spec) + "'");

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
                    Tensor r(d);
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
                          const Tensor& a,
                          const Tensor& b,
                          double alpha)
            {
                const Spec s = parse(spec, true);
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
                Tensor c(d);
                einsum(spec, alpha, a, b, 0, c);
                return c;
            }

            double contract_all(std::string_view spec,
                                const Tensor& a,
                                const Tensor& b)
            {
                const Spec s = parse(spec, false);
                check_labels(s.a, a.rank());
                check_labels(s.b, b.rank());
                if (s.a == s.b)
                    return a.dot(b);
                return a.dot(permute(b, s.b, s.a));
            }
        }
    }
}
