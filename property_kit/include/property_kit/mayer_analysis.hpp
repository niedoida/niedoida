/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_PROPERTY_KIT_MAYER_ANALYSIS_HPP
#define NIEDOIDA_PROPERTY_KIT_MAYER_ANALYSIS_HPP

#include "bond_order_analysis.hpp"

#include "core_kit/basis_set.hpp"

#include <boost/numeric/ublas/vector.hpp>

namespace niedoida {
    namespace property {
        /**
         * @ingroup property_kit
         *
         * @brief Mayer bond order analysis implementation
         */
        class MayerAnalysis: public BondOrderAnalysis {
        public:
            MayerAnalysis(const core::BasisSet& basis_set,
                          const Eigen::MatrixXd& P_alpha,
                          const Eigen::MatrixXd& P_beta);

            const Eigen::MatrixXd& bond_orders() const {
                return m_bond_orders;
            };

            const Eigen::VectorXd& free_valences() const {
                return m_free_valences;
            };

            const Eigen::VectorXd& total_valences() const {
                return m_total_valences;
            };

        private:
            Eigen::MatrixXd m_bond_orders;
            Eigen::VectorXd m_free_valences;
            Eigen::VectorXd m_total_valences;
        };
    }
}

#endif
