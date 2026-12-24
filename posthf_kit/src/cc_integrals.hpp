/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CC_INTEGRALS_HPP
#define NIEDOIDA_POSTHF_KIT_CC_INTEGRALS_HPP

#include <memory>

#include <Eigen/Dense>
#include <boost/mpi/communicator.hpp>

#include "cc_distribution.hpp"
#include "cc_tensor.hpp"
#include "core_kit/integral_engine_factory.hpp"
#include "core_kit/system.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            /// Two-electron integrals (pq|rs) over the active molecular
            /// orbitals, in the blocks closed-shell CCSD and (T) use.
            /// o: active occupied, v: active virtual orbitals.
            struct MOIntegrals {
                /// the virtual orbitals shared out among the processes
                Shares virtuals;
                /// those of this process: first_virtual <= a < end_virtual
                std::size_t first_virtual = 0, end_virtual = 0;
                /// the pairs (a,b) with a of the share of this process
                PairRows pairs;

                // in every process
                Tensor oooo; ///< [k,i,l,j] = (ki|lj)
                Tensor ovoo; ///< [l,c,k,i] = (lc|ki)
                Tensor vovo; ///< [a,i,b,j] = (ai|bj)

                // only the rows with a of the share of this process
                Tensor vvoo; ///< [a,i,c,k] = (ac|ik)
                Tensor vovv; ///< [a,k,d,c] = (kd|ac)
                Tensor vvvv; ///< [ab,c,d] = (ac|bd), the rows ab as in pairs
            };

            /// Bytes each of NO_PROCESSES processes needs at the peak of
            /// the transformation: its parts of the half-transformed
            /// integrals and of the blocks.
            double integral_transformation_memory(std::size_t no_aos,
                                                  std::size_t no_occ,
                                                  std::size_t no_virt,
                                                  std::size_t no_processes);

            /// Transforms the AO integrals to the active orbitals: the
            /// first NO_OCC columns of C, which has to be the same in all
            /// processes, are occupied, the rest virtual.  Shell quartets
            /// whose Schwarz bound is below THRESHOLD are skipped.  The
            /// processes of COMM share the work, each on its global thread
            /// pool; all of them have to call it.
            MOIntegrals transform_integrals(
                const boost::mpi::communicator& comm,
                std::shared_ptr<const core::System> system,
                const core::TwoElectronIntegralEngineFactory& factory,
                const Eigen::MatrixXd& C,
                std::size_t no_occ,
                double threshold);
        }
    }
}

#endif
