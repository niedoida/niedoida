/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/core_utils.hpp"
#include "io_kit/io_kit.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {

    namespace core {

        Eigen::MatrixXd canonical_purification(const Eigen::MatrixXd& P,
                                         const Eigen::MatrixXd& S,
                                         double eps,
                                         unsigned n)
        {
            Eigen::MatrixXd R = P;

            Eigen::MatrixXd PS;
            Eigen::MatrixXd PSP;
            Eigen::MatrixXd PSPS;
            Eigen::MatrixXd PSPSP;
            Eigen::MatrixXd SP;
            Eigen::MatrixXd SPSP;
            Eigen::MatrixXd SPSPSP;
            Eigen::MatrixXd newP;
            for (unsigned i = 0; i < n; ++i) {
                PS = R * S;
                PSP = PS * R;
                if (la::norm_inf(PSP - R) < eps)
                    break;
                PSPS = PSP * S;
                PSPSP = PSPS * R;
                SP = PS.transpose();
                SPSP = PSPS.transpose();
                SPSPSP = S * PSPSP;
                niedoida::io::Log::instance().write(niedoida::io::Logger::DEBUG,
                                                    "norm PSP-P",
                                                    la::norm_inf(PSP - R));
                niedoida::io::Log::instance().write(
                    niedoida::io::Logger::DEBUG, "trace PS", PS.trace());
                double c = (SPSP - SPSPSP).trace() / (SP - SPSP).trace();
                niedoida::io::Log::instance().write(
                    niedoida::io::Logger::DEBUG, "c coefficient", c);

                if (c < 0.5) {
                    newP = ((1 - 2 * c) * R + (1 + c) * PSP - PSPSP) / (1 - c);
                } else {
                    newP = ((1 + c) * PSP - PSPSP) / c;
                }
                R = 0.5 * (newP + newP.transpose());
            }
            return R;
        }
    }
}
