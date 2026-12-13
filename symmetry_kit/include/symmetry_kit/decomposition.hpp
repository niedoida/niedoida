/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SYMMETRY_KIT_DECOMPOSITION_HPP
#define NIEDOIDA_SYMMETRY_KIT_DECOMPOSITION_HPP

#include <Eigen/Dense>
#include "misc_kit/linear_algebra.hpp"
#include <exception>
#include <vector>

namespace niedoida {
    namespace symmetry {
        class Decomposition {
        public:
            explicit Decomposition(unsigned dim);
            Decomposition(const Decomposition&, const Decomposition&);
            explicit Decomposition(
                const std::vector<Decomposition>& decompositions);
            Decomposition(const Eigen::MatrixXcd& M, double threshold = 1e-5);
            Decomposition(const Eigen::VectorXd& eig_vals,
                          const Eigen::MatrixXcd& eig_vecs,
                          double threshold = 1e-5);

            Eigen::MatrixXcd get_basis() const;

            unsigned get_dim() const { return _m_dim; };

        private:
            la::CxTensor3 _m_projections;
            unsigned _m_dim;
        };

        struct NotEigenVectorError : std::exception {
            const char* what() const noexcept;
        };

        Decomposition common_eig_gen(const la::CxTensor3& Ms);
    }
}

#endif
