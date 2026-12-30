/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_LINEAR_ALGEBRA_HPP
#define NIEDOIDA_MISC_KIT_LINEAR_ALGEBRA_HPP

/**
 * Linear-algebra helpers on top of Eigen.
 *
 * The decompositions call the same LAPACK drivers, with the same options and
 * workspace sizes, as Armadillo did (niedoida used Armadillo before), so that
 * eigenvectors keep their signs and results stay bit-for-bit comparable.
 * The text writers produce Armadillo's arma_ascii / raw_ascii layouts, so
 * files written by niedoida keep their format.
 */

#include <algorithm>
#include <complex>
#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

#include <Eigen/Dense>
#include <unsupported/Eigen/CXX11/Tensor>

namespace niedoida {
    namespace la {
        using Tensor3 = Eigen::Tensor<double, 3>;

        /// Inclusive index range, usable as a row or column index: Eigen::seq(a, b).
        using Span = decltype(Eigen::seq(Eigen::Index(0), Eigen::Index(0)));

        /**
         * Two-dimensional container of arbitrary objects (column-major), the
         * subset of arma::field that niedoida uses (up to three indices).
         */
        template <typename T>
        class Field {
        public:
            Field() = default;
            explicit Field(std::size_t rows, std::size_t cols = 1, std::size_t slices = 1)
                : m_rows(rows), m_cols(cols), m_slices(slices), m_data(rows * cols * slices) {}

            void resize(std::size_t rows, std::size_t cols = 1, std::size_t slices = 1)
            {
                m_rows = rows;
                m_cols = cols;
                m_slices = slices;
                m_data.assign(rows * cols * slices, T());
            }
            void set_size(std::size_t rows, std::size_t cols = 1, std::size_t slices = 1)
            {
                resize(rows, cols, slices);
            }

            T& operator()(std::size_t i, std::size_t j, std::size_t k = 0)
            {
                return m_data[i + m_rows * (j + m_cols * k)];
            }
            const T& operator()(std::size_t i, std::size_t j, std::size_t k = 0) const
            {
                return m_data[i + m_rows * (j + m_cols * k)];
            }
            T& operator()(std::size_t i) { return m_data[i]; }
            const T& operator()(std::size_t i) const { return m_data[i]; }
            T& operator[](std::size_t i) { return m_data[i]; }
            const T& operator[](std::size_t i) const { return m_data[i]; }

            T& at(std::size_t i, std::size_t j, std::size_t k = 0) { return (*this)(i, j, k); }
            const T& at(std::size_t i, std::size_t j, std::size_t k = 0) const { return (*this)(i, j, k); }
            T& at(std::size_t i) { return m_data.at(i); }
            const T& at(std::size_t i) const { return m_data.at(i); }
            void fill(const T& value) { std::fill(m_data.begin(), m_data.end(), value); }

            std::size_t rows() const { return m_rows; }
            std::size_t cols() const { return m_cols; }
            std::size_t slices() const { return m_slices; }
            std::size_t size() const { return m_data.size(); }

        private:
            std::size_t m_rows = 0, m_cols = 0, m_slices = 0;
            std::vector<T> m_data;
        };
        using CxTensor3 = Eigen::Tensor<std::complex<double>, 3>;

        /**
         * Slice @p k of a rank-3 tensor (column-major, like arma::cube) seen
         * as a matrix, without copying.
         */
        template <typename Scalar>
        Eigen::Map<Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>>
        slice(Eigen::Tensor<Scalar, 3>& t, Eigen::Index k)
        {
            const Eigen::Index r = t.dimension(0), c = t.dimension(1);
            return {t.data() + k * r * c, r, c};
        }

        template <typename Scalar>
        Eigen::Map<const Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>>
        slice(const Eigen::Tensor<Scalar, 3>& t, Eigen::Index k)
        {
            const Eigen::Index r = t.dimension(0), c = t.dimension(1);
            return {t.data() + k * r * c, r, c};
        }

        /// Elements (i, j, 0), (i, j, 1), ... of a rank-3 tensor, as a vector view.
        template <typename Scalar>
        Eigen::Map<Eigen::Matrix<Scalar, Eigen::Dynamic, 1>, 0, Eigen::InnerStride<>>
        tube(Eigen::Tensor<Scalar, 3>& t, Eigen::Index i, Eigen::Index j)
        {
            const Eigen::Index r = t.dimension(0), c = t.dimension(1);
            return {t.data() + i + j * r, t.dimension(2), Eigen::InnerStride<>(r * c)};
        }

        template <typename Scalar>
        Eigen::Map<const Eigen::Matrix<Scalar, Eigen::Dynamic, 1>, 0, Eigen::InnerStride<>>
        tube(const Eigen::Tensor<Scalar, 3>& t, Eigen::Index i, Eigen::Index j)
        {
            const Eigen::Index r = t.dimension(0), c = t.dimension(1);
            return {t.data() + i + j * r, t.dimension(2), Eigen::InnerStride<>(r * c)};
        }

        /**
         * Armadillo's resize(): keeps the elements that fit and sets new
         * elements to zero (Eigen's resize() discards everything).
         */
        template <typename Derived>
        void resize(Eigen::PlainObjectBase<Derived>& x, Eigen::Index rows, Eigen::Index cols)
        {
            x.conservativeResizeLike(Derived::Zero(rows, cols));
        }

        template <typename Derived>
        void resize(Eigen::PlainObjectBase<Derived>& x, Eigen::Index size)
        {
            static_assert(Derived::IsVectorAtCompileTime, "resize(x, n) needs a vector");
            x.conservativeResizeLike(Derived::Zero(size));
        }

        /// A size or index as Eigen::Index.  Eigen::Tensor's constructor,
        /// resize() and operator() take their arguments as a parameter pack
        /// and put them in an array of Eigen::Index with braces, so a
        /// std::size_t argument is a narrowing conversion, which MSVC
        /// rejects.
        template <typename T>
        constexpr Eigen::Index idx(T n)
        {
            return static_cast<Eigen::Index>(n);
        }

        /// Tensor of the given size with all elements set to zero.
        inline Tensor3 zeros(Eigen::Index rows, Eigen::Index cols, Eigen::Index slices)
        {
            Tensor3 t(rows, cols, slices);
            t.setZero();
            return t;
        }

        /**
         * Eigenvalues (ascending) and eigenvectors of a symmetric matrix;
         * only the upper triangle of @p a is read.  LAPACK dsyevd, falling
         * back to dsyev.  Returns false if both fail.
         */
        bool eig_sym(Eigen::VectorXd& eigval,
                     Eigen::MatrixXd& eigvec,
                     const Eigen::MatrixXd& a);

        /// Eigenvalues (ascending) of a symmetric matrix (LAPACK dsyev).
        Eigen::VectorXd eig_sym(const Eigen::MatrixXd& a);

        /// Eigen-decomposition of a general real matrix (LAPACK dgeev).
        bool eig_gen(Eigen::VectorXcd& eigval,
                     Eigen::MatrixXcd& eigvec,
                     const Eigen::MatrixXd& a);

        /// Eigen-decomposition of a general complex matrix (LAPACK zgeev).
        bool eig_gen(Eigen::VectorXcd& eigval,
                     Eigen::MatrixXcd& eigvec,
                     const Eigen::MatrixXcd& a);

        /**
         * Full singular value decomposition A = U diag(S) V^H of a complex
         * matrix (LAPACK zgesdd).  Returns false if it fails.
         */
        bool svd(Eigen::MatrixXcd& u,
                 Eigen::VectorXd& s,
                 Eigen::MatrixXcd& v,
                 const Eigen::MatrixXcd& a);

        /**
         * Thin singular value decomposition A = U diag(S) V^T of a real
         * matrix: only the min(rows, cols) columns of U and V that go with
         * the singular values, which are in descending order.  LAPACK
         * dgesdd, falling back to dgesvd.  Returns false if both fail.
         */
        bool svd_econ(Eigen::MatrixXd& u,
                      Eigen::VectorXd& s,
                      Eigen::MatrixXd& v,
                      const Eigen::MatrixXd& a);

        /**
         * Square root of a symmetric positive semi-definite matrix.
         * Throws std::runtime_error if the matrix has a negative eigenvalue.
         */
        Eigen::MatrixXd sqrtmat_sympd(const Eigen::MatrixXd& a);

        /// Symmetric matrix built from the lower triangle of @p a.
        template <typename Derived>
        Eigen::Matrix<typename Derived::Scalar, Eigen::Dynamic, Eigen::Dynamic>
        symmatl(const Eigen::MatrixBase<Derived>& a)
        {
            return a.template selfadjointView<Eigen::Lower>();
        }

        /// Symmetric matrix built from the upper triangle of @p a.
        template <typename Derived>
        Eigen::Matrix<typename Derived::Scalar, Eigen::Dynamic, Eigen::Dynamic>
        symmatu(const Eigen::MatrixBase<Derived>& a)
        {
            return a.template selfadjointView<Eigen::Upper>();
        }

        /// Cross product of two 3-element vectors of any (also dynamic) size.
        template <typename A, typename B>
        Eigen::Vector3d cross(const Eigen::MatrixBase<A>& a, const Eigen::MatrixBase<B>& b)
        {
            return Eigen::Vector3d(a(0), a(1), a(2)).cross(Eigen::Vector3d(b(0), b(1), b(2)));
        }

        /// Kronecker product.
        Eigen::MatrixXd kron(const Eigen::MatrixXd& a, const Eigen::MatrixXd& b);

        /// Largest singular value (Armadillo's default matrix norm).
        double norm2(const Eigen::MatrixXd& a);

        /**
         * Infinity norm, as Armadillo's norm(x, "inf"): the largest absolute
         * element of a vector, the largest absolute row sum of a matrix.
         */
        template <typename Derived>
        double norm_inf(const Eigen::MatrixBase<Derived>& a)
        {
            if (a.size() == 0)
                return 0.0;
            if (a.rows() == 1 || a.cols() == 1)
                return a.cwiseAbs().maxCoeff();
            return a.cwiseAbs().rowwise().sum().maxCoeff();
        }

        /**
         * 1-norm, as Armadillo's norm(x, 1): the sum of absolute values of a
         * vector, the largest absolute column sum of a matrix.
         */
        template <typename Derived>
        double norm1(const Eigen::MatrixBase<Derived>& a)
        {
            if (a.size() == 0)
                return 0.0;
            if (a.rows() == 1 || a.cols() == 1)
                return a.cwiseAbs().sum();
            return a.cwiseAbs().colwise().sum().maxCoeff();
        }

        /// [a b]; an empty operand is ignored, as in Armadillo.
        template <typename A, typename B>
        Eigen::Matrix<typename A::Scalar, Eigen::Dynamic, Eigen::Dynamic>
        join_rows(const Eigen::MatrixBase<A>& a, const Eigen::MatrixBase<B>& b)
        {
            using M = Eigen::Matrix<typename A::Scalar, Eigen::Dynamic, Eigen::Dynamic>;
            if (a.size() == 0)
                return M(b);
            if (b.size() == 0)
                return M(a);
            M out(a.rows(), a.cols() + b.cols());
            out << a, b;
            return out;
        }

        /// [a; b]; an empty operand is ignored, as in Armadillo.
        template <typename A, typename B>
        Eigen::Matrix<typename A::Scalar, Eigen::Dynamic, Eigen::Dynamic>
        join_cols(const Eigen::MatrixBase<A>& a, const Eigen::MatrixBase<B>& b)
        {
            using M = Eigen::Matrix<typename A::Scalar, Eigen::Dynamic, Eigen::Dynamic>;
            if (a.size() == 0)
                return M(b);
            if (b.size() == 0)
                return M(a);
            M out(a.rows() + b.rows(), a.cols());
            out << a, b;
            return out;
        }

        /// Appends matrix @p m as a new last slice of @p t.
        template <typename Scalar, typename Derived>
        void append_slice(Eigen::Tensor<Scalar, 3>& t, const Eigen::MatrixBase<Derived>& m)
        {
            const Eigen::Index n = t.dimension(2);
            Eigen::Tensor<Scalar, 3> out(m.rows(), m.cols(), n + 1);
            if (n > 0)
                std::copy(t.data(), t.data() + t.size(), out.data());
            slice(out, n) = m;
            t = std::move(out);
        }

        /// Writes in Armadillo's arma_ascii layout (header, size, values).
        void save_arma_ascii(const Eigen::MatrixXd& m, std::ostream& os);
        bool save_arma_ascii(const Eigen::MatrixXd& m, const std::string& path);
        void save_arma_ascii(const Tensor3& t, std::ostream& os);
        bool save_arma_ascii(const Tensor3& t, const std::string& path);

        /// Writes in Armadillo's raw_ascii layout (values only).
        void save_raw_ascii(const Eigen::MatrixXd& m, std::ostream& os);
        bool save_raw_ascii(const Eigen::MatrixXd& m, const std::string& path);
    }
}

#endif
