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
#include <atomic>
#include <cmath>
#include <cstddef>
#include <exception>
#include <memory>
#include <mutex>
#include <string_view>
#include <utility>
#include <vector>

#include "misc_kit/threadpool.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            // std::allocator, except that a vector's elements without an
            // initial value are left uninitialized: the memory of a large
            // tensor is touched first by the threads that fill it
            template <typename T>
            struct UninitializedAllocator : std::allocator<T> {
                template <typename U> struct rebind {
                    using other = UninitializedAllocator<U>;
                };
                template <typename U> void construct(U* p) noexcept
                {
                    ::new (static_cast<void*>(p)) U;
                }
                template <typename U, typename... Args>
                void construct(U* p, Args&&... args)
                {
                    ::new (static_cast<void*>(p))
                        U(std::forward<Args>(args)...);
                }
            };

            /// Tag: leave the elements of a new tensor uninitialized.
            struct Uninitialized {};
            inline constexpr Uninitialized UNINITIALIZED;

            /// Dense tensor in row-major order (the last index runs fastest).
            class Tensor {
            public:
                Tensor() = default;
                /// zero-filled
                explicit Tensor(std::vector<std::size_t> dims);
                Tensor(std::vector<std::size_t> dims, Uninitialized);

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
                std::vector<double, UninitializedAllocator<double>> m_data;
            };

            /// Read access to a tensor, or to contiguous elements of one,
            /// e.g. to some of its rows.  Does not own them.
            class ConstView {
            public:
                ConstView(const Tensor& t) : m_dims(t.dims()), m_data(t.data())
                {
                }
                ConstView(std::vector<std::size_t> dims, const double* data) :
                    m_dims(std::move(dims)), m_data(data)
                {
                }

                std::size_t rank() const { return m_dims.size(); }
                const std::vector<std::size_t>& dims() const { return m_dims; }
                std::size_t dim(std::size_t k) const { return m_dims[k]; }
                std::size_t size() const;
                const double* data() const { return m_data; }

            private:
                std::vector<std::size_t> m_dims;
                const double* m_data;
            };

            /// The same with write access.
            class View {
            public:
                View(Tensor& t) : m_dims(t.dims()), m_data(t.data()) {}
                View(std::vector<std::size_t> dims, double* data) :
                    m_dims(std::move(dims)), m_data(data)
                {
                }

                operator ConstView() const { return {m_dims, m_data}; }

                std::size_t rank() const { return m_dims.size(); }
                const std::vector<std::size_t>& dims() const { return m_dims; }
                std::size_t dim(std::size_t k) const { return m_dims[k]; }
                std::size_t size() const { return ConstView(*this).size(); }
                double* data() const { return m_data; }

            private:
                std::vector<std::size_t> m_dims;
                double* m_data;
            };

            /// The elements of T with BEGIN <= first index < END.
            ConstView rows(const Tensor& t, std::size_t begin, std::size_t end);
            View rows(Tensor& t, std::size_t begin, std::size_t end);

            /// sum of the elementwise products of tensors of the same shape
            double dot(const ConstView& x, const ConstView& y);

            /// The tensor IN with indices labelled FROM, its indices
            /// reordered to TO, e.g. permute(t, "ijab", "jiba").
            Tensor permute(const ConstView& in,
                           std::string_view from,
                           std::string_view to);

            /// OUT(TO) = BETA * OUT(TO) + ALPHA * IN(FROM): indices with
            /// the same label are identified, e.g.
            /// permute_add(1, x, "jiba", y, "ijab") adds x[j,i,b,a] to
            /// y[i,j,a,b].  Call it with PARALLEL false from inside a
            /// pool task.
            void permute_add(double alpha,
                             const ConstView& in,
                             std::string_view from,
                             const View& out,
                             std::string_view to,
                             double beta = 1,
                             bool parallel = true);

            /// C = ALPHA * contraction + BETA * C for a pairwise
            /// contraction in einsum notation, e.g. "klij,klab->ijab".
            /// Every label of the output occurs in exactly one operand;
            /// every other label occurs in both and is summed over.
            void einsum(std::string_view spec,
                        double alpha,
                        const ConstView& a,
                        const ConstView& b,
                        double beta,
                        const View& c);

            /// The contraction of A and B as a new tensor.
            Tensor einsum(std::string_view spec,
                          const ConstView& a,
                          const ConstView& b,
                          double alpha = 1);

            /// C = ALPHA * op(A) op(B) + BETA * C for row-major matrices:
            /// op(A) is M x K (stored K x M if TRANS_A), op(B) is K x N
            /// (stored N x K if TRANS_B).  If PARALLEL, C is cut into
            /// tiles, which the threads of the global pool compute;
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

            /// How gemm() cuts an M x N result for NO_THREADS threads:
            /// the numbers of parts of the rows and of the columns.
            std::pair<std::size_t, std::size_t>
            gemm_tiles(std::size_t m, std::size_t n, std::size_t no_threads);

            /// The number of threads of the global thread pool, at least 1.
            inline std::size_t no_threads()
            {
                return std::max<std::size_t>(
                    1, misc::GlobalThreadPool::no_threads());
            }

            /// Runs F(0), ..., F(NO_WORKERS - 1) at the same time on the
            /// global thread pool and waits for all of them.  Rethrows the
            /// first exception.
            template <typename F>
            void parallel_workers(std::size_t no_workers, F f)
            {
                if (no_workers == 1) {
                    f(std::size_t(0));
                    return;
                }
                std::mutex mutex;
                std::exception_ptr error;
                misc::ThreadPool& pool = misc::GlobalThreadPool::instance();
                for (std::size_t t = 0; t < no_workers; ++t)
                    pool.schedule([&f, &mutex, &error, t]() {
                        try {
                            f(t);
                        } catch (...) {
                            std::lock_guard<std::mutex> lock(mutex);
                            if (!error)
                                error = std::current_exception();
                        }
                    });
                pool.wait();
                if (error)
                    std::rethrow_exception(error);
            }

            /// Runs F(begin, end) on equal chunks of [0, N), one for each
            /// thread of the global pool, and waits for all of them.
            template <typename F> void parallel_for(std::size_t n, F f)
            {
                const std::size_t no_chunks = std::min(n, no_threads());
                if (no_chunks == 0)
                    return;
                parallel_workers(no_chunks, [&](std::size_t t) {
                    f(n * t / no_chunks, n * (t + 1) / no_chunks);
                });
            }

            /// Deals the numbers 0, ..., N - 1 out to threads, one by one.
            class TaskCounter {
            public:
                explicit TaskCounter(std::size_t n) : m_next(0), m_end(n) {}

                /// the next number in I, or false if there are no more
                bool take(std::size_t& i)
                {
                    i = m_next.fetch_add(1, std::memory_order_relaxed);
                    return i < m_end;
                }

            private:
                std::atomic<std::size_t> m_next;
                const std::size_t m_end;
            };

            /// Runs F(i) for every i < N on the global thread pool, each
            /// thread taking the next i when it is done with its last.
            template <typename F> void parallel_tasks(std::size_t n, F f)
            {
                if (n == 0)
                    return;
                TaskCounter tasks(n);
                parallel_workers(std::min(n, no_threads()), [&](std::size_t) {
                    for (std::size_t i; tasks.take(i);)
                        f(i);
                });
            }
        }
    }
}

#endif
