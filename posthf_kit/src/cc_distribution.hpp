/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CC_DISTRIBUTION_HPP
#define NIEDOIDA_POSTHF_KIT_CC_DISTRIBUTION_HPP

// How the coupled-cluster code shares its tensors out among the MPI
// processes, and the communication this takes.  The large tensors have a
// virtual orbital as their first index, and each process keeps and computes
// the rows of its share of the virtual orbitals, which has equally many
// orbitals of each irrep, up to 1.  All functions that take a
// communicator are collective: every process has to call them.

#include <cstddef>
#include <vector>

#include <boost/mpi/communicator.hpp>

#include "cc_tensor.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            /// Shares the orbitals of ALL out among processes: consecutive
            /// ones of each irrep, in the order of the processes.  The
            /// sizes of the shares differ by at most 1, both those of one
            /// irrep and the total ones (some are empty if there are more
            /// processes than orbitals).
            std::vector<Range> share_orbitals(const Range& all,
                                              std::size_t no_shares);

            /// The unordered pairs {a, b} of the orbitals of a Range, a = b
            /// included, by the product of their irreps: each pair once, and
            /// for each a the same number of pairs (up to 1), so that equal
            /// shares of the a have equal numbers of pairs.  These are the
            /// pairs of the a in a share.
            class Pairs {
            public:
                struct Pair {
                    // the irreps, and the numbers in ALL of the orbitals
                    // among those of their irrep
                    std::size_t irrep_a, a, irrep_b, b;
                    // the number of the pair among those with the same
                    // product of the irreps
                    std::size_t row;

                    std::size_t irrep() const { return irrep_a ^ irrep_b; }
                    bool same() const { return irrep_a == irrep_b && a == b; }
                };

                Pairs(const Range& all, const Range& share);
                Pairs() : Pairs(0, 0) {}

                /// the numbers of pairs by the product of the irreps
                const Range& range() const { return m_range; }
                /// the pairs of orbital N of the share
                const Pair* begin(std::size_t n) const
                {
                    return m_pairs.data() + m_first[n];
                }
                const Pair* end(std::size_t n) const { return begin(n + 1); }

            private:
                std::vector<Pair> m_pairs;
                std::vector<std::size_t> m_first; // pair of each orbital
                Range m_range;
            };

            /// Replaces X, of the same shape in all processes, by its sum
            /// over the processes.
            void sum_over_processes(const boost::mpi::communicator& comm,
                                    Tensor& x);
            double sum_over_processes(const boost::mpi::communicator& comm,
                                      double x);

            /// Puts the parts X of the processes, the rows of their SHARES
            /// of the first index, together to ALL, the same in all
            /// processes.
            void gather_rows(const boost::mpi::communicator& comm,
                             const std::vector<Range>& shares,
                             const Tensor& x,
                             Tensor& all);
            /// The same with the elements of the tensors at X and ALL, whose
            /// layout is LAYOUT, that of X but for the first index.
            void gather_rows(const boost::mpi::communicator& comm,
                             const std::vector<Range>& shares,
                             const Layout& layout,
                             const double* x,
                             double* all);

            /// Y[a,i,b,j] += X[b,j,a,i], where each process has the rows of
            /// its share of the first index of X and Y.
            void add_transposed(const boost::mpi::communicator& comm,
                                const std::vector<Range>& shares,
                                const Tensor& x,
                                Tensor& y);

            /// Throws std::runtime_error(MESSAGE) in all processes if OK is
            /// false in any, so that none waits for one that gave up.
            void require_in_all(const boost::mpi::communicator& comm,
                                bool ok,
                                const char* message);
        }
    }
}

#endif
