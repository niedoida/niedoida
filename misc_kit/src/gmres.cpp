/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/gmres.hpp"

#include <Eigen/Sparse>
#include <unsupported/Eigen/IterativeSolvers>

// Eigen's iterative solvers take a matrix-free operator as a class that
// looks to them like a sparse matrix whose product with a vector is
// computed by the user.  The two classes and the two specialisations below
// follow the "Matrix-free solvers" page of Eigen's documentation.

namespace niedoida {
    namespace misc {
        namespace detail {
            class LinearOperator;
        }
    }
}

namespace Eigen {
    namespace internal {
        template <>
        struct traits<niedoida::misc::detail::LinearOperator>
            : public traits<Eigen::SparseMatrix<double>> {};
    }
}

namespace niedoida {
    namespace misc {
        namespace detail {
            class LinearOperator : public Eigen::EigenBase<LinearOperator> {
            public:
                using Scalar = double;
                using RealScalar = double;
                using StorageIndex = int;
                enum {
                    ColsAtCompileTime = Eigen::Dynamic,
                    MaxColsAtCompileTime = Eigen::Dynamic,
                    IsRowMajor = false
                };

                LinearOperator(const LinearMap& apply, Eigen::Index n) :
                    apply(apply), n(n)
                {
                }

                Eigen::Index rows() const { return n; }
                Eigen::Index cols() const { return n; }

                template <typename Rhs>
                Eigen::Product<LinearOperator, Rhs, Eigen::AliasFreeProduct>
                operator*(const Eigen::MatrixBase<Rhs>& x) const
                {
                    return Eigen::Product<LinearOperator,
                                          Rhs,
                                          Eigen::AliasFreeProduct>(*this,
                                                                   x.derived());
                }

                const LinearMap& apply;

            private:
                Eigen::Index n;
            };

            // Preconditioner given by its action, in the form Eigen's
            // iterative solvers expect.
            class FunctionPreconditioner {
            public:
                FunctionPreconditioner() = default;

                template <typename MatrixType>
                FunctionPreconditioner& analyzePattern(const MatrixType&)
                {
                    return *this;
                }

                template <typename MatrixType>
                FunctionPreconditioner& factorize(const MatrixType&)
                {
                    return *this;
                }

                template <typename MatrixType>
                FunctionPreconditioner& compute(const MatrixType&)
                {
                    return *this;
                }

                void set(const LinearMap& apply) { this->apply = &apply; }

                template <typename Rhs>
                Eigen::VectorXd solve(const Rhs& b) const
                {
                    const Eigen::VectorXd x = b;
                    Eigen::VectorXd y(x.size());
                    (*apply)(x, y);
                    return y;
                }

                Eigen::ComputationInfo info() { return Eigen::Success; }

            private:
                const LinearMap* apply = nullptr;
            };
        }
    }
}

namespace Eigen {
    namespace internal {
        template <typename Rhs>
        struct generic_product_impl<niedoida::misc::detail::LinearOperator,
                                    Rhs,
                                    SparseShape,
                                    DenseShape,
                                    GemvProduct>
            : generic_product_impl_base<
                  niedoida::misc::detail::LinearOperator,
                  Rhs,
                  generic_product_impl<niedoida::misc::detail::LinearOperator,
                                       Rhs>> {
            using LinearOperator = niedoida::misc::detail::LinearOperator;
            using Scalar = typename Product<LinearOperator, Rhs>::Scalar;

            // dst += alpha * A rhs
            template <typename Dest>
            static void scaleAndAddTo(Dest& dst,
                                      const LinearOperator& lhs,
                                      const Rhs& rhs,
                                      const Scalar& alpha)
            {
                const Eigen::VectorXd x = rhs;
                Eigen::VectorXd y(lhs.rows());
                lhs.apply(x, y);
                dst.noalias() += alpha * y;
            }
        };
    }
}

namespace niedoida {
    namespace misc {
        std::string to_string(GMRESStatus status)
        {
            switch (status) {
            case GMRESStatus::CONVERGED:
                return "converged";
            case GMRESStatus::NOT_CONVERGED:
                return "not converged";
            case GMRESStatus::NUMERICAL_ISSUE:
                return "numerical issue";
            }
            return "???";
        }

        GMRESResult gmres(const LinearMap& apply_A,
                          const LinearMap& apply_M,
                          const Eigen::VectorXd& b,
                          Eigen::VectorXd& x,
                          const GMRESOptions& options)
        {
            const detail::LinearOperator A(apply_A, b.size());

            Eigen::GMRES<detail::LinearOperator, detail::FunctionPreconditioner>
                solver;
            solver.preconditioner().set(apply_M);
            solver.set_restart(options.restart);
            solver.setTolerance(options.tolerance);
            solver.setMaxIterations(options.max_iterations);
            solver.compute(A);

            const Eigen::VectorXd x0 = x;
            x = solver.solveWithGuess(b, x0);

            GMRESStatus status;
            switch (solver.info()) {
            case Eigen::Success:
                status = GMRESStatus::CONVERGED;
                break;
            case Eigen::NoConvergence:
                status = GMRESStatus::NOT_CONVERGED;
                break;
            default:
                status = GMRESStatus::NUMERICAL_ISSUE;
                break;
            }

            return {status, solver.iterations(), solver.error()};
        }
    }
}
