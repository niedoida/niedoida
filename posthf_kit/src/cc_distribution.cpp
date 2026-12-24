/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "cc_distribution.hpp"

#include <functional>
#include <stdexcept>

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/operations.hpp>

namespace niedoida {
    namespace posthf {
        namespace cc {

            namespace {
                // MPI counts are ints: large messages are counted in blocks
                // of N doubles
                class BlockType {
                public:
                    explicit BlockType(std::size_t n)
                    {
                        MPI_Type_contiguous(int(n), MPI_DOUBLE, &m_type);
                        MPI_Type_commit(&m_type);
                    }
                    ~BlockType() { MPI_Type_free(&m_type); }
                    BlockType(const BlockType&) = delete;
                    BlockType& operator=(const BlockType&) = delete;

                    operator MPI_Datatype() const { return m_type; }

                private:
                    MPI_Datatype m_type;
                };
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
                             const Shares& shares,
                             const View& x)
            {
                if (comm.size() == 1 || x.size() == 0)
                    return;
                std::vector<int> counts, offsets;
                for (int r = 0; r < comm.size(); ++r) {
                    counts.push_back(int(shares.size(r)));
                    offsets.push_back(int(shares.begin(r)));
                }
                const BlockType row(x.size() / x.dim(0));
                MPI_Allgatherv(MPI_IN_PLACE,
                               0,
                               MPI_DATATYPE_NULL,
                               x.data(),
                               counts.data(),
                               offsets.data(),
                               row,
                               comm);
            }

            void add_transposed(const boost::mpi::communicator& comm,
                                const Shares& shares,
                                const ConstView& x,
                                const View& y)
            {
                if (comm.size() == 1) {
                    permute_add(1, x, "bjai", y, "aibj");
                    return;
                }

                const std::size_t nv = shares.no_items();
                const std::size_t no = x.dim(1);
                const std::size_t nl = x.dim(0); // rows of this process
                // what goes to process r, x[a,i,b,j] with b of its share, is
                // sent as [b,j,a,i]: the rows of r's result, in part
                Tensor send({nl, no, nv, no}, UNINITIALIZED);
                Tensor recv({nl, no, nv, no}, UNINITIALIZED);
                std::vector<int> counts, offsets;
                for (int r = 0; r < comm.size(); ++r) {
                    counts.push_back(int(shares.size(r) * nl));
                    offsets.push_back(int(shares.begin(r) * nl));
                }
                permute_add(1,
                            x,
                            "aibj",
                            View({nv, no, nl, no}, send.data()),
                            "bjai",
                            0);

                const BlockType block(no * no);
                MPI_Alltoallv(send.data(),
                              counts.data(),
                              offsets.data(),
                              block,
                              recv.data(),
                              counts.data(),
                              offsets.data(),
                              block,
                              comm);

                for (int r = 0; r < comm.size(); ++r) {
                    // [a,i,b,j] with b of the share of r
                    const std::size_t begin = shares.begin(r);
                    const std::size_t width = shares.size(r) * no;
                    const double* from = recv.data() + begin * nl * no * no;
                    double* to = y.data() + begin * no;
                    const std::size_t stride = nv * no;
                    parallel_for(nl * no, [=](std::size_t b, std::size_t e) {
                        for (std::size_t ai = b; ai < e; ++ai)
                            for (std::size_t bj = 0; bj < width; ++bj)
                                to[ai * stride + bj] += from[ai * width + bj];
                    });
                }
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
