/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_ROHF_HPP
#define NIEDOIDA_SCF_KIT_ROHF_HPP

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
         * @brief The class implements Restricted Open-shell Hartree-Fock algorithm.
         *
         */
        class ROHF: public SCF {
        public:
            ROHF(std::shared_ptr<const core::System> s, 
                 std::unique_ptr<core::Occupations> occupations,
                 std::unique_ptr<core::FockMatrixGenerator> fock_matrix_generator,
                 std::unique_ptr<const DiagonalizeFockMatrix> diagonalize_fock_matrix,
                 std::unique_ptr<ConvergenceAccelerator> convergence_accelerator,
                 bool incremental,
                 std::optional<double> shift_1, std::optional<double> shift_2,
                 double energy_threshold = 1e-2, double density_threshold = 1e-2,
                 bool hold_occupations = false);

            bool is_restricted() const override { return true; }

            void set_initial_density_matrix(
                const Eigen::MatrixXd&,
                const Eigen::MatrixXd&) override;

            void hold_occupations() override;
            bool occupations_held() const override;

            bool next_iteration() override;

            bool is_converged() const override;

            const Eigen::VectorXd& mo_energies(core::Spin) const override;
            const Eigen::MatrixXd& mo_coefficients(core::Spin) const override;
            const Eigen::VectorXd& mo_occupations(core::Spin) const override;
            const std::vector<std::size_t>& mo_irreps(core::Spin) const override;
            const Eigen::MatrixXd& density_matrix(core::Spin) const override;
            double electronic_energy() const override;
            double efield_energy() const override;
            double energy() const override;
            const Eigen::MatrixXd& fock_matrix(core::Spin) const override;

        private:
            bool do_next_iteration(bool allow_incremental);

            IncrementalBuilds m_incremental_builds;
            OccupationHold m_occupation_hold;
            FreeRotations m_free_rotations;
            // whether the last build of the Fock matrix was incremental
            bool m_last_build_incremental = false;

            const Eigen::MatrixXd m_S;
            const Eigen::MatrixXd m_B;
            const Eigen::MatrixXd m_h;

            std::unique_ptr<core::Occupations> m_occ;

            Eigen::MatrixXd m_P[2];
            Eigen::MatrixXd m_prev_P[2];

            Eigen::MatrixXd m_C;
            std::vector<std::size_t> m_mo_irreps;
            Eigen::VectorXd m_n[2];

            Eigen::MatrixXd m_J;
            Eigen::MatrixXd m_K[2];
            Eigen::MatrixXd m_g;
            Eigen::MatrixXd m_F;

            double m_E;
            double m_prev_E;

            const double m_energy_threshold;
            const double m_density_threshold;

            bool m_energy_converged;
            bool m_density_converged;

            Eigen::VectorXd m_epsilons;

            std::shared_ptr<const core::System> m_system;
            std::unique_ptr<core::FockMatrixGenerator> m_fock_matrix_generator;
            std::unique_ptr<const DiagonalizeFockMatrix> m_diagonalize_fock_matrix;
            std::unique_ptr<ConvergenceAccelerator> m_convergence_accelerator;
            std::optional<double> m_shift_1;
            std::optional<double> m_shift_2;
            bool m_first_iteration;
        };

        inline
        const Eigen::VectorXd& ROHF::mo_energies(core::Spin) const
        {
            return m_epsilons;
        }

        inline
        const Eigen::MatrixXd& ROHF::mo_coefficients(core::Spin) const
        {
            return m_C;
        }

        inline
        const Eigen::VectorXd& ROHF::mo_occupations(core::Spin s) const
        {
            return m_n[s];
        }

        inline
        const std::vector<std::size_t>& ROHF::mo_irreps(core::Spin) const
        {
            return m_mo_irreps;
        }

        inline
        const Eigen::MatrixXd& ROHF::density_matrix(core::Spin s) const
        {
            return m_P[s];
        }

        inline
        double ROHF::electronic_energy() const
        {
            return m_fock_matrix_generator->electronic_energy();
        }

        inline
        double ROHF::efield_energy() const
        {
            return *(m_system->efield_energy);
        }

        inline
        double ROHF::energy() const
        {
            return m_fock_matrix_generator->energy();
        }

        inline
        const Eigen::MatrixXd& ROHF::fock_matrix(core::Spin) const
        {
            return m_F;
        }
    }
}

#endif
