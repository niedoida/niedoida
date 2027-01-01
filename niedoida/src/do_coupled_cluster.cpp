/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <stdexcept>
#include <string>

#include "io_kit/log.hpp"
#include "niedoida/niedoida.hpp"
#include "posthf_kit/coupled_cluster.hpp"

namespace niedoida {
    namespace {
        // correlation energies need more digits than the log's default
        const std::string ENERGY_FORMAT = "% 20.12f";
    }

    void do_coupled_cluster(
        const InputData& input_data,
        std::shared_ptr<const core::System> system,
        const scf::SCF& scf,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
            two_e_ie_factory)
    {
        const InputData::CoupledClusterParams& p =
            input_data.coupled_cluster_params;
        const bool triples =
            p.method == InputData::CoupledClusterParams::CCSD_T;

        io::Log::Section section("coupled cluster");
        io::Logger& log = io::Log::instance();
        log.write(io::Logger::NORMAL, "method", triples ? "ccsd(t)" : "ccsd");
        log.write(io::Logger::NORMAL, "no_frozen", p.no_frozen);
        log.write(io::Logger::NORMAL, "no_deleted", p.no_deleted);

        posthf::RHFCoupledCluster::Options options;
        options.no_frozen = p.no_frozen;
        options.no_deleted = p.no_deleted;
        options.max_no_iterations = p.max_no_iterations;
        options.energy_threshold = p.energy_threshold;
        options.amplitude_threshold = p.amplitude_threshold;
        options.diis_size = p.diis_size;
        options.integral_threshold = input_data.integration_params.threshold;

        posthf::RHFCoupledCluster cc(system,
                                     two_e_ie_factory,
                                     scf.mo_energies(core::SPIN_ALPHA),
                                     scf.mo_coefficients(core::SPIN_ALPHA),
                                     options);

        log.write(io::Logger::NORMAL,
                  "mp2_energy_correction",
                  cc.mp2_energy_correction(),
                  ENERGY_FORMAT);

        const bool converged = cc.solve_ccsd();
        log.write(io::Logger::TERSE, "ccsd converged", converged);
        log.write(
            io::Logger::NORMAL, "no_ccsd_iterations", cc.no_ccsd_iterations());
        // The job fails, as when its SCF does not converge.  The iterations
        // also stop, before the limit, when the energy or the amplitudes are
        // no longer finite
        if (!converged)
            throw std::runtime_error(
                "CCSD did not converge in " +
                std::to_string(cc.no_ccsd_iterations()) +
                " iterations (max_no_iterations: " +
                std::to_string(p.max_no_iterations) + ")");

        const double E_scf = scf.energy();
        const double E_ccsd = cc.ccsd_energy_correction();
        log.write(io::Logger::NORMAL,
                  "ccsd_energy_correction",
                  E_ccsd,
                  ENERGY_FORMAT);
        log.write(io::Logger::TERSE,
                  "total_ccsd_energy",
                  E_scf + E_ccsd,
                  ENERGY_FORMAT);
        log.write(io::Logger::NORMAL, "t1_diagnostic", cc.t1_diagnostic());
        log.write(io::Logger::NORMAL, "max_t1_amplitude", cc.max_t1());
        log.write(io::Logger::NORMAL, "max_t2_amplitude", cc.max_t2());

        if (triples) {
            double E_t = 0;
            {
                io::Log::Section section("triples");
                E_t = cc.triples_energy_correction();
            }
            log.write(io::Logger::NORMAL,
                      "triples_energy_correction",
                      E_t,
                      ENERGY_FORMAT);
            log.write(io::Logger::TERSE,
                      "total_ccsd(t)_energy",
                      E_scf + E_ccsd + E_t,
                      ENERGY_FORMAT);
        }
    }
}
