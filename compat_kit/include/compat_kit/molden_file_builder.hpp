/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_COMPAT_KIT_MOLDEN_FILE_BUILDER_HPP
#define NIEDOIDA_COMPAT_KIT_MOLDEN_FILE_BUILDER_HPP

#include <iosfwd>
#include <memory>

#include <Eigen/Dense>

#include "core_kit/system.hpp"

namespace niedoida {
    namespace compat {
        class MoldenFileBuilder {
        public:
            MoldenFileBuilder(std::shared_ptr<const core::System> system);

            /* There are several variants of this function */

            // for UHF: a set of MOs for each spin, with explicit occupation
            // numbers
            void add_scf_step(double energy,
                              const Eigen::VectorXd& mo_energies_alpha,
                              const Eigen::VectorXd& mo_energies_beta,
                              const Eigen::MatrixXd& mo_coeffs_alpha,
                              const Eigen::MatrixXd& mo_coeffs_beta,
                              const Eigen::VectorXd& mo_occups_alpha,
                              const Eigen::VectorXd& mo_occups_beta);

            // for RHF and ROHF (there is no reason to double MOs in such a
            // case) with explicit occupation numbers, those of both spins
            // together: 2 for a doubly occupied orbital
            void add_scf_step(double energy,
                              const Eigen::VectorXd& mo_energies,
                              const Eigen::MatrixXd& mo_coeffs,
                              const Eigen::VectorXd& mo_occups);

            // for UHF without explicit occupation numbers
            // (they will be taken from system->occupations)
            void add_scf_step(double energy,
                              const Eigen::VectorXd& mo_energies_alpha,
                              const Eigen::VectorXd& mo_energies_beta,
                              const Eigen::MatrixXd& mo_coeffs_alpha,
                              const Eigen::MatrixXd& mo_coeffs_beta);

            // for RHF and ROHF without explicit occupation numbers
            // (they will be taken from system->occupations)
            void add_scf_step(double energy,
                              const Eigen::VectorXd& mo_energies,
                              const Eigen::MatrixXd& mo_coeffs);


            void write(std::ostream&);

        private:
            std::shared_ptr<const core::System> m_system;

            std::vector<double> m_scf_energies;
            Eigen::MatrixXd m_mo_coeffs[2];
            Eigen::VectorXd m_mo_energies[2];
            Eigen::VectorXd m_mo_occups[2];

            bool m_has_two_mo_sets = false;
        };
    }
}

#endif
