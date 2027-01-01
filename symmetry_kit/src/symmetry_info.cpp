/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "symmetry_kit/symmetry_info.hpp"

#include "symmetry_kit/rotation_matrix.hpp"

#include <Eigen/Eigenvalues>
#include <Eigen/Geometry>

#include <algorithm>
#include <cassert>
#include <numbers>
#include <numeric>
#include <optional>
#include <set>
#include <stdexcept>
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

    bool parallel(const Eigen::Vector3d& a, const Eigen::Vector3d& b, double tol)
    {
        return a.cross(b).norm() < tol;
    }

    /**
     * The atoms of a molecule (3 x n coordinates, centred), sorted into
     * classes that a symmetry operation can only permute among themselves:
     * atoms of one element at one distance from the centre, within tol.
     * Atoms whose distances from the centre differ by at most tol are always
     * in one class, so restricting the search for the image of an atom to
     * its class loses no match.
     */
    class Atoms {
    public:
        Atoms(const Eigen::MatrixXd& x, const std::vector<unsigned>& q, double tol) :
            x(x), q(q), tol(tol), cls(q.size())
        {
            std::vector<double> r(q.size());
            for (std::size_t a = 0; a < q.size(); ++a)
                r[a] = x.col(a).norm();

            std::vector<unsigned> order(q.size());
            std::iota(order.begin(), order.end(), 0);
            std::sort(order.begin(), order.end(), [&](unsigned a, unsigned b) {
                return q[a] != q[b] ? q[a] < q[b] : r[a] < r[b];
            });

            for (std::size_t k = 0; k < order.size(); ++k) {
                const unsigned a = order[k];
                if (k == 0 || q[a] != q[order[k - 1]] || r[a] - r[order[k - 1]] > tol)
                    classes.emplace_back();
                classes.back().push_back(a);
                cls[a] = classes.size() - 1;
            }
        }

        /**
         * Whether M takes every atom to within tol of an atom of the same
         * element.
         */
        bool is_symmetry_operation(const Eigen::Matrix3d& M, double scale = 1) const
        {
            const double t = scale * tol;
            for (std::size_t a = 0; a < q.size(); ++a) {
                const Eigen::Vector3d y = M * x.col(a);
                bool found = false;
                for (unsigned b : classes[cls[a]])
                    if ((y - x.col(b)).norm() <= t) {
                        found = true;
                        break;
                    }
                if (!found)
                    return false;
            }
            return true;
        }

        /**
         * Whether the symmetry operation M is a rotation that takes every
         * atom to itself: the atoms are then on its axis, but for less than
         * the tolerance. Only a linear molecule has such rotations; in one
         * bent just enough not to be linear they pass
         * is_symmetry_operation() if the angle is small.
         */
        bool is_rotation_in_place(const Eigen::Matrix3d& M) const
        {
            if (M.determinant() < 0 || (M - Eigen::Matrix3d::Identity()).norm() < 1e-8)
                return false;
            for (std::size_t a = 0; a < q.size(); ++a) {
                const Eigen::Vector3d y = M * x.col(a);
                const double d = (y - x.col(a)).norm();
                for (unsigned b : classes[cls[a]])
                    if (b != a && (y - x.col(b)).norm() < d)
                        return false;
            }
            return true;
        }

        /**
         * The number of atoms on the line through the centre along the unit
         * vector u.
         */
        unsigned on_axis(const Eigen::Vector3d& u) const
        {
            unsigned n = 0;
            for (std::size_t a = 0; a < q.size(); ++a)
                if (u.cross(Eigen::Vector3d(x.col(a))).norm() <= tol)
                    ++n;
            return n;
        }

        const Eigen::MatrixXd x;
        const std::vector<unsigned> q;
        const double tol;
        std::vector<unsigned> cls;
        std::vector<std::vector<unsigned>> classes;
    };

    /**
     * Directions along which symmetry axes and normals of mirror planes may
     * lie. A Cn axis (n > 2) is the normal of the plane of any three atoms of
     * an orbit, unless it passes through an atom; the axis of a C2 is along
     * the sum of an atom and its image, unless the whole molecule is planar
     * and the axis perpendicular to it; a mirror plane is perpendicular to
     * the difference between an atom and its image, unless the molecule is
     * planar; the axis of an improper rotation is also that of a proper one.
     * So the candidates are the principal axes, the directions of the atoms,
     * and, for the atoms of one class only, the sums and differences of pairs
     * and the normals of triples. Candidates closer than tol.direction are
     * merged into a cluster; each cluster gives its weighted mean direction,
     * and, separately, its single best estimate.
     */
    struct Candidate {
        Eigen::Vector3d mean;
        Eigen::Vector3d best;
    };

    std::vector<Candidate> candidate_directions(const Atoms& atoms,
                                                const SymmetryTolerances& tol)
    {
        struct Cluster {
            Eigen::Vector3d sum;
            Eigen::Vector3d best;
            double best_weight;
        };
        std::vector<Cluster> clusters;

        // v is a direction whose error is about (the errors of the
        // coordinates) / length, so it is weighted by length^2
        const auto add = [&](const Eigen::Vector3d& v, double length) {
            const Eigen::Vector3d u = v.normalized();
            const double w = length * length;
            for (Cluster& c : clusters) {
                const Eigen::Vector3d m = c.sum.normalized();
                if (parallel(u, m, tol.direction)) {
                    c.sum += (u.dot(m) < 0 ? -w : w) * u;
                    if (w > c.best_weight) {
                        c.best = u;
                        c.best_weight = w;
                    }
                    return;
                }
            }
            clusters.push_back({w * u, u, w});
        };

        const Eigen::MatrixXd& x = atoms.x;

        for (Eigen::Index a = 0; a < x.cols(); ++a) {
            const Eigen::Vector3d r = x.col(a);
            if (r.norm() > tol.dist)
                add(r, r.norm());
        }

        for (const std::vector<unsigned>& c : atoms.classes) {
            for (std::size_t i = 0; i < c.size(); ++i) {
                const Eigen::Vector3d first = x.col(c[i]);
                for (std::size_t j = i + 1; j < c.size(); ++j) {
                    const Eigen::Vector3d second = x.col(c[j]);

                    const Eigen::Vector3d s = first + second;
                    if (s.norm() > tol.dist)
                        add(s, s.norm());

                    const Eigen::Vector3d d = first - second;
                    if (d.norm() > tol.dist)
                        add(d, d.norm());
                }
            }

            // the triples a, Ca, C^2 a of a Cn: the middle atom is equally
            // far from the other two
            for (std::size_t j = 0; j < c.size(); ++j) {
                const Eigen::Vector3d middle = x.col(c[j]);
                for (std::size_t i = 0; i < c.size(); ++i) {
                    if (i == j)
                        continue;
                    const Eigen::Vector3d first = x.col(c[i]);
                    const double d = (first - middle).norm();
                    for (std::size_t k = i + 1; k < c.size(); ++k) {
                        if (k == j)
                            continue;
                        const Eigen::Vector3d third = x.col(c[k]);
                        if (std::abs((third - middle).norm() - d) > 2 * tol.dist)
                            continue;
                        const Eigen::Vector3d n = (middle - first).cross(third - first);
                        if (n.norm() < tol.area)
                            continue;
                        add(n, n.norm() / std::max(d, (third - first).norm()));
                    }
                }
            }
        }

        std::vector<Candidate> candidates;

        // the principal axes (this is the frame of the inertia tensor) are
        // candidates on their own, not merged: those of a degenerate pair
        // lie at random in their plane
        for (int i = 0; i < 3; ++i)
            candidates.push_back({Eigen::Vector3d::Unit(i), Eigen::Vector3d::Unit(i)});

        for (const Cluster& c : clusters)
            candidates.push_back({c.sum.normalized(), c.best});

        return candidates;
    }

    /**
     * The proper (fold n > 0) and improper (fold -n for Sn, n > 2; -1 for a
     * mirror plane, given by its normal) symmetry elements of the atoms of a
     * molecule that is not linear, without those implied by another element
     * along the same direction.
     */
    AxisSet find_elements(const Atoms& atoms, const SymmetryTolerances& tol)
    {
        const compare_axes compare_axes(tol.direction);
        AxisSet axes(compare_axes);

        const auto try_element = [&](const Candidate& c, int fold) {
            for (const Eigen::Vector3d& d : {c.mean, c.best}) {
                const Eigen::Vector3d dir = canonic(d);
                const Eigen::Matrix3d g = rotation_matrix(fold, dir);
                // the square of an improper rotation is a proper one
                if (atoms.is_symmetry_operation(g) &&
                    !atoms.is_rotation_in_place(fold > 0 ? g : g * g)) {
                    axes.insert({dir, fold});
                    return;
                }
                if (parallel(c.mean, c.best, 1e-14))
                    return;
            }
        };

        for (const Candidate& c : candidate_directions(atoms, tol)) {
            for (int n = 8; n > 1; --n)
                try_element(c, n);
            for (int n = 12; n > 1; --n)
                try_element(c, n > 2 ? -n : -1);
        }

        AxisSet unique_axes(compare_axes);
        for (const SymmetryElement& a : axes) {
            bool redundant = false;
            for (const SymmetryElement& b : axes) {
                if (!parallel(a.dir, b.dir, tol.direction))
                    continue;
                // Cn along the axis of a C(kn)
                if (a.fold > 0 && b.fold > a.fold && b.fold % a.fold == 0)
                    redundant = true;
                // Sn along the axis of an S(kn)
                if (a.fold < -1 && b.fold < a.fold && b.fold % a.fold == 0)
                    redundant = true;
                // the same element found twice
                if (a.fold == b.fold && &a != &b && compare_axes(b, a))
                    redundant = true;
                if (redundant)
                    break;
            }

            if (!redundant)
                unique_axes.insert(a);
        }
        return unique_axes;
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

    /**
     * A guess of the rotation to the standard orientation from the symmetry
     * elements. It is checked afterwards; whenever it fails, a search over
     * the axes of the symmetry group takes over (align_to_predefined_group).
     */
    Eigen::Matrix3d standard_orientation(const AxisSet& elems)
    {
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
                if (parallel(R.col(2), R.col(0), 1e-6))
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
            if (p == elems.end())
                return Eigen::MatrixXd::Identity(3, 3);

            const auto q = std::find_if(
                elems.begin(), elems.end(), [&p](const SymmetryElement& a) {
                    return a.fold == 2 &&
                           std::abs(p->dir.dot(a.dir)) < 1e-8;
                });
            if (q == elems.end())
                return Eigen::MatrixXd::Identity(3, 3);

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
            if (p == elems.end() || std::next(p) == elems.end())
                return Eigen::MatrixXd::Identity(3, 3);

            Eigen::Matrix3d R;

            R.col(2) = p->dir;
            R.col(1) = std::next(p)->dir;
            R.col(0) = la::cross(R.col(1), R.col(2));

            return R.transpose();
        }

        // not recognized
        return Eigen::MatrixXd::Identity(3, 3);
    }

    /**
     * The rotation with the z axis of R (its last row) and its x axis (its
     * first row) made perpendicular to it: the rows of R come from the
     * directions of symmetry elements, which, found one by one, are
     * perpendicular only within the tolerance.
     */
    Eigen::Matrix3d orthonormalized(const Eigen::Matrix3d& R)
    {
        const Eigen::Vector3d z = R.row(2).transpose().normalized();
        const Eigen::Vector3d x0 = R.row(0).transpose();
        const Eigen::Vector3d x = (x0 - x0.dot(z) * z).normalized();

        Eigen::Matrix3d Q;
        Q.row(0) = x;
        Q.row(1) = z.cross(x);
        Q.row(2) = z;
        return Q;
    }

    // the tolerance for telling elements of a group apart: distinct
    // elements differ by at least 0.29 in some entry
    const double element_tol = 1e-2;

    bool same_element(const Eigen::Matrix3d& a, const Eigen::Matrix3d& b)
    {
        return (a - b).cwiseAbs().maxCoeff() <= element_tol;
    }

    template <typename Matrix>
    bool contains(const std::vector<Matrix>& group, const Eigen::Matrix3d& g)
    {
        return std::any_of(group.begin(), group.end(), [&](const Matrix& h) {
            return same_element(h, g);
        });
    }

    /**
     * The group generated by the operations, each a symmetry operation of
     * the atoms, which are not on a line. A generator is skipped if it takes
     * the group beyond max_rank elements or makes a product that is not a
     * symmetry operation (within 3 tol: the errors of the generators add up)
     * or a rotation that leaves every atom in place, as with generators that
     * are each within the tolerance but not quite consistent.
     */
    std::vector<Eigen::Matrix3d>
    generate_group(const std::vector<Eigen::Matrix3d>& generators,
                   const Atoms& atoms,
                   std::size_t max_rank = 120)
    {
        std::vector<Eigen::Matrix3d> group{Eigen::Matrix3d::Identity()};

        for (const Eigen::Matrix3d& g : generators) {
            if (contains(group, g))
                continue;

            std::vector<Eigen::Matrix3d> h = group;
            h.push_back(g);
            bool ok = true;
            for (std::size_t i = 0; i < h.size() && ok; ++i)
                for (std::size_t j = 0; j < h.size() && ok; ++j) {
                    const Eigen::Matrix3d p = h[i] * h[j];
                    if (contains(h, p))
                        continue;
                    if (h.size() == max_rank || !atoms.is_symmetry_operation(p, 3) ||
                        atoms.is_rotation_in_place(p))
                        ok = false;
                    else
                        h.push_back(p);
                }

            if (ok)
                group = h;
        }

        return group;
    }

    const FiniteSymmetryGroup& predefined(const std::string& name)
    {
        return dynamic_cast<const FiniteSymmetryGroup&>(
            SymmetryGroups::instance().get(name));
    }

    /**
     * The predefined group of the highest rank all of whose elements are in
     * the group.
     */
    const FiniteSymmetryGroup&
    largest_predefined_subgroup(const std::vector<Eigen::Matrix3d>& group)
    {
        const FiniteSymmetryGroup* result = &predefined("C1");

        const SymmetryGroups& groups = SymmetryGroups::instance();
        for (SymmetryGroups::iterator g = groups.begin(); g != groups.end(); ++g) {
            if (!g->second->is_finite())
                continue;

            const FiniteSymmetryGroup& fg =
                dynamic_cast<const FiniteSymmetryGroup&>(*g->second);

            if (fg.rank() <= result->rank() || fg.rank() > group.size())
                continue;

            if (std::all_of(fg.elements().begin(),
                            fg.elements().end(),
                            [&](const Eigen::MatrixXd& e) {
                                return contains(group, e);
                            }))
                result = &fg;
        }
        return *result;
    }

    /**
     * The axis of a rotation (eigenvector of eigenvalue 1) or of an improper
     * rotation (eigenvalue -1), from the symmetric part of the matrix.
     */
    Eigen::Vector3d operation_axis(const Eigen::Matrix3d& g)
    {
        const Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> es(
            0.5 * (g + g.transpose()));
        return g.determinant() > 0 ? es.eigenvectors().col(2)
                                   : es.eigenvectors().col(0);
    }

    // the order of a proper rotation by an angle theta = 2 pi k / n
    unsigned rotation_order(const Eigen::Matrix3d& g)
    {
        const double c = std::clamp(0.5 * (g.trace() - 1), -1.0, 1.0);
        const double turns = std::acos(c) / (2 * std::numbers::pi);
        for (unsigned n = 1; n <= 16; ++n)
            if (std::abs(turns * n - std::round(turns * n)) < 1e-3)
                return n;
        return 0;
    }

    /**
     * A proper rotation R that takes the group (in the frame of the atoms)
     * onto a predefined group: R g R^T for g in the group make up the
     * predefined group or, failing any of the rank of the group, the largest
     * possible predefined subgroup. R takes some axis of the group to z and
     * an axis perpendicular to it (or a direction in a mirror plane) to x,
     * so all such pairs are tried, preferring axes of high order, then axes
     * with many atoms on them.
     */
    std::optional<std::pair<Eigen::Matrix3d, const FiniteSymmetryGroup*>>
    align_to_predefined_group(const std::vector<Eigen::Matrix3d>& group,
                              const Atoms& atoms,
                              unsigned min_rank)
    {
        struct Axis {
            Eigen::Vector3d dir;
            unsigned order; // of the highest proper rotation about it
            unsigned atoms; // on it
        };
        std::vector<Axis> axes;

        for (const Eigen::Matrix3d& g : group) {
            if (same_element(g, Eigen::Matrix3d::Identity()) ||
                same_element(g, -Eigen::Matrix3d::Identity()))
                continue;
            const Eigen::Vector3d u = operation_axis(g);
            const unsigned order = g.determinant() > 0 ? rotation_order(g) : 0;
            auto a = std::find_if(axes.begin(), axes.end(), [&](const Axis& b) {
                return parallel(u, b.dir, 1e-3);
            });
            if (a == axes.end())
                axes.push_back({u, order, atoms.on_axis(u)});
            else
                a->order = std::max(a->order, order);
        }
        std::stable_sort(axes.begin(), axes.end(), [](const Axis& a, const Axis& b) {
            return a.order != b.order ? a.order > b.order : a.atoms > b.atoms;
        });

        // the frames, as rotations whose rows are x, y, z
        std::vector<Eigen::Matrix3d> frames;
        const auto add_frame = [&](const Eigen::Vector3d& z, const Eigen::Vector3d& x) {
            for (double sz : {1.0, -1.0})
                for (double sx : {1.0, -1.0}) {
                    Eigen::Matrix3d R;
                    R.row(0) = sx * x;
                    R.row(2) = sz * z;
                    R.row(1) = R.row(2).cross(R.row(0));
                    frames.push_back(R);
                }
        };

        if (axes.empty())
            frames.push_back(Eigen::Matrix3d::Identity());

        for (const Axis& z : axes) {
            std::vector<Axis> xs;
            for (const Axis& a : axes)
                if (std::abs(a.dir.dot(z.dir)) < 1e-3) {
                    xs.push_back(a);
                    const Eigen::Vector3d in_plane = z.dir.cross(a.dir).normalized();
                    xs.push_back({in_plane, 0, atoms.on_axis(in_plane)});
                }
            std::stable_sort(xs.begin(), xs.end(), [](const Axis& a, const Axis& b) {
                return a.atoms > b.atoms;
            });
            for (const Axis& x : xs)
                add_frame(z.dir, x.dir);

            // any perpendicular direction, if the group allows it
            const Eigen::Vector3d e =
                std::abs(z.dir(0)) < 0.9 ? Eigen::Vector3d::UnitX() : Eigen::Vector3d::UnitY();
            add_frame(z.dir, (e - e.dot(z.dir) * z.dir).normalized());
        }

        std::vector<const FiniteSymmetryGroup*> candidates;
        const SymmetryGroups& groups = SymmetryGroups::instance();
        for (SymmetryGroups::iterator g = groups.begin(); g != groups.end(); ++g)
            if (g->second->is_finite()) {
                const FiniteSymmetryGroup* fg =
                    dynamic_cast<const FiniteSymmetryGroup*>(g->second);
                if (fg->rank() >= min_rank && fg->rank() <= group.size() &&
                    group.size() % fg->rank() == 0)
                    candidates.push_back(fg);
            }
        std::stable_sort(candidates.begin(), candidates.end(),
                         [](const FiniteSymmetryGroup* a, const FiniteSymmetryGroup* b) {
                             return a->rank() > b->rank();
                         });

        for (const FiniteSymmetryGroup* fg : candidates)
            for (const Eigen::Matrix3d& R : frames)
                if (std::all_of(fg->elements().begin(),
                                fg->elements().end(),
                                [&](const Eigen::MatrixXd& e) {
                                    return contains(group, R.transpose() * e * R);
                                }))
                    return std::make_pair(R, fg);

        return std::nullopt;
    }

    /**
     * The permutation of the atoms by the operation g: the image of each
     * atom is the nearest atom of the same element. Throws if this is not a
     * permutation or an image is further than max_dist from its atom.
     */
    std::vector<unsigned> atom_permutation(const Eigen::Matrix3d& g,
                                           const Eigen::MatrixXd& x,
                                           const std::vector<unsigned>& q,
                                           double max_dist)
    {
        const std::size_t n = q.size();
        std::vector<unsigned> perm(n);
        std::vector<bool> hit(n, false);

        for (std::size_t a = 0; a < n; ++a) {
            const Eigen::Vector3d y = g * x.col(a);
            double best = std::numeric_limits<double>::max();
            for (std::size_t b = 0; b < n; ++b) {
                if (q[b] != q[a])
                    continue;
                const double d = (y - x.col(b)).norm();
                if (d < best) {
                    best = d;
                    perm[a] = b;
                }
            }
            if (best > max_dist || hit[perm[a]])
                throw std::runtime_error(
                    "symmetry detection: the symmetry operations do not "
                    "permute the atoms; try a different tol_dist");
            hit[perm[a]] = true;
        }

        return perm;
    }

    /**
     * The small rotation that brings the configuration x (3 x n) closest to
     * s in the least squares sense; with a linear x, the one without a
     * component along the line.
     */
    Eigen::Matrix3d best_rotation(const Eigen::MatrixXd& x, const Eigen::MatrixXd& s)
    {
        Eigen::Matrix3d A = Eigen::Matrix3d::Zero();
        Eigen::Vector3d b = Eigen::Vector3d::Zero();
        for (Eigen::Index a = 0; a < x.cols(); ++a) {
            const Eigen::Vector3d r = x.col(a);
            A += r.squaredNorm() * Eigen::Matrix3d::Identity() - r * r.transpose();
            b += r.cross(Eigen::Vector3d(s.col(a)) - r);
        }

        const Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> es(A);
        const double lmax = es.eigenvalues().maxCoeff();
        Eigen::Vector3d w = Eigen::Vector3d::Zero();
        for (int k = 0; k < 3; ++k)
            if (es.eigenvalues()(k) > 1e-8 * lmax)
                w += es.eigenvectors().col(k) *
                     (es.eigenvectors().col(k).dot(b) / es.eigenvalues()(k));

        const double angle = w.norm();
        if (angle == 0)
            return Eigen::Matrix3d::Identity();
        return Eigen::AngleAxisd(angle, w / angle).toRotationMatrix();
    }

    /**
     * Whether turns about z leave the group, in its standard frame, as it
     * is: C1, Ci, Cs, Cn, Cnh and S2n, whose standard frame fixes only z.
     */
    bool allows_turns_about_z(const FiniteSymmetryGroup& fg)
    {
        const Eigen::Matrix3d t =
            Eigen::AngleAxisd(1.0, Eigen::Vector3d::UnitZ()).toRotationMatrix();
        return std::all_of(fg.elements().begin(),
                           fg.elements().end(),
                           [&](const Eigen::MatrixXd& e) {
                               return (t * e - e * t).cwiseAbs().maxCoeff() < 1e-8;
                           });
    }

    // the turn about z that brings the rotation T nearest to the identity:
    // the largest trace of the turn times T
    Eigen::Matrix3d nearest_turn_about_z(const Eigen::Matrix3d& T)
    {
        const double angle = std::atan2(T(0, 1) - T(1, 0), T(0, 0) + T(1, 1));
        return Eigen::AngleAxisd(angle, Eigen::Vector3d::UnitZ()).toRotationMatrix();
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
            SymmetryInfo(coords_start, q, tol, nullptr, CONVENTIONAL_FRAME, max_axis_rep)
        {
        }

        SymmetryInfo::SymmetryInfo(const Eigen::MatrixXd& coords_start,
                                   const std::vector<unsigned>& q,
                                   const SymmetryTolerances& tol,
                                   const SymmetryGroup& requested,
                                   unsigned max_axis_rep) :
            SymmetryInfo(coords_start, q, tol, &requested, CONVENTIONAL_FRAME, max_axis_rep)
        {
        }

        SymmetryInfo::SymmetryInfo(const Eigen::MatrixXd& coords_start,
                                   const std::vector<unsigned>& q,
                                   const SymmetryTolerances& tol,
                                   const SymmetryGroup* requested,
                                   FrameChoice frame,
                                   unsigned max_axis_rep) :
            _symmetry_group(&SymmetryGroups::instance().get("C1")),
            _requested_group(requested),
            _atomic_numbers(q),
            _translation_to_std_frame(
                (coords_start *
                 Eigen::Map<const Eigen::Matrix<unsigned, Eigen::Dynamic, 1>>(q.data(), q.size())
                     .cast<double>()) /
                static_cast<double>(std::accumulate(q.begin(), q.end(), std::size_t(0))))
        {
            detect(coords_start, q, tol, max_axis_rep);
            _detected_group = _symmetry_group;
            if (requested)
                lower(coords_start, *requested, tol, max_axis_rep);
            if (frame == NEAREST_FRAME)
                choose_nearest_frame(coords_start, tol.dist);
        }

        void SymmetryInfo::detect(const Eigen::MatrixXd& coords_start,
                                  const std::vector<unsigned>& q,
                                  const SymmetryTolerances& tol,
                                  unsigned max_axis_rep)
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
                _perm_rep.assign(_finite_symmetry_group->rank(), {0});
                _unique_atoms = {0};

                return;
            }

            Eigen::VectorXd lambda;
            Eigen::MatrixXd beta;
            la::eig_sym(lambda, beta, inertia(coords, q));

            // Linear: every atom is within tol_dist of the axis. The bound has
            // to be that of the images of the atoms: symmetrize_coords()
            // takes them within 4 tol_dist, and the operations of the linear
            // group move an atom by up to twice its distance from the axis,
            // and by up to tol_dist along it.
            Eigen::Vector3d v = beta.col(0);
            double off_axis = 0;
            for (std::size_t a = 0; a < q.size(); ++a)
                off_axis = std::max(off_axis, v.cross(Eigen::Vector3d(coords.col(a))).norm());

            if (off_axis <= tol_dist) {
                _symmetry_type = LINEAR_SYMMETRY;
                _top_type = SYMMETRIC_TOP;

                // z from the first atom to the second one, but do not flip
                // the molecule; the sign of a rounding error does not matter
                if (v.dot(coords.col(1) - coords.col(0)) < 0)
                    v = -v;
                if (v(2) < -1e-10)
                    v = -v;

                _rotation_to_std_frame = align_to_z_axis(v);
                coords = _rotation_to_std_frame * coords;

                // the atoms put on the axis: off it, the inversion would
                // move them by twice their distance from it
                Eigen::MatrixXd on_axis = coords;
                on_axis.topRows(2).setZero();
                const Atoms atoms(on_axis, q, tol_dist);
                if (atoms.is_symmetry_operation(-Eigen::Matrix3d::Identity()))
                    _symmetry_group = &SymmetryGroups::instance().get("D*h");
                else
                    _symmetry_group = &SymmetryGroups::instance().get("C*v");

                downgrade_infinite_symm_group(max_axis_rep);

                symmetrize_coords(coords, tol_dist);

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

            const Atoms atoms(coords, q, tol_dist);

            const AxisSet elems = find_elements(atoms, tol);
            const bool inversion =
                atoms.is_symmetry_operation(-Eigen::Matrix3d::Identity());

            // the symmetry group of the molecule, from its elements: proper
            // axes of the highest order first, so that the elements of any
            // inconsistent set skipped are those of the lowest order
            std::vector<SymmetryElement> sorted_elems(elems.begin(), elems.end());
            std::stable_sort(sorted_elems.begin(), sorted_elems.end(),
                             [](const SymmetryElement& a, const SymmetryElement& b) {
                                 if ((a.fold > 0) != (b.fold > 0))
                                     return a.fold > 0;
                                 return std::abs(a.fold) > std::abs(b.fold);
                             });
            std::vector<Eigen::Matrix3d> generators;
            for (const SymmetryElement& e : sorted_elems)
                generators.push_back(rotation_matrix(e.fold, e.dir));
            if (inversion)
                generators.push_back(-Eigen::Matrix3d::Identity());
            const std::vector<Eigen::Matrix3d> group = generate_group(generators, atoms);

            // the standard orientation: first the guess from the elements,
            // accepted if the predefined group found in it is the whole
            // group, otherwise a search
            Eigen::Matrix3d R = orthonormalized(standard_orientation(elems));

            const auto rotated = [&](const Eigen::Matrix3d& S) {
                std::vector<Eigen::Matrix3d> g;
                for (const Eigen::Matrix3d& e : group)
                    g.push_back(S * e * S.transpose());
                return g;
            };

            _finite_symmetry_group = &largest_predefined_subgroup(rotated(R));

            if (_finite_symmetry_group->rank() < group.size()) {
                const auto aligned = align_to_predefined_group(
                    group, atoms, _finite_symmetry_group->rank() + 1);
                if (aligned) {
                    R = orthonormalized(aligned->first);
                    _finite_symmetry_group = aligned->second;
                }
            }
            _symmetry_group = _finite_symmetry_group;

            if (group.size() > _finite_symmetry_group->rank())
                for (const Eigen::Matrix3d& g : group)
                    _group_elements.push_back(R * g * R.transpose());

            coords = R * coords;
            _rotation_to_std_frame = R * beta.transpose();

            symmetrize_coords(coords, tol_dist);
        }

        void SymmetryInfo::lower(const Eigen::MatrixXd& coords_start,
                                 const SymmetryGroup& requested,
                                 const SymmetryTolerances& tol,
                                 unsigned max_axis_rep)
        {
            // the symmetry of the molecule itself
            if (requested.name() == _symmetry_group->name() ||
                requested.name() == _finite_symmetry_group->name())
                return;

            const std::string too_high = "the requested symmetry group " + requested.name() +
                                         " is not a subgroup of " + _symmetry_group->name() +
                                         ", the symmetry group of the molecule";

            const std::vector<unsigned>& q = _atomic_numbers;
            const Eigen::MatrixXd centred = coords_start.colwise() - _translation_to_std_frame;

            // an infinite group: the axis of a linear molecule stays along
            // z, an atom at the origin
            if (!requested.is_finite()) {
                const std::string d = _symmetry_group->name();
                const std::string r = requested.name();
                if (!((d == "Kh" && (r == "D*h" || r == "C*v")) || (d == "D*h" && r == "C*v")))
                    throw std::runtime_error(too_high);
                _symmetry_group = &requested;
                downgrade_infinite_symm_group(max_axis_rep);
                if (q.size() == 1)
                    _perm_rep.assign(_finite_symmetry_group->rank(), {0});
                else
                    symmetrize_coords(_rotation_to_std_frame * centred, tol.dist);
                return;
            }

            const FiniteSymmetryGroup& sub = dynamic_cast<const FiniteSymmetryGroup&>(requested);

            // already in a standard orientation of the requested group
            const Atoms input(centred, q, tol.dist);
            if (std::all_of(sub.elements().begin(), sub.elements().end(),
                            [&](const Eigen::MatrixXd& e) {
                                return input.is_symmetry_operation(e);
                            })) {
                _rotation_to_std_frame = Eigen::Matrix3d::Identity();
            } else {
                // the copies of the requested group in the group of the
                // molecule, in the standard frame of the latter
                std::vector<Eigen::Matrix3d> frames;
                if (!_symmetry_group->is_finite())
                    frames = subgroup_orientations(sub, *_symmetry_group);
                else if (!_group_elements.empty())
                    frames = subgroup_orientations(sub, _group_elements, element_tol);
                else
                    frames = subgroup_orientations(sub, *_finite_symmetry_group);
                if (frames.empty())
                    throw std::runtime_error(too_high);

                // the copy that leaves the most atoms in place, counted
                // over all its elements; then the orientation closest to
                // the standard frame of the group of the molecule, the
                // rotation with the largest trace; then the first in the
                // order of the entries, largest first
                const Atoms atoms(_symmetrized_coords.transpose(), q, tol.dist);
                const auto fixed_atoms = [&](const Eigen::Matrix3d& T) {
                    unsigned n = 0;
                    for (const Eigen::MatrixXd& h : sub.elements()) {
                        const Eigen::Matrix3d g = T.transpose() * h * T;
                        for (Eigen::Index a = 0; a < atoms.x.cols(); ++a)
                            if ((g * atoms.x.col(a) - atoms.x.col(a)).norm() <= tol.dist)
                                ++n;
                    }
                    return n;
                };
                const auto closer = [](const Eigen::Matrix3d& a, const Eigen::Matrix3d& b) {
                    const double eps = 1e-8;
                    if (std::abs(a.trace() - b.trace()) > eps)
                        return a.trace() > b.trace();
                    for (int i = 0; i < 3; ++i)
                        for (int j = 0; j < 3; ++j)
                            if (std::abs(a(i, j) - b(i, j)) > eps)
                                return a(i, j) > b(i, j);
                    return false;
                };

                const Eigen::Matrix3d* best = &frames.front();
                unsigned best_fixed = fixed_atoms(*best);
                for (const Eigen::Matrix3d& T : frames) {
                    const unsigned n = fixed_atoms(T);
                    if (n > best_fixed || (n == best_fixed && closer(T, *best))) {
                        best = &T;
                        best_fixed = n;
                    }
                }
                _rotation_to_std_frame = *best * _rotation_to_std_frame;
            }

            _symmetry_group = _finite_symmetry_group = &sub;
            _group_elements.clear();

            if (q.size() == 1) {
                _symmetrized_coords = Eigen::MatrixXd::Zero(1, 3);
                _perm_rep.assign(sub.rank(), {0});
                _unique_atoms = {0};
                return;
            }

            symmetrize_coords(_rotation_to_std_frame * centred, tol.dist);
        }

        void SymmetryInfo::symmetrize_coords(Eigen::MatrixXd coords, double tol_dist)
        {
            const std::size_t no_atoms = coords.cols();
            const std::vector<Eigen::MatrixXd>& elements =
                _finite_symmetry_group->elements();
            const std::size_t rank = elements.size();

            const std::vector<unsigned>& q = _atomic_numbers;

            // The images of the atoms are taken within a few tolerances: the
            // elements were checked within tol_dist, and their products and
            // the standard orientation add errors of the same order.
            _perm_rep.clear();
            for (std::size_t e = 0; e < rank; ++e)
                _perm_rep.push_back(
                    atom_permutation(elements[e], coords, q, 4 * tol_dist));

            // The symmetric configuration closest to coords: the
            // representative of each orbit of atoms is averaged over the
            // group, r_a = sum_g g^T r_g(a) / |G|, which is invariant under
            // the elements that leave a in place, and its images are g r_a.
            // The orientation is then refined by the small rotation that
            // brings the atoms closest to their symmetrized positions.
            const auto project = [&](const Eigen::MatrixXd& x) {
                Eigen::MatrixXd s(3, no_atoms);
                std::vector<bool> done(no_atoms, false);
                std::vector<unsigned> unique_atoms;
                for (std::size_t a = 0; a < no_atoms; ++a) {
                    if (done[a])
                        continue;
                    unique_atoms.push_back(a);
                    Eigen::Vector3d r = Eigen::Vector3d::Zero();
                    for (std::size_t e = 0; e < rank; ++e)
                        r += elements[e].transpose() * x.col(_perm_rep[e][a]);
                    r /= rank;
                    for (std::size_t e = 0; e < rank; ++e) {
                        const unsigned b = _perm_rep[e][a];
                        if (!done[b]) {
                            s.col(b) = elements[e] * r;
                            done[b] = true;
                        }
                    }
                }
                _unique_atoms = unique_atoms;
                return s;
            };

            Eigen::MatrixXd s = project(coords);
            for (int iter = 0; iter < 10; ++iter) {
                const Eigen::Matrix3d Q = best_rotation(coords, s);
                if ((Q - Eigen::Matrix3d::Identity()).cwiseAbs().maxCoeff() < 1e-14)
                    break;
                coords = Q * coords;
                _rotation_to_std_frame = Q * _rotation_to_std_frame;
                s = project(coords);
            }

            _symmetrized_coords = s.transpose();
        }

        void SymmetryInfo::choose_nearest_frame(const Eigen::MatrixXd& coords_start,
                                                double tol_dist)
        {
            // an atom stays at the origin, and the axis of a linear
            // molecule is turned onto z by the smallest rotation already
            if (_symmetry_type != NON_LINEAR_SYMMETRY)
                return;

            const FiniteSymmetryGroup& fg = *_finite_symmetry_group;
            const Eigen::Matrix3d R = _rotation_to_std_frame;

            // the standard orientations to choose from, R first, so that a
            // tie keeps it
            std::vector<Eigen::Matrix3d> frames{R};
            if (allows_turns_about_z(fg)) {
                // R turned about z, and these with z flipped
                const Eigen::Matrix3d flip_z = Eigen::Vector3d(1, -1, -1).asDiagonal();
                frames.push_back(flip_z * R);
                if (_top_type == ASYMMETRIC_TOP) {
                    // x and y are principal axes: only their signs are free
                    const Eigen::Matrix3d half_turn = Eigen::Vector3d(-1, -1, 1).asDiagonal();
                    frames.push_back(half_turn * R);
                    frames.push_back(half_turn * flip_z * R);
                } else {
                    // x and y are arbitrary: any turn
                    for (Eigen::Matrix3d& T : frames)
                        T = nearest_turn_about_z(T) * T;
                }
            } else {
                // finitely many: N R for the rotations N that take fg onto
                // itself, found in the standard frame, where the axes of fg
                // are exact (in the frame of the coordinates they may come
                // within the tolerance of the unit axes, which are tried too)
                const std::vector<Eigen::Matrix3d> elements(fg.elements().begin(),
                                                            fg.elements().end());
                for (const Eigen::Matrix3d& N : subgroup_orientations(fg, elements, 1e-6))
                    frames.push_back(N * R);
            }

            // the rotation by the smallest angle has the largest trace
            const Eigen::Matrix3d* nearest = &frames.front();
            for (const Eigen::Matrix3d& T : frames)
                if (T.trace() > nearest->trace() + 1e-10)
                    nearest = &T;

            if ((*nearest - R).cwiseAbs().maxCoeff() < 1e-12)
                return;

            const Eigen::Matrix3d D = *nearest * R.transpose();
            for (Eigen::Matrix3d& g : _group_elements)
                g = D * g * D.transpose();

            _rotation_to_std_frame = *nearest;
            symmetrize_coords(
                *nearest * (coords_start.colwise() - _translation_to_std_frame), tol_dist);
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

        std::unique_ptr<AbstractSymmetryInfo> SymmetryInfo::clone() const
        {
            return std::unique_ptr<AbstractSymmetryInfo>(new SymmetryInfo(*this));
        }

        void SymmetryInfo::continue_from(const AbstractSymmetryInfo& previous)
        {
            compose(previous, _rotation_to_std_frame, _translation_to_std_frame);
        }

        const SymmetryGroup& SymmetryInfo::detected_symmetry_group() const
        {
            return *_detected_group;
        }

        const SymmetryGroup* SymmetryInfo::requested_group() const
        {
            return _requested_group;
        }
    }
}
