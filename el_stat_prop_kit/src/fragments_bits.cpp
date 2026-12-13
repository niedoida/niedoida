/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include<stdexcept>
#include<el_stat_prop_kit/fragments_bits.hpp>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace el_stat_prop {

    // *****************************************************************************
    // ***********        FragmentBit - abstract base class:          **************
    // *****************************************************************************

    FragmentBit::FragmentBit(const SystemAdapterAbstractBase& system) :
    m_system(system) {
    }

    FragmentBit::~FragmentBit() = default;

    // *****************************************************************************
    // ***********        FragmentTag - concrete classes:             **************
    // *****************************************************************************

    MullikenBit::MullikenBit(
            tag_t tag,
            const SystemAdapterAbstractBase& system) :
    FragmentBit(system),
    m_tag(tag) {
    }

    Eigen::MatrixXd MullikenBit::trim_electron_operator(const Eigen::MatrixXd& one_electron_operator) const {
        // acquisition necessary data:
        const la::Span atomic_spans = m_system.atomic_basis_span(m_tag.m_atom);
        const unsigned n_basis = m_system.n_basis();
        // formal argument validity check:
        if (one_electron_operator.rows() != n_basis || one_electron_operator.cols() != n_basis) {
            std::string message = "The one_electron_operator formal argument has wrong shape.";
            throw std::invalid_argument(message);
        }
        // calculations: 
        Eigen::MatrixXd result = Eigen::MatrixXd::Zero(n_basis, n_basis);
        result(Eigen::all, atomic_spans) = one_electron_operator(Eigen::all, atomic_spans);
        return ( result + result.transpose()) / 2.0;
    }

    Eigen::VectorXd MullikenBit::trim_nuclei_contraction_coeffs(const Eigen::VectorXd& nuclei_contraction_coeffs) const {
        // acquisition necessary data:
        const unsigned n_atom = m_system.n_atoms();
        // formal argument validity check:
        if (nuclei_contraction_coeffs.rows() != n_atom) {
            std::string message = "The nuclei_contraction_coeffs formal argument has wrong shape.";
            throw std::invalid_argument(message);
        }
        // calculations: 
        Eigen::VectorXd result = Eigen::VectorXd::Zero(n_atom);
        result(m_tag.m_atom) = nuclei_contraction_coeffs(m_tag.m_atom);
        return result;
    }

    // *****************************************************************************

    LowdinBit::LowdinBit(
            tag_t tag,
            const SystemAdapterAbstractBase& system) :
    FragmentBit(system),
    m_tag(tag) {
    }

    Eigen::MatrixXd LowdinBit::trim_electron_operator(const Eigen::MatrixXd& one_electron_operator) const {
        // acquisition necessary data:
        const la::Span atomic_spans = m_system.atomic_basis_span(m_tag.m_atom);
        const unsigned n_basis = m_system.n_basis();
        // formal argument validity check:
        if (one_electron_operator.rows() != n_basis || one_electron_operator.cols() != n_basis) {
            std::string message = "The one_electron_operator formal argument has wrong shape.";
            throw std::invalid_argument(message);
        }
        // calculations:
        const Eigen::MatrixXd tmp =
                m_system.sqrt_overlap_matrix()(Eigen::all, atomic_spans) *
                m_system.inv_sqrt_overlap_matrix()(atomic_spans, Eigen::all);
        Eigen::MatrixXd result = tmp * one_electron_operator;
        return (result + result.transpose()) / 2.0;
    }

    Eigen::VectorXd LowdinBit::trim_nuclei_contraction_coeffs(const Eigen::VectorXd& nuclei_contraction_coeffs) const {
        // acquisition necessary data:
        const unsigned n_atom = m_system.n_atoms();
        // formal argument validity check:
        if (nuclei_contraction_coeffs.rows() != n_atom) {
            std::string message = "The nuclei_contraction_coeffs formal argument has wrong shape.";
            throw std::invalid_argument(message);
        }
        // calculations: 
        Eigen::VectorXd result = Eigen::VectorXd::Zero(n_atom);
        result(m_tag.m_atom) = nuclei_contraction_coeffs(m_tag.m_atom);
        return result;
    }

} // end of namespace el_stat_prop
