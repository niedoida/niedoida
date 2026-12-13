/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "symmetry_kit/decomposition.hpp"

#include <cassert>

#include <list>

#include "io_kit/log.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace symmetry {
        /*
         * The constructor making the trivial unity decomposition (ie. id=id)
         * in space of given dimension.
         */
        Decomposition::Decomposition(unsigned dim) :
            _m_projections(dim, dim, 1),
            _m_dim(dim)
        {
            la::slice(_m_projections, 0) = Eigen::MatrixXcd::Identity(dim, dim);
        }

        Decomposition::Decomposition(const Decomposition& d1,
                                     const Decomposition& d2) :
            _m_projections(d1._m_dim, d1._m_dim, 0),
            _m_dim(d1._m_dim)
        {
            assert(d1._m_dim == d2._m_dim);

            for (Eigen::Index i = 0; i < d1._m_projections.dimension(2); ++i)
                for (Eigen::Index j = 0; j < d2._m_projections.dimension(2); ++j) {
                    const Eigen::MatrixXcd p1p2 = la::slice(d1._m_projections, i) *
                                                  la::slice(d2._m_projections, j);
                    if (std::abs(p1p2.trace()) > 1e-6)
                        la::append_slice(_m_projections, p1p2);
                }
        }

        /*
         * Unity decomposition being the intersection of many given
         * decompositions.
         */
        Decomposition::Decomposition(
            const std::vector<Decomposition>& decompositions)
        {
            assert(!decompositions.empty());
            *this = Decomposition(decompositions.front()._m_dim);
            for (const Decomposition& d : decompositions)
                *this = Decomposition(*this, d);
        }

        /*
         * Unity decomposition which reflects a matrix spectral decomposition.
         * The matrix is specified by its eigenvalues and eigenvectors. The
         * threshold is a numeric parameter determining whether or not the two
         * eigenvalues are considered the same.
         */
        Decomposition::Decomposition(const Eigen::VectorXd& eig_vals,
                                     const Eigen::MatrixXcd& eig_vecs,
                                     double threshold) :
            _m_projections(eig_vecs.rows(), eig_vecs.rows(), 0),
            _m_dim(eig_vecs.rows())
        {
            std::list<unsigned> elements;
            for (unsigned i = 0; i < eig_vecs.cols(); i++)
                elements.push_back(i);
            while (!elements.empty()) {
                Eigen::MatrixXd projectionDiag =
                    Eigen::MatrixXd::Zero(_m_dim, _m_dim);
                const double eigVal = eig_vals(*(elements.begin()));
                for (std::list<unsigned>::iterator it = elements.begin();
                     it != elements.end();)
                    if (std::abs(eig_vals(*it) - eigVal) < 1e-4) {
                        projectionDiag(*it, *it) = 1;
                        it = elements.erase(it);
                    } else
                        it++;
                const Eigen::MatrixXcd projection =
                    eig_vecs * projectionDiag * eig_vecs.adjoint();
                la::append_slice(_m_projections, projection);
            }
        }

        /*
         * Unity decomposition which reflects a matrix SVD. The matrix is given
         * explicitly. The threshold is a numeric parameter determining whether
         * or not the two singular values are considered the same.
         */
        Decomposition::Decomposition(const Eigen::MatrixXcd& M, double threshold)
        {
            assert(M.rows() == M.cols());

            Eigen::MatrixXcd U, V;
            Eigen::VectorXd sing_vals;
            la::svd(U, sing_vals, V, M);
            *this = Decomposition(sing_vals, V, threshold);
        }

        /*
         * The function return the base that made up by common eigenvectors for
         * all the decomposition projection operators. (The projection operators
         * may either annihilate the basis vector or leave unchanged, in other
         * words the two possible eigenvalues are 0 and 1).
         */
        Eigen::MatrixXcd Decomposition::get_basis() const
        {
            Eigen::MatrixXcd basis;

            for (Eigen::Index k = 0; k < _m_projections.dimension(2); ++k) {
                const Eigen::MatrixXcd projection = la::slice(_m_projections, k);
                Eigen::VectorXcd eigVals;
                Eigen::MatrixXcd beta;
                la::eig_gen(eigVals, beta, projection);
                for (unsigned i = 0; i < eigVals.size(); i++)
                    if (std::abs(eigVals(i) - 1.0) < 1e-6)
                        basis = la::join_rows(basis, beta.col(i));
                    else if (std::abs(eigVals(i)) > 1e-6)
                        throw std::logic_error(
                            "Internal error: the projection operator has an "
                            "eigenvalue other than 0 or 1.: " +
                            std::to_string(std::real(eigVals(i))) + " " +
                            std::to_string(std::imag(eigVals(i))) + "i.");
            }

            return basis;
        }

        Decomposition common_svn(const std::vector<Eigen::MatrixXcd>& Ms)
        {
            std::vector<Decomposition> decompositions;
            for (Eigen::MatrixXcd M : Ms)
                decompositions.push_back(Decomposition(M));
            return Decomposition(decompositions);
        }

        Decomposition _eig_gen(const Eigen::MatrixXcd& M)
        {
            const int dim = M.rows();
            const Eigen::MatrixXcd unity_matrix = Eigen::MatrixXcd::Identity(dim, dim);
            const std::vector<Eigen::MatrixXcd> Ms = {M,
                                                  M + 1 * unity_matrix,
                                                  M + std::complex<double>(0, 1) *
                                                          unity_matrix};
            return common_svn(Ms);
        }

        std::complex<double> determine_eigen_val(const Eigen::MatrixXcd& M,
                                            const Eigen::VectorXcd& v,
                                            double threshold)
        {
            assert(M.rows() == M.cols());
            assert(M.cols() == v.rows());

            const int dim = M.rows();
            const Eigen::VectorXcd res = M * v;
            const Eigen::VectorXcd lambdas = res.cwiseQuotient(v);
            std::complex<double> lambda_numerator;
            int lambda_denominator = 0;
            for (int i = 0; i < dim; i++)
                if (std::abs(v(i)) > threshold) {
                    lambda_numerator += lambdas(i);
                    lambda_denominator++;
                }

            const std::complex<double> lambda =
                lambda_numerator / double(lambda_denominator);

            if ((res - lambda * v).norm() > threshold)
                throw NotEigenVectorError();

            return lambda;
        }

        Decomposition eig_gen(const Eigen::MatrixXcd& M)
        {
            const Decomposition decomposition = _eig_gen(M);

            // If basis_vec is not an eigenvector than
            // determine_eigen_val function throws an exception.
            const Eigen::MatrixXcd basis = decomposition.get_basis();
            for (Eigen::Index j = 0; j < basis.cols(); ++j)
                determine_eigen_val(M, basis.col(j), 1e-5);

            return decomposition;
        }

        Decomposition common_eig_gen(const la::CxTensor3& Ms)
        {
            std::vector<Decomposition> decompositions;

            for (Eigen::Index k = 0; k < Ms.dimension(2); ++k)
                decompositions.push_back(eig_gen(la::slice(Ms, k)));

            return Decomposition(decompositions);
        }

        const char* NotEigenVectorError::what() const noexcept
        {
            return "The tested vector is not an eigen vector.";
        }
    }
}
