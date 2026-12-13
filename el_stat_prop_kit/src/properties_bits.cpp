/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include<stdexcept>

#include<el_stat_prop_kit/properties_bits.hpp>
#include<el_stat_prop_kit/direction_enum.hpp>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace el_stat_prop {


    // *****************************************************************************
    // ***********      PropertyBit - abstract base class:            **************
    // *****************************************************************************

    PropertyBit::PropertyBit(
            const SystemAdapterAbstractBase& system) :
    m_system(system) {
    }

    double PropertyBit::value_electron(Eigen::MatrixXd density_matrix_alpha, Eigen::MatrixXd density_matrix_beta) const {
        const Eigen::MatrixXd o = electron_operator();
        // TO DO: napisac to bez mniezenia maciezowego.
        return (density_matrix_alpha * o).trace() + (density_matrix_beta * o).trace();
    }

    double PropertyBit::value_electron() const {
        return value_electron(m_system.density_operator(0), m_system.density_operator(1));
    }

    double PropertyBit::value_nuclei(Eigen::VectorXd nuclei_charges) const {
        //nuclei_charges.print("nuclei_charges:");
        const Eigen::VectorXd coefs = nuclei_contraction_coeffs();
        //coefs.print("coefs:");
        return coefs.dot(nuclei_charges);
    }

    double PropertyBit::value_nuclei() const {
        Eigen::VectorXd nuclei_charges = Eigen::VectorXd::Zero(m_system.n_atoms());
        for (unsigned atom = 0; atom < m_system.n_atoms(); ++atom) {
            nuclei_charges(atom) = m_system.nuclei_charge(atom);
        }
        return value_nuclei(nuclei_charges);
    }

    double PropertyBit::value() const {
        return value_nuclei() + value_electron();
    }

    // *****************************************************************************
    // ***********      PropertyBit - concrete classes:                *************
    // *****************************************************************************

    ChargeBit::ChargeBit(
            tag_t tag, const SystemAdapterAbstractBase& system) :
    PropertyBit(system) {
    }

    Eigen::MatrixXd ChargeBit::electron_operator() const {
        return -m_system.overlap_matrix();
    }

    Eigen::VectorXd ChargeBit::nuclei_contraction_coeffs() const {
        Eigen::VectorXd result = Eigen::VectorXd::Ones(m_system.n_atoms());
        return result;
    }

    // *****************************************************************************

    DipoleMomentBit::DipoleMomentBit(
            tag_t tag, const SystemAdapterAbstractBase& system) :
    PropertyBit(system),
    m_tag(tag),
    m_reference_point_bit(bit_from_tag<ReferencePointBit, ReferencePointBitsList>(*(m_tag.m_reference_point), m_system)) {
        if (!m_reference_point_bit) {
            throw std::logic_error("Fail to create reference-point-bit in dipole-moment-bit.");
        }
    }

    /* Helper function.
     * Returns the rank1-direction represented as a vector on inp basis. */
    static Eigen::Vector3d concretize_direction(
            Orient orient, Direction direction,
            const Eigen::Matrix3d & rotation_to_std_frame) {

        Eigen::Vector3d resut = direction_to_vec<Eigen::VectorXd>(direction);
        switch (orient) {
            case (Orient::stdOrient):
                return resut;
            case (Orient::inpOrient):
                return rotation_to_std_frame * resut;
            default: exit(54);
        }
    }

    Eigen::MatrixXd DipoleMomentBit::electron_operator() const {
        // acquisition of necessary data:
        const Eigen::Vector3d direction = concretize_direction(
                m_tag.m_orient, m_tag.m_direction,
                m_system.rotation_to_std_frame());
        const Eigen::Vector3d reference_point = m_reference_point_bit->reference_point();
        const unsigned n_basis = m_system.n_basis();
        // calculations: 
        Eigen::MatrixXd result = Eigen::MatrixXd::Zero(n_basis, n_basis);
        result -= m_system.r_std_oritent_matrix(Direction::x) * direction(0);
        result -= m_system.r_std_oritent_matrix(Direction::y) * direction(1);
        result -= m_system.r_std_oritent_matrix(Direction::z) * direction(2);
        const double contraction = reference_point.dot(direction);
        result += m_system.overlap_matrix() * contraction;
        return result;
    }

    Eigen::VectorXd DipoleMomentBit::nuclei_contraction_coeffs() const {
        Eigen::VectorXd result = Eigen::VectorXd::Zero(m_system.n_atoms());
        // acquisition of necessary data:
        using BitsList = PossibleBitsList<
                StdOrientReferencePointBit,
                InpOrientReferencePointBit,
                AtomReferencePointBit>;
        const auto reference_point_bit = bit_from_tag<ReferencePointBit, BitsList>(
                *(m_tag.m_reference_point), m_system);
        const Eigen::Vector3d direction = concretize_direction(
                m_tag.m_orient, m_tag.m_direction,
                m_system.rotation_to_std_frame());
        const Eigen::Vector3d reference_point = reference_point_bit->reference_point();
        // calculations: 
        for (unsigned atom = 0; atom < m_system.n_atoms(); ++atom) {
            const Eigen::Vector3d pos = m_system.atom_coords_std_frame(atom);
            const Eigen::Vector3d temp = pos - reference_point;
            result(atom) = temp.dot(direction);
        }
        return result;
    }

    // *****************************************************************************

    QuadrupoleMomentBit::QuadrupoleMomentBit(
            tag_t tag, const SystemAdapterAbstractBase& system) :
    PropertyBit(system),
    m_tag(tag),
    m_reference_point_bit(bit_from_tag<ReferencePointBit, ReferencePointBitsList>(*(m_tag.m_reference_point), m_system)) {
        if (!m_reference_point_bit) {
            throw std::logic_error("Fail to create reference-point-bit in quadrupole-moment-bit.");
        }
    }

    /* Helper function.
     * Returns the rank2-direction represented as a vector on inp basis. */
    static Eigen::Matrix3d concretize_direction2(
            Orient orient, Direction2 direction,
            const Eigen::Matrix3d & rotation_to_std_frame) {
        auto directions = direction2_to_directions_pair(direction);
        const Eigen::RowVectorXd v1 = direction_to_vec<Eigen::RowVectorXd>(directions.first);
        const Eigen::VectorXd v2 = direction_to_vec<Eigen::VectorXd>(directions.second);
        switch (orient) {
            case (Orient::stdOrient):
                return la::kron(v1, v2);
            case (Orient::inpOrient):
                return la::kron(v1 * rotation_to_std_frame.transpose(), rotation_to_std_frame * v2);
            default: exit(56);
        }
    }

    Eigen::MatrixXd QuadrupoleMomentBit::electron_operator() const {
        // acquisition of necessary data:
        const Eigen::Matrix3d direction2 = concretize_direction2(
                m_tag.m_orient, m_tag.m_direction,
                m_system.rotation_to_std_frame());
        const Eigen::Vector3d reference_point = m_reference_point_bit->reference_point();
        const unsigned n_basis = m_system.n_basis();
        // calculations: 
        const Eigen::Matrix3d direction2_symm = (direction2 + direction2.transpose()) / 2;
        Eigen::MatrixXd result = Eigen::MatrixXd::Zero(n_basis, n_basis);
        result -= m_system.rr_std_oritent_matrix(Direction::x, Direction::x) * direction2_symm(0, 0);
        result -= m_system.rr_std_oritent_matrix(Direction::x, Direction::y) * direction2_symm(0, 1) * 2;
        result -= m_system.rr_std_oritent_matrix(Direction::x, Direction::z) * direction2_symm(0, 2) * 2;
        result -= m_system.rr_std_oritent_matrix(Direction::y, Direction::y) * direction2_symm(1, 1);
        result -= m_system.rr_std_oritent_matrix(Direction::y, Direction::z) * direction2_symm(1, 2) * 2;
        result -= m_system.rr_std_oritent_matrix(Direction::z, Direction::z) * direction2_symm(2, 2);
        const Eigen::Vector3d temp_contraction1 = direction2_symm * reference_point;
        result += 2 * m_system.r_std_oritent_matrix(Direction::x) * temp_contraction1(0);
        result += 2 * m_system.r_std_oritent_matrix(Direction::y) * temp_contraction1(1);
        result += 2 * m_system.r_std_oritent_matrix(Direction::z) * temp_contraction1(2);
        const double temp_contraction2 = reference_point.dot(temp_contraction1);
        result -= m_system.overlap_matrix() * temp_contraction2;
        return result;
    }

    Eigen::VectorXd QuadrupoleMomentBit::nuclei_contraction_coeffs() const {
        Eigen::VectorXd result = Eigen::VectorXd::Zero(m_system.n_atoms());
        // acquisition of necessary data:
        using BitsList = PossibleBitsList<
                StdOrientReferencePointBit,
                InpOrientReferencePointBit,
                AtomReferencePointBit>;
        const auto reference_point_bit = bit_from_tag<ReferencePointBit, BitsList>(
                *(m_tag.m_reference_point), m_system);
        const Eigen::Matrix3d direction2 = concretize_direction2(
                m_tag.m_orient, m_tag.m_direction,
                m_system.rotation_to_std_frame());
        const Eigen::Vector3d reference_point = reference_point_bit->reference_point();
        // calculations: 
        for (unsigned atom = 0; atom < m_system.n_atoms(); ++atom) {
            const Eigen::Vector3d pos = m_system.atom_coords_std_frame(atom);
            const Eigen::Vector3d temp = pos - reference_point;
            result(atom) = temp.dot(direction2 * temp);
        }
        return result;
    }

} // end of namespace el_stat_prop
