/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <map>
#include <utility>
#include <vector>

#include <Eigen/QR>

#include "cphf_kit/cphf_hessian.hpp"
#include "io_kit/logger.hpp"

namespace {
    typedef std::pair<Eigen::MatrixXd, Eigen::MatrixXd> MatrixPair;

    // both matrices of a pair column by column in one vector, and back
    Eigen::VectorXd pack(const MatrixPair& m)
    {
        Eigen::VectorXd v(m.first.size() + m.second.size());
        v << Eigen::Map<const Eigen::VectorXd>(m.first.data(), m.first.size()),
            Eigen::Map<const Eigen::VectorXd>(m.second.data(), m.second.size());
        return v;
    }

    MatrixPair unpack(const Eigen::VectorXd& v, const MatrixPair& shape)
    {
        return {Eigen::Map<const Eigen::MatrixXd>(
                    v.data(), shape.first.rows(), shape.first.cols()),
                Eigen::Map<const Eigen::MatrixXd>(v.data() + shape.first.size(),
                                                  shape.second.rows(),
                                                  shape.second.cols())};
    }
}

namespace niedoida {
    namespace cphf {

        CPHF_Hessian::CPHF_Hessian(CPHF_linearResponse& cphf_linearResponse) :
            cphf_linearResponse(cphf_linearResponse)
        {
        }

        std::pair<Eigen::MatrixXd, Eigen::MatrixXd>
        CPHF_Hessian::response(const Eigen::MatrixXd& DDE_over_DxDkappa_alpha,
                               const Eigen::MatrixXd& DDE_over_DxDkappa_beta)
        {
            cphf_linearResponse.solveCPHFequations_given_DDE(
                DDE_over_DxDkappa_alpha, DDE_over_DxDkappa_beta);
            return {cphf_linearResponse.get_solution(core::SPIN_ALPHA),
                    cphf_linearResponse.is_restricted()
                        ? Eigen::MatrixXd()
                        : cphf_linearResponse.get_solution(core::SPIN_BETA)};
        }

        std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>
        CPHF_Hessian::responses(
            const std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>&
                collectionOf_DDE_over_DxDkappa)
        {
            std::vector<MatrixPair> result;

            const std::vector<std::size_t> irreps = cphf_linearResponse.irreps();
            if (irreps.empty() || collectionOf_DDE_over_DxDkappa.empty()) {
                for (const MatrixPair& p : collectionOf_DDE_over_DxDkappa)
                    result.push_back(response(p.first, p.second));
                return result;
            }

            // the perturbations as the columns of B, and their responses
            const bool restricted = cphf_linearResponse.is_restricted();
            MatrixPair shape = collectionOf_DDE_over_DxDkappa.front();
            if (restricted)
                shape.second.resize(0, 0);
            const Eigen::Index no_perturbations =
                Eigen::Index(collectionOf_DDE_over_DxDkappa.size());
            Eigen::MatrixXd B(Eigen::Index(irreps.size()), no_perturbations);
            for (Eigen::Index p = 0; p < no_perturbations; ++p) {
                const MatrixPair& m =
                    collectionOf_DDE_over_DxDkappa[std::size_t(p)];
                B.col(p) =
                    pack({m.first, restricted ? Eigen::MatrixXd() : m.second});
            }
            Eigen::MatrixXd X = Eigen::MatrixXd::Zero(B.rows(), B.cols());

            const double max_norm = B.colwise().norm().maxCoeff();
            if (max_norm > 0) {
                std::map<std::size_t, std::vector<Eigen::Index>> rows;
                for (std::size_t i = 0; i < irreps.size(); ++i)
                    rows[irreps[i]].push_back(Eigen::Index(i));

                for (const auto& [irrep, r] : rows) {
                    // the parts in the irrep are the combinations Q R of the
                    // orthonormal columns of Q
                    Eigen::MatrixXd part = B(r, Eigen::all);
                    const double norm = part.colwise().norm().maxCoeff();
                    if (norm <= 1e-10 * max_norm)
                        continue;
                    Eigen::ColPivHouseholderQR<Eigen::MatrixXd> qr;
                    qr.setThreshold(1e-10 * max_norm / norm);
                    qr.compute(part);
                    const Eigen::MatrixXd Q =
                        qr.householderQ() *
                        Eigen::MatrixXd::Identity(part.rows(), qr.rank());
                    const Eigen::MatrixXd R = Q.transpose() * part;

                    for (Eigen::Index k = 0; k < Q.cols(); ++k) {
                        Eigen::VectorXd b = Eigen::VectorXd::Zero(B.rows());
                        b(r) = Q.col(k);
                        const MatrixPair m = unpack(b, shape);
                        X += pack(response(m.first, m.second)) * R.row(k);
                    }
                }
            }

            for (Eigen::Index p = 0; p < no_perturbations; ++p)
                result.push_back(unpack(X.col(p), shape));
            return result;
        }

        Eigen::MatrixXd CPHF_Hessian::calculate_CPHF_Hessian_given_DDE(
            const std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>&
                collectionOf_DDE_over_DxDkappa)
        {
            const std::vector<MatrixPair> Dkappa_over_Dx =
                responses(collectionOf_DDE_over_DxDkappa);
            const bool restricted = cphf_linearResponse.is_restricted();

            const Eigen::Index Nperturbations =
                Eigen::Index(collectionOf_DDE_over_DxDkappa.size());
            Eigen::MatrixXd hessian(Nperturbations, Nperturbations);
            for (Eigen::Index pertA = 0; pertA < Nperturbations; pertA++)
                for (Eigen::Index pertB = 0; pertB < Nperturbations; pertB++) {
                    const MatrixPair& a =
                        collectionOf_DDE_over_DxDkappa[std::size_t(pertA)];
                    const MatrixPair& b = Dkappa_over_Dx[std::size_t(pertB)];
                    const double alpha = a.first.cwiseProduct(b.first).sum();
                    hessian(pertA, pertB) =
                        restricted ? 2 * alpha
                                   : alpha + a.second.cwiseProduct(b.second).sum();
                }
            return hessian;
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
            for (const MatrixPair& p : responses(collectionOf_DDE_over_DxDkappa))
                calculated_U_matrices.push_back(p.first);
        }
    }
}
