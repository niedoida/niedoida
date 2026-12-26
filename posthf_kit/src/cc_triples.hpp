/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CC_TRIPLES_HPP
#define NIEDOIDA_POSTHF_KIT_CC_TRIPLES_HPP

#include <cstddef>
#include <vector>

#include <Eigen/Core>
#include <boost/mpi/communicator.hpp>

#include "cc_integrals.hpp"
#include "cc_tensor.hpp"
#include "levels.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            /**
             * The (T) correction of closed-shell CCSD(T): K. Raghavachari,
             * G. W. Trucks, J. A. Pople and M. Head-Gordon, Chem. Phys.
             * Lett. 157, 479 (1989).
             *
             * It is a sum over the triples of occupied orbitals ijk, of which
             * those that are distinct under the point group are computed (see
             * levels.hpp).  The processes share them.  Of the W_ijk^abc of a
             * triple, only those
             * are computed and stored where the product of the irreps of a,
             * b and c is that of i, j and k.
             */
            class Triples {
            public:
                /// Every process needs all the integrals with three virtual
                /// orbitals: they are collected from the INTS.VOVV of the
                /// processes, which is freed.  LEVELS are those of the
                /// occupied orbitals.  All processes have to call it.
                Triples(const boost::mpi::communicator& comm,
                        const Orbitals& orbitals,
                        const std::vector<Level>& levels,
                        MOIntegrals& ints);

                /// The correction for the amplitudes T1 [a,i] = t_i^a and
                /// T2 [a,i,b,j] = t_ij^ab, the same in all processes.  All
                /// of them have to call it.
                double energy(const Tensor& t1, const Tensor& t2) const;

            private:
                class Worker;

                boost::mpi::communicator m_comm;
                std::vector<OccupiedTriple> m_triples;
                Range m_occ, m_virt;
                Eigen::VectorXd m_e_occ, m_e_virt;

                // The elements for one x, one pair xy or one z are together
                Tensor m_ovvv; // [x|a,b,d] = (xa|bd)
                Tensor m_oovo; // [x,y|a,m] = (xa|ym)
                Tensor m_oovv; // [z|m,b,c] = (bm|cz)
            };
        }
    }
}

#endif
