/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CC_DISTRIBUTION_HPP
#define NIEDOIDA_POSTHF_KIT_CC_DISTRIBUTION_HPP

// How the coupled-cluster code shares its tensors out among the MPI
// processes, and the communication this takes.  The large tensors have a
// virtual orbital as their first index, and each process keeps and computes
// the rows of its share of the virtual orbitals.  All functions that take a
// communicator are collective: every process has to call them.

#include <cstddef>

#include <boost/mpi/communicator.hpp>

#include "cc_tensor.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            /// N items shared out among processes: contiguous shares, in the
            /// order of the processes, whose sizes differ by at most 1 (some
            /// are empty if there are more processes than items).
            class Shares {
            public:
                Shares() = default;
                Shares(std::size_t n, std::size_t no_shares) :
                    m_n(n), m_no_shares(no_shares)
                {
                }

                std::size_t no_items() const { return m_n; }
                std::size_t no_shares() const { return m_no_shares; }
                std::size_t begin(std::size_t share) const
                {
                    return m_n * share / m_no_shares;
                }
                std::size_t end(std::size_t share) const
                {
                    return begin(share + 1);
                }
                std::size_t size(std::size_t share) const
                {
                    return end(share) - begin(share);
                }

            private:
                std::size_t m_n = 0;
                std::size_t m_no_shares = 1;
            };

            /// The unordered pairs {a, b} of N orbitals, a = b included, as
            /// rows (a, b) of a matrix: each pair once, and for each a the
            /// same number of pairs (up to 1), b = a, a + 1, ... modulo N,
            /// so that equal shares of the a have equal numbers of rows.
            class PairRows {
            public:
                /// the rows of the pairs with BEGIN <= a < END
                PairRows(std::size_t n, std::size_t begin, std::size_t end) :
                    m_n(n), m_begin(begin), m_end(end)
                {
                }
                PairRows() : PairRows(0, 0, 0) {}

                /// number of pairs (a, .)
                std::size_t no_partners(std::size_t a) const
                {
                    return m_n / 2 + (m_n % 2 == 1 || a < m_n / 2 ? 1 : 0);
                }
                /// b of the pair number T of a
                std::size_t partner(std::size_t a, std::size_t t) const
                {
                    return a + t < m_n ? a + t : a + t - m_n;
                }
                /// the row of the pair number 0 of a, (a, a)
                std::size_t first_row(std::size_t a) const
                {
                    return offset(a) - offset(m_begin);
                }
                std::size_t no_rows() const
                {
                    return offset(m_end) - offset(m_begin);
                }

            private:
                std::size_t offset(std::size_t a) const
                {
                    return a * (m_n / 2) +
                           (m_n % 2 == 1 ? a : std::min(a, m_n / 2));
                }

                std::size_t m_n, m_begin, m_end;
            };

            /// Replaces X, of the same shape in all processes, by its sum
            /// over the processes.
            void sum_over_processes(const boost::mpi::communicator& comm,
                                    Tensor& x);
            double sum_over_processes(const boost::mpi::communicator& comm,
                                      double x);

            /// Completes X, of which each process has the rows of its share
            /// of the first index, with those of the other processes.
            void gather_rows(const boost::mpi::communicator& comm,
                             const Shares& shares,
                             const View& x);

            /// Y[a,i,b,j] += X[b,j,a,i], where each process has the rows of
            /// its share of the first index of X and Y.
            void add_transposed(const boost::mpi::communicator& comm,
                                const Shares& shares,
                                const ConstView& x,
                                const View& y);

            /// Throws std::runtime_error(MESSAGE) in all processes if OK is
            /// false in any, so that none waits for one that gave up.
            void require_in_all(const boost::mpi::communicator& comm,
                                bool ok,
                                const char* message);
        }
    }
}

#endif
