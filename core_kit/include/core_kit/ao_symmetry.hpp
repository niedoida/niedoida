#ifndef NIEDOIDA_CORE_KIT_AO_SYMMETRY_HPP
#define NIEDOIDA_CORE_KIT_AO_SYMMETRY_HPP

#include "core_kit/system.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace core {
        /**
         * The matrix of a point-group operation op (3 x 3, orthogonal) on
         * the AOs of one atom: column i holds the image of AO i, expanded
         * in the same AOs (block diagonal, one Wigner block per shell and
         * angular momentum).
         */
        Eigen::MatrixXd atomic_ao_rotation(const AtomicBasisSet&,
                                           const Eigen::MatrixXd& op);

        la::Tensor3 ao_rotations(const System&);
        la::Tensor3 ao_projections(const System&);
    }
}

#endif