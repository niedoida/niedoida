/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "symmetry_kit/symmetry_operation_info.hpp"

#include "symmetry_kit/rotation_matrix.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    boost::rational<unsigned> farey(double x, unsigned n = 16)
    {
        unsigned a = 0, b = 1;
        unsigned c = 1, d = 1;

        while (b <= n && d <= n) {
            const double mediant = static_cast<double>(a + c) / (b + d);
            if (x == mediant) {
                if (b + d <= n)
                    return boost::rational<unsigned>(a + c, b + d);
                else if (d > b)
                    return boost::rational<unsigned>(c, d);
                else
                    return boost::rational<unsigned>(a, b);
            } else if (x > mediant) {
                a = a + c;
                b = b + d;
            } else {
                c = a + c;
                d = b + d;
            }
        }

        if (b > n)
            return boost::rational<unsigned>(c, d);
        else
            return boost::rational<unsigned>(a, b);
    }

    // The cosines are clamped: rounding can take them out of [-1, 1] (by
    // 1e-16 for a C2), and with -ffast-math std::isnan cannot be relied on
    // to catch the NaN acos would return.
    unsigned proper_axis_fold(double trace)
    {
        const double theta = std::acos(std::clamp((trace - 1.) / 2., -1., 1.));
        if (std::abs(theta) < 0.001)
            return 1;
        else {
            return farey(theta / (2 * M_PI)).denominator();
        }
    }

    unsigned improper_axis_fold(double trace)
    {
        const double theta = std::acos(std::clamp((trace + 1.) / 2., -1., 1.));
        if (std::abs(theta) < 0.001)
            return 1;
        else {
            return farey(theta / (2 * M_PI)).denominator();
        }
    }

    Eigen::VectorXd axis_direction(const Eigen::MatrixXd& R)
    {
        const double d = R.determinant();
        Eigen::VectorXcd eigen_values;
        Eigen::MatrixXcd eigen_vectors;
        la::eig_gen(eigen_values, eigen_vectors, R);

        for (unsigned i = 0; i < eigen_values.rows(); ++i)
            if (std::abs(eigen_values(i).real() - d) < 1e-3 &&
                std::abs(eigen_values(i).imag()) < 1e-3)
                return eigen_vectors.col(i).real();

        throw std::runtime_error(
            "axis_direction: matrix has no eigenvalue equal to its determinant");
    }
}

namespace niedoida {
    namespace symmetry {

        SymmetryOperationInfo::SymmetryOperationInfo(const Eigen::MatrixXd& R) :
            _is_proper(R.determinant() > 0),
            _direction(axis_direction(R))
        {
            const Eigen::Vector3d x{{1, 0, 0}};
            const Eigen::Vector3d y{{0, 1, 0}};
            const Eigen::Vector3d z{{0, 0, 1}};

            if (la::norm_inf(R - Eigen::MatrixXd::Identity(3, 3)) < 1e-3) {
                _direction = z;
                _fold = boost::rational<unsigned>(1, 1);
                _label = "C1";
            } else if (la::norm_inf(R + Eigen::MatrixXd::Identity(3, 3)) <
                       1e-3) {
                _direction = z;
                _fold = boost::rational<unsigned>(1, 2);
                _label = "i";
            } else {
                const unsigned f = _is_proper
                                       ? proper_axis_fold(R.trace())
                                       : improper_axis_fold(R.trace());
                if (f > 1) {
                    const Eigen::MatrixXd A = rotation_matrix((_is_proper ? 1 : -1) *
                                                            static_cast<int>(f),
                                                        _direction);
                    Eigen::MatrixXd B = A;

                    for (unsigned i = 1; i < 2 * f; ++i) {
                        if (la::norm_inf(R - B) < 1e-3) {
                            _fold = boost::rational<unsigned>(i, f);
                            break;
                        }
                        B *= A;
                    }
                }

                _label = _is_proper ? "C" : "S";

                _label += std::to_string(_fold.denominator());
                if (_fold.numerator() > 1)
                    _label += '^' + std::to_string(_fold.numerator());

                if (!_is_proper && _fold.denominator() == 1) {
                    if (la::norm2(la::cross(_direction, z)) < 1e-3)
                        _label += "h";
                    else if (la::norm2(la::cross(_direction, x)) < 1e-3)
                        _label += "vyz";
                    else if (la::norm2(la::cross(_direction, y)) < 1e-3)
                        _label += "vxz";
                    else if (std::abs(_direction.cwiseProduct(z).sum()) < 1e-3)
                        _label += 'd';
                } else {
                    if (std::abs(_direction.cwiseProduct(x).sum() - 1) < 1e-3)
                        _label += "x";
                    else if (std::abs(_direction.cwiseProduct(y).sum() - 1) < 1e-3)
                        _label += "y";
                    else if (std::abs(_direction.cwiseProduct(z).sum() - 1) < 1e-3)
                        _label += "z";
                }
            }
        }
    }
}
