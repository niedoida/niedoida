/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <utility>
#include <vector>

#include "cphf_kit/cphf_hessian.hpp"

namespace niedoida {
    namespace cphf {

        CPHF_Hessian::CPHF_Hessian(CPHF_linearResponse& cphf_linearResponse) :
            cphf_linearResponse(cphf_linearResponse)
        {
        }

        Eigen::MatrixXd CPHF_Hessian::pack(
            const std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>&
                collectionOf_DDE_over_DxDkappa) const
        {
            if (collectionOf_DDE_over_DxDkappa.empty())
                return Eigen::MatrixXd();

            const bool restricted = cphf_linearResponse.is_restricted();
            const auto& [alpha, beta] = collectionOf_DDE_over_DxDkappa.front();
            Eigen::MatrixXd B(alpha.size() + (restricted ? 0 : beta.size()),
                              Eigen::Index(collectionOf_DDE_over_DxDkappa.size()));
            for (Eigen::Index p = 0; p < B.cols(); ++p) {
                const auto& [a, b] =
                    collectionOf_DDE_over_DxDkappa[std::size_t(p)];
                B.col(p).head(a.size()) = a.reshaped();
                if (!restricted)
                    B.col(p).tail(b.size()) = b.reshaped();
            }
            return B;
        }

        Eigen::MatrixXd CPHF_Hessian::calculate_CPHF_Hessian_given_DDE(
            const std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>&
                collectionOf_DDE_over_DxDkappa)
        {
            const Eigen::MatrixXd B = pack(collectionOf_DDE_over_DxDkappa);
            const double no_spins = cphf_linearResponse.is_restricted() ? 2 : 1;
            return no_spins * B.transpose() * cphf_linearResponse.responses(B);
        }

        std::vector<Eigen::MatrixXd> CPHF_Hessian::get_U()
        {
            return calculated_U_matrices;
        }

        void CPHF_Hessian::calc_u_matrices(
            const std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>&
                collectionOf_DDE_over_DxDkappa)
        {
            if (!cphf_linearResponse.is_restricted())
                return;

            calculated_U_matrices.clear();
            const Eigen::MatrixXd X = cphf_linearResponse.responses(
                pack(collectionOf_DDE_over_DxDkappa));
            for (Eigen::Index p = 0; p < X.cols(); ++p) {
                const Eigen::MatrixXd& shape =
                    collectionOf_DDE_over_DxDkappa[std::size_t(p)].first;
                calculated_U_matrices.push_back(
                    X.col(p).reshaped(shape.rows(), shape.cols()));
            }
        }
    }
}
