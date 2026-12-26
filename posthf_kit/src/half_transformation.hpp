/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_HALF_TRANSFORMATION_HPP
#define NIEDOIDA_POSTHF_KIT_HALF_TRANSFORMATION_HPP

// The first half of the integral transformation of MP2, (x|qs) -> (x|ai),
// where x are some AO pairs or auxiliary functions.

#include <cstddef>
#include <utility>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/basis_set_info.hpp"
#include "orbitals.hpp"

namespace niedoida {
    namespace posthf {

        /// What the (x|ai) are made for: for each kind of orbitals (the
        /// spins, or one kind if closed-shell), some consecutive occupied
        /// orbitals i and all virtual orbitals a.  Shared by the threads.
        class KetSpace {
        public:
            struct Kind {
                const Orbitals* orbitals;
                /// the occupied orbitals first_i, ..., last_i - 1, counted
                /// irrep by irrep
                std::size_t first_i, last_i;

                std::size_t no_i() const { return last_i - first_i; }
                std::size_t no_a() const { return orbitals->virtuals.total(); }
            };

            /// SOS are the SOs of the basis set of BSI, the irreps of which
            /// the orbitals refer to.
            KetSpace(const core::BasisSetInfo& bsi,
                     const SymmetryOrbitals& sos,
                     std::vector<Kind> kinds);

            const core::BasisSetInfo& bsi() const { return m_bsi; }
            const std::vector<Kind>& kinds() const { return m_kinds; }

            /// The number of all (a,i).  They are in the order of the kinds,
            /// and those of a kind at offset(k) + (i - first_i) * no_a + a,
            /// with the virtual orbitals counted irrep by irrep.
            std::size_t size() const { return m_offsets.back(); }
            std::size_t offset(std::size_t k) const { return m_offsets[k]; }

            /// The numbers of the tiles, groups of consecutive shells, that
            /// the shells Q and S are in.  KetTransformer is fast if the
            /// pairs with the same tiles come one after another.
            std::pair<std::size_t, std::size_t> tiles(unsigned Q,
                                                      unsigned S) const
            {
                return {m_tile[Q], m_tile[S]};
            }

        private:
            friend class KetTransformer;

            const core::BasisSetInfo& m_bsi;
            const SymmetryOrbitals& m_sos;
            std::vector<Kind> m_kinds;
            std::vector<std::size_t> m_offsets;
            std::vector<std::size_t> m_tile;     // of each shell
            std::vector<std::size_t> m_first_ao; // of each tile
            std::size_t m_max_tile_size;
            // C(q,i) at (i,q), the i of all kinds one after another
            Eigen::MatrixXd m_C_occupied;
            // for each kind and irrep, those of the virtual orbitals (a,q)
            // in the SOs q
            std::vector<std::vector<Eigen::MatrixXd>> m_C_virtual;
        };

        /// Transforms the integrals (x|qs) of up to MAX_NO_X functions x at a
        /// time.  Each thread has one.
        class KetTransformer {
        public:
            KetTransformer(const KetSpace& space, std::size_t max_no_x);

            /// Starts anew, with the functions number X[0], X[1], ... of
            /// those of the integrals to come.  X has to live until finish().
            void start(const std::vector<std::size_t>& x);

            /// Adds the integrals [x][q][s] at G of the shells Q <= S.  Each
            /// pair of shells comes once: (x|qs) = (x|sq).
            void add(unsigned Q, unsigned S, const double* g);

            /// whether nothing was added since start()
            bool empty() const { return m_empty; }

            /// Writes (x|ai) for the function X[n] to Y + n * LDY, in the
            /// order of KetSpace.
            void finish(double* y, std::size_t ldy);

        private:
            void flush();

            const KetSpace& m_space;
            const std::vector<std::size_t>* m_x;
            bool m_empty;
            // the integrals of the present tiles of Q and S, [x][q][s]
            std::vector<double> m_g;
            std::size_t m_tile_q, m_tile_s;
            bool m_filled;
            // (x|qi) at (i,q)
            std::vector<Eigen::MatrixXd> m_half; // of each x
            Eigen::MatrixXd m_half_so;
        };
    }
}

#endif
