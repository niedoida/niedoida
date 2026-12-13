/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef SIMPLE_SYSTEM_ADAPTER_HPP
#define SIMPLE_SYSTEM_ADAPTER_HPP

#include<memory>
#include<vector>

#include<el_stat_prop_kit/adapter.hpp>
#include "misc_kit/linear_algebra.hpp"

namespace el_stat_prop {

    class SimpleSystemAdapter : public SystemAdapterBase {
    public:
        unsigned n_atoms() const override;
        Eigen::Vector3d atom_coords_std_frame(unsigned atom) const override;
        unsigned n_basis() const override;
        niedoida::la::Span atomic_basis_span(unsigned atom) const override;
        Eigen::Matrix3d rotation_to_std_frame() const override;
        Eigen::Vector3d translation_to_std_frame() const override;
        Eigen::MatrixXd overlap_matrix() const override;
        Eigen::MatrixXd r_std_oritent_matrix(Direction) const override;
        Eigen::MatrixXd rr_std_oritent_matrix(Direction, Direction) const override;
        double nuclei_charge(unsigned atom) const override;
        Eigen::MatrixXd density_operator(int spin) const override;
        // Set functions:
        SimpleSystemAdapter& set_n_atoms(unsigned);
        SimpleSystemAdapter& set_atom_coords_std_frame(const Eigen::MatrixXd&); // expects matrix size: 3 x n_atoms
        SimpleSystemAdapter& set_n_basis(unsigned);
        SimpleSystemAdapter& set_atomic_basis_sizes(const std::vector<unsigned>&); // expects vector size: n_atoms
        SimpleSystemAdapter& set_rotation_to_std_frame(const Eigen::Matrix3d&);
        SimpleSystemAdapter& set_translation_to_std_frame(const Eigen::Vector3d&);
        SimpleSystemAdapter& set_overlap_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_x_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_y_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_z_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_xx_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_xy_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_xz_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_yy_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_yz_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_zz_std_oritent_matrix(const Eigen::MatrixXd&);
        SimpleSystemAdapter& set_nuclei_charges(const Eigen::VectorXd&);
        SimpleSystemAdapter& set_density_operators(const Eigen::MatrixXd&, const Eigen::MatrixXd&);
    private:
        void check_out_of_range(unsigned atom) const;
        std::shared_ptr<unsigned> m_n_atoms;
        std::shared_ptr<Eigen::MatrixXd> m_atom_coords_std_frame;
        std::shared_ptr<unsigned> m_n_basis;
        std::shared_ptr<std::vector<niedoida::la::Span>> m_atomic_basis_span;
        std::shared_ptr<Eigen::Matrix3d> m_rotation_to_std_frame;
        std::shared_ptr<Eigen::Vector3d> m_translation_to_std_frame;
        std::shared_ptr<Eigen::MatrixXd> m_overlap_matrix;
        niedoida::la::Field<std::shared_ptr<Eigen::MatrixXd>> m_r_std_oritent_matrices
        {
            3, 1, 1
        };
        niedoida::la::Field<std::shared_ptr<Eigen::MatrixXd>> m_rr_std_oritent_matrices
        {
            3, 3, 1
        };
        std::shared_ptr<Eigen::VectorXd> m_nuclei_charges;
        std::shared_ptr<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>> m_density_operators;
    };

} // end of namespace el_stat_prop

#endif

