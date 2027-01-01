/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/convergence_accelerators.hpp"

#include "io_kit/log.hpp"

#include <boost/numeric/ublas/lu.hpp>

#include "misc_kit/linear_algebra.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace la = niedoida::la;

namespace {
    // The least part of an error vector, relative to its length, that the
    // newer ones must lack for it to be used.  The parts are 3e-3 or more in
    // the SCF calculations of molecules.  In those of atoms, with their few
    // degrees of freedom, they go down to the rounding errors, and so would
    // the coefficients of the extrapolation be made of them.
    const double dependence_threshold = 1e-5;

    // The minimum of g c + c H c / 2 for coefficients c that are not negative
    // and add up to 1.  It is a stationary point for the coefficients that
    // are not 0; as there are few, all the sets of them are tried.
    Eigen::VectorXd minimum_on_simplex(const Eigen::VectorXd& g,
                                       const Eigen::MatrixXd& H)
    {
        const unsigned n = g.size();
        Eigen::VectorXd best;
        double lowest = std::numeric_limits<double>::max();

        for (unsigned set = 1; set < (1u << n); ++set) {
            std::vector<unsigned> used;
            for (unsigned i = 0; i < n; ++i)
                if (set & (1u << i))
                    used.push_back(i);

            // with a Lagrange multiplier for the sum
            const unsigned k = used.size();
            Eigen::MatrixXd A = Eigen::MatrixXd::Zero(k + 1, k + 1);
            Eigen::VectorXd b(k + 1);
            // the multiplier is of the magnitude of H, so that the rank does
            // not depend on the unit of the energy
            const double scale = std::max(H.cwiseAbs().maxCoeff(),
                                          std::numeric_limits<double>::min());
            A.topLeftCorner(k, k) = H(used, used) / scale;
            A.row(k).head(k).setOnes();
            A.col(k).head(k).setOnes();
            b.head(k) = -g(used) / scale;
            b(k) = 1;

            const Eigen::FullPivLU<Eigen::MatrixXd> lu(A);
            // then the same minimum is on the edge of the set, too
            if (!lu.isInvertible())
                continue;
            const Eigen::VectorXd x = lu.solve(b);
            if (x.head(k).minCoeff() < 0)
                continue;

            Eigen::VectorXd c = Eigen::VectorXd::Zero(n);
            c(used) = x.head(k);
            const double value = g.dot(c) + 0.5 * c.dot(H * c);
            if (value < lowest) {
                lowest = value;
                best = c;
            }
        }

        return best;
    }
}

namespace niedoida {
    namespace scf {
        DIIS::DIIS(double threshold, const Eigen::MatrixXd& basis, bool adiis) :
            threshold_(threshold), adiis_(adiis), real_diis_enabled_(false)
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
            density_matrices_alpha.clear();
            density_matrices_beta.clear();

            adiis_active_ = false;
            no_high_ = 0;
            no_adiis_ = 0;
            lowest_.reset();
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
            if (!density_matrices_alpha.empty()) {
                density_matrices_alpha.erase(density_matrices_alpha.begin() +
                                             i);
                density_matrices_beta.erase(density_matrices_beta.begin() + i);
            }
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

        bool DIIS::wanders(double E,
                           const Eigen::MatrixXd& F_alpha,
                           const Eigen::MatrixXd& P_alpha,
                           const Eigen::MatrixXd& F_beta,
                           const Eigen::MatrixXd& P_beta)
        {
            if (!lowest_ || E < lowest_->E)
                lowest_ = Iteration{E, F_alpha, P_alpha, F_beta, P_beta};
            else if (E > lowest_->E + high)
                ++no_high_;

            return no_high_ >=
                   (no_adiis_ == 0 ? max_no_high : max_no_high_again);
        }

        Eigen::VectorXd DIIS::adiis_coefficients() const
        {
            // the energy to the second order in the changes of the density
            // matrices from the newest ones; exact for Hartree-Fock
            const std::size_t n = density_matrices_alpha.size();
            Eigen::VectorXd g = Eigen::VectorXd::Zero(n);
            Eigen::MatrixXd H = Eigen::MatrixXd::Zero(n, n);

            for (const auto& [P, F] :
                 {std::pair(&density_matrices_alpha, &fock_matrices_alpha),
                  std::pair(&density_matrices_beta, &fock_matrices_beta)})
                for (std::size_t i = 0; i < n; ++i) {
                    const Eigen::MatrixXd dP = (*P)[i] - P->back();
                    g(i) += dP.cwiseProduct(F->back()).sum();
                    for (std::size_t j = 0; j < n; ++j) {
                        const double h =
                            0.5 * dP.cwiseProduct((*F)[j] - F->back()).sum();
                        H(i, j) += h;
                        H(j, i) += h;
                    }
                }

            return minimum_on_simplex(g, H);
        }

        std::pair<Eigen::MatrixXd, Eigen::MatrixXd>
        DIIS::extrapolate(const Eigen::VectorXd& c) const
        {
            const Eigen::Index n = fock_matrices_alpha.front().rows();
            Eigen::MatrixXd F_alpha = Eigen::MatrixXd::Zero(n, n);
            Eigen::MatrixXd F_beta = Eigen::MatrixXd::Zero(n, n);

            for (std::size_t i = 0; i < fock_matrices_alpha.size(); ++i) {
                F_alpha += c[i] * fock_matrices_alpha[i];
                F_beta += c[i] * fock_matrices_beta[i];
            }

            return std::make_pair(F_alpha, F_beta);
        }

        std::pair<Eigen::MatrixXd, Eigen::MatrixXd>
        DIIS::apply(const Eigen::MatrixXd& S,
                    const Eigen::MatrixXd& h,
                    const Eigen::MatrixXd& g_alpha,
                    const Eigen::MatrixXd& P_alpha,
                    const Eigen::MatrixXd& g_beta,
                    const Eigen::MatrixXd& P_beta,
                    const double E)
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

            const double end_adiis =
                adiis_threshold * std::pow(0.1, int(no_adiis_) - 1);
            if (adiis_active_ && la::norm_inf(err_vec_alpha) < end_adiis &&
                la::norm_inf(err_vec_beta) < end_adiis) {
                adiis_active_ = false;
                no_high_ = 0;
                density_matrices_alpha.clear();
                density_matrices_beta.clear();
            }

            if (adiis_ && !adiis_active_ &&
                wanders(E, F_alpha, P_alpha, F_beta, P_beta)) {
                io::Log::instance().write(
                    io::Logger::NORMAL,
                    "convergence accelerator",
                    "ADIIS from the density of the lowest energy, as DIIS "
                    "wanders above it");

                const Iteration start = std::move(*lowest_);
                const unsigned no_adiis = no_adiis_ + 1;
                reset();
                adiis_active_ = true;
                no_adiis_ = no_adiis;
                err_vecs_alpha.push_back(
                    error_vector(S, start.F_alpha, start.P_alpha));
                fock_matrices_alpha.push_back(start.F_alpha);
                density_matrices_alpha.push_back(start.P_alpha);
                err_vecs_beta.push_back(
                    error_vector(S, start.F_beta, start.P_beta));
                fock_matrices_beta.push_back(start.F_beta);
                density_matrices_beta.push_back(start.P_beta);
                return std::make_pair(start.F_alpha, start.F_beta);
            }

            err_vecs_alpha.push_back(err_vec_alpha);
            fock_matrices_alpha.push_back(F_alpha);
            err_vecs_beta.push_back(err_vec_beta);
            fock_matrices_beta.push_back(F_beta);
            if (adiis_active_) {
                density_matrices_alpha.push_back(P_alpha);
                density_matrices_beta.push_back(P_beta);
            }

            if (err_vecs_alpha.size() >
                (real_diis_enabled_ || adiis_active_ ? 8 : 2))
                remove(0);

            if (adiis_active_) {
                const Eigen::VectorXd c = adiis_coefficients();
                io::Log::instance().write(
                    io::Logger::VERBOSE, "adiis coeffs", c);

                // The newest iteration lowers the energy, so its coefficient
                // is not 0, but for rounding errors.  Without it the next
                // density would be one of the previous ones, which looks
                // like convergence.
                if (c.size() == 0 || c(c.size() - 1) < 1e-6)
                    return std::make_pair(F_alpha, F_beta);

                return extrapolate(c);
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

            return extrapolate(c);
        }
    }
}
