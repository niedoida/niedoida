/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include "io_kit/log.hpp"

#include "td_kit/cis.hpp"
#include "td_kit/dress.hpp"
#include "td_kit/dressed_cis.hpp"
#include "td_kit/mo_integral.hpp"
#include "td_kit/nto.hpp"

#include "misc_kit/phys_consts.hpp"
#include "td_kit/tdks_dressed_tda.hpp"
#include "td_kit/tdks_rpa.hpp"
#include "td_kit/tdks_tda.hpp"

#include "core_kit/mo_symmetry.hpp"

namespace {
    using namespace niedoida;

    void print_excitation_info(const td::RestrictedTD& rtd,
                               unsigned no_occ,
                               unsigned no_virt,
                               unsigned no_frozen,
                               unsigned no_deleted,
                               const symmetry::FiniteSymmetryGroup& fsg,
                               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy,
                               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
                               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& mo_symmetry)
    {
        const unsigned eff_no_occ = no_occ - no_frozen;
        const unsigned eff_no_virt = no_virt - no_deleted;

        io::Log::instance().write(io::Logger::VERBOSE,
                                  "no_states_converged",
                                  std::size_t(rtd.energies().size()));

        if (rtd.energies().size() > 0) {

            io::Log::instance().write(
                io::Logger::NORMAL, "energies", rtd.energies());
            io::Log::instance().write(
                io::Logger::NORMAL,
                "energies (eV)",
                Eigen::VectorXd(misc::hartree_to_ev * rtd.energies()));

            for (std::size_t n = 0; n < rtd.coefficients().cols(); ++n) {
                // dominant configuration of this state, used to assign its
                // symmetry
                std::size_t a_max = no_frozen;
                std::size_t i_max = no_occ;
                double max_v = 0;
                io::Log::instance().write(io::Logger::NORMAL,
                                          "state", n + 1);
                io::Log::instance().write(io::Logger::NORMAL,
                                          "energy (eV)",
                                          misc::hartree_to_ev * rtd.energies()(n));

                std::vector<std::string> labels;
                Eigen::VectorXd values = Eigen::VectorXd::Zero(rtd.coefficients().rows());
                std::size_t k = 0;
                for (std::size_t a = 0; a < eff_no_occ; ++a)
                    for (std::size_t i = 0; i < eff_no_virt; ++i) {
                        const double v =
                            rtd.coefficients()(a * eff_no_virt + i, n);
                        if (std::abs(v) > max_v) {
                            max_v = std::abs(v);
                            a_max = a + no_frozen;
                            i_max = i + no_occ;
                        }
                        if (std::abs(v) > 5e-2) {
                            const std::string sa =
                                std::to_string(a + no_frozen + 1);
                            const std::string si =
                                std::to_string(i + no_occ + 1);
                            const std::string label = sa + "->" + si;
                            labels.push_back(label);
                            values(k) = v;
                            k += 1;
                        }
                    }

                // occupations of all MOs (as mo_symmetry), a_max and
                // i_max are absolute MO indices
                Eigen::VectorXd occ = Eigen::VectorXd::Zero(no_occ + no_virt);

                for (unsigned i = 0; i < no_occ; ++i)
                    occ(i) = 2;
                occ(a_max) -= 1;
                occ(i_max) += 1;

                const Eigen::MatrixXd rct = fsg.real_character_table();
                const std::vector<std::string>& rcl =
                    fsg.real_character_labels();

                const std::size_t ss =
                    core::state_symmetry(rct,
                                         cc_sizes,
                                         occ,
                                         degeneracy,
                                         mo_symmetry);

                const std::string ss_label = (ss == std::size_t(-1))
                    ? "?symmetry"
                    : rcl[ss];

                io::Log::instance().write(io::Logger::NORMAL,
                                          "symmetry",
                                          ss_label);

                io::Logger::VectorFormatInfo vfi =
                    io::Logger::DEFAULT_VECTOR_FORMAT;

                vfi.labels = labels;

                io::Log::instance().write(
                    io::Logger::TERSE, "coefficients", values.head(k), vfi);
            }
            io::Log::instance().write(
                io::Logger::TERSE,
                "ground state -> excited states transition dipole moments",
                rtd.transition_dipoles());
        }
    }
    // oscillator strengths and natural transition orbitals of singlet states
    void print_singlet_properties(const td::RestrictedTD& rtd,
                                  unsigned eff_no_occ,
                                  unsigned eff_no_virt)
    {
        const Eigen::VectorXd energies = rtd.energies();
        const Eigen::MatrixXd coeffs = rtd.coefficients();

        if (energies.size() == 0)
            return;

        Eigen::VectorXd f = Eigen::VectorXd::Zero(energies.size());
        for (Eigen::Index n = 0; n < energies.size(); ++n) {
            const double m = rtd.transition_dipoles().row(n).norm();
            f(n) = 2.0 / 3.0 * energies(n) * m * m;
        }

        io::Log::instance().write(io::Logger::NORMAL, "oscillator_strength", f);

        io::Log::Section section("NTO");

        for (Eigen::Index n = 0; n < coeffs.cols(); ++n) {
            io::Log::instance().write(
                io::Logger::NORMAL, "state", std::size_t(n));

            Eigen::MatrixXd T = Eigen::MatrixXd::Zero(eff_no_occ, eff_no_virt);

            for (std::size_t a = 0; a < eff_no_occ; ++a)
                for (std::size_t i = 0; i < eff_no_virt; ++i)
                    T(a, i) = coeffs(a * eff_no_virt + i, n);

            td::NTO nto(T);

            for (Eigen::Index i = 0;
                 i < nto.coeffs().size() && nto.coeffs()(i) > 0.1;
                 ++i) {
                io::Log::instance().write(
                    io::Logger::NORMAL, "contribution", nto.coeffs()(i));
                io::Log::instance().write(io::Logger::NORMAL,
                                          "h coeffs",
                                          Eigen::VectorXd(nto.h_orbs().col(i)));
                io::Log::instance().write(io::Logger::NORMAL,
                                          "e coeffs",
                                          Eigen::VectorXd(nto.e_orbs().col(i)));
            }
        }
    }
}

namespace niedoida {
    void do_td(const InputData& input_data,
               std::shared_ptr<const core::System> system,
               std::unique_ptr<scf::SCF> scf,
               std::shared_ptr<const core::OneElectronIntegralEngineFactory>
                   one_e_ie_factory,
               std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                   two_e_ie_factory,
               std::shared_ptr<const core::AOValueEngineFactory>
                   ao_value_engine_factory,
               std::shared_ptr<const grid::GridFactory> grid_factory,
               std::shared_ptr<const DFTMethod> dft_method,
               std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen,
               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy,
               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& mo_symmetry)
    {
        const InputData::TDParams& tp = input_data.td_params;

        const unsigned no_frozen = tp.no_frozen;
        const unsigned no_deleted = tp.no_deleted;

        const unsigned no_occ = system->no_electrons(core::SPIN_ALPHA);
        const unsigned no_virt = system->basis_set.real_size() - no_occ;

        const unsigned eff_no_occ = no_occ - no_frozen;
        const unsigned eff_no_virt = no_virt - no_deleted;

        const unsigned no_roots =
            std::min(tp.no_roots, eff_no_occ * eff_no_virt);
        const unsigned no_states = std::min(tp.no_states, no_roots);

        if (no_states < tp.no_states)
            throw std::runtime_error(
                "too many excited states requested, max allowed is " +
                std::to_string(eff_no_occ * eff_no_virt));

        const double dress_delta_energy = tp.dress_double_config_energy_range;

        // {HF, DFT} x {TDA, RPA}: CIS, TDA-TDKS, TDHF and TDDFT
        const bool hf = input_data.theory == InputData::THEORY_HF;
        const bool rpa = tp.type == InputData::TDParams::RPA;

        if (tp.type != InputData::TDParams::TDA && !rpa)
            throw std::logic_error("do_td: unknown td type");

        // the XC kernel generator serves both the singlet and the triplet
        // states; the generator takes the functional variant as is (LDA or
        // GGA)
        std::shared_ptr<td::XCMultiKernelGenerator> xc_kernel_gen;
        if (!hf)
            xc_kernel_gen = std::make_shared<td::XCMultiKernelGenerator>(
                system,
                grid_factory->make(system),
                ao_value_engine_factory,
                dft_method->xc_functional,
                1024);

        const double hf_exchange_contrib =
            hf ? 1.0 : dft_method->fock_exchange_contrib;

        const Eigen::MatrixXd C = scf->mo_coefficients(core::SPIN_ALPHA);
        const Eigen::VectorXd eps = scf->mo_energies(core::SPIN_ALPHA);

        auto solve = [&](td::RestrictedTD::Multiplicity multiplicity)
            -> std::unique_ptr<td::RestrictedTD> {
            if (rpa && hf)
                return std::make_unique<td::RTDHF>(multiplicity,
                                                   system,
                                                   C,
                                                   eps,
                                                   two_e_ie_factory,
                                                   no_frozen,
                                                   no_deleted,
                                                   no_states,
                                                   no_roots,
                                                   tp.no_iterations,
                                                   tp.diagonalization_threshold,
                                                   tp.integral_threshold);
            if (rpa)
                return std::make_unique<td::TDKS_RPA>(
                    multiplicity,
                    system,
                    C,
                    eps,
                    two_e_ie_factory,
                    no_frozen,
                    no_deleted,
                    no_states,
                    no_roots,
                    tp.no_iterations,
                    tp.diagonalization_threshold,
                    tp.integral_threshold,
                    xc_kernel_gen,
                    hf_exchange_contrib);
            if (hf)
                return std::make_unique<td::RCIS>(multiplicity,
                                                  system,
                                                  C,
                                                  eps,
                                                  two_e_ie_factory,
                                                  no_frozen,
                                                  no_deleted,
                                                  no_states,
                                                  no_roots,
                                                  tp.no_iterations,
                                                  tp.diagonalization_threshold,
                                                  tp.integral_threshold);
            return std::make_unique<td::TDKS_TDA>(multiplicity,
                                                  system,
                                                  C,
                                                  eps,
                                                  two_e_ie_factory,
                                                  no_frozen,
                                                  no_deleted,
                                                  no_states,
                                                  no_roots,
                                                  tp.no_iterations,
                                                  tp.diagonalization_threshold,
                                                  tp.integral_threshold,
                                                  xc_kernel_gen,
                                                  hf_exchange_contrib);
        };

        const symmetry::FiniteSymmetryGroup& fsg =
            system->symmetry_info->finite_symmetry_group();

        auto print_info = [&](const td::RestrictedTD& rtd) {
            print_excitation_info(rtd,
                                  no_occ,
                                  no_virt,
                                  no_frozen,
                                  no_deleted,
                                  fsg,
                                  degeneracy,
                                  cc_sizes,
                                  mo_symmetry);
        };

        // dressed CIS / dressed TDA of the singlet states (TDA only;
        // check_input rejects dressing with td type rpa)
        auto dress = [&](std::unique_ptr<td::RestrictedTD>& rtd) {
            Eigen::VectorXd energies = rtd->energies();
            Eigen::MatrixXd coeffs = rtd->coefficients();
            Eigen::MatrixXd full_coeffs = rtd->coefficients(true);
            Eigen::VectorXd full_energies = rtd->energies(true);

            print_info(*rtd);

            std::shared_ptr<const td::MOOneEIntGenerator> mo_one_e_int_gen(
                new td::MOOneEIntGenerator(one_e_ie_factory->make(system), C));

            std::shared_ptr<td::MOTwoEIntGenerator> mo_two_e_int_gen(
                new td::MOTwoEIntGenerator(
                    system, two_e_ie_factory->make(system), C));

            td::Dress dresser(system,
                              coeffs,
                              energies,
                              C,
                              eps,
                              energies.size() < no_states ? energies.size()
                                                          : no_states,
                              mo_one_e_int_gen,
                              mo_two_e_int_gen,
                              two_e_ie_factory,
                              dress_delta_energy,
                              tp.dress_state);

            for (unsigned k = 0; k < tp.dress_no_iterations; ++k) {
                io::Log::instance().write(
                    io::Logger::TERSE, "dress iteration", k);
                Eigen::VectorXd old_energies = energies;

                const unsigned no_dressed_states =
                    energies.size() < no_states ? energies.size() : no_states;

                if (hf)
                    rtd.reset(new td::RDressedCIS(
                        td::RestrictedTD::SINGLET,
                        system,
                        C,
                        eps,
                        two_e_ie_factory,
                        no_frozen,
                        no_deleted,
                        no_dressed_states,
                        tp.dress_no_davidson_iterations,
                        tp.dress_diagonalization_threshold,
                        dresser.get_dress_matrix(),
                        full_coeffs));
                else
                    rtd.reset(new td::TDKS_DressedTDA(
                        td::RestrictedTD::SINGLET,
                        system,
                        C,
                        eps,
                        two_e_ie_factory,
                        no_frozen,
                        no_deleted,
                        no_dressed_states,
                        tp.dress_no_davidson_iterations,
                        tp.dress_diagonalization_threshold,
                        xc_kernel_gen,
                        dresser.get_dress_matrix(),
                        full_coeffs,
                        hf_exchange_contrib));

                energies = rtd->energies();
                coeffs = rtd->coefficients();
                full_coeffs = rtd->coefficients(true);
                full_energies = rtd->energies(true);

                print_info(*rtd);

                double max_energy_change = 0.0;

                for (Eigen::Index i = 0;
                     i < energies.size() && i < old_energies.size();
                     ++i) {

                    const double current_change =
                        std::abs(energies[i] - old_energies[i]);

                    if (current_change > max_energy_change)
                        max_energy_change = current_change;
                }

                io::Log::instance().write(io::Logger::NORMAL,
                                          "max energy change",
                                          max_energy_change);

                if (max_energy_change > 0.0001 ||
                    energies.size() != old_energies.size()) {
                    dresser.update_dress(
                        full_energies.head(no_states),
                        full_coeffs.middleCols(0, (no_states - 1) + 1));
                } else {
                    break;
                }
            }
        };

        // singlets (bit 0 of td multiplicity), then triplets (bit 1)
        for (const td::RestrictedTD::Multiplicity multiplicity :
             {td::RestrictedTD::SINGLET, td::RestrictedTD::TRIPLET}) {
            const bool singlet = multiplicity == td::RestrictedTD::SINGLET;

            if (!(tp.multiplicity & (1 << (singlet ? 0 : 1))))
                continue;

            io::Log::Section section(singlet ? "singlet states"
                                             : "triplet states");

            std::unique_ptr<td::RestrictedTD> rtd = solve(multiplicity);

            if (singlet && tp.dress_no_iterations > 0)
                dress(rtd);

            print_info(*rtd);

            if (singlet)
                print_singlet_properties(*rtd, eff_no_occ, eff_no_virt);
        }
    }
}
