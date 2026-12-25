/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CC_TENSOR_HPP
#define NIEDOIDA_POSTHF_KIT_CC_TENSOR_HPP

// Tensors of rank 1-4 over molecular orbitals and the operations the
// coupled-cluster code is written in: index permutations and pairwise
// contractions in einsum notation.
//
// The orbitals belong to the irreps of an abelian group, whose elements are
// their own inverses, and an element of a tensor is zero unless the product
// of the irreps of its indices is totally symmetric. Only the other elements
// are stored. An irrep is a number below |H| = 1, 2, 4 or 8, 0 the totally
// symmetric one, and the product of the irreps g and h is g ^ h. Without
// symmetry there is one irrep, and the tensors are dense.
//
// Contractions are reshaped into matrix products, one for each irrep of the
// summed indices (BLAS dgemm through Eigen), split over niedoida's global
// thread pool; BLAS itself is single-threaded in niedoida builds.

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <exception>
#include <initializer_list>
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

            /// The orbitals an index of a tensor runs over, by irrep: all
            /// orbitals of a kind, or for each irrep some consecutive ones
            /// of them.  (Or pairs of orbitals, by the product of their
            /// irreps.)
            class Range {
            public:
                /// N orbitals without symmetry
                Range(std::size_t n = 0) : Range(std::vector<std::size_t>(1, n))
                {
                }
                /// SIZES[g] orbitals of irrep g, from number FIRST[g] on
                /// (from 0 if FIRST is empty) of all those of the irrep
                explicit Range(std::vector<std::size_t> sizes,
                               std::vector<std::size_t> first = {});

                std::size_t no_irreps() const { return m_sizes.size(); }
                std::size_t size(std::size_t g) const { return m_sizes[g]; }
                std::size_t first(std::size_t g) const { return m_first[g]; }
                std::size_t end(std::size_t g) const
                {
                    return m_first[g] + m_sizes[g];
                }
                /// the number of orbitals of the irreps before g
                std::size_t offset(std::size_t g) const { return m_offsets[g]; }
                /// the number of orbitals
                std::size_t total() const { return m_offsets.back(); }

                bool operator==(const Range& r) const
                {
                    return m_sizes == r.m_sizes && m_first == r.m_first;
                }
                bool operator!=(const Range& r) const { return !(*this == r); }

            private:
                std::vector<std::size_t> m_sizes, m_first, m_offsets;
            };

            /// How a tensor is stored: as a matrix for each irrep h.  Its
            /// rows are the values of the first SPLIT indices whose irreps
            /// have the product h, its columns those of the other indices,
            /// whose irreps have the same product.  Rows and columns are in
            /// lexicographic order of the irreps first and then of the
            /// orbitals; the matrices are row-major, one after another.
            /// Without symmetry this is a dense tensor in row-major order,
            /// whatever SPLIT.
            class Layout {
            public:
                static constexpr std::size_t MAX_RANK = 4;

                /// the elements with given irreps of the indices: element
                /// (i, j, ...), numbered from 0 in the ranges, is at
                /// offset + i * strides[0] + j * strides[1] + ... of matrix
                struct Block {
                    std::size_t matrix = 0;
                    std::size_t offset = 0;
                    std::array<std::size_t, MAX_RANK> dims = {1, 1, 1, 1};
                    std::array<std::size_t, MAX_RANK> strides = {0, 0, 0, 0};
                    std::size_t size() const
                    {
                        return dims[0] * dims[1] * dims[2] * dims[3];
                    }
                };

                Layout() : Layout({}, 0) {}
                Layout(std::vector<Range> ranges, std::size_t split);

                /// half of the indices, at least one
                static std::size_t default_split(std::size_t rank)
                {
                    return std::max<std::size_t>(1, rank / 2);
                }

                std::size_t rank() const { return m_ranges.size(); }
                const std::vector<Range>& ranges() const { return m_ranges; }
                const Range& range(std::size_t k) const { return m_ranges[k]; }
                std::size_t split() const { return m_split; }
                std::size_t no_irreps() const { return m_offsets.size() - 1; }
                /// the number of stored elements
                std::size_t size() const { return m_offsets.back(); }

                std::size_t rows(std::size_t h) const { return m_rows[h]; }
                std::size_t cols(std::size_t h) const { return m_cols[h]; }
                /// where matrix h begins
                std::size_t offset(std::size_t h) const { return m_offsets[h]; }

                /// The block with these irreps of the rank() indices, whose
                /// product has to be 0
                Block block(const std::size_t* irreps) const;
                template <std::convertible_to<std::size_t>... G>
                Block block(G... g) const
                {
                    const std::size_t irreps[] = {std::size_t(g)...};
                    return block(irreps);
                }

                /// Where the rows whose SPLIT = 2 indices have the irreps g
                /// and f begin in matrix g ^ f, and the same for the columns
                /// of the last two indices
                std::size_t first_row(std::size_t g, std::size_t f) const
                {
                    return m_first_row[g * no_irreps() + f];
                }
                std::size_t first_col(std::size_t g, std::size_t f) const
                {
                    return m_first_col[g * no_irreps() + f];
                }

                bool operator==(const Layout& l) const
                {
                    return m_ranges == l.m_ranges &&
                           (m_split == l.m_split || no_irreps() == 1);
                }
                bool operator!=(const Layout& l) const { return !(*this == l); }

            private:
                std::vector<Range> m_ranges;
                std::size_t m_split;
                std::vector<std::size_t> m_rows, m_cols, m_offsets;
                // the first row and column of a block, by the irreps of the
                // indices as the digits of a number
                std::vector<std::size_t> m_first_row, m_first_col;
            };

            class Tensor {
            public:
                Tensor() = default;
                /// zero-filled
                explicit Tensor(std::vector<Range> ranges);
                Tensor(std::vector<Range> ranges, std::size_t split);
                Tensor(std::vector<Range> ranges, Uninitialized);
                Tensor(Layout layout, Uninitialized);

                const Layout& layout() const { return m_layout; }
                std::size_t rank() const { return m_layout.rank(); }
                const Range& range(std::size_t k) const
                {
                    return m_layout.range(k);
                }
                /// the number of orbitals of index k
                std::size_t dim(std::size_t k) const
                {
                    return range(k).total();
                }
                std::size_t no_irreps() const { return m_layout.no_irreps(); }
                /// the number of stored elements
                std::size_t size() const { return m_data.size(); }

                double* data() { return m_data.data(); }
                const double* data() const { return m_data.data(); }
                double* matrix(std::size_t h)
                {
                    return data() + m_layout.offset(h);
                }
                const double* matrix(std::size_t h) const
                {
                    return data() + m_layout.offset(h);
                }

                /// an element of a tensor without symmetry
                template <typename... I> double& operator()(I... i)
                {
                    return m_data[dense_offset({std::size_t(i)...})];
                }
                template <typename... I> double operator()(I... i) const
                {
                    return m_data[dense_offset({std::size_t(i)...})];
                }

                void set_zero();

                /// this += alpha * x (same layout)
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

                /// the largest absolute value
                double max_abs() const;

            private:
                std::size_t
                dense_offset(std::initializer_list<std::size_t> i) const
                {
                    std::size_t o = 0, k = 0;
                    for (const std::size_t x : i)
                        o = o * m_layout.range(k++).size(0) + x;
                    return o;
                }

                Layout m_layout;
                std::vector<double, UninitializedAllocator<double>> m_data;
            };

            /// The elements that a tensor OUT, over other parts of the same
            /// orbitals, has in common with IN:
            /// OUT[to labels] = BETA * OUT + ALPHA * IN[from labels],
            /// e.g. from = "iajb", to = "ijab".  Elements of OUT whose
            /// orbitals IN does not have stay as they are.
            void permute_add(double alpha,
                             const Tensor& in,
                             std::string_view from,
                             Tensor& out,
                             std::string_view to,
                             double beta = 1);
            /// The same with the elements of the tensors at IN_DATA and
            /// OUT_DATA
            void permute_add(double alpha,
                             const Layout& in,
                             const double* in_data,
                             std::string_view from,
                             const Layout& out,
                             double* out_data,
                             std::string_view to,
                             double beta = 1);

            /// IN with its indices in another order.
            Tensor permute(const Tensor& in,
                           std::string_view from,
                           std::string_view to);

            /// The elements of IN whose first index is in RANGE
            Tensor part(const Tensor& in, const Range& range);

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
