/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CC_INTEGRALS_HPP
#define NIEDOIDA_POSTHF_KIT_CC_INTEGRALS_HPP

#include <memory>
#include <vector>

#include <Eigen/Dense>
#include <boost/mpi/communicator.hpp>

#include "cc_distribution.hpp"
#include "cc_tensor.hpp"
#include "core_kit/integral_engine_factory.hpp"
#include "core_kit/symmetry_data.hpp"
#include "core_kit/system.hpp"

namespace niedoida {
    namespace posthf {
        namespace cc {

            /// The active molecular orbitals by irrep, those of an irrep in
            /// the order they were given in.
            struct Orbitals {
                Range occupied, virtuals;
                /// the orbital energies, that of orbital i of irrep g at
                /// occupied.offset(g) + i or virtuals.offset(g) + i
                Eigen::VectorXd e_occupied, e_virtual;

                /// that of the system the orbitals were made for, or null if
                /// symmetry is not used; there is one irrep then
                const core::SymmetryData* symmetry = nullptr;
                /// the irreps of SYMMETRY
                std::vector<std::size_t> irreps;
                /// for each irrep, its occupied and then its virtual
                /// orbitals (columns) in the symmetry orbitals of
                /// SYMMETRY, or in the AOs without symmetry
                std::vector<Eigen::MatrixXd> C;

                std::size_t no_irreps() const { return C.size(); }
            };

            /// The orbitals with energies E and coefficients C, the first
            /// NO_OCC occupied.  Symmetry is used if the SCF used it (see
            /// core::System::scf_symmetry) and every orbital belongs to an
            /// irrep of its abelian group.  E and C have to be the same in
            /// all processes of COMM, all of which have to call this.
            Orbitals make_orbitals(const boost::mpi::communicator& comm,
                                   const core::System& system,
                                   const Eigen::VectorXd& e,
                                   const Eigen::MatrixXd& C,
                                   std::size_t no_occ);

            /// Two-electron integrals (pq|rs) over the active molecular
            /// orbitals, in the blocks closed-shell CCSD and (T) use.
            /// o: active occupied, v: active virtual orbitals; the split of
            /// the indices (see Layout) is in the middle.
            struct MOIntegrals {
                /// the virtual orbitals shared out among the processes
                std::vector<Range> shares;
                /// those of this process
                Range my_virtuals;
                /// the pairs (a,b) with a of the share of this process
                Pairs pairs;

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
            double integral_transformation_memory(const core::System& system,
                                                  const Orbitals& orbitals,
                                                  std::size_t no_processes);

            /// Transforms the AO integrals to the active orbitals.  Shell
            /// quartets whose Schwarz bound is below THRESHOLD are skipped,
            /// and of the shell pairs related by symmetry one is used.  The
            /// processes of COMM share the work, each on its global thread
            /// pool; all of them have to call it with the same orbitals.
            MOIntegrals transform_integrals(
                const boost::mpi::communicator& comm,
                std::shared_ptr<const core::System> system,
                const core::TwoElectronIntegralEngineFactory& factory,
                const Orbitals& orbitals,
                double threshold);
        }
    }
}

#endif
