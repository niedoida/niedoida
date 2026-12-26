/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_LEVELS_HPP
#define NIEDOIDA_POSTHF_KIT_LEVELS_HPP

// The degenerate levels of the occupied orbitals, and the pairs and triples
// of occupied orbitals that are enough for a correlation energy.
//
// Let F(i,j) be the energy of a pair, summed over all virtual orbitals.  If
// all orbitals have the symmetry of the point group G, F(i,j) is a diagonal
// element of a matrix that G leaves invariant.  Summed over the orbitals j of
// a whole level J, it becomes a diagonal element of an invariant matrix of
// the level I of i, which is a multiple of the identity if I is irreducible:
// the sum is the same for every i of I, and one i, times their number, is
// enough.  The same holds for triples.  It does not matter which orthonormal
// orbitals of a level the SCF has found.

#include <cstddef>
#include <optional>
#include <vector>

#include <boost/mpi/communicator.hpp>

#include "core_kit/system.hpp"
#include "orbitals.hpp"

namespace niedoida {
    namespace posthf {

        /// Occupied orbitals that the point group turns into combinations of
        /// each other only.
        struct Level {
            /// their numbers, counted irrep by irrep
            std::vector<std::size_t> orbitals;
            /// whether one of them can stand for all, as they belong to one
            /// irrep of the point group
            bool irreducible;

            /// how many orbitals one of them can stand for
            std::size_t multiplicity() const
            {
                return irreducible ? orbitals.size() : 1;
            }
        };

        /// The levels of N orbitals without the point group: each orbital by
        /// itself.
        std::vector<Level> single_orbitals(std::size_t n);

        /// The levels of the occupied ones of ORBITALS under the point group
        /// that the SCF used beyond its abelian subgroup (see
        /// core::SymmetryData::full_group).  Nothing if there is none or if
        /// ORBITALS, the virtual ones included, do not have its symmetry, for
        /// instance because some orbitals of a level are frozen or deleted.
        /// The same in all processes of COMM, which all have to call this.
        std::optional<std::vector<Level>>
        occupied_levels(const boost::mpi::communicator& comm,
                        const core::System& system,
                        const Orbitals& orbitals);

        /// A pair of occupied orbitals, i of one kind and j of another or the
        /// same; the kinds are the spins, or one kind if closed-shell.
        struct OccupiedPair {
            std::size_t kind_i, i, kind_j, j;
            /// the number of pairs it stands for, ij and ji being one
            double weight;
        };

        /// The pairs that are enough for the energy of all pairs of the
        /// orbitals of LEVELS[k], k being their kind: the sum of their
        /// energies times their weights.  The energy of a pair is F(i,j), of
        /// two orbitals of the same kind F(i,j) + F(j,i), but F(i,i) if they
        /// are the same.  The pairs with the same i, and of these those with
        /// the same kind of j, are together.  As few orbitals as possible are
        /// an i.
        std::vector<OccupiedPair>
        distinct_pairs(const std::vector<std::vector<Level>>& levels);

        /// Three occupied orbitals i >= j >= k.
        struct OccupiedTriple {
            std::size_t i, j, k;
            /// the number of triples it stands for, all orderings counted
            double weight;
        };

        /// The triples that are enough for the energy of all triples of the
        /// orbitals of LEVELS: the sum over i, j and k of an F(i,j,k) that is
        /// the same for all orderings of them is that of F times the weight.
        std::vector<OccupiedTriple>
        distinct_triples(const std::vector<Level>& levels);
    }
}

#endif
