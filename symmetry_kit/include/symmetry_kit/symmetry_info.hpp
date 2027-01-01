/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SYMMETRY_KIT_SYMMETRY_INFO_HPP
#define NIEDOIDA_SYMMETRY_KIT_SYMMETRY_INFO_HPP

#include <Eigen/Dense>

#include "symmetry_group.hpp"
#include <memory>
#include <vector>

namespace niedoida {
    namespace symmetry {

        class AbstractSymmetryInfo {
	public:
            virtual ~AbstractSymmetryInfo() = default;
            // virtual SymmetryType symmetry_type() const override;
            // virtual TopType top_type() const override;
            virtual const SymmetryGroup& symmetry_group() const = 0;
            virtual const FiniteSymmetryGroup& finite_symmetry_group() const = 0;
            virtual const Eigen::MatrixXd& rotation_to_std_frame() const = 0;
            virtual const Eigen::VectorXd& translation_to_std_frame() const = 0;
            virtual const Eigen::MatrixXd& symmetrized_coords() const = 0;
            virtual const std::vector<std::vector< unsigned> >& perm_rep() const = 0;
            virtual const std::vector<unsigned>& unique_atoms() const = 0;
            virtual std::unique_ptr<AbstractSymmetryInfo> clone() const = 0;

            /**
             * For coordinates given in the standard frame of previous: the
             * transformation to the standard frame becomes that from the
             * frame of the coordinates given to previous, first to its
             * standard frame and then to this one.
             */
            virtual void continue_from(const AbstractSymmetryInfo& previous) = 0;

        protected:
            // r' = R (r - t) after that of previous: R (R0 (r - t0) - t)
            static void compose(const AbstractSymmetryInfo& previous,
                                Eigen::MatrixXd& R,
                                Eigen::VectorXd& t)
            {
                const Eigen::MatrixXd& R0 = previous.rotation_to_std_frame();
                t = (previous.translation_to_std_frame() + R0.transpose() * t).eval();
                R = (R * R0).eval();
            }
        };


        /**
         * Symmetry information for use_input_coords: the molecule is kept in
         * the input frame and treated as C1, its coordinates are neither
         * moved nor symmetrized.
         */
        class NoneSymmetryInfo : public AbstractSymmetryInfo {
        public:
            // coords: 3 x n_atoms
            explicit NoneSymmetryInfo(const Eigen::MatrixXd& coords) :
                _symmetrized_coords(coords.transpose()),
                _rotation_to_std_frame(Eigen::MatrixXd::Identity(3, 3)),
                _translation_to_std_frame(Eigen::VectorXd::Zero(3)),
                _perm_rep(1),
                _unique_atoms(coords.cols())
            {
                for (unsigned a = 0; a < _unique_atoms.size(); ++a)
                    _unique_atoms[a] = a;
                _perm_rep.front() = _unique_atoms;
            }

            const SymmetryGroup& symmetry_group() const override
            {
                return SymmetryGroups::instance().get("C1");
            }

            const FiniteSymmetryGroup& finite_symmetry_group() const override
            {
                return dynamic_cast<const FiniteSymmetryGroup&>(
                    SymmetryGroups::instance().get("C1"));
            }

            const Eigen::MatrixXd& rotation_to_std_frame() const override
            {
                return _rotation_to_std_frame;
            }

            const Eigen::VectorXd& translation_to_std_frame() const override
            {
                return _translation_to_std_frame;
            }

            const Eigen::MatrixXd& symmetrized_coords() const override
            {
                return _symmetrized_coords;
            }

            const std::vector<std::vector<unsigned>>& perm_rep() const override
            {
                return _perm_rep;
            }

            const std::vector<unsigned>& unique_atoms() const override
            {
                return _unique_atoms;
            }

            std::unique_ptr<AbstractSymmetryInfo> clone() const override
            {
                return std::make_unique<NoneSymmetryInfo>(*this);
            }

            void continue_from(const AbstractSymmetryInfo& previous) override
            {
                compose(previous, _rotation_to_std_frame, _translation_to_std_frame);
            }

        private:
            // n_atoms x 3, like SymmetryInfo::symmetrized_coords()
            Eigen::MatrixXd _symmetrized_coords;
            // dynamic types: the accessors return references to these
            Eigen::MatrixXd _rotation_to_std_frame;
            Eigen::VectorXd _translation_to_std_frame;
            // the identity permutation only
            std::vector<std::vector<unsigned>> _perm_rep;
            // all atoms
            std::vector<unsigned> _unique_atoms;
        };


        /**
         * Tolerances of symmetry detection, one for each kind of quantity
         * compared, so that they can be scaled to the units of the
         * coordinates (see scaled()).
         */
        struct SymmetryTolerances {
            // distances between atoms and lengths of position vectors; a
            // molecule is linear if no atom is further than this from its
            // principal axis
            double dist;
            // |(b - a) x (c - a)| below which atoms a, b, c are taken as
            // collinear (length^2)
            double area;
            // components of unit vectors along symmetry axes (dimensionless)
            double direction;
            // differences of principal moments of the nuclear-charge
            // weighted inertia tensor taken as degenerate (length^2)
            double inertia;

            /**
             * The tolerances that SymmetryInfo has always used with a
             * single tol_dist: it bounds distances, areas and axis
             * directions alike.
             */
            static SymmetryTolerances uniform(double tol_dist,
                                              double tol_eigenvectors = 1e-1)
            {
                return {tol_dist, tol_dist, tol_dist, tol_eigenvectors};
            }

            /**
             * The same tolerances for coordinates multiplied by
             * length_factor (e.g. angstrom_to_bohr).
             */
            SymmetryTolerances scaled(double length_factor) const
            {
                const double f2 = length_factor * length_factor;
                return {dist * length_factor, area * f2, direction, inertia * f2};
            }
        };

        class SymmetryInfo : public AbstractSymmetryInfo {
        public:
            enum SymmetryType {
                ATOMIC_SYMMETRY,
                LINEAR_SYMMETRY,
                NON_LINEAR_SYMMETRY
            };

            enum TopType {
                ASYMMETRIC_TOP,
                SYMMETRIC_TOP,
                SPHERIC_TOP
            };

            /**
             * Which standard orientation to take. A molecule has several,
             * related by the rotations that take its group, in the
             * standard frame, onto itself: for NH3 (C3v), turns about z by
             * multiples of 60 degrees, half of which mirror the H triangle,
             * and half turns that flip z; for a symmetric top whose group
             * allows it (C3, C3h, S6, ...), any turn about its axis.
             */
            enum FrameChoice {
                // the one found from the symmetry elements; for a symmetric
                // top it depends on its principal axes in the degenerate
                // plane, which are arbitrary, so on rounding
                CONVENTIONAL_FRAME,
                // the one nearest to the frame of the coordinates, the
                // rotation by the smallest angle: coordinates already in a
                // standard orientation keep it, as in the steps of a
                // geometry optimization (except that an asymmetric top
                // whose group allows any turn about z keeps x and y along
                // its principal axes, as found, and only their signs are
                // chosen)
                NEAREST_FRAME
            };

            SymmetryInfo(
                const Eigen::MatrixXd& coords,
                const std::vector<unsigned>& q,
                const SymmetryTolerances& tol,
                unsigned max_axis_rep = 4);
            /**
             * The symmetry lowered to the requested group, a subgroup of
             * that of the molecule; throws std::runtime_error if it is not
             * one. With the group of the molecule itself (its finite group,
             * for a linear molecule or an atom), the same as without it.
             * Otherwise the molecule is moved to a standard orientation of
             * the requested group, kept if the coordinates are already in
             * one; of the copies of the requested group in that of the
             * molecule, the one that leaves the most atoms in place, in
             * the orientation closest to the standard frame of the group
             * of the molecule. The coordinates are symmetrized with the
             * requested group only.
             */
            SymmetryInfo(
                const Eigen::MatrixXd& coords,
                const std::vector<unsigned>& q,
                const SymmetryTolerances& tol,
                const SymmetryGroup& requested,
                unsigned max_axis_rep = 4);
            SymmetryInfo(
                const Eigen::MatrixXd& coords,
                const std::vector<unsigned>& q,
                double tol_dist,
                unsigned max_axis_rep = 4,
                double tol_eigenvectors=1e-1);
            /**
             * The general form: requested is the group to use, as above, or
             * nullptr for that of the molecule; frame chooses among the
             * standard orientations.
             */
            SymmetryInfo(
                const Eigen::MatrixXd& coords,
                const std::vector<unsigned>& q,
                const SymmetryTolerances& tol,
                const SymmetryGroup* requested,
                FrameChoice frame,
                unsigned max_axis_rep = 4);
            SymmetryType symmetry_type() const;
            TopType top_type() const;
            const SymmetryGroup& symmetry_group() const override;
            const FiniteSymmetryGroup& finite_symmetry_group() const override;
            const Eigen::MatrixXd& rotation_to_std_frame() const override;
            const Eigen::VectorXd& translation_to_std_frame() const override;
            const Eigen::MatrixXd& symmetrized_coords() const override;
            const std::vector<std::vector< unsigned> >& perm_rep() const override;
            const std::vector<unsigned>& unique_atoms() const override;
            std::unique_ptr<AbstractSymmetryInfo> clone() const override;
            void continue_from(const AbstractSymmetryInfo& previous) override;

            // the symmetry group of the molecule, as found; symmetry_group()
            // unless a lower one was requested
            const SymmetryGroup& detected_symmetry_group() const;
            // the group requested, or nullptr
            const SymmetryGroup* requested_group() const;

        private:
            SymmetryType _symmetry_type;  //vide supra
            TopType _top_type;
            const SymmetryGroup* _symmetry_group;
            const FiniteSymmetryGroup* _finite_symmetry_group;
            const SymmetryGroup* _detected_group = nullptr;
            const SymmetryGroup* _requested_group = nullptr;
            // the elements of the symmetry group of the molecule in its
            // standard frame, when there are more of them than in the
            // predefined group found (a C9 axis, say)
            std::vector<Eigen::Matrix3d> _group_elements;
            std::vector<unsigned> _atomic_numbers;
            Eigen::MatrixXd _rotation_to_std_frame; // rotation to std. orientation
            Eigen::VectorXd _translation_to_std_frame;
            Eigen::MatrixXd _symmetrized_coords;
            std::vector<unsigned> _unique_atoms;
            std::vector<std::vector<unsigned> > _perm_rep;

            void downgrade_infinite_symm_group(
                unsigned max_axis_rep );

            // the symmetry of the molecule: the group, the standard frame,
            // the symmetrized coordinates
            void detect(const Eigen::MatrixXd& coords_start,
                        const std::vector<unsigned>& q,
                        const SymmetryTolerances& tol,
                        unsigned max_axis_rep);

            // lowers the symmetry found by detect() to the requested group
            void lower(const Eigen::MatrixXd& coords_start,
                       const SymmetryGroup& requested,
                       const SymmetryTolerances& tol,
                       unsigned max_axis_rep);

            // coords: 3 x n in the standard frame; sets the permutation
            // representation, the symmetrized coordinates and the unique
            // atoms, and refines the rotation to the standard frame
            void symmetrize_coords(Eigen::MatrixXd coords, double tol_dist);

            // replaces the standard orientation found by the one nearest
            // to the frame of coords_start (NEAREST_FRAME)
            void choose_nearest_frame(const Eigen::MatrixXd& coords_start,
                                      double tol_dist);
        };
    }
}

#endif
