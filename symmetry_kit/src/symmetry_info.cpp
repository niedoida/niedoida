/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "symmetry_kit/symmetry_info.hpp"

#include "symmetry_kit/rotation_matrix.hpp"
#include "symmetry_kit/symmetry_utils.hpp"

#include <boost/math/quaternion.hpp>

#include <algorithm>
#include <numeric>
#include <cassert>
#include <set>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    using namespace niedoida::symmetry;

    Eigen::Matrix3d inertia(const Eigen::MatrixXd& r, const std::vector<unsigned>& m)
    {
        assert(r.cols() == m.size());

        Eigen::Matrix3d I = Eigen::MatrixXd::Zero(3, 3);

        for (unsigned i = 0; i < r.cols(); ++i) {
            const double x = r(0, i);
            const double y = r(1, i);
            const double z = r(2, i);

            I(0, 0) += m[i] * (y * y + z * z);
            I(1, 1) += m[i] * (x * x + z * z);
            I(2, 2) += m[i] * (x * x + y * y);
            I(0, 1) -= m[i] * x * y;
            I(0, 2) -= m[i] * x * z;
            I(1, 2) -= m[i] * y * z;
        }
        I(1, 0) = I(0, 1);
        I(2, 0) = I(0, 2);
        I(2, 1) = I(1, 2);
        return I;
    }


    Eigen::VectorXd canonic(const Eigen::VectorXd& vec, double tol = 1e-3)
    {
        for (int i = vec.size() - 1; i >= 0; --i) {
            if (std::abs(vec(i)) < tol)
                continue;

            if (vec(i) < 0)
                return -vec;
            else
                return vec;
        }
        return vec;
    }

    struct SymmetryElement {
        Eigen::Vector3d dir;
        int fold;
    };

    struct fp_less {

        explicit fp_less(double eps) : eps(eps) {}



        bool operator()(double lhs, double rhs) const
        {
            if (std::abs(lhs - rhs) < eps)
                return false;

            return lhs < rhs;
        }
        
        double eps;
    };

    struct compare_vecs {

        explicit compare_vecs(double eps) : comp(eps) {}

        bool operator()(const Eigen::VectorXd& lhs, const Eigen::VectorXd& rhs) const
        {
            return std::lexicographical_compare(
                lhs.begin(), lhs.end(), rhs.begin(), rhs.end(), comp);
        }

        fp_less comp;
    };

    struct compare_axes {

        explicit compare_axes(double eps) : vec_compare(eps) {}

        bool operator()(const SymmetryElement& lhs,
                        const SymmetryElement& rhs) const
        {
            if (lhs.fold != rhs.fold) {
                return lhs.fold < rhs.fold;
            }

            return vec_compare(lhs.dir, rhs.dir);
        }

        compare_vecs vec_compare;
    };

    typedef std::set<SymmetryElement, compare_axes> AxisSet;

    bool are_equivalent(const Eigen::MatrixXd& coords_1,
                        const Eigen::MatrixXd& coords_2,
                        const std::vector<unsigned>& q,
                        double tol_dist)
    {
        assert(coords_1.cols() == coords_2.cols());

        const std::size_t n = coords_1.cols();

        for (std::size_t i = 0; i < n; ++i) {
            const Eigen::VectorXd& atom_1 = coords_1.col(i);
            bool flag = false;
            for (std::size_t j = 0; j < n; ++j) {
                const Eigen::VectorXd& atom_2 = coords_2.col(j);
                if ((q[i] == q[j]) &&
                    (la::norm2(atom_1 - atom_2) <= tol_dist))
                    flag = true;
            }
            if (!flag)
                return false;
        }
        return true;
    }

    Eigen::MatrixXd rotate(const Eigen::MatrixXd& coords, const SymmetryElement& axis)
    {
        return rotation_matrix(axis.fold, axis.dir) * coords;
    }

    class UnknownSymmetryGroup : public FiniteSymmetryGroup {
    public:
        UnknownSymmetryGroup(const std::vector<Eigen::MatrixXd>& generators) :
            FiniteSymmetryGroup(generators)
        {
        }

        std::string name() const { return "???"; }
    };

    const FiniteSymmetryGroup& find_finite_group(const AxisSet& elems)
    {
        std::vector<Eigen::MatrixXd> generators;
        for (const auto& e : elems)
            generators.push_back(rotation_matrix(e.fold, e.dir));

        const FiniteSymmetryGroup* result =
            dynamic_cast<const FiniteSymmetryGroup*>(
                &SymmetryGroups::instance().get("C1"));

        UnknownSymmetryGroup unknown(generators);

        const SymmetryGroups& groups = SymmetryGroups::instance();

        for (SymmetryGroups::iterator g = groups.begin(); g != groups.end();
             ++g) {
            if (!g->second->is_finite())
                continue;

            const FiniteSymmetryGroup& fg =
                dynamic_cast<const FiniteSymmetryGroup&>(*(*g).second);

            if (is_subgroup(fg, unknown) && fg.rank() > result->rank()) {
                result = &fg;
            }
        }
        return *result;
    }

    Eigen::MatrixXd align_to_z_axis(Eigen::Vector3d v)
    {
        v = v.normalized();

        const Eigen::Vector3d z{{0.0, 0.0, 1.0}};

        const Eigen::Vector3d x = la::cross(v, z);
        const double s = la::norm2(x);

        if (std::abs(s) < std::numeric_limits<double>::epsilon())
            return (v(2) < 0 ? -1 : 1) * Eigen::MatrixXd::Identity(3, 3);

        const Eigen::MatrixXd xx{
            {0.0, -x(2), x(1)}, {x(2), 0.0, -x(0)}, {-x(1), x(0), 0.0}};

        const double c = v.dot(z);

        return Eigen::MatrixXd::Identity(3, 3) +
               xx * (Eigen::MatrixXd::Identity(3, 3) + xx / (1 + c));
    }

    AxisSet find_proper_elements(const Eigen::MatrixXd& coords,
                                 const std::vector<unsigned>& q,
                                 const SymmetryTolerances& tol)
    {
        const double tol_dist = tol.dist;
        const compare_axes compare_axes(tol.direction);
        AxisSet axes(compare_axes);
        for (int n = 8; n > 1; --n) {
            for (unsigned i = 0; i < coords.cols(); ++i) {
                const Eigen::VectorXd& first = coords.col(i);
                if (la::norm2(first) > tol_dist) {
                    const SymmetryElement axis = {canonic(first.normalized()), n};
                    if (are_equivalent(
                            coords, rotate(coords, axis), q, tol_dist))
                        axes.insert(axis);
                }
                for (unsigned j = i + 1; j < coords.cols(); ++j) {
                    const Eigen::VectorXd& second = coords.col(j);

                    if (la::norm2(first + second) > tol_dist) {
                        const SymmetryElement axis = {
                            canonic((first + second).normalized()), n};
                        if (are_equivalent(
                                coords, rotate(coords, axis), q, tol_dist))
                            axes.insert(axis);
                    }

                    if (la::norm2(first - second) > tol_dist) {
                        SymmetryElement axis = {
                            canonic((first - second).normalized()), n};
                        if (are_equivalent(
                                coords, rotate(coords, axis), q, tol_dist))
                            axes.insert(axis);
                    }

                    for (unsigned k = j + 1; k < coords.cols(); ++k) {
                        const Eigen::VectorXd& third = coords.col(k);

                        if (la::norm2(la::cross(second - first,
                                                   third - first)) < tol.area)
                            continue;

                        const SymmetryElement axis = {
                            canonic((la::cross(second - first, third - first)).normalized()),
                            n};

                        if (are_equivalent(
                                coords, rotate(coords, axis), q, tol_dist))
                            axes.insert(axis);
                    }
                }
            }
        }

        AxisSet unique_axes(compare_axes);
        for (const SymmetryElement& a : axes) {
            bool redundant = false;
            for (const SymmetryElement& b : axes) {
                if (la::norm2(a.dir - b.dir) <
                    std::numeric_limits<double>::epsilon())
                    if (b.fold > a.fold && (b.fold % a.fold) == 0) {
                        redundant = true;
                        break;
                    }
            }

            if (!redundant)
                unique_axes.insert(a);
        }
        return unique_axes;
    }

    AxisSet find_improper_elements(const Eigen::MatrixXd& coords,
                                   const std::vector<unsigned>& q,
                                   const SymmetryTolerances& tol)
    {
        const double tol_dist = tol.dist;
        const compare_axes compare_axes(tol.direction);
        AxisSet axes(compare_axes);
        for (int n = 12; n > 1; --n) {
            for (unsigned i = 0; i < coords.cols(); ++i) {
                const Eigen::VectorXd& first = coords.col(i);
                if (la::norm2(first) > tol_dist) {
                    SymmetryElement axis = {canonic(first.normalized()),
                                            n > 2 ? -n : -1};
                    if (are_equivalent(
                            coords, rotate(coords, axis), q, tol_dist))
                        axes.insert(axis);
                }
                for (unsigned j = i + 1; j < coords.cols(); ++j) {
                    const Eigen::VectorXd& second = coords.col(j);

                    if (la::norm2(first + second) > tol_dist) {
                        const SymmetryElement axis = {
                            canonic((first + second).normalized()),
                            n > 2 ? -n : -1};
                        if (are_equivalent(
                                coords, rotate(coords, axis), q, tol_dist))
                            axes.insert(axis);
                    }

                    if (la::norm2(first - second) > tol_dist) {
                        const SymmetryElement axis = {
                            canonic((first - second).normalized()),
                            n > 2 ? -n : -1};
                        if (are_equivalent(
                                coords, rotate(coords, axis), q, tol_dist))
                            axes.insert(axis);
                    }

                    for (unsigned k = j + 1; k < coords.cols(); ++k) {
                        const Eigen::VectorXd& third = coords.col(k);

                        if (la::norm2(la::cross(second - first,
                                                   third - first)) < tol.area)
                            continue;

                        const SymmetryElement axis = {
                            canonic((la::cross(second - first, third - first)).normalized()),
                            n > 2 ? -n : -1};

                        if (are_equivalent(
                                coords, rotate(coords, axis), q, tol_dist))
                            axes.insert(axis);
                    }
                }
            }
        }

        AxisSet unique_axes(compare_axes);
        for (const SymmetryElement& a : axes) {
            bool redundant = false;
            for (const SymmetryElement& b : axes) {
                if (la::norm2(a.dir - b.dir) < 1e-16) {
                    if (a.fold < -1 && b.fold < a.fold &&
                        (b.fold % a.fold) == 0) {
                        redundant = true;
                        break;
                    }
                }
            }

            if (!redundant)
                unique_axes.insert(a);
        }
        return unique_axes;
    }

    Eigen::Matrix3d standard_orientation(const AxisSet& elems)
    {
        // FIXME: This spaghetti most likely could be replaced by going
        // through symmetry groups and trying to align passed symmetry
        // elements to those present in a group. This way both finding the
        // symmetry group of the molecule and standard orientation of the
        // molecule could be done in a simpler and more robust way.

        // C1
        if (elems.empty())
            return Eigen::MatrixXd::Identity(3, 3);

        // Cs or Cn
        if (elems.size() == 1)
            return align_to_z_axis(elems.begin()->dir);

        // Cnh or Cnv
        if (std::count_if(
                elems.begin(),
                elems.end(),
                [](const SymmetryElement& a) { return a.fold > 0; }) == 1 &&
            elems.begin()->fold >= -elems.rbegin()->fold) {
            // Cnh
            if (std::count_if(
                    elems.begin(), elems.end(), [](const SymmetryElement& a) {
                        return a.fold == -1;
                    }) == 1) {
                return align_to_z_axis(elems.rbegin()->dir);
            } else { // Cnv
                Eigen::Matrix3d R;

                R.col(2) = elems.rbegin()->dir;
                R.col(1) = elems.begin()->dir;
                R.col(0) = la::cross(R.col(1), R.col(2));

                return R.transpose();
            }
        }

        // Dn or Dnd or Dnh
        if (std::next(elems.rbegin())->fold == 2 &&
            std::count_if(elems.begin(),
                          std::prev(elems.end()),
                          [](const SymmetryElement& a) {
                              return a.fold == 2;
                          }) == elems.rbegin()->fold) {

            const int fold = elems.rbegin()->fold;

            Eigen::Matrix3d R;

            R.col(2) = elems.rbegin()->dir;
            R.col(0) = std::next(elems.rbegin())->dir;

            if (elems.begin()->fold == -2 * fold) {
                // Dnd
                R.col(2) = elems.begin()->dir;
                if (std::abs(R.col(2).dot(R.col(0)) - 1) <
                    std::numeric_limits<double>::epsilon())
                    R.col(0) = elems.rbegin()->dir;
            }

            R.col(1) = la::cross(R.col(2), R.col(0));

            return R.transpose();
        }

        // Sn
        if (elems.begin()->fold < -1 &&
            elems.begin()->fold != std::next(elems.begin())->fold)
            return align_to_z_axis(elems.begin()->dir);

        // I or Ih
        if (std::count_if(
                elems.begin(), elems.end(), [](const SymmetryElement& a) {
                    return a.fold == 5;
                }) == 6) {
            const auto p = std::find_if(
                elems.begin(), elems.end(), [](const SymmetryElement& a) {
                    return a.fold == 2;
                });

            const auto q = std::find_if(
                elems.begin(), elems.end(), [&p](const SymmetryElement& a) {
                    return a.fold == 2 &&
                           std::abs(p->dir.dot(a.dir)) < 1e-8;
                });
            Eigen::Matrix3d R;

            R.col(2) = p->dir;
            R.col(1) = q->dir;
            R.col(0) = la::cross(R.col(1), R.col(2));

            return R.transpose();
        }

        // O or Oh
        if (std::count_if(
                elems.begin(), elems.end(), [](const SymmetryElement& a) {
                    return a.fold == 4;
                }) == 3) {
            const auto p = std::find_if(
                elems.begin(), elems.end(), [](const SymmetryElement& a) {
                    return a.fold == 4;
                });

            Eigen::Matrix3d R;

            R.col(2) = p->dir;
            R.col(1) = std::next(p)->dir;
            R.col(0) = la::cross(R.col(1), R.col(2));

            return R.transpose();
        }

        // T or Td or Th
        if (std::count_if(
                elems.begin(), elems.end(), [](const SymmetryElement& a) {
                    return a.fold == 3;
                }) == 4) {

            const auto p = std::find_if(
                elems.begin(), elems.end(), [](const SymmetryElement& a) {
                    return a.fold == 2;
                });

            Eigen::Matrix3d R;

            R.col(2) = p->dir;
            R.col(1) = std::next(p)->dir;
            R.col(0) = la::cross(R.col(1), R.col(2));

            return R.transpose();
        }

        // Ups, failed to recognize the group
        // FIXME: warn the user
        return Eigen::MatrixXd::Identity(3, 3);
    }
}

namespace niedoida {
    namespace symmetry {
        SymmetryInfo::SymmetryInfo(const Eigen::MatrixXd& coords_start,
                                   const std::vector<unsigned>& q,
                                   double tol_dist,
                                   unsigned max_axis_rep,
                                   double tol_eigenvectors) :
            SymmetryInfo(coords_start,
                         q,
                         SymmetryTolerances::uniform(tol_dist, tol_eigenvectors),
                         max_axis_rep)
        {
        }

        SymmetryInfo::SymmetryInfo(const Eigen::MatrixXd& coords_start,
                                   const std::vector<unsigned>& q,
                                   const SymmetryTolerances& tol,
                                   unsigned max_axis_rep) :
            _symmetry_group(&SymmetryGroups::instance().get("C1")),
            _translation_to_std_frame(
                (coords_start *
                 Eigen::Map<const Eigen::Matrix<unsigned, Eigen::Dynamic, 1>>(q.data(), q.size())
                     .cast<double>()) /
                static_cast<double>(std::accumulate(q.begin(), q.end(), std::size_t(0))))
        {
            const double tol_dist = tol.dist;

            Eigen::MatrixXd coords =
                coords_start.colwise() - _translation_to_std_frame;

            if (q.size() == 1) {
                _symmetry_type = ATOMIC_SYMMETRY;
                _top_type = SPHERIC_TOP;
                _symmetry_group = &SymmetryGroups::instance().get("Kh");
                downgrade_infinite_symm_group(max_axis_rep);
                _rotation_to_std_frame = Eigen::MatrixXd::Identity(3, 3);
                _symmetrized_coords = Eigen::MatrixXd::Zero(1, 3);

                return;
            }

            Eigen::VectorXd lambda;
            Eigen::MatrixXd beta;
            la::eig_sym(lambda, beta, inertia(coords, q));

            if (lambda(0) < tol.linear) {
                _symmetry_type = LINEAR_SYMMETRY;
                _top_type = SYMMETRIC_TOP;

                Eigen::Vector3d v = (coords.col(1) - coords.col(0)).normalized();

                // prevent flipping
                if (v.dot(Eigen::Vector3d(0.0, 0.0, 1.0)) < 0)
                    v = -v;

                _rotation_to_std_frame = align_to_z_axis(v);
                _symmetrized_coords = _rotation_to_std_frame * coords;

                if (are_equivalent(
                        _symmetrized_coords, -_symmetrized_coords, q, tol_dist))
                    _symmetry_group = &SymmetryGroups::instance().get("D*h");
                else
                    _symmetry_group = &SymmetryGroups::instance().get("C*v");

                downgrade_infinite_symm_group(max_axis_rep);

                for (std::size_t i = 0; i < _finite_symmetry_group->rank();
                     ++i) {
                    _perm_rep.push_back(
                        create_perm_rep(_finite_symmetry_group->elements()[i],
                                        _symmetrized_coords,
                                        tol_dist));
                }

                symmetrize_coords(_symmetrized_coords);

                return;
            }

            _symmetry_type = NON_LINEAR_SYMMETRY;

            const Eigen::VectorXd diff{{std::abs(lambda(0) - lambda(1)),
                                    std::abs(lambda(0) - lambda(2)),
                                    std::abs(lambda(1) - lambda(2))}};

            if (diff.minCoeff() < tol.inertia)
                if (diff.sum() < 3 * tol.inertia)
                    _top_type = SPHERIC_TOP;
                else
                    _top_type = SYMMETRIC_TOP;
            else
                _top_type = ASYMMETRIC_TOP;

            const Eigen::Vector3d x{{1.0, 0.0, 0.0}};
            const Eigen::Vector3d z{{0.0, 0.0, 1.0}};

            if (_top_type == SPHERIC_TOP) {
                // any orthogonal system will do, so we'll find one later on
                beta = Eigen::MatrixXd::Identity(3, 3);
            } else if (_top_type == SYMMETRIC_TOP) {
                // find the nondegenerate dimension
                Eigen::Index i_min;
                diff.minCoeff(&i_min);
                const unsigned p = 2 - i_min;
                if (p != 2) {
                    beta.col(2).swap(beta.col(p));
                }
            } else {
                // find the axis most similar to z
                Eigen::Index p;
                (z.transpose() * beta).cwiseAbs().maxCoeff(&p);
                if (p != 2) {
                    beta.col(2).swap(beta.col(p));
                }
            }

            if (z.dot(beta.col(2)) < 0)
                beta.col(2) = -beta.col(2);

            Eigen::Index i_max;
            (x.transpose() * beta.leftCols(2)).cwiseAbs().maxCoeff(&i_max);
            if (i_max != 0)
                beta.col(0).swap(beta.col(1));

            if (x.dot(beta.col(0)) < 0)
                beta.col(0) = -beta.col(0);

            // enforce proper rotation
            if (beta.determinant() < 0)
                beta.col(1) = -beta.col(1);

            coords = beta.transpose() * coords;

            const AxisSet proper_elems =
                find_proper_elements(coords, q, tol);
            const AxisSet improper_elems =
                find_improper_elements(coords, q, tol);

            AxisSet elems(proper_elems);
            elems.insert(improper_elems.begin(), improper_elems.end());

            const Eigen::MatrixXd R = standard_orientation(elems);

            coords = R * coords;
            _rotation_to_std_frame = R * beta.transpose();

            const compare_axes compare_axes(tol.direction);
            AxisSet sf_elems(compare_axes);

            for (const auto& e : elems)
                sf_elems.insert({R * e.dir, e.fold});

            if (are_equivalent(coords, -coords, q, tol_dist))
                sf_elems.insert({{0.0, 0.0, 1.0}, -2});

            _finite_symmetry_group = &find_finite_group(sf_elems);
            _symmetry_group = _finite_symmetry_group;

            for (std::size_t i = 0; i < _finite_symmetry_group->rank(); ++i) {
                _perm_rep.push_back(
                    create_perm_rep(_finite_symmetry_group->elements()[i],
                                    coords,
                                    tol_dist));
            }

            symmetrize_coords(coords);
        }

        SymmetryInfo::SymmetryType SymmetryInfo::symmetry_type() const
        {
            return _symmetry_type;
        }

        SymmetryInfo::TopType SymmetryInfo::top_type() const
        {
            return _top_type;
        }

        const SymmetryGroup& SymmetryInfo::symmetry_group() const
        {
            return *_symmetry_group;
        }

        const FiniteSymmetryGroup& SymmetryInfo::finite_symmetry_group() const
        {
            return *_finite_symmetry_group;
        }

        const Eigen::MatrixXd& SymmetryInfo::rotation_to_std_frame() const
        {
            return _rotation_to_std_frame;
        }

        const Eigen::VectorXd& SymmetryInfo::translation_to_std_frame() const
        {
            return _translation_to_std_frame;
        }

        const Eigen::MatrixXd& SymmetryInfo::symmetrized_coords() const
        {
            return _symmetrized_coords;
        }

        const std::vector<std::vector<unsigned>>& SymmetryInfo::perm_rep() const
        {
            return _perm_rep;
        }

        const std::vector<unsigned>& SymmetryInfo::unique_atoms() const
        {
            return _unique_atoms;
        }
    }
}
