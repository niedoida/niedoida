/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_UHF_HPP
#define NIEDOIDA_SCF_KIT_UHF_HPP

#include <optional>
#include <memory>


#include "scf_kit/scf.hpp"
#include "scf_kit/diagonalize_fock_matrix.hpp"
#include "scf_kit/convergence_accelerators.hpp"
#include "scf_kit/incremental_builds.hpp"
#include "scf_kit/free_rotations.hpp"
#include "scf_kit/occupation_hold.hpp"
#include "core_kit/system.hpp"
#include "core_kit/occupations.hpp"
#include "core_kit/fock_matrix_generator.hpp"

namespace niedoida {
    namespace scf {
        /**
         * @ingroup scf_kit
         *
         * @brief The class implements Unrestricted Hartree-Fock algorithm.
         *
         */
        class UHF: public SCF {
        public:
            UHF(std::shared_ptr<const core::System> s, 
                std::unique_ptr<core::Occupations> occupations,
                std::unique_ptr<core::FockMatrixGenerator> fock_matrix_generator,
                std::unique_ptr<const DiagonalizeFockMatrix> diagonalize_fock_matrix,
                std::unique_ptr<ConvergenceAccelerator> convergence_accelerator,
                bool incremental,
                std::optional<double> shift_1, std::optional<double> shift_2,
                double energy_threshold = 1e-2, double density_threshold = 1e-2,
                bool hold_occupations = false);

            bool is_restricted() const { return false; }

            void set_initial_density_matrix(
                const Eigen::MatrixXd&,
                const Eigen::MatrixXd&);

            void hold_occupations();
            bool occupations_held() const;

            bool next_iteration();

            bool is_converged() const;

            const Eigen::VectorXd& mo_energies(core::Spin) const;
            const Eigen::MatrixXd& mo_coefficients(core::Spin) const;
            const Eigen::VectorXd& mo_occupations(core::Spin) const;
            const std::vector<std::size_t>& mo_irreps(core::Spin) const;
            const Eigen::MatrixXd& density_matrix(core::Spin) const;
            double electronic_energy() const;
            double efield_energy() const;
            double energy() const;
            const Eigen::MatrixXd& fock_matrix(core::Spin) const;

        private:
            bool do_next_iteration(bool allow_incremental);

            IncrementalBuilds m_incremental_builds;
            OccupationHold m_occupation_hold[2];
            FreeRotations m_free_rotations;
            // whether the last build of the Fock matrix was incremental
            bool m_last_build_incremental = false;

            const Eigen::MatrixXd m_S;
            const Eigen::MatrixXd m_B;
            const Eigen::MatrixXd m_h;

            std::unique_ptr<core::Occupations> m_occ;

            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_prev_P[2];

            Eigen::MatrixXd m_C[2];
            std::vector<std::size_t> m_mo_irreps[2];
            Eigen::VectorXd m_n[2];

            Eigen::MatrixXd m_J;
            Eigen::MatrixXd m_K[2];
            Eigen::MatrixXd m_g[2];
            Eigen::MatrixXd m_F[2];

            double m_E;
            double m_prev_E;

            const double m_energy_threshold;
            const double m_density_threshold;

            bool m_energy_converged;
            bool m_density_converged;

            std::unique_ptr<core::FockMatrixGenerator> m_fock_matrix_generator;
            std::unique_ptr<const DiagonalizeFockMatrix> m_diagonalize_fock_matrix;
            std::unique_ptr<ConvergenceAccelerator> m_convergence_accelerator;
            Eigen::VectorXd m_epsilons[2];
            std::shared_ptr<const core::System> m_system;
            std::optional<double> m_shift_1;
            std::optional<double> m_shift_2;
            bool m_first_iteration;
        };

        inline
        const Eigen::VectorXd& UHF::mo_energies(core::Spin s) const
        {
            return m_epsilons[s];
        }

        inline
        const Eigen::MatrixXd& UHF::mo_coefficients(core::Spin s) const
        {
            return m_C[s];
        }

        inline
        const Eigen::VectorXd& UHF::mo_occupations(core::Spin s) const
        {
            return m_n[s];
        }

        inline
        const std::vector<std::size_t>& UHF::mo_irreps(core::Spin s) const
        {
            return m_mo_irreps[s];
        }

        inline
        const Eigen::MatrixXd& UHF::density_matrix(core::Spin s) const
        {
            return m_P[s];
        }

        inline
        double UHF::electronic_energy() const
        {
            return m_fock_matrix_generator->electronic_energy();
        }

        inline
        double UHF::efield_energy() const
        {
            return *(m_system->efield_energy);
        }

        inline
        double UHF::energy() const
        {
            return m_fock_matrix_generator->energy();
        }

        inline
        const Eigen::MatrixXd& UHF::fock_matrix(core::Spin s) const
        {
            return m_F[s];
        }
    }
}

#endif
