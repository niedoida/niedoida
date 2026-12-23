/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_ORTHONORMAL_BASIS_HPP
#define NIEDOIDA_CORE_KIT_ORTHONORMAL_BASIS_HPP

#include <Eigen/Dense>

#include <string>
#include <vector>

namespace niedoida {
    namespace core {

        class SymmetryData;

        /**
         * @ingroup core_kit
         *
         * @brief An orthonormal basis in which the Fock matrix is
         * diagonalized, as the columns of an AO x MO matrix.
         *
         * Built by canonical orthogonalization: the eigenvectors of S whose
         * eigenvalues are below the threshold are dropped. With symmetry,
         * that is done in the SO basis of each irrep in turn, and the
         * columns come in blocks, one per irrep, that an invariant Fock
         * matrix does not couple.
         */
        struct OrthonormalBasis {
            Eigen::MatrixXd vectors;
            // the number of columns of each block; empty for one block
            std::vector<std::size_t> block_sizes;
            std::vector<std::string> block_labels;
        };

        OrthonormalBasis orthonormal_basis(const Eigen::MatrixXd& S,
                                           double threshold,
                                           const SymmetryData* symmetry = nullptr);
    }
}

#endif
