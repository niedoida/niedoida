/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/linear_algebra.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <ios>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <vector>

// With EIGEN_USE_LAPACKE Eigen includes its own copy of lapacke.h, which
// declares the routines used below.
#ifndef EIGEN_USE_LAPACKE
#    error "niedoida must be built with EIGEN_USE_LAPACKE"
#endif

namespace niedoida {
    namespace la {
        namespace {
            lapack_int to_int(Eigen::Index n) { return static_cast<lapack_int>(n); }

            // LAPACKE's complex type is layout-compatible with std::complex
            lapack_complex_double* cx(std::complex<double>* p)
            {
                return reinterpret_cast<lapack_complex_double*>(p);
            }

            // values-only or fallback path: LAPACK dsyev with Armadillo's
            // workspace size
            bool dsyev(char jobz, Eigen::VectorXd& w, Eigen::MatrixXd& a)
            {
                const lapack_int n = to_int(a.rows());
                w.resize(a.rows());
                std::vector<double> work(static_cast<std::size_t>((64 + 2) * n));
                const lapack_int info = LAPACKE_dsyev_work(
                    LAPACK_COL_MAJOR, jobz, 'U', n, a.data(), n, w.data(),
                    work.data(), to_int(static_cast<Eigen::Index>(work.size())));
                return info == 0;
            }

            // stream setup used by Armadillo's text writers
            struct ArmaStream {
                std::ostream& os;
                std::ios::fmtflags flags;
                std::streamsize precision;
                char fill;

                explicit ArmaStream(std::ostream& o)
                    : os(o), flags(o.flags()), precision(o.precision()), fill(o.fill())
                {
                    os.unsetf(std::ios::fixed);
                    os.setf(std::ios::scientific);
                    os.fill(' ');
                    os.precision(16);
                }

                ~ArmaStream()
                {
                    os.flags(flags);
                    os.precision(precision);
                    os.fill(fill);
                }

                void element(double x)
                {
                    os.put(' ');
                    os.width(24);
                    if (std::isfinite(x))
                        os << x;
                    else
                        os << (std::isinf(x) ? (x <= 0 ? "-inf" : "inf") : "nan");
                }
            };

            template <typename Write>
            bool to_file(const std::string& path, Write write)
            {
                std::ofstream f(path);
                if (!f)
                    return false;
                write(f);
                return f.good();
            }
        }

        bool eig_sym(Eigen::VectorXd& eigval,
                     Eigen::MatrixXd& eigvec,
                     const Eigen::MatrixXd& a)
        {
            if (a.rows() != a.cols())
                throw std::invalid_argument("eig_sym(): given matrix must be square sized");

            eigvec = a;
            if (eigvec.size() == 0) {
                eigval.resize(0);
                return true;
            }

            const lapack_int n = to_int(a.rows());
            eigval.resize(a.rows());

            // divide and conquer (dsyevd), as Armadillo's default "dc" method
            const lapack_int info = LAPACKE_dsyevd(
                LAPACK_COL_MAJOR, 'V', 'U', n, eigvec.data(), n, eigval.data());
            if (info == 0)
                return true;

            // fall back to the standard algorithm, as Armadillo does
            eigvec = a;
            return dsyev('V', eigval, eigvec);
        }

        Eigen::VectorXd eig_sym(const Eigen::MatrixXd& a)
        {
            if (a.rows() != a.cols())
                throw std::invalid_argument("eig_sym(): given matrix must be square sized");

            Eigen::MatrixXd tmp = a;
            Eigen::VectorXd w;
            if (!dsyev('N', w, tmp))
                throw std::runtime_error("eig_sym(): decomposition failed");
            return w;
        }

        bool eig_gen(Eigen::VectorXcd& eigval,
                     Eigen::MatrixXcd& eigvec,
                     const Eigen::MatrixXd& a)
        {
            if (a.rows() != a.cols())
                throw std::invalid_argument("eig_gen(): given matrix must be square sized");

            const Eigen::Index n = a.rows();
            eigval.resize(n);
            eigvec.resize(n, n);
            if (n == 0)
                return true;

            Eigen::MatrixXd x = a, vr(n, n);
            Eigen::VectorXd wr(n), wi(n);
            double vl = 0;
            std::vector<double> work(static_cast<std::size_t>(64 * n));
            const lapack_int info = LAPACKE_dgeev_work(
                LAPACK_COL_MAJOR, 'N', 'V', to_int(n), x.data(), to_int(n),
                wr.data(), wi.data(), &vl, 1, vr.data(), to_int(n),
                work.data(), to_int(static_cast<Eigen::Index>(work.size())));
            if (info != 0)
                return false;

            for (Eigen::Index i = 0; i < n; ++i)
                eigval(i) = {wr(i), wi(i)};

            // complex-conjugate pairs are stored as (re, im) column pairs
            for (Eigen::Index j = 0; j < n; ++j) {
                if (j < n - 1 && eigval(j) == std::conj(eigval(j + 1))) {
                    for (Eigen::Index i = 0; i < n; ++i) {
                        eigvec(i, j) = {vr(i, j), vr(i, j + 1)};
                        eigvec(i, j + 1) = {vr(i, j), -vr(i, j + 1)};
                    }
                    ++j;
                } else {
                    for (Eigen::Index i = 0; i < n; ++i)
                        eigvec(i, j) = {vr(i, j), 0.0};
                }
            }
            return true;
        }

        bool eig_gen(Eigen::VectorXcd& eigval,
                     Eigen::MatrixXcd& eigvec,
                     const Eigen::MatrixXcd& a)
        {
            if (a.rows() != a.cols())
                throw std::invalid_argument("eig_gen(): given matrix must be square sized");

            const Eigen::Index n = a.rows();
            eigval.resize(n);
            eigvec.resize(n, n);
            if (n == 0)
                return true;

            Eigen::MatrixXcd x = a;
            std::complex<double> vl = 0;
            std::vector<std::complex<double>> work(static_cast<std::size_t>(64 * n));
            std::vector<double> rwork(static_cast<std::size_t>(2 * n));
            const lapack_int info = LAPACKE_zgeev_work(
                LAPACK_COL_MAJOR, 'N', 'V', to_int(n), cx(x.data()), to_int(n),
                cx(eigval.data()), cx(&vl), 1, cx(eigvec.data()), to_int(n),
                cx(work.data()), to_int(static_cast<Eigen::Index>(work.size())),
                rwork.data());
            return info == 0;
        }

        bool svd(Eigen::MatrixXcd& u,
                 Eigen::VectorXd& s,
                 Eigen::MatrixXcd& v,
                 const Eigen::MatrixXcd& a)
        {
            const Eigen::Index m = a.rows(), n = a.cols();
            if (a.size() == 0) {
                u = Eigen::MatrixXcd::Identity(m, m);
                s.resize(0);
                v = Eigen::MatrixXcd::Identity(n, n);
                return true;
            }

            Eigen::MatrixXcd x = a, vt(n, n);
            u.resize(m, m);
            const Eigen::Index min_mn = std::min(m, n), max_mn = std::max(m, n);
            s.resize(min_mn);

            // workspace sizes as in Armadillo's auxlib::svd_dc
            const Eigen::Index lwork_min = min_mn * min_mn + 2 * min_mn + max_mn;
            const Eigen::Index lrwork =
                min_mn * std::max(5 * min_mn + 7, 2 * max_mn + 2 * min_mn + 1);
            std::vector<double> rwork(static_cast<std::size_t>(lrwork));
            std::vector<lapack_int> iwork(static_cast<std::size_t>(8 * min_mn));

            Eigen::Index lwork_proposed = 0;
            if (a.size() >= 256) {
                std::complex<double> query[2] = {};
                const lapack_int info = LAPACKE_zgesdd_work(
                    LAPACK_COL_MAJOR, 'A', to_int(m), to_int(n), cx(x.data()), to_int(m),
                    s.data(), cx(u.data()), to_int(m), cx(vt.data()), to_int(n),
                    cx(query), -1, rwork.data(), iwork.data());
                if (info != 0)
                    return false;
                lwork_proposed = static_cast<Eigen::Index>(query[0].real());
            }
            const Eigen::Index lwork = std::max(lwork_proposed, lwork_min);
            std::vector<std::complex<double>> work(static_cast<std::size_t>(lwork));
            const lapack_int info = LAPACKE_zgesdd_work(
                LAPACK_COL_MAJOR, 'A', to_int(m), to_int(n), cx(x.data()), to_int(m),
                s.data(), cx(u.data()), to_int(m), cx(vt.data()), to_int(n),
                cx(work.data()), to_int(lwork), rwork.data(), iwork.data());
            if (info != 0)
                return false;
            v = vt.adjoint();
            return true;
        }

        bool svd_econ(Eigen::MatrixXd& u,
                      Eigen::VectorXd& s,
                      Eigen::MatrixXd& v,
                      const Eigen::MatrixXd& a)
        {
            const Eigen::Index m = a.rows(), n = a.cols(), k = std::min(m, n);
            u.resize(m, k);
            s.resize(k);
            v.resize(n, k);
            if (k == 0)
                return true;

            Eigen::MatrixXd x = a, vt(k, n);
            lapack_int info = LAPACKE_dgesdd(
                LAPACK_COL_MAJOR, 'S', to_int(m), to_int(n), x.data(), to_int(m),
                s.data(), u.data(), to_int(m), vt.data(), to_int(k));
            if (info != 0) {
                x = a;
                Eigen::VectorXd superdiagonal(k);
                info = LAPACKE_dgesvd(
                    LAPACK_COL_MAJOR, 'S', 'S', to_int(m), to_int(n), x.data(),
                    to_int(m), s.data(), u.data(), to_int(m), vt.data(),
                    to_int(k), superdiagonal.data());
            }
            v = vt.transpose();
            return info == 0;
        }

        Eigen::MatrixXd sqrtmat_sympd(const Eigen::MatrixXd& a)
        {
            if (a.rows() != a.cols())
                throw std::invalid_argument("sqrtmat_sympd(): given matrix must be square sized");

            const Eigen::Index n = a.rows();

            // diagonal matrices are handled element-wise, as in Armadillo
            const bool is_diagonal =
                (a - Eigen::MatrixXd(a.diagonal().asDiagonal())).cwiseAbs().maxCoeff() == 0.0;
            if (n == 0 || is_diagonal) {
                Eigen::MatrixXd out = a;
                for (Eigen::Index i = 0; i < n; ++i) {
                    if (out(i, i) < 0)
                        throw std::runtime_error("sqrtmat_sympd(): transformation failed");
                    out(i, i) = std::sqrt(out(i, i));
                }
                return out;
            }

            Eigen::VectorXd eigval;
            Eigen::MatrixXd eigvec;
            if (!eig_sym(eigval, eigvec, a) || (eigval.array() < 0).any())
                throw std::runtime_error("sqrtmat_sympd(): transformation failed");

            return eigvec * eigval.cwiseSqrt().asDiagonal() * eigvec.transpose();
        }

        Eigen::MatrixXd kron(const Eigen::MatrixXd& a, const Eigen::MatrixXd& b)
        {
            Eigen::MatrixXd out(a.rows() * b.rows(), a.cols() * b.cols());
            for (Eigen::Index j = 0; j < a.cols(); ++j)
                for (Eigen::Index i = 0; i < a.rows(); ++i)
                    out.block(i * b.rows(), j * b.cols(), b.rows(), b.cols()) = a(i, j) * b;
            return out;
        }

        double norm2(const Eigen::MatrixXd& a)
        {
            if (a.size() == 0)
                return 0.0;
            if (a.rows() == 1 || a.cols() == 1)
                return a.norm();
            Eigen::JacobiSVD<Eigen::MatrixXd> svd(a);
            return svd.singularValues()(0);
        }

        void save_arma_ascii(const Eigen::MatrixXd& m, std::ostream& os)
        {
            os << "ARMA_MAT_TXT_FN008" << '\n';
            os << m.rows() << ' ' << m.cols() << '\n';
            ArmaStream s(os);
            for (Eigen::Index i = 0; i < m.rows(); ++i) {
                for (Eigen::Index j = 0; j < m.cols(); ++j)
                    s.element(m(i, j));
                os.put('\n');
            }
        }

        bool save_arma_ascii(const Eigen::MatrixXd& m, const std::string& path)
        {
            return to_file(path, [&m](std::ostream& f) { save_arma_ascii(m, f); });
        }

        void save_arma_ascii(const Tensor3& t, std::ostream& os)
        {
            os << "ARMA_CUB_TXT_FN008" << '\n';
            os << t.dimension(0) << ' ' << t.dimension(1) << ' ' << t.dimension(2) << '\n';
            ArmaStream s(os);
            for (Eigen::Index k = 0; k < t.dimension(2); ++k)
                for (Eigen::Index i = 0; i < t.dimension(0); ++i) {
                    for (Eigen::Index j = 0; j < t.dimension(1); ++j)
                        s.element(t(i, j, k));
                    os.put('\n');
                }
        }

        bool save_arma_ascii(const Tensor3& t, const std::string& path)
        {
            return to_file(path, [&t](std::ostream& f) { save_arma_ascii(t, f); });
        }

        void save_raw_ascii(const Eigen::MatrixXd& m, std::ostream& os)
        {
            ArmaStream s(os);
            for (Eigen::Index i = 0; i < m.rows(); ++i) {
                for (Eigen::Index j = 0; j < m.cols(); ++j)
                    s.element(m(i, j));
                os.put('\n');
            }
        }

        bool save_raw_ascii(const Eigen::MatrixXd& m, const std::string& path)
        {
            return to_file(path, [&m](std::ostream& f) { save_raw_ascii(m, f); });
        }
    }
}
