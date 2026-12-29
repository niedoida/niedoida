/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/double_excitations.hpp"

#include <cassert>

namespace niedoida {
    namespace td {
        std::optional<std::pair<Eigen::Index, double>>
        main_state(const Eigen::VectorXd& weights)
        {
            if (weights.sum() < 0.5)
                return std::nullopt;

            Eigen::Index n = 0;
            const double weight = weights.maxCoeff(&n);

            return std::make_pair(n, weight);
        }

        DoublesBorder::DoublesBorder(
            const std::vector<DoubleExcitation>& doubles, bool subtraction) :
            m_doubles(doubles), m_subtraction(subtraction)
        {
            assert(!doubles.empty());

            const Eigen::Index no_doubles = Eigen::Index(doubles.size());

            m_couplings.resize(doubles.front().couplings.size(), no_doubles);
            m_energies.resize(no_doubles);

            for (Eigen::Index k = 0; k < no_doubles; ++k) {
                m_couplings.col(k) = doubles[std::size_t(k)].couplings;
                m_energies(k) = doubles[std::size_t(k)].energy;
            }

            assert(!subtraction || m_energies.minCoeff() > 0);
        }

        Eigen::MatrixXd
        DoublesBorder::singles_part(const Eigen::MatrixXd& b) const
        {
            return b.topRows(m_couplings.rows());
        }

        Eigen::MatrixXd
        DoublesBorder::doubles_part(const Eigen::MatrixXd& b) const
        {
            return b.bottomRows(m_couplings.cols());
        }

        Eigen::MatrixXd DoublesBorder::product(const Eigen::MatrixXd& sb,
                                               const Eigen::MatrixXd& b) const
        {
            Eigen::MatrixXd d = doubles_part(b);
            const Eigen::MatrixXd ed =
                m_couplings.transpose() * singles_part(b) +
                m_energies.asDiagonal() * d;

            // H d + H E^-1 H^T s = H E^-1 (H^T s + E d)
            if (m_subtraction)
                d = m_energies.cwiseInverse().asDiagonal() * ed;

            Eigen::MatrixXd r(b.rows(), b.cols());
            r << sb + m_couplings * d, ed;

            return r;
        }

        Eigen::VectorXd
        DoublesBorder::diagonal(const Eigen::VectorXd& s_diagonal) const
        {
            Eigen::VectorXd r(s_diagonal.size() + m_energies.size());
            r << s_diagonal, m_energies;

            if (m_subtraction)
                r.head(s_diagonal.size()) +=
                    m_couplings.cwiseAbs2() * m_energies.cwiseInverse();

            return r;
        }

        DoublesBorder::Derivatives
        DoublesBorder::derivatives(const Eigen::VectorXd& b) const
        {
            const Eigen::VectorXd s = singles_part(b);
            const Eigen::VectorXd d = doubles_part(b);

            // s^T S s + 2 s^T H d + d^T E d
            Derivatives r = {2 * s * d.transpose(), d.cwiseAbs2()};

            // + s^T H E^-1 H^T s
            if (m_subtraction) {
                const Eigen::VectorXd q =
                    (m_couplings.transpose() * s).cwiseQuotient(m_energies);
                r.couplings += 2 * s * q.transpose();
                r.energies -= q.cwiseAbs2();
            }

            return r;
        }

        std::vector<std::size_t>
        DoublesBorder::irreps(const std::vector<std::size_t>& s_irreps) const
        {
            std::vector<std::size_t> r = s_irreps;
            if (!r.empty())
                for (const DoubleExcitation& d : m_doubles)
                    r.push_back(d.irrep);
            return r;
        }

        Eigen::MatrixXd
        DoublesBorder::starting_vectors(const Eigen::MatrixXd& v) const
        {
            const Eigen::Index no_doubles = m_energies.size();

            Eigen::MatrixXd r = Eigen::MatrixXd::Zero(v.rows() + no_doubles,
                                                      v.cols() + no_doubles);
            r.topLeftCorner(v.rows(), v.cols()) = v;
            r.bottomRightCorner(no_doubles, no_doubles).setIdentity();

            return r;
        }
    }
}
