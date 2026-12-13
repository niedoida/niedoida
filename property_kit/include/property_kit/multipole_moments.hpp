/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_PROPERTY_KIT_MULTIPOLE_MOMENTS_HPP
#define NIEDOIDA_PROPERTY_KIT_MULTIPOLE_MOMENTS_HPP

#include <Eigen/Dense>
#include <vector>
#include "core_kit/system.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace property {
        class DipoleMoment {
        public:
            DipoleMoment(const DipoleMoment&) = delete;
            DipoleMoment& operator=(const DipoleMoment&) = delete;
            DipoleMoment(
                std::shared_ptr<const core::System> system,
                const std::vector<Eigen::MatrixXd>& dipole_matrices,
                const Eigen::MatrixXd& P);

            const Eigen::VectorXd& nuclear() const;
            const Eigen::VectorXd& electronic() const;
            Eigen::VectorXd total() const;

        private:
            Eigen::VectorXd d_n, d_e;
        };

        class QuadrupoleMoment {
        public:
            QuadrupoleMoment(const QuadrupoleMoment&) = delete;
            QuadrupoleMoment& operator=(const QuadrupoleMoment&) = delete;
            QuadrupoleMoment(
                std::shared_ptr<const core::System> system,
                const la::Field<Eigen::MatrixXd>& dipole_matrices,
                const Eigen::MatrixXd& P);

            const Eigen::MatrixXd& nuclear() const;
            const Eigen::MatrixXd& electronic() const;
            Eigen::MatrixXd total() const;

        private:
            Eigen::MatrixXd q_n, q_e;
        };

        inline
        const Eigen::VectorXd& DipoleMoment::nuclear() const
        {
            return d_n;
        }

        inline
        const Eigen::VectorXd& DipoleMoment::electronic() const
        {
            return d_e;
        }

        inline
        Eigen::VectorXd DipoleMoment::total() const
        {
            return d_n + d_e;
        }

        inline
        const Eigen::MatrixXd& QuadrupoleMoment::nuclear() const
        {
            return q_n;
        }

        inline
        const Eigen::MatrixXd& QuadrupoleMoment::electronic() const
        {
            return q_e;
        }

        inline
        Eigen::MatrixXd QuadrupoleMoment::total() const
        {
            return q_n + q_e;
        }
        
    }
}

#endif
