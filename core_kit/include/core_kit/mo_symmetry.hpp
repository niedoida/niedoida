/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_MO_SYMMETRY_HPP
#define NIEDOIDA_CORE_KIT_MO_SYMMETRY_HPP

#include "core_kit/system.hpp"

namespace niedoida {
    namespace core {
        Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> mo_degeneracy(const core::System& system,
                                 const Eigen::VectorXd& energies,
                                 const double eps = 1e-6);
        Eigen::MatrixXd symmetrize_mo(const core::System& system,
                                const Eigen::VectorXd& energies,
                                const Eigen::MatrixXd& C,
                                const double eps = 1e-6);
        Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> mo_symmetry(const core::System& system, const Eigen::MatrixXd& C);
        std::vector<std::string> mo_symmetry_labels(const core::System& system,
                                                    const Eigen::MatrixXd& C);
        std::size_t state_symmetry(const Eigen::MatrixXd& rct,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
                                   const Eigen::VectorXd& occ,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& mo_symmetry);
    }
}

#endif
