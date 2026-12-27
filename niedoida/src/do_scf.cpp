/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/phys_consts.hpp"
#include <algorithm>

namespace niedoida {
    double output_energy_unit(const InputData& input_data)
    {
        return (input_data.units.energy_unit ==
                InputData::Units::ENERGY_UNIT_HARTREE)
                   ? 1
                   : 1 / misc::ev_to_hartree;
    }

    void write_scf_targets(const InputData::SCFParams& scf_params,
                           double energy_unit,
                           io::Logger::VerbosityLevel verbosity)
    {
        io::Log::instance().write(verbosity,
                                  "target_dE",
                                  scf_params.energy_threshold * energy_unit,
                                  "%e");
        io::Log::instance().write(verbosity,
                                  "target_dPRMS",
                                  scf_params.density_threshold / 100,
                                  "%e");
        io::Log::instance().write(
            verbosity, "target_dPMax", scf_params.density_threshold, "%e");
    }

    void do_scf(scf::SCF& scf,
                double energy_unit,
                unsigned max_no_iterations,
                compat::MoldenFileBuilder* molden_file_builder,
                io::Logger::VerbosityLevel verbosity)
    {
        double Ee = 0;
        Eigen::MatrixXd P_alpha = scf.density_matrix(core::SPIN_ALPHA);
        Eigen::MatrixXd P_beta = scf.density_matrix(core::SPIN_BETA);

        for (unsigned i = 0; !scf.is_converged() && i < max_no_iterations;
             ++i) {
            io::Log::instance().write(verbosity, "i", (int)i);

            scf.next_iteration();
            const double dE = scf.electronic_energy() * energy_unit - Ee;
            Ee = scf.electronic_energy() * energy_unit;

            const Eigen::MatrixXd dP_alpha =
                P_alpha - scf.density_matrix(core::SPIN_ALPHA);
            const Eigen::MatrixXd dP_beta =
                P_beta - scf.density_matrix(core::SPIN_BETA);

            P_alpha = scf.density_matrix(core::SPIN_ALPHA);
            P_beta = scf.density_matrix(core::SPIN_BETA);

            const std::size_t n = dP_alpha.rows();

            const double norm_f_P = std::max(dP_alpha.norm(),
                                             dP_beta.norm());
            const double norm_rms_P = norm_f_P / (n * n);

            double norm_max_P = 0;
            for (std::size_t ia = 0; ia < n; ++ia)
                for (std::size_t ib = 0; ib < n; ++ib) {
                    norm_max_P = std::max({norm_max_P,
                                           std::abs(dP_alpha(ia, ib)),
                                           std::abs(dP_beta(ia, ib))});
                }

            io::Log::instance().write(verbosity, "E", Ee);
            io::Log::instance().write(verbosity, "dE", dE);
            io::Log::instance().write(verbosity, "dPRMS", norm_rms_P);
            io::Log::instance().write(verbosity, "dPMax", norm_max_P);

            if (molden_file_builder) {
                if (scf.is_restricted())
                    molden_file_builder->add_scf_step(
                        Ee,
                        scf.mo_energies(core::SPIN_ALPHA),
                        scf.mo_coefficients(core::SPIN_ALPHA),
                        scf.mo_occupations(core::SPIN_ALPHA) +
                            scf.mo_occupations(core::SPIN_BETA));
                else
                    molden_file_builder->add_scf_step(
                        Ee,
                        scf.mo_energies(core::SPIN_ALPHA),
                        scf.mo_energies(core::SPIN_BETA),
                        scf.mo_coefficients(core::SPIN_ALPHA),
                        scf.mo_coefficients(core::SPIN_BETA),
                        scf.mo_occupations(core::SPIN_ALPHA),
                        scf.mo_occupations(core::SPIN_BETA));
            }
        }

        // the memory is for what comes after the SCF
        scf.release_caches();
    }
}
