/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/convergence_accelerators.hpp"

#include "io_kit/log.hpp"

#include <boost/numeric/ublas/lu.hpp>

#include <algorithm>
#include <cmath>
#include <vector>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    // The least part of an error vector, relative to its length, that the
    // newer ones must lack for it to be used.  The parts are 3e-3 or more in
    // the SCF calculations of molecules.  In those of atoms, with their few
    // degrees of freedom, they go down to the rounding errors, and so would
    // the coefficients of the extrapolation be made of them.
    const double dependence_threshold = 1e-5;
}

namespace niedoida {
    namespace scf {
        DIIS::DIIS(double threshold, const Eigen::MatrixXd& basis) :
            threshold_(threshold),
            real_diis_enabled_(false)
        {
            if (basis.cols() < basis.rows())
                basis_ = basis;
        }

        void DIIS::reset()
        {
            err_vecs_alpha.clear();
            fock_matrices_alpha.clear();
            err_vecs_beta.clear();
            fock_matrices_beta.clear();
        }

        Eigen::VectorXd DIIS::error_vector(const Eigen::MatrixXd& S,
                                           const Eigen::MatrixXd& F,
                                           const Eigen::MatrixXd& P) const
        {
            const Eigen::MatrixXd PS = P * S;
            const Eigen::MatrixXd SP = S * P;
            Eigen::MatrixXd M = F * PS;
            M -= SP * F;

            // F couples the occupied orbitals with the linearly dependent
            // combinations of functions that are left out, and always will,
            // as the orbitals cannot change to include them. That part of M
            // does not vanish at convergence, and would hide the rest.
            if (basis_.size() != 0)
                M = (basis_.transpose() * M * basis_).eval();

            return Eigen::Map<const Eigen::VectorXd>(M.data(), M.size());
        }

        void DIIS::remove(std::size_t i)
        {
            err_vecs_alpha.erase(err_vecs_alpha.begin() + i);
            fock_matrices_alpha.erase(fock_matrices_alpha.begin() + i);
            err_vecs_beta.erase(err_vecs_beta.begin() + i);
            fock_matrices_beta.erase(fock_matrices_beta.begin() + i);
        }

        void DIIS::remove_dependent()
        {
            // The coefficients of the extrapolation add up to 1, so they are
            // determined as long as the differences between the error vectors
            // and the newest of them are linearly independent: in a space of
            // k dimensions, for up to k + 1 vectors.  The factor L of the
            // Cholesky decomposition of the matrix of their scalar products,
            // from the newest to the oldest, shows how much each of them
            // adds to the newer ones.
            const std::size_t newest = err_vecs_alpha.size() - 1;
            const Eigen::VectorXd& e_alpha = err_vecs_alpha[newest];
            const Eigen::VectorXd& e_beta = err_vecs_beta[newest];

            std::vector<std::size_t> kept;
            Eigen::MatrixXd L = Eigen::MatrixXd::Zero(newest, newest);

            for (std::size_t i = newest; i-- > 0;) {
                auto product = [&](std::size_t j) {
                    return (err_vecs_alpha[i] - e_alpha)
                               .dot(err_vecs_alpha[j] - e_alpha) +
                           (err_vecs_beta[i] - e_beta)
                               .dot(err_vecs_beta[j] - e_beta);
                };

                const std::size_t k = kept.size();
                const double norm = product(i);
                double rest = norm;
                for (std::size_t j = 0; j < k; ++j) {
                    L(k, j) = (product(kept[j]) -
                               L.row(k).head(j).dot(L.row(j).head(j))) /
                              L(j, j);
                    rest -= L(k, j) * L(k, j);
                }

                if (rest > dependence_threshold * dependence_threshold * norm) {
                    L(k, k) = std::sqrt(rest);
                    kept.push_back(i);
                }
            }

            for (std::size_t i = newest; i-- > 0;)
                if (std::find(kept.begin(), kept.end(), i) == kept.end()) {
                    io::Log::instance().write(io::Logger::DEBUG,
                                              "diis removing linear dependence",
                                              i);
                    remove(i);
                }
        }

        std::pair<Eigen::MatrixXd, Eigen::MatrixXd> DIIS::apply(const Eigen::MatrixXd& S,
                                                    const Eigen::MatrixXd& h,
                                                    const Eigen::MatrixXd& g_alpha,
                                                    const Eigen::MatrixXd& P_alpha,
                                                    const Eigen::MatrixXd& g_beta,
                                                    const Eigen::MatrixXd& P_beta,
                                                    const double)
        {
            const bool polarized = (la::norm_inf(P_alpha - P_beta) != 0 ||
                                    la::norm_inf(g_alpha - g_beta) != 0);

            const Eigen::MatrixXd F_alpha = h + g_alpha;
            const Eigen::MatrixXd F_beta = h + g_beta;

            assert(F_alpha.rows() == S.rows());
            assert(P_alpha.rows() == S.rows());
            assert(F_beta.rows() == S.rows());
            assert(P_beta.rows() == S.rows());

            const Eigen::VectorXd err_vec_alpha =
                error_vector(S, F_alpha, P_alpha);
            const Eigen::VectorXd err_vec_beta =
                polarized ? error_vector(S, F_beta, P_beta) : err_vec_alpha;

            if (!real_diis_enabled_ &&
                la::norm_inf(err_vec_alpha) < threshold_ &&
                la::norm_inf(err_vec_beta) < threshold_)
                real_diis_enabled_ = true;

            err_vecs_alpha.push_back(err_vec_alpha);
            fock_matrices_alpha.push_back(F_alpha);
            err_vecs_beta.push_back(err_vec_beta);
            fock_matrices_beta.push_back(F_beta);

            if ((!real_diis_enabled_ && err_vecs_alpha.size() > 2) ||
                (err_vecs_alpha.size() > 8)) {

                for (unsigned i = 0; i < err_vecs_alpha.size() - 1; ++i) {
                    std::swap(err_vecs_alpha[i], err_vecs_alpha[i + 1]);
                    std::swap(fock_matrices_alpha[i], fock_matrices_alpha[i + 1]);
                    std::swap(err_vecs_beta[i], err_vecs_beta[i + 1]);
                    std::swap(fock_matrices_beta[i], fock_matrices_beta[i + 1]);
                }

                err_vecs_alpha.pop_back();
                fock_matrices_alpha.pop_back();
                err_vecs_beta.pop_back();
                fock_matrices_beta.pop_back();
            }

            remove_dependent();

            Eigen::VectorXd c;
            bool solved;

            do {
                const unsigned no_err_vecs = err_vecs_alpha.size();

                if (no_err_vecs == 0)
                    return std::make_pair(F_alpha, F_beta);

                Eigen::MatrixXd A = Eigen::MatrixXd::Zero(no_err_vecs + 1, no_err_vecs + 1);

                for (unsigned i = 0; i < no_err_vecs; ++i)
                    for (unsigned j = 0; j <= i; ++j)
                        A(i, j) =
                            0.5 * (err_vecs_alpha[i].dot(err_vecs_alpha[j]) +
                                   err_vecs_beta[i].dot(err_vecs_beta[j]));

                for (unsigned i = 0; i < no_err_vecs; ++i)
                    A(no_err_vecs, i) = -1.0;

                A = la::symmatl(A);

                namespace ublas = boost::numeric::ublas;

                ublas::vector<double> b =
                    ublas::zero_vector<double>(no_err_vecs + 1);
                b(no_err_vecs) = -1.0;

                ublas::matrix<double> LU(A.rows(), A.cols());
                for (std::size_t i = 0; i < A.rows(); ++i)
                    for (std::size_t j = 0; j < A.rows(); ++j)
                        LU(i, j) = A(i, j);
                ublas::permutation_matrix<> pivot(A.rows());

                ublas::matrix<double>::size_type singular =
                    ublas::lu_factorize(LU, pivot);

                if (singular) {
                    // the newest vector stays: without it the extrapolated
                    // matrix may repeat the previous one, which looks like
                    // convergence
                    io::Log::instance().write(
                        io::Logger::DEBUG, "diis singular matrix", no_err_vecs);
                    remove(0);
                    solved = false;
                } else {
                    ublas::vector<double> x = b;
                    ublas::lu_substitute(LU, pivot, x);

                    c.resize(x.size());
                    for (std::size_t i = 0; i < x.size(); ++i)
                        c(i) = x(i);

                    solved = true;
                }
            } while (!solved);

            io::Log::instance().write(io::Logger::VERBOSE, "diis coeffs", c);

            Eigen::MatrixXd new_F_alpha = Eigen::MatrixXd::Zero(F_alpha.rows(), F_alpha.rows());
            Eigen::MatrixXd new_F_beta = Eigen::MatrixXd::Zero(F_beta.rows(), F_beta.rows());

            for (unsigned i = 0; i < c.size() - 1; ++i) {
                new_F_alpha += c[i] * fock_matrices_alpha[i];
                new_F_beta += c[i] * fock_matrices_beta[i];
            }

            return std::make_pair(new_F_alpha, new_F_beta);
        }
    }
}
