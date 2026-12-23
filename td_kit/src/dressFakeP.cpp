/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "io_kit/log.hpp"
#include "td_kit/dress.hpp"
#include <list>
#include <cassert>
#include <cmath>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace td {
        void Dress::makePseudoDensityMatrix(
            const std::vector<Double>& H_dd_vector,
            std::vector<la::Tensor3>& fakeP)
        {

            m_ia2fakePind.clear();
            std::list<std::size_t> unique_p;

            for (std::size_t dd_it = 0; dd_it < H_dd_vector.size(); ++dd_it) {
                std::size_t i = H_dd_vector[dd_it].first.first;
                std::size_t a = H_dd_vector[dd_it].first.second;

                unique_p.push_back(i);
                unique_p.push_back(a + no_occ);
            }

            unique_p.sort();
            unique_p.unique();

            // one matrix for each orbital and one for the ground state
            fakeP[core::SPIN_ALPHA].resize(m_mo_coeffs.rows(),
                                           m_mo_coeffs.rows(),
                                           la::idx(unique_p.size() + 1));
            fakeP[core::SPIN_BETA].resize(m_mo_coeffs.rows(),
                                          m_mo_coeffs.rows(),
                                          la::idx(unique_p.size() + 1));

            int fakePind = 0;
            for (std::list<std::size_t>::iterator pIt = unique_p.begin();
                 pIt != unique_p.end();
                 pIt++, fakePind++) {
                std::size_t p = *pIt;
                Eigen::VectorXd Ccut = m_mo_coeffs.col(p);

                Eigen::MatrixXd fP = Ccut * Ccut.transpose();

                la::slice(fakeP[core::SPIN_ALPHA], fakePind) = fP;
                la::slice(fakeP[core::SPIN_BETA], fakePind) = fP;
                m_ia2fakePind[p] = fakePind;
            }

            const Eigen::MatrixXd C_occ =
                m_mo_coeffs.leftCols(la::idx(no_occ));
            const Eigen::MatrixXd P = C_occ * C_occ.transpose();

            la::slice(fakeP[core::SPIN_ALPHA], fakePind) = P;
            la::slice(fakeP[core::SPIN_BETA], fakePind) = P;
            m_ground_state_fakePind = fakePind;
        }
    }
}
