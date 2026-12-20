/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_BLACKBOX_HPP
#define NIEDOIDA_MISC_KIT_BLACKBOX_HPP

#include <functional>
#include <stdexcept>
#include <string>

#include <Eigen/Dense>

namespace niedoida {
    namespace misc {
        /*
         * @brief Diagonalize a symmetric, positive definite matrix.
         *
         */
        unsigned davidson_liu_diagonalize(
            std::function<
                Eigen::VectorXd(
                    const Eigen::VectorXd&)> ax,
            const Eigen::VectorXd& a_diagonal,
            const Eigen::MatrixXd& v_0,
            unsigned k_min,
            unsigned k_max,
            Eigen::VectorXd& lambda,
            Eigen::MatrixXd& X,
            unsigned iter_max = 10,
            double eps = 1e-10);

        /*
         * @brief Diagonalize a symmetric, positive definite matrix.
         *
         */
        unsigned davidson_liu_diagonalize(
            std::function<
                Eigen::MatrixXd(
                    const Eigen::MatrixXd&)> ax,
            const Eigen::VectorXd& a_diagonal,
            const Eigen::MatrixXd& v_0,
            unsigned k_min,
            unsigned k_max,
            Eigen::VectorXd& lambda,
            Eigen::MatrixXd& X,
            unsigned iter_max = 10,
            double eps = 1e-10);

        /*
         * @brief Thrown by davidson_rpa when A + B or A - B is not positive
         * definite, i.e. the reference state is unstable.
         */
        class RPAInstability: public std::runtime_error {
        public:
            RPAInstability(const std::string& what, bool a_plus_b):
                std::runtime_error(what), m_a_plus_b(a_plus_b) {}

            // true if A + B is not positive definite, false if A - B is not
            bool a_plus_b() const { return m_a_plus_b; }

        private:
            bool m_a_plus_b;
        };

        /*
         * @brief The lowest roots of the RPA (Casida) eigenproblem
         *
         *     [ A  B ] [X]       [ 1  0 ] [X]
         *     [ B  A ] [Y] = w   [ 0 -1 ] [Y]
         *
         * for real symmetric A and B with A + B and A - B positive
         * definite, by the Davidson method of Stratmann, Scuseria and Frisch
         * (J. Chem. Phys. 109, 8218 (1998)).  X + Y and X - Y are expanded in
         * one orthonormal subspace V; with M+- = V^T (A +- B) V and the
         * Cholesky factor M- = L L^T, the subspace problem is the symmetric
         * eigenproblem L^T M+ L z = w^2 z.
         *
         * @param apb_amb computes (A + B) V and (A - B) V for the columns of V
         * @param a_diagonal approximation of the diagonal of A and of
         *        A +- B (orbital energy differences), for the preconditioner
         * @param v_0 starting vectors, at least k_max of them
         * @param k_min number of roots that must converge
         * @param k_max number of roots followed
         * @param omega the k_max lowest w
         * @param X, Y their amplitudes, normalized to (X + Y)^T (X - Y) = 1
         * @param eps convergence threshold on the norm of the residual,
         *        sqrt((|R+|^2 + |R-|^2) / 2) with R+ = (A + B)(X + Y) -
         *        w (X - Y) and R- = (A - B)(X - Y) - w (X + Y); for B = 0 this
         *        is the residual of the Davidson diagonalization of A
         * @return the number of converged roots (the lowest ones, at most
         *         k_min)
         * @throws RPAInstability if A + B or A - B is not positive definite
         *         on the subspace
         */
        unsigned davidson_rpa(
            std::function<void(const Eigen::MatrixXd&,
                               Eigen::MatrixXd&,
                               Eigen::MatrixXd&)> apb_amb,
            const Eigen::VectorXd& a_diagonal,
            const Eigen::MatrixXd& v_0,
            unsigned k_min,
            unsigned k_max,
            Eigen::VectorXd& omega,
            Eigen::MatrixXd& X,
            Eigen::MatrixXd& Y,
            unsigned iter_max = 50,
            double eps = 1e-5);
    }
}
#endif
