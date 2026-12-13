/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef TRANSFORM_RAW_QUADRUPOLE_INTO_TRACELESS_QUADUPOLE_HPP
#define TRANSFORM_RAW_QUADRUPOLE_INTO_TRACELESS_QUADUPOLE_HPP

#include <Eigen/Dense>

namespace el_stat_prop {

    /*
     * Transform transform raw quadrupole into traceless quadupole
     * The quadupoles are represented as Eigen::Matrix<double, 6, 1>
     * using conventions vec = {Q_xx, Q_xy, Q_xz, Q_yy, Q_yz, Q_zz}
     */
    Eigen::Matrix<double, 6, 1> transform_raw_quadrupole_into_traceless_quadupole(const Eigen::Matrix<double, 6, 1>& raw);

} // end of namespace el_stat_prop

#endif