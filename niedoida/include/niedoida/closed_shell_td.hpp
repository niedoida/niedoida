/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CLOSED_SHELL_TD_HPP
#define NIEDOIDA_CLOSED_SHELL_TD_HPP

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include <Eigen/Dense>

#include "core_kit/integral_engine_factory.hpp"
#include "core_kit/system.hpp"
#include "core_kit/two_electron_operator.hpp"
#include "input_data.hpp"
#include "td_kit/double_excitations.hpp"
#include "td_kit/dress.hpp"
#include "td_kit/restricted_td.hpp"
#include "td_kit/xc_kernel_generator.hpp"

namespace niedoida {
    // "i->a" with the MOs counted from 1
    std::string label(const td::DoubleCouplings::Single& s, unsigned no_occ);

    // "i->a,j->b"
    std::string label(const td::DoubleCouplings::Configuration& d,
                      unsigned no_occ);

    // the same, with "(T)" for the singlet made of two triplet excitations
    std::string label(const td::DoubleExcitation& d, unsigned no_occ);

    // whether an MO, counted from 0, belongs to a degenerate level; see
    // core::mo_degeneracy
    bool is_degenerate(
        std::size_t mo,
        const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy);

    /**
     * The excited states of a closed-shell reference at one geometry, by the
     * method of the td section of the input: what single points and geometry
     * optimizations have in common.
     */
    class ClosedShellTD {
    public:
        typedef td::DoubleCouplings::Single Single;
        typedef td::DoubleCouplings::Configuration Configuration;

        /**
         * @param kernel_generator the XC kernel; null for Hartree-Fock
         * @param hf_exchange the operator of the exact exchange
         * @throws std::runtime_error if more states are requested than
         *         there are
         */
        ClosedShellTD(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
            const InputData::TDParams& params,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                two_e_ie_factory,
            std::shared_ptr<td::XCMultiKernelGenerator> kernel_generator,
            const core::TwoElectronOperator& hf_exchange);

        const std::shared_ptr<const core::System>& system() const
        {
            return m_system;
        }
        const Eigen::MatrixXd& mo_coeffs() const { return m_mo_coeffs; }
        const Eigen::VectorXd& eps() const { return m_eps; }
        const InputData::TDParams& params() const { return m_params; }
        const std::shared_ptr<const core::TwoElectronIntegralEngineFactory>&
        two_e_ie_factory() const
        {
            return m_two_e_ie_factory;
        }
        const std::shared_ptr<td::XCMultiKernelGenerator>&
        kernel_generator() const
        {
            return m_kernel_generator;
        }
        const core::TwoElectronOperator& hf_exchange() const
        {
            return m_hf_exchange;
        }

        unsigned no_occ() const { return m_no_occ; }
        // the active orbitals
        unsigned no_active_occ() const { return m_no_occ - m_params.no_frozen; }
        unsigned no_active_virt() const { return m_no_active_virt; }

        unsigned no_states() const { return m_no_states; }
        unsigned no_roots() const { return m_no_roots; }

        // the states without dressing: CIS, TDA, TDHF or TDDFT
        std::unique_ptr<td::RestrictedTD>
        solve(td::RestrictedTD::Multiplicity multiplicity) const;

        // the state and the configuration of dress_method iterative; all the
        // undressed singlet states have to be converged
        td::Dress create_dress(const td::RestrictedTD& undressed) const;

        // the singlet states of the last iteration of dress_method iterative
        struct Iterated {
            std::unique_ptr<td::RestrictedTD> states;
            bool converged;
        };

        /**
         * @param dress an active one, and the energy of its state follows the
         *        iterations
         * @param report called with the states of every iteration
         */
        Iterated dress_iteratively(
            td::Dress& dress,
            const td::RestrictedTD& undressed,
            const std::function<void(const td::RestrictedTD&)>& report) const;

        // the doubly excited configurations of dress_double, or HOMO,HOMO ->
        // LUMO,LUMO
        std::vector<Configuration> configurations() const;

        // the singlet states with doubly excited configurations, dress_method
        // linear
        struct Dressed {
            // rows of the bordered matrix
            td::DoublesBorder border;
            // for the energies of the configurations from those of the
            // undressed states: the states of their single excitations
            std::map<Single, Eigen::Index> main_states;
            // a td::LinearDressing too
            std::unique_ptr<td::RestrictedTD> states;
        };

        /**
         * @param undressed the singlet states without dressing, all of them
         *        converged; needed for dress_double_energies excitation,
         *        otherwise it can be null
         * @param no_states the number of states to converge
         */
        Dressed dress(const std::vector<Configuration>& configurations,
                      const td::RestrictedTD* undressed,
                      unsigned no_states) const;

    private:
        // the state in which the single excitation has its largest weight
        Eigen::Index main_state(const Single& s,
                                const td::RestrictedTD& undressed) const;

        const std::shared_ptr<const core::System> m_system;
        const Eigen::MatrixXd m_mo_coeffs;
        const Eigen::VectorXd m_eps;
        const InputData::TDParams m_params;
        const std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
            m_two_e_ie_factory;
        const std::shared_ptr<td::XCMultiKernelGenerator> m_kernel_generator;
        const core::TwoElectronOperator m_hf_exchange;

        const unsigned m_no_occ;
        const unsigned m_no_active_virt;
        unsigned m_no_states;
        unsigned m_no_roots;
    };
}

#endif
