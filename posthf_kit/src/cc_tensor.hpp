/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CC_TENSOR_HPP
#define NIEDOIDA_POSTHF_KIT_CC_TENSOR_HPP

// Dense tensors of rank 1-4 and the operations the coupled-cluster code
// is written in: index permutations and pairwise contractions in einsum
// notation.  Contractions are reshaped into matrix products (BLAS dgemm
// through Eigen), split over niedoida's global thread pool; BLAS itself is
// single-threaded in niedoida builds.

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <string_view>
#include <vector>

#include "misc_kit/threadpool.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            /// Dense tensor in row-major order (the last index runs fastest).
            class Tensor {
            public:
                Tensor() = default;
                explicit Tensor(std::vector<std::size_t> dims);

                std::size_t rank() const { return m_dims.size(); }
                const std::vector<std::size_t>& dims() const { return m_dims; }
                std::size_t dim(std::size_t k) const { return m_dims[k]; }
                std::size_t size() const { return m_data.size(); }

                double* data() { return m_data.data(); }
                const double* data() const { return m_data.data(); }

                double& operator()(std::size_t i, std::size_t j)
                {
                    return m_data[i * m_dims[1] + j];
                }
                double operator()(std::size_t i, std::size_t j) const
                {
                    return m_data[i * m_dims[1] + j];
                }
                double& operator()(std::size_t i, std::size_t j, std::size_t k)
                {
                    return m_data[(i * m_dims[1] + j) * m_dims[2] + k];
                }
                double
                operator()(std::size_t i, std::size_t j, std::size_t k) const
                {
                    return m_data[(i * m_dims[1] + j) * m_dims[2] + k];
                }
                double& operator()(std::size_t i,
                                   std::size_t j,
                                   std::size_t k,
                                   std::size_t l)
                {
                    return m_data[((i * m_dims[1] + j) * m_dims[2] + k) *
                                      m_dims[3] +
                                  l];
                }
                double operator()(std::size_t i,
                                  std::size_t j,
                                  std::size_t k,
                                  std::size_t l) const
                {
                    return m_data[((i * m_dims[1] + j) * m_dims[2] + k) *
                                      m_dims[3] +
                                  l];
                }

                void set_zero();

                /// this += alpha * x (same dimensions)
                void axpy(double alpha, const Tensor& x);
                Tensor& operator+=(const Tensor& x)
                {
                    axpy(1, x);
                    return *this;
                }
                Tensor& operator-=(const Tensor& x)
                {
                    axpy(-1, x);
                    return *this;
                }
                Tensor& operator*=(double alpha);

                /// sum of the elementwise products
                double dot(const Tensor& x) const;

                /// Frobenius norm
                double norm() const { return std::sqrt(dot(*this)); }

            private:
                std::vector<std::size_t> m_dims;
                std::vector<double> m_data;
            };

            /// The tensor IN with indices labelled FROM, its indices
            /// reordered to TO, e.g. permute(t, "ijab", "jiba").
            Tensor permute(const Tensor& in,
                           std::string_view from,
                           std::string_view to);

            /// OUT(TO) = BETA * OUT(TO) + ALPHA * IN(FROM): indices with
            /// the same label are identified, e.g.
            /// permute_add(1, x, "jiba", y, "ijab") adds x[j,i,b,a] to
            /// y[i,j,a,b].
            void permute_add(double alpha,
                             const Tensor& in,
                             std::string_view from,
                             Tensor& out,
                             std::string_view to,
                             double beta = 1);

            /// C = ALPHA * contraction + BETA * C for a pairwise
            /// contraction in einsum notation, e.g. "klij,klab->ijab".
            /// Every label of the output occurs in exactly one operand;
            /// every other label occurs in both and is summed over.
            void einsum(std::string_view spec,
                        double alpha,
                        const Tensor& a,
                        const Tensor& b,
                        double beta,
                        Tensor& c);

            /// The contraction of A and B as a new tensor.
            Tensor einsum(std::string_view spec,
                          const Tensor& a,
                          const Tensor& b,
                          double alpha = 1);

            /// Full contraction to a number, e.g. "iajb,ijab".
            double contract_all(std::string_view spec,
                                const Tensor& a,
                                const Tensor& b);

            /// C = ALPHA * op(A) op(B) + BETA * C for row-major matrices:
            /// op(A) is M x K (stored K x M if TRANS_A), op(B) is K x N
            /// (stored N x K if TRANS_B).  If PARALLEL, the rows (or the
            /// columns) of C are split over the global thread pool;
            /// call it with PARALLEL false from inside a pool task.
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
                      bool parallel = true);

            /// Runs F(begin, end) on chunks of [0, N) on the global
            /// thread pool and waits for all of them.
            template <typename F> void parallel_for(std::size_t n, F f);

        }
    }
}

namespace niedoida {
    namespace posthf {
        namespace cc {

            template <typename F> void parallel_for(std::size_t n, F f)
            {
                const std::size_t no_threads = std::max<std::size_t>(
                    1, misc::GlobalThreadPool::no_threads());
                if (no_threads == 1 || n < 2) {
                    if (n > 0)
                        f(std::size_t(0), n);
                    return;
                }
                const std::size_t no_chunks = std::min(n, no_threads);
                misc::ThreadPool& pool = misc::GlobalThreadPool::instance();
                for (std::size_t t = 0; t < no_chunks; ++t) {
                    const std::size_t begin = n * t / no_chunks;
                    const std::size_t end = n * (t + 1) / no_chunks;
                    pool.schedule([=, &f]() { f(begin, end); });
                }
                pool.wait();
            }

        }
    }
}

#endif
