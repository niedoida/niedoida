/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_CC_INTEGRALS_HPP
#define NIEDOIDA_POSTHF_KIT_CC_INTEGRALS_HPP

#include <memory>

#include <Eigen/Dense>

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
                Tensor oooo; ///< [k,i,l,j] = (ki|lj)
                Tensor ovoo; ///< [l,c,k,i] = (lc|ki)
                Tensor ovov; ///< [k,c,l,d] = (kc|ld)
                Tensor oovv; ///< [k,i,a,c] = (ki|ac)
                Tensor ovvv; ///< [k,d,a,c] = (kd|ac)
                Tensor vvvv; ///< [a,b,c,d] = (ac|bd)
            };

            /// Bytes the transformation needs at its peak: the
            /// half-transformed integrals plus the blocks.
            double integral_transformation_memory(std::size_t no_aos,
                                                  std::size_t no_occ,
                                                  std::size_t no_virt);

            /// Transforms the AO integrals to the active orbitals: the
            /// first NO_OCC columns of C are occupied, the rest virtual.
            /// Shell quartets whose Schwarz bound is below THRESHOLD are
            /// skipped.  Runs on the global thread pool.
            MOIntegrals transform_integrals(
                std::shared_ptr<const core::System> system,
                const core::TwoElectronIntegralEngineFactory& factory,
                const Eigen::MatrixXd& C,
                std::size_t no_occ,
                double threshold);
        }
    }
}

#endif
