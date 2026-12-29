/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/dress.hpp"

#include <cmath>

namespace niedoida {
    namespace td {

        Dress_matrix::Dress_matrix(const Eigen::VectorXd& couplings,
                                   double denominator) :
            m_couplings(couplings),
            m_denominator(denominator)
        {
        }

        Eigen::MatrixXd Dress_matrix::operator()(const Eigen::MatrixXd& b) const
        {
            return m_couplings * (m_couplings.transpose() * b) / m_denominator;
        }

        double Dress_matrix::singles_weight(const Eigen::VectorXd& c) const
        {
            const double d = m_couplings.dot(c) / m_denominator;

            return 1 / (1 + d * d);
        }

        double Dress_matrix::double_amplitude(const Eigen::VectorXd& c) const
        {
            return m_couplings.dot(c) / m_denominator *
                   std::sqrt(singles_weight(c));
        }

        void Dress_matrix::set_denominator(double new_denominator)
        {
            m_denominator = new_denominator;
        }
    }
}
