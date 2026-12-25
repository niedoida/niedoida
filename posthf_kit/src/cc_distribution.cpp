/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_distribution.hpp"

#include <algorithm>
#include <functional>
#include <stdexcept>
#include <string_view>

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/operations.hpp>

namespace niedoida {
    namespace posthf {
        namespace cc {

            namespace {
                // Messages are counted in blocks of this many doubles, the
                // last one filled up: MPI counts are ints
                constexpr std::size_t BLOCK_SIZE = 1024;

                class BlockType {
                public:
                    BlockType()
                    {
                        MPI_Type_contiguous(
                            int(BLOCK_SIZE), MPI_DOUBLE, &m_type);
                        MPI_Type_commit(&m_type);
                    }
                    ~BlockType() { MPI_Type_free(&m_type); }
                    BlockType(const BlockType&) = delete;
                    BlockType& operator=(const BlockType&) = delete;

                    operator MPI_Datatype() const { return m_type; }

                private:
                    MPI_Datatype m_type;
                };

                using Buffer =
                    std::vector<double, UninitializedAllocator<double>>;

                // One tensor for each process, in a buffer for messages
                class Messages {
                public:
                    void add(Layout layout)
                    {
                        const std::size_t no_blocks =
                            (layout.size() + BLOCK_SIZE - 1) / BLOCK_SIZE;
                        m_counts.push_back(int(no_blocks));
                        m_offsets.push_back(int(m_no_blocks));
                        m_no_blocks += no_blocks;
                        m_layouts.push_back(std::move(layout));
                    }
                    void allocate() { m_data.resize(m_no_blocks * BLOCK_SIZE); }

                    const Layout& layout(std::size_t r) const
                    {
                        return m_layouts[r];
                    }
                    double* data() { return m_data.data(); }
                    double* data(std::size_t r)
                    {
                        return data() + m_offsets[r] * BLOCK_SIZE;
                    }
                    const int* counts() const { return m_counts.data(); }
                    const int* offsets() const { return m_offsets.data(); }

                private:
                    std::vector<Layout> m_layouts;
                    std::vector<int> m_counts, m_offsets;
                    std::size_t m_no_blocks = 0;
                    Buffer m_data;
                };

                Layout with_range(const Layout& layout,
                                  std::size_t k,
                                  const Range& range)
                {
                    std::vector<Range> r = layout.ranges();
                    r[k] = range;
                    return Layout(std::move(r), layout.split());
                }

                std::string_view labels(std::size_t rank)
                {
                    return std::string_view("abcd").substr(0, rank);
                }
            }

            std::vector<Range> share_orbitals(const Range& all,
                                              std::size_t no_shares)
            {
                const std::size_t n = all.no_irreps();
                std::vector<std::vector<std::size_t>> sizes(
                    no_shares, std::vector<std::size_t>(n));
                // the orbitals, irrep by irrep, are dealt out in turn
                for (std::size_t g = 0; g < n; ++g)
                    for (std::size_t r = 0; r < no_shares; ++r) {
                        // the number of i < end with i % no_shares == r
                        const auto count = [&](std::size_t end) {
                            return (end + no_shares - 1 - r) / no_shares;
                        };
                        sizes[r][g] =
                            count(all.offset(g + 1)) - count(all.offset(g));
                    }

                std::vector<Range> shares;
                std::vector<std::size_t> first(n);
                for (std::size_t g = 0; g < n; ++g)
                    first[g] = all.first(g);
                for (std::size_t r = 0; r < no_shares; ++r) {
                    shares.emplace_back(sizes[r], first);
                    for (std::size_t g = 0; g < n; ++g)
                        first[g] += sizes[r][g];
                }
                return shares;
            }

            Pairs::Pairs(const Range& all, const Range& share) : m_first(1, 0)
            {
                // The pairs of orbital a of N are those with b = a, a + 1,
                // ..., a + N / 2 modulo N; for even N, the last b is that of
                // the lower half of the a only.
                const std::size_t N = all.total();
                const std::size_t no_irreps = all.no_irreps();
                std::vector<std::size_t> irrep(N);
                for (std::size_t g = 0; g < no_irreps; ++g)
                    std::fill(irrep.begin() + all.offset(g),
                              irrep.begin() + all.offset(g + 1),
                              g);

                std::vector<std::size_t> no_pairs(no_irreps, 0);
                for (std::size_t g = 0; g < no_irreps; ++g)
                    for (std::size_t i = share.first(g); i < share.end(g);
                         ++i) {
                        const std::size_t a = all.offset(g) + i;
                        const std::size_t no_partners =
                            N / 2 + (N % 2 == 1 || a < N / 2 ? 1 : 0);
                        for (std::size_t t = 0; t < no_partners; ++t) {
                            const std::size_t b = a + t < N ? a + t : a + t - N;
                            const std::size_t h = irrep[b];
                            m_pairs.push_back({g,
                                               i,
                                               h,
                                               b - all.offset(h),
                                               no_pairs[g ^ h]++});
                        }
                        m_first.push_back(m_pairs.size());
                    }
                m_range = Range(std::move(no_pairs));
            }

            void sum_over_processes(const boost::mpi::communicator& comm,
                                    Tensor& x)
            {
                if (comm.size() == 1)
                    return;
                const std::size_t max_count = std::size_t(1) << 27;
                for (std::size_t i = 0; i < x.size(); i += max_count)
                    boost::mpi::all_reduce(
                        comm,
                        boost::mpi::inplace(x.data() + i),
                        int(std::min(max_count, x.size() - i)),
                        std::plus<double>());
            }

            double sum_over_processes(const boost::mpi::communicator& comm,
                                      double x)
            {
                return boost::mpi::all_reduce(comm, x, std::plus<double>());
            }

            void gather_rows(const boost::mpi::communicator& comm,
                             const std::vector<Range>& shares,
                             const Tensor& x,
                             Tensor& all)
            {
                gather_rows(comm, shares, all.layout(), x.data(), all.data());
            }

            void gather_rows(const boost::mpi::communicator& comm,
                             const std::vector<Range>& shares,
                             const Layout& layout,
                             const double* x,
                             double* all)
            {
                const std::string_view l = labels(layout.rank());
                if (comm.size() == 1) {
                    permute_add(1, layout, x, l, layout, all, l, 0);
                    return;
                }

                Messages messages;
                for (const Range& share : shares)
                    messages.add(with_range(layout, 0, share));
                messages.allocate();
                std::copy(x,
                          x + messages.layout(comm.rank()).size(),
                          messages.data(comm.rank()));
                MPI_Allgatherv(MPI_IN_PLACE,
                               0,
                               MPI_DATATYPE_NULL,
                               messages.data(),
                               messages.counts(),
                               messages.offsets(),
                               BlockType(),
                               comm);
                for (int r = 0; r < comm.size(); ++r)
                    permute_add(1,
                                messages.layout(r),
                                messages.data(r),
                                l,
                                layout,
                                all,
                                l,
                                0);
            }

            void add_transposed(const boost::mpi::communicator& comm,
                                const std::vector<Range>& shares,
                                const Tensor& x,
                                Tensor& y)
            {
                if (comm.size() == 1) {
                    permute_add(1, x, "bjai", y, "aibj");
                    return;
                }

                // to process r go the x[a,i,b,j] with b of its share, as
                // [b,j,a,i]: elements of its y
                const Layout transposed(
                    {x.range(2), x.range(3), x.range(0), x.range(1)}, 2);
                Messages send, recv;
                for (const Range& share : shares) {
                    send.add(with_range(transposed, 0, share));
                    recv.add(with_range(y.layout(), 2, share));
                }
                send.allocate();
                recv.allocate();
                for (int r = 0; r < comm.size(); ++r)
                    permute_add(1,
                                x.layout(),
                                x.data(),
                                "aibj",
                                send.layout(r),
                                send.data(r),
                                "bjai",
                                0);

                const BlockType block;
                MPI_Alltoallv(send.data(),
                              send.counts(),
                              send.offsets(),
                              block,
                              recv.data(),
                              recv.counts(),
                              recv.offsets(),
                              block,
                              comm);

                for (int r = 0; r < comm.size(); ++r)
                    permute_add(1,
                                recv.layout(r),
                                recv.data(r),
                                "aibj",
                                y.layout(),
                                y.data(),
                                "aibj");
            }

            void require_in_all(const boost::mpi::communicator& comm,
                                bool ok,
                                const char* message)
            {
                if (!boost::mpi::all_reduce(comm, ok, std::logical_and<bool>()))
                    throw std::runtime_error(message);
            }
        }
    }
}
