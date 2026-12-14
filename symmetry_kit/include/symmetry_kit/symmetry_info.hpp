/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SYMMETRY_KIT_SYMMETRY_INFO_HPP
#define NIEDOIDA_SYMMETRY_KIT_SYMMETRY_INFO_HPP

#include <Eigen/Dense>

#include "symmetry_group.hpp"
#include <stdexcept> // for implementation of NoneSymmetryInfo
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
        };


        class NoneSymmetryInfo : public AbstractSymmetryInfo {
	public:
          NoneSymmetryInfo(const Eigen::MatrixXd& coords) : _symmetrized_coords(coords.transpose()),
						      _rotation_to_std_frame(Eigen::MatrixXd::Identity(3, 3)),
						      _translation_to_std_frame(Eigen::VectorXd::Zero(3)){
	  }; // ctr-args: coords: 3 x n_atom

	  const SymmetryGroup& symmetry_group() const override {
	    throw std::logic_error("Do not apply.");	    
	  }

	  const FiniteSymmetryGroup& finite_symmetry_group() const override {
	    throw std::logic_error("Do not apply.");
	  }

	  const Eigen::MatrixXd& rotation_to_std_frame() const override {
	    return _rotation_to_std_frame; 
	  }

	  const Eigen::VectorXd& translation_to_std_frame() const override {
	    return  _translation_to_std_frame;
	  }

	  const Eigen::MatrixXd& symmetrized_coords() const override {
	    return _symmetrized_coords;
	  }

	  const std::vector<std::vector< unsigned> >& perm_rep() const override {
	    throw std::logic_error("Do not apply.");
	  }

	  const std::vector<unsigned>& unique_atoms() const override {
	    throw std::logic_error("Do not apply.");
	  }

	private:
            Eigen::MatrixXd _symmetrized_coords;
            // dynamic types: the accessors return references to these
            Eigen::MatrixXd _rotation_to_std_frame;
            Eigen::VectorXd _translation_to_std_frame;
        };


        /**
         * Tolerances of symmetry detection, one for each kind of quantity
         * compared, so that they can be scaled to the units of the
         * coordinates (see scaled()).
         */
        struct SymmetryTolerances {
            // distances between atoms and lengths of position vectors
            double dist;
            // |(b - a) x (c - a)| below which atoms a, b, c are taken as
            // collinear (length^2)
            double area;
            // components of unit vectors along symmetry axes (dimensionless)
            double direction;
            // differences of principal moments of the nuclear-charge
            // weighted inertia tensor taken as degenerate (length^2)
            double inertia;
            // smallest principal moment of a linear molecule (length^2)
            double linear;

            /**
             * The tolerances that SymmetryInfo has always used with a
             * single tol_dist: it bounds distances, areas and axis
             * directions alike.
             */
            static SymmetryTolerances uniform(double tol_dist,
                                              double tol_eigenvectors = 1e-1,
                                              double tol_linear = 1e-2)
            {
                return {tol_dist, tol_dist, tol_dist, tol_eigenvectors, tol_linear};
            }

            /**
             * The same tolerances for coordinates multiplied by
             * length_factor (e.g. angstrom_to_bohr).
             */
            SymmetryTolerances scaled(double length_factor) const
            {
                const double f2 = length_factor * length_factor;
                return {dist * length_factor, area * f2, direction, inertia * f2, linear * f2};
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

            SymmetryInfo(
                const Eigen::MatrixXd& coords,
                const std::vector<unsigned>& q,
                const SymmetryTolerances& tol,
                unsigned max_axis_rep = 4);
            SymmetryInfo(
                const Eigen::MatrixXd& coords,
                const std::vector<unsigned>& q, 
                double tol_dist,
                unsigned max_axis_rep = 4,
                double tol_eigenvectors=1e-1);
            SymmetryType symmetry_type() const;
            TopType top_type() const;
            const SymmetryGroup& symmetry_group() const override;
            const FiniteSymmetryGroup& finite_symmetry_group() const override;
            const Eigen::MatrixXd& rotation_to_std_frame() const override;
            const Eigen::VectorXd& translation_to_std_frame() const override;
            const Eigen::MatrixXd& symmetrized_coords() const override;
            const std::vector<std::vector< unsigned> >& perm_rep() const override;
            const std::vector<unsigned>& unique_atoms() const override;

        private:
            SymmetryType _symmetry_type;  //vide supra
            TopType _top_type;
            const SymmetryGroup* _symmetry_group;
            const FiniteSymmetryGroup* _finite_symmetry_group;
            Eigen::MatrixXd _rotation_to_std_frame; // rotation (incl. reflections) to std. orientation
            Eigen::VectorXd _translation_to_std_frame;
            Eigen::MatrixXd _symmetrized_coords;
            std::vector<unsigned> _unique_atoms;
            std::vector<std::vector<unsigned> > _perm_rep;

            void find_symmetry_atomic(unsigned max_axis_rep);

            void find_symmetry_linear(
                const Eigen::MatrixXd& coords,
                const std::vector<unsigned>& q,
                const Eigen::VectorXd& principal_axis,
                double tol_dist);

            void find_symmetry_asymmetric_top(
                const Eigen::MatrixXd& passed_coords,
                const std::vector<unsigned>& q,
                const Eigen::VectorXd& principal_axis,
                double tol_dist);

            void find_symmetry_symmetric_top(
                const Eigen::MatrixXd& passed_coords,
                const std::vector<unsigned>& q,
                double tol_dist,
                double tol_eigenvect);


            void find_symmetry_spheric_top(
                const Eigen::MatrixXd& passed_coords,
                const std::vector<unsigned>& q,
                double tol_dist);

            void downgrade_infinite_symm_group(
                unsigned max_axis_rep );

            void symmetrize_coords(const Eigen::MatrixXd& coords);
        };
    }
}

#endif
