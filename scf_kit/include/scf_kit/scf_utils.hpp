/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_SCF_UTILS_HPP
#define NIEDOIDA_SCF_KIT_SCF_UTILS_HPP

#include <Eigen/Dense>

#include "core_kit/atom.hpp"

namespace niedoida {
    namespace scf {
        Eigen::MatrixXd density_matrix(const Eigen::MatrixXd& C, unsigned no_occ);
        Eigen::MatrixXd hole_density_matrix(const Eigen::MatrixXd& C, unsigned no_occ);
        Eigen::MatrixXd density_matrix(const Eigen::MatrixXd& C, const Eigen::VectorXd& occ);
        
        void shift_fock_matrix(Eigen::MatrixXd& F,
                               const Eigen::MatrixXd& S,
                               const Eigen::MatrixXd& C,
                               double shift_1,
                               unsigned no_electrons_alpha);
        
        double nuclear_repulsion(const std::vector<core::Atom*>& atoms);
    }
}

#endif
