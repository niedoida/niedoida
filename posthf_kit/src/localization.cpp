/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "posthf_kit/localization.hpp"
#include "scf_kit/scf_utils.hpp"

namespace niedoida {

    namespace posthf {

        CholeskyLocalization::CholeskyLocalization(
            const std::shared_ptr<const niedoida::core::System> system) :
            m_system(system),
            m_no_base(0),
            m_no_complement(0)
        {
        }

        Eigen::MatrixXd
        CholeskyLocalization::localize_orbitals(const Eigen::MatrixXd& C) const
        {
            Eigen::MatrixXd P = niedoida::scf::density_matrix(C, C.cols());
            return localize_density_matrix(P);
        }

        Eigen::MatrixXd CholeskyLocalization::localize_density_matrix(
            const Eigen::MatrixXd& P, const bool skip_complement) const
        {
            Eigen::MatrixXd r;
            return r;
            // 
            //    dzemm::dzemm<double> gemm(PUI::no_cores());
            //    Eigen::MatrixXd loc_alpha = P;
            //    const int lapack_n = loc_alpha.size1();
            //    ublas::vector<int> piv(lapack_n);
            //    ublas::vector<double> work(2 * lapack_n);
            //    const char lapack_uplo = 'L';
            //    const double tol = 1e-10; //quick hack
            //    int rank;
            //    int info;
            //
            //    LAPACK_DPSTRF(&lapack_uplo, &lapack_n, &loc_alpha(0, 0),
            //                  &lapack_n, &piv(0), &rank, &tol, &work(0),
            //                  &info);
            //
            //    m_no_base = rank;
            //
            //    Eigen::MatrixXd loc = ublas::zero_matrix<double>(lapack_n, rank);
            //
            //    loc_alpha = loc_alpha.transpose();
            //
            //    for(std::size_t i = 0; i < lapack_n; ++i)
            //        for(std::size_t j = 0; j <= std::min(int(i), rank - 1);
            //        ++j)
            //            loc(i, j) = loc_alpha(i, j);
            //
            //    loc_alpha = loc;
            //
            //    for(std::size_t i = 0; i < loc_alpha.size1(); ++i)
            //        for(std::size_t j = 0; j < loc_alpha.size2(); ++j)
            //            loc(piv(i) - 1, j) = loc_alpha(i, j);
            //
            //    if(skip_complement) {
            //        return loc;
            //    } else {
            //        Eigen::MatrixXd SS =
            //            *(m_system->basis_set.overlap_matrix);
            //
            //
            //        Eigen::MatrixXd Q = Eigen::MatrixXd::Zero(P.size1(), SS.size2());
            //
            //        gemm(P, SS, Q);
            //        Q = ublas::identity_matrix<double>(lapack_n, lapack_n) -
            //        Q;
            //
            //        Eigen::MatrixXd QT = Q.transpose();
            //
            //        Eigen::MatrixXd DT_alpha = Eigen::MatrixXd::Zero(Q.size1(), Q.size2());
            //        gemm(Q, QT, DT_alpha);
            //
            //        LAPACK_DPSTRF(&lapack_uplo, &lapack_n, &DT_alpha(0, 0),
            //                      &lapack_n, &piv(0), &rank, &tol, &work(0),
            //                      &info);
            //
            //        m_no_complement = rank;
            //
            //        DT_alpha = DT_alpha.transpose();
            //
            //        Eigen::MatrixXd DT = ublas::zero_matrix<double>(lapack_n, rank);
            //
            //        for(std::size_t i = 0; i < lapack_n; ++i)
            //            for(std::size_t j = 0; j <= std::min(int(i), rank -
            //            1); ++j)
            //                DT(i, j) = DT_alpha(i, j);
            //
            //        DT_alpha = DT;
            //
            //        for(std::size_t i = 0; i < DT_alpha.size1(); ++i)
            //            for(std::size_t j = 0; j < DT_alpha.size2(); ++j)
            //                DT(piv(i) - 1, j) = DT_alpha(i, j);
            //
            //        Eigen::MatrixXd DTT = DT.transpose();
            //        Eigen::MatrixXd DTTS = Eigen::MatrixXd::Zero(DTT.size1(), SS.size2());
            //        Eigen::MatrixXd ST = Eigen::MatrixXd::Zero(DTTS.size1(), DT.size2());
            //        Eigen::MatrixXd loc_virt = Eigen::MatrixXd::Zero(DT.size1(), ST.size2());
            //        Eigen::MatrixXd ST_inv_root = Eigen::MatrixXd::Zero(ST.size1(), ST.size2());
            //
            //        gemm(DTT, SS, DTTS);
            //        gemm(DTTS, DT, ST);
            //        ST_inv_root = pow(ST, -0.5);
            //        gemm(DT, ST_inv_root, loc_virt);
            //
            //        Eigen::MatrixXd full_loc = Eigen::MatrixXd::Zero(lapack_n, loc.size2() +
            //        loc_virt.size2());
            //
            //        for(std::size_t i = 0; i < lapack_n; ++i)
            //            for(std::size_t j = 0; j < loc.size2(); ++j)
            //                full_loc(i, j) = loc(i, j);
            //
            //        for(std::size_t i = 0; i < lapack_n; ++i)
            //            for(std::size_t j = 0; j < loc_virt.size2(); ++j)
            //                full_loc(i, j + loc.size2()) = loc_virt(i, j);
            //
            //        return full_loc;
            //    }
        }
    }
}
