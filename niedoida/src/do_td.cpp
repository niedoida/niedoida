/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include "io_kit/log.hpp"

#include "td_kit/cis.hpp"
#include "td_kit/double_excitations.hpp"
#include "td_kit/dress.hpp"
#include "td_kit/dressed_cis.hpp"
#include "td_kit/nto.hpp"

#include "misc_kit/phys_consts.hpp"
#include "td_kit/tdks_dressed_tda.hpp"
#include "td_kit/tdks_linear_dressed_rpa.hpp"
#include "td_kit/tdks_linear_dressed_tda.hpp"
#include "td_kit/tdks_rpa.hpp"
#include "td_kit/tdks_tda.hpp"
#include "td_kit/unrestricted_td.hpp"

#include "core_kit/mo_symmetry.hpp"

#include <algorithm>
#include <array>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
    using namespace niedoida;

    // amplitudes of the excitations i -> a are vectors in the order
    // i * no_virt + a
    using RowMajorMatrix = Eigen::
        Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;

    // What did not converge: requested states, which are not among the
    // results, or their dressing, without which their energies are not
    // self-consistent.  The job has to fail, as when its SCF does not
    // converge, but only after it has printed the states it has.
    class Unconverged {
    public:
        // states: what they are called; keyword: the input keyword with the
        // limit of iterations, max_no_iterations
        void check_states(const std::string& states,
                          std::size_t no_converged,
                          std::size_t no_requested,
                          const std::string& keyword,
                          unsigned max_no_iterations)
        {
            if (no_converged < no_requested)
                add(std::to_string(no_converged) + " of " +
                        std::to_string(no_requested) + " " + states +
                        " converged",
                    keyword,
                    max_no_iterations);
        }

        void check_dressing(bool converged, unsigned max_no_iterations)
        {
            if (!converged)
                add("dressing of the singlet states",
                    "max_no_dressing_iterations",
                    max_no_iterations);
        }

        void throw_if_any() const
        {
            if (!m_what.empty())
                throw std::runtime_error("excited states did not converge: " +
                                         m_what);
        }

    private:
        void add(const std::string& what,
                 const std::string& keyword,
                 unsigned max_no_iterations)
        {
            if (!m_what.empty())
                m_what += "; ";
            m_what += what + " (" + keyword + ": " +
                      std::to_string(max_no_iterations) + ")";
        }

        std::string m_what;
    };

    // the Y amplitudes of full linear response (TDHF, TDDFT); null for CIS
    // and TDA, where Y = 0
    const td::TDKS_RPA* full_response(const td::RestrictedTD& rtd)
    {
        return dynamic_cast<const td::TDKS_RPA*>(&rtd);
    }

    // the doubly excited configurations of linear dressing; null for the
    // other methods
    const td::LinearDressing* linear_dressing(const td::RestrictedTD& rtd)
    {
        return dynamic_cast<const td::LinearDressing*>(&rtd);
    }

    // "i->a" with the MOs counted from 1
    std::string label(const td::DoubleCouplings::Single& s, unsigned no_occ)
    {
        return std::to_string(s.first + 1) + "->" +
               std::to_string(s.second + no_occ + 1);
    }

    // "i->a,j->b"
    std::string label(const td::DoubleCouplings::Configuration& d,
                      unsigned no_occ)
    {
        return label(d.first, no_occ) + "," + label(d.second, no_occ);
    }

    // the same, with "(T)" for the singlet made of two triplet excitations
    std::string label(const td::DoubleExcitation& d, unsigned no_occ)
    {
        return label(d.configuration, no_occ) + (d.triplet_pair ? "(T)" : "");
    }

    // whether an MO, counted from 0, belongs to a degenerate level
    bool is_degenerate(
        std::size_t mo,
        const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy)
    {
        std::size_t end = 0;
        for (Eigen::Index level = 0; level < degeneracy.size(); ++level) {
            end += degeneracy(level);
            if (mo < end)
                return degeneracy(level) > 1;
        }

        return false;
    }

    void write_labelled(const std::string& key,
                        const std::vector<std::string>& labels,
                        const std::vector<double>& values)
    {
        io::Logger::VectorFormatInfo vfi = io::Logger::DEFAULT_VECTOR_FORMAT;
        vfi.labels = labels;

        io::Log::instance().write(
            io::Logger::TERSE,
            key,
            Eigen::VectorXd(Eigen::Map<const Eigen::VectorXd>(
                values.data(), Eigen::Index(values.size()))),
            vfi);
    }

    // the amplitudes t of one state above 0.05, labelled
    // "<occupied><arrow><virtual>" with the MOs counted from 1
    void write_amplitudes(const std::string& key,
                          const Eigen::VectorXd& t,
                          const std::string& arrow,
                          unsigned no_occ,
                          unsigned no_frozen,
                          unsigned eff_no_occ,
                          unsigned eff_no_virt,
                          bool skip_if_none)
    {
        std::vector<std::string> labels;
        std::vector<double> values;
        for (unsigned i = 0; i < eff_no_occ; ++i)
            for (unsigned a = 0; a < eff_no_virt; ++a) {
                const double v = t(i * eff_no_virt + a);
                if (std::abs(v) > 5e-2) {
                    labels.push_back(std::to_string(i + no_frozen + 1) +
                                     arrow +
                                     std::to_string(a + no_occ + 1));
                    values.push_back(v);
                }
            }

        if (values.empty() && skip_if_none)
            return;

        write_labelled(key, labels, values);
    }

    void print_excitation_info(const td::RestrictedTD& rtd,
                               const core::MatrixSymmetry& matrix_symmetry,
                               const Eigen::MatrixXd& C,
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

        if (rtd.energies().size() == 0)
            return;

        const Eigen::VectorXd energies = rtd.energies();
        const Eigen::MatrixXd x = rtd.coefficients();

        // Y for full linear response, normalized with X, as
        // X^T X - Y^T Y = 1
        const td::TDKS_RPA* rpa = full_response(rtd);
        const Eigen::MatrixXd y =
            rpa ? rpa->y_coefficients() : Eigen::MatrixXd();

        // the doubly excited configurations of linear dressing, normalized
        // together with X and Y
        const td::LinearDressing* dressed = linear_dressing(rtd);
        const Eigen::MatrixXd d =
            dressed ? dressed->double_amplitudes() : Eigen::MatrixXd();

        io::Log::instance().write(io::Logger::NORMAL, "energies", energies);
        io::Log::instance().write(
            io::Logger::NORMAL,
            "energies (eV)",
            Eigen::VectorXd(misc::hartree_to_ev * energies));

        if (rpa)
            io::Log::instance().write(
                io::Logger::NORMAL,
                "deexcitation weights",
                Eigen::VectorXd(y.colwise().squaredNorm().transpose()));

        if (dressed)
            io::Log::instance().write(
                io::Logger::NORMAL,
                "double excitation weights",
                Eigen::VectorXd(
                    dressed->double_weights().colwise().sum().transpose()));

        const Eigen::MatrixXd rct = fsg.real_character_table();
        const std::vector<std::string>& rcl = fsg.real_character_labels();

        for (Eigen::Index n = 0; n < x.cols(); ++n) {
            io::Log::instance().write(
                io::Logger::NORMAL, "state", std::size_t(n + 1));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "energy (eV)",
                                      misc::hartree_to_ev * energies(n));

            // the transition density gives the symmetry of this state, as
            // the ground state is totally symmetric
            Eigen::VectorXd t = x.col(n);
            if (rpa)
                t += y.col(n);
            std::size_t ss = -1;
            if (t.norm() > 1e-3)
                ss = matrix_symmetry.irrep(
                    {C.middleCols(no_frozen, eff_no_occ) *
                     Eigen::Map<const RowMajorMatrix>(
                         t.data(), eff_no_occ, eff_no_virt) *
                     C.middleCols(no_occ, eff_no_virt).transpose()});

            // if it does not, the dominant configuration can
            Eigen::Index ia_max = 0;
            const double x_max = x.col(n).cwiseAbs().maxCoeff(&ia_max);

            // occupations of all MOs (as mo_symmetry)
            Eigen::VectorXd occ = Eigen::VectorXd::Zero(no_occ + no_virt);
            for (unsigned i = 0; i < no_occ; ++i)
                occ(i) = 2;

            // two electrons moved from or to degenerate MOs do not make an
            // irrep
            bool one_irrep = true;

            Eigen::Index k_max = 0;
            if (dressed && d.col(n).cwiseAbs().maxCoeff(&k_max) > x_max) {
                const td::DoubleCouplings::Configuration& double_excitation =
                    dressed->doubles()[std::size_t(k_max)].configuration;
                for (const auto& [i, a] :
                     {double_excitation.first, double_excitation.second}) {
                    occ(Eigen::Index(i)) -= 1;
                    occ(Eigen::Index(a + no_occ)) += 1;
                    one_irrep = one_irrep && !is_degenerate(i, degeneracy) &&
                                !is_degenerate(a + no_occ, degeneracy);
                }
            } else {
                occ(ia_max / eff_no_virt + no_frozen) -= 1;
                occ(ia_max % eff_no_virt + no_occ) += 1;
            }

            if (ss == std::size_t(-1) && one_irrep)
                ss = core::state_symmetry(
                    rct, cc_sizes, occ, degeneracy, mo_symmetry);

            io::Log::instance().write(
                io::Logger::NORMAL,
                "symmetry",
                ss == std::size_t(-1) ? std::string("?symmetry") : rcl[ss]);

            write_amplitudes("coefficients",
                             x.col(n),
                             "->",
                             no_occ,
                             no_frozen,
                             eff_no_occ,
                             eff_no_virt,
                             false);

            if (rpa)
                write_amplitudes("deexcitation coefficients",
                                 y.col(n),
                                 "<-",
                                 no_occ,
                                 no_frozen,
                                 eff_no_occ,
                                 eff_no_virt,
                                 true);

            if (dressed) {
                std::vector<std::string> labels;
                std::vector<double> values;
                for (Eigen::Index k = 0; k < d.rows(); ++k)
                    if (std::abs(d(k, n)) > 5e-2) {
                        labels.push_back(label(
                            dressed->doubles()[std::size_t(k)], no_occ));
                        values.push_back(d(k, n));
                    }

                if (!values.empty())
                    write_labelled(
                        "double excitation coefficients", labels, values);
            }
        }

        io::Log::instance().write(
            io::Logger::TERSE,
            "ground state -> excited states transition dipole moments",
            rtd.transition_dipoles());
    }

    // oscillator strengths and natural transition orbitals of singlet
    // states
    void print_singlet_properties(const td::RestrictedTD& rtd,
                                  unsigned eff_no_occ,
                                  unsigned eff_no_virt)
    {
        const Eigen::VectorXd energies = rtd.energies();

        if (energies.size() == 0)
            return;

        Eigen::VectorXd f = Eigen::VectorXd::Zero(energies.size());
        for (Eigen::Index n = 0; n < energies.size(); ++n) {
            const double m = rtd.transition_dipoles().row(n).norm();
            f(n) = 2.0 / 3.0 * energies(n) * m * m;
        }

        io::Log::instance().write(io::Logger::NORMAL, "oscillator_strength", f);

        // the NTOs diagonalize the transition density, X + Y (X for CIS
        // and TDA), normalized so that the contributions add up to 1
        Eigen::MatrixXd amplitudes = rtd.coefficients();
        if (const td::TDKS_RPA* rpa = full_response(rtd))
            amplitudes += rpa->y_coefficients();

        io::Log::Section section("NTO");

        for (Eigen::Index n = 0; n < amplitudes.cols(); ++n) {
            io::Log::instance().write(
                io::Logger::NORMAL, "state", std::size_t(n + 1));

            Eigen::MatrixXd T = Eigen::MatrixXd::Zero(eff_no_occ, eff_no_virt);

            for (std::size_t i = 0; i < eff_no_occ; ++i)
                for (std::size_t a = 0; a < eff_no_virt; ++a)
                    T(i, a) = amplitudes(i * eff_no_virt + a, n);

            // a doubly excited configuration (linear dressing) which couples
            // with nothing
            if (T.norm() < 1e-6)
                continue;

            T /= T.norm();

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

    // a (no_occ x no_virt) amplitude block as a vector, i * no_virt + a
    Eigen::VectorXd flatten(const Eigen::MatrixXd& m)
    {
        const RowMajorMatrix r = m;
        return Eigen::Map<const Eigen::VectorXd>(r.data(), r.size());
    }

    // Excited states of an unrestricted (UHF or UKS) reference: one set of
    // states, not spin-adapted, with <S^2>.  The amplitudes of each spin
    // are printed separately ("alpha coefficients", "beta coefficients"),
    // labelled with that spin's MO numbers.  Returns the number of states
    // that converged.
    std::size_t do_td_unrestricted(
        const InputData& input_data,
        std::shared_ptr<const core::System> system,
        const scf::SCF& scf,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
            two_e_ie_factory,
        std::shared_ptr<const core::AOValueEngineFactory>
            ao_value_engine_factory,
        std::shared_ptr<const grid::GridFactory> grid_factory,
        const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes)
    {
        const InputData::TDParams& tp = input_data.td_params;

        const xc::XCMethod& xc_method = input_data.theory.method();
        const bool rpa = tp.type == InputData::TDParams::RPA;

        const std::array<Eigen::MatrixXd, 2> C = {
            scf.mo_coefficients(core::SPIN_ALPHA),
            scf.mo_coefficients(core::SPIN_BETA)};
        const std::array<Eigen::VectorXd, 2> eps = {
            scf.mo_energies(core::SPIN_ALPHA), scf.mo_energies(core::SPIN_BETA)};

        unsigned max_no_states = 0;
        for (int s = 0; s < 2; ++s) {
            const unsigned no_occ = system->no_electrons(core::Spin(s));
            const unsigned no_mo = unsigned(C[s].cols());
            if (no_occ >= tp.no_frozen && no_occ + tp.no_deleted <= no_mo)
                max_no_states += (no_occ - tp.no_frozen) *
                                 (no_mo - no_occ - tp.no_deleted);
        }

        const unsigned no_roots = std::min(tp.no_roots, max_no_states);
        const unsigned no_states = std::min(tp.no_states, no_roots);

        if (no_states < tp.no_states)
            throw std::runtime_error(
                "too many excited states requested, max allowed is " +
                std::to_string(max_no_states));

        std::shared_ptr<td::XCMultiKernelGenerator> xc_kernel_gen;
        if (xc_method.functional)
            xc_kernel_gen = std::make_shared<td::XCMultiKernelGenerator>(
                system,
                grid_factory->make(system),
                ao_value_engine_factory,
                xc_method.functional,
                1024);

        io::Log::Section section("excited states");

        const td::UnrestrictedTD utd(system,
                                     C,
                                     eps,
                                     two_e_ie_factory,
                                     tp.no_frozen,
                                     tp.no_deleted,
                                     no_states,
                                     no_roots,
                                     tp.no_iterations,
                                     tp.diagonalization_threshold,
                                     tp.integral_threshold,
                                     xc_kernel_gen,
                                     exact_exchange_operator(xc_method),
                                     rpa);

        const Eigen::VectorXd& energies = utd.energies();

        io::Log::instance().write(io::Logger::VERBOSE,
                                  "no_states_converged",
                                  std::size_t(energies.size()));

        if (energies.size() == 0)
            return 0;

        io::Log::instance().write(io::Logger::NORMAL, "energies", energies);
        io::Log::instance().write(
            io::Logger::NORMAL,
            "energies (eV)",
            Eigen::VectorXd(misc::hartree_to_ev * energies));

        if (rpa)
            io::Log::instance().write(
                io::Logger::NORMAL,
                "deexcitation weights",
                Eigen::VectorXd(utd.y().colwise().squaredNorm().transpose()));

        io::Log::instance().write(
            io::Logger::NORMAL, "ground state S^2", utd.ground_state_s2());
        io::Log::instance().write(io::Logger::NORMAL, "S^2", utd.s2());

        // the irreps of the MOs of each spin
        std::array<Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>, 2> degeneracy;
        std::array<Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>, 2> mo_symmetry;
        for (int s = 0; s < 2; ++s) {
            degeneracy[s] = core::mo_degeneracy(*system, eps[s]);
            mo_symmetry[s] = core::mo_symmetry(
                *system, core::symmetrize_mo(*system, eps[s], C[s]));
        }

        const symmetry::FiniteSymmetryGroup& fsg =
            system->symmetry_info->finite_symmetry_group();
        const Eigen::MatrixXd rct = fsg.real_character_table();
        const std::vector<std::string>& rcl = fsg.real_character_labels();

        const std::array<const char*, 2> spin_name = {"alpha", "beta"};

        const core::MatrixSymmetry matrix_symmetry(*system);

        // the occupations of the MOs of each spin in the reference
        std::array<Eigen::VectorXd, 2> reference_occ;
        for (int s = 0; s < 2; ++s) {
            reference_occ[s] = Eigen::VectorXd::Zero(C[s].cols());
            reference_occ[s].head(system->no_electrons(core::Spin(s))).setOnes();
        }
        const std::size_t reference_symmetry = core::state_symmetry(
            rct, cc_sizes, reference_occ, degeneracy, mo_symmetry);

        // the irrep of the products of the reference and an excitation, if it
        // is one
        const auto product_symmetry = [&](std::size_t excitation) {
            if (reference_symmetry == std::size_t(-1) ||
                excitation == std::size_t(-1))
                return std::size_t(-1);
            const Eigen::RowVectorXd characters =
                rct.row(reference_symmetry).cwiseProduct(rct.row(excitation));
            for (Eigen::Index nu = 0; nu < rct.rows(); ++nu)
                if ((rct.row(nu) - characters).cwiseAbs().maxCoeff() < 1e-6)
                    return std::size_t(nu);
            return std::size_t(-1);
        };

        for (Eigen::Index n = 0; n < energies.size(); ++n) {
            io::Log::instance().write(
                io::Logger::NORMAL, "state", std::size_t(n + 1));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "energy (eV)",
                                      misc::hartree_to_ev * energies(n));

            // the reference and the transition densities of the two spins
            // give the symmetry of this state
            std::vector<Eigen::MatrixXd> T;
            for (int s = 0; s < 2; ++s) {
                const core::Spin spin = core::Spin(s);
                T.push_back(
                    C[s].middleCols(utd.first_occ(), utd.no_occ(spin)) *
                    (utd.block(utd.x(), n, spin) + utd.block(utd.y(), n, spin)) *
                    C[s].middleCols(utd.first_virt(spin), utd.no_virt(spin))
                        .transpose());
            }
            std::size_t ss = product_symmetry(matrix_symmetry.irrep(T));

            // if they do not, the dominant configuration can
            int s_max = 0;
            Eigen::Index i_max = 0, a_max = 0;
            double v_max = -1;
            for (int s = 0; s < 2; ++s) {
                const Eigen::MatrixXd x = utd.block(utd.x(), n, core::Spin(s));
                Eigen::Index i, a;
                if (x.size() > 0 && x.cwiseAbs().maxCoeff(&i, &a) > v_max) {
                    v_max = std::abs(x(i, a));
                    s_max = s;
                    i_max = i;
                    a_max = a;
                }
            }

            std::array<Eigen::VectorXd, 2> occ = reference_occ;
            occ[s_max](utd.first_occ() + i_max) = 0;
            occ[s_max](utd.first_virt(core::Spin(s_max)) + a_max) = 1;

            if (ss == std::size_t(-1))
                ss = core::state_symmetry(
                    rct, cc_sizes, occ, degeneracy, mo_symmetry);

            io::Log::instance().write(
                io::Logger::NORMAL,
                "symmetry",
                ss == std::size_t(-1) ? std::string("?symmetry") : rcl[ss]);

            for (int s = 0; s < 2; ++s) {
                const core::Spin spin = core::Spin(s);
                write_amplitudes(std::string(spin_name[s]) + " coefficients",
                                 flatten(utd.block(utd.x(), n, spin)),
                                 "->",
                                 utd.first_virt(spin),
                                 utd.first_occ(),
                                 utd.no_occ(spin),
                                 utd.no_virt(spin),
                                 true);
            }

            if (rpa)
                for (int s = 0; s < 2; ++s) {
                    const core::Spin spin = core::Spin(s);
                    write_amplitudes(std::string(spin_name[s]) +
                                         " deexcitation coefficients",
                                     flatten(utd.block(utd.y(), n, spin)),
                                     "<-",
                                     utd.first_virt(spin),
                                     utd.first_occ(),
                                     utd.no_occ(spin),
                                     utd.no_virt(spin),
                                     true);
                }
        }

        io::Log::instance().write(
            io::Logger::TERSE,
            "ground state -> excited states transition dipole moments",
            utd.transition_dipoles());

        Eigen::VectorXd f(energies.size());
        for (Eigen::Index n = 0; n < energies.size(); ++n)
            f(n) = 2.0 / 3.0 * energies(n) *
                   utd.transition_dipoles().row(n).squaredNorm();

        io::Log::instance().write(io::Logger::NORMAL, "oscillator_strength", f);

        return std::size_t(energies.size());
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
               std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen,
               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy,
               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
               const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& mo_symmetry)
    {
        const InputData::TDParams& tp = input_data.td_params;

        Unconverged unconverged;

        if (!scf->is_restricted()) {
            const std::size_t no_converged =
                do_td_unrestricted(input_data,
                                   system,
                                   *scf,
                                   two_e_ie_factory,
                                   ao_value_engine_factory,
                                   grid_factory,
                                   cc_sizes);
            unconverged.check_states("states",
                                     no_converged,
                                     tp.no_states,
                                     "no_iterations",
                                     tp.no_iterations);
            unconverged.throw_if_any();
            return;
        }

        const unsigned no_frozen = tp.no_frozen;
        const unsigned no_deleted = tp.no_deleted;

        const unsigned no_occ = system->no_electrons(core::SPIN_ALPHA);
        const unsigned no_virt = system->basis_set.no_orbitals() - no_occ;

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
        const xc::XCMethod& xc_method = input_data.theory.method();
        const bool hf = input_data.theory.is_hf();
        const bool rpa = tp.type == InputData::TDParams::RPA;

        if (tp.type != InputData::TDParams::TDA && !rpa)
            throw std::logic_error("do_td: unknown td type");

        // the XC kernel generator serves both the singlet and the triplet
        // states
        std::shared_ptr<td::XCMultiKernelGenerator> xc_kernel_gen;
        if (xc_method.functional)
            xc_kernel_gen = std::make_shared<td::XCMultiKernelGenerator>(
                system,
                grid_factory->make(system),
                ao_value_engine_factory,
                xc_method.functional,
                1024);

        const core::TwoElectronOperator hf_exchange =
            exact_exchange_operator(xc_method);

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
                    hf_exchange);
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
                                                  hf_exchange);
        };

        const symmetry::FiniteSymmetryGroup& fsg =
            system->symmetry_info->finite_symmetry_group();

        const core::MatrixSymmetry matrix_symmetry(*system);

        auto print_info = [&](const td::RestrictedTD& rtd) {
            print_excitation_info(rtd,
                                  matrix_symmetry,
                                  C,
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
        // check_input rejects dressing with td type rpa); returns whether
        // rtd is now the dressed calculation
        auto dress = [&](std::unique_ptr<td::RestrictedTD>& rtd) -> bool {
            print_info(*rtd);

            Eigen::VectorXd energies = rtd->energies();

            td::Dress dresser(system,
                              rtd->coefficients(),
                              energies,
                              C,
                              eps,
                              no_frozen,
                              no_deleted,
                              two_e_ie_factory,
                              tp.integral_threshold,
                              dress_delta_energy,
                              tp.dress_state,
                              tp.dress_double_energies ==
                                      InputData::TDParams::EXCITATION_ENERGIES
                                  ? td::Dress::EXCITATION
                                  : td::Dress::ORBITAL);

            if (!dresser.is_active())
                return false;

            bool converged = false;

            for (unsigned k = 0; k < tp.dress_no_iterations && !converged;
                 ++k) {
                io::Log::instance().write(
                    io::Logger::TERSE, "dress iteration", k);

                const Eigen::VectorXd old_energies = energies;
                const double old_omega = dresser.omega();
                const Eigen::MatrixXd v_0 = rtd->coefficients(true);

                if (hf)
                    rtd = std::make_unique<td::RDressedCIS>(
                        system,
                        C,
                        eps,
                        two_e_ie_factory,
                        no_frozen,
                        no_deleted,
                        no_states,
                        tp.dress_no_davidson_iterations,
                        tp.dress_diagonalization_threshold,
                        tp.integral_threshold,
                        dresser,
                        v_0);
                else
                    rtd = std::make_unique<td::TDKS_DressedTDA>(
                        system,
                        C,
                        eps,
                        two_e_ie_factory,
                        no_frozen,
                        no_deleted,
                        no_states,
                        tp.dress_no_davidson_iterations,
                        tp.dress_diagonalization_threshold,
                        tp.integral_threshold,
                        xc_kernel_gen,
                        dresser,
                        v_0,
                        hf_exchange);

                energies = rtd->energies();
                dresser.update_dress(rtd->energies(true),
                                     rtd->coefficients(true));

                print_info(*rtd);

                double max_energy_change =
                    std::abs(dresser.omega() - old_omega);

                for (Eigen::Index i = 0;
                     i < energies.size() && i < old_energies.size();
                     ++i)
                    max_energy_change =
                        std::max(max_energy_change,
                                 std::abs(energies[i] - old_energies[i]));

                io::Log::instance().write(io::Logger::NORMAL,
                                          "max energy change",
                                          max_energy_change);

                converged = max_energy_change <= 0.0001 &&
                            energies.size() == old_energies.size();
            }

            io::Log::instance().write(
                io::Logger::TERSE, "dressing converged", converged);
            unconverged.check_dressing(converged, tp.dress_no_iterations);

            if (dresser.find_state(rtd->coefficients(true)) >= energies.size())
                io::Log::instance().write(
                    io::Logger::TERSE,
                    "warning",
                    std::string("the dressed state is not among the "
                                "converged states below, increase no_states"));

            return true;
        };

        // the same, with the singlets of the doubly excited configurations as
        // more rows of the matrix; the undressed states if some of them did
        // not converge and the energies of the configurations depend on them
        auto linear_dress = [&]() -> std::unique_ptr<td::RestrictedTD> {
            using Single = td::DoubleCouplings::Single;
            using Configuration = td::DoubleCouplings::Configuration;

            // j -> b, both counted from 0, b from the first virtual MO
            const auto single = [&](unsigned j, unsigned b) -> Single {
                if (j <= no_frozen || j > no_occ || b <= no_occ ||
                    b > no_occ + eff_no_virt)
                    throw std::runtime_error(
                        "dress_double: " + std::to_string(j) + "->" +
                        std::to_string(b) +
                        " is not an excitation from an active occupied to an "
                        "active virtual orbital");

                return {j - 1, b - no_occ - 1};
            };

            std::vector<Configuration> configurations;
            for (const std::vector<unsigned>& d : tp.dress_double)
                configurations.emplace_back(
                    single(d[0], d[1]),
                    d.size() == 2 ? single(d[0], d[1]) : single(d[2], d[3]));
            if (configurations.empty()) {
                const Single homo_lumo(no_occ - 1, 0);
                configurations.emplace_back(homo_lumo, homo_lumo);
            }

            // the energies of the single excitations
            std::map<Single, double> energies;
            for (const Configuration& d : configurations)
                for (const Single& s : {d.first, d.second})
                    energies[s] = eps(s.second + no_occ) - eps(s.first);

            Eigen::MatrixXd v_0;

            if (tp.dress_double_energies ==
                InputData::TDParams::EXCITATION_ENERGIES) {
                std::unique_ptr<td::RestrictedTD> undressed =
                    solve(td::RestrictedTD::SINGLET);

                // the states of the single excitations can be missing ones
                if (undressed->energies().size() < no_states)
                    return undressed;

                print_info(*undressed);

                const td::TDKS_RPA* response = full_response(*undressed);

                for (auto& [s, energy] : energies) {
                    const Eigen::Index jb = Eigen::Index(
                        (s.first - no_frozen) * eff_no_virt + s.second);

                    Eigen::VectorXd weights = undressed->coefficients()
                                                  .row(jb)
                                                  .cwiseAbs2()
                                                  .transpose();
                    if (response)
                        weights -= response->y_coefficients()
                                       .row(jb)
                                       .cwiseAbs2()
                                       .transpose();

                    const auto state = td::main_state(weights);

                    if (!state)
                        throw std::runtime_error(
                            "dress_double_energies excitation: the single "
                            "excitation " +
                            label(s, no_occ) +
                            " of a double excitation is not among the "
                            "calculated states, increase no_states");

                    energy = undressed->energies()(state->first);

                    io::Log::instance().write(io::Logger::NORMAL,
                                              "single excitation",
                                              label(s, no_occ));
                    io::Log::instance().write(io::Logger::NORMAL,
                                              "state of the single excitation",
                                              std::size_t(state->first + 1));
                    io::Log::instance().write(io::Logger::NORMAL,
                                              "its weight in that state",
                                              state->second);
                    if (state->second < 0.8)
                        io::Log::instance().write(
                            io::Logger::TERSE,
                            "warning",
                            std::string(
                                "the single excitation is spread over several "
                                "states, the energy of the double excitation "
                                "is uncertain"));
                }

                const Eigen::MatrixXd x = undressed->coefficients(true);
                if (response) {
                    const Eigen::MatrixXd y = response->y_coefficients(true);
                    v_0.resize(x.rows(), 2 * x.cols());
                    v_0 << x + y, x - y;
                } else
                    v_0 = x;
            }

            const td::DoubleCouplings couplings(system,
                                                C,
                                                no_frozen,
                                                no_deleted,
                                                two_e_ie_factory,
                                                tp.integral_threshold,
                                                configurations);

            std::vector<td::DoubleExcitation> doubles;
            bool degenerate = false;

            for (const Configuration& d : configurations) {
                const double energy =
                    energies.at(d.first) + energies.at(d.second);

                io::Log::instance().write(io::Logger::NORMAL,
                                          "dressed with double excitation",
                                          label(d, no_occ));
                io::Log::instance().write(io::Logger::NORMAL,
                                          "energy of the double excitation",
                                          energy);

                if (tp.dress_subtraction && energy <= 0)
                    throw std::runtime_error(
                        "dress_subtraction needs a positive energy of the "
                        "double excitation");

                for (const auto& [i, a] : {d.first, d.second})
                    degenerate = degenerate || is_degenerate(i, degeneracy) ||
                                 is_degenerate(a + no_occ, degeneracy);

                bool triplet_pair = false;
                for (const Eigen::VectorXd& h : couplings(d)) {
                    doubles.push_back(
                        {d, energy, h, couplings.irrep(d), triplet_pair});
                    triplet_pair = true;
                }
            }

            if (tp.dress_subtraction)
                io::Log::instance().write(
                    io::Logger::NORMAL,
                    "subtracted",
                    std::string("the effect of the double excitation at zero "
                                "frequency"));

            if (degenerate)
                io::Log::instance().write(
                    io::Logger::TERSE,
                    "warning",
                    std::string("a double excitation involves one of several "
                                "degenerate orbitals, the results depend on "
                                "their choice unless dress_double has all the "
                                "combinations of these orbitals"));

            const td::DoublesBorder border(doubles, tp.dress_subtraction);

            if (rpa)
                return std::make_unique<td::TDKS_LinearDressedRPA>(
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
                    border,
                    v_0,
                    hf_exchange);
            return std::make_unique<td::TDKS_LinearDressedTDA>(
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
                border,
                v_0,
                hf_exchange);
        };

        // singlets (bit 0 of td multiplicity), then triplets (bit 1)
        for (const td::RestrictedTD::Multiplicity multiplicity :
             {td::RestrictedTD::SINGLET, td::RestrictedTD::TRIPLET}) {
            const bool singlet = multiplicity == td::RestrictedTD::SINGLET;

            if (!(tp.multiplicity & (1 << (singlet ? 0 : 1))))
                continue;

            io::Log::Section section(singlet ? "singlet states"
                                             : "triplet states");

            const bool linear =
                singlet &&
                tp.dress_method == InputData::TDParams::LINEAR_DRESSING;

            std::unique_ptr<td::RestrictedTD> rtd =
                linear ? linear_dress() : solve(multiplicity);

            // the state to dress and the double excitation are chosen by the
            // energies of all the states, so without some of them there is no
            // dressing
            const bool dressed = singlet && !linear &&
                                 tp.dress_no_iterations > 0 &&
                                 rtd->energies().size() == no_states &&
                                 dress(rtd);

            print_info(*rtd);

            if (singlet)
                print_singlet_properties(*rtd, eff_no_occ, eff_no_virt);

            unconverged.check_states(
                singlet ? "singlet states" : "triplet states",
                std::size_t(rtd->energies().size()),
                no_states,
                dressed ? "max_no_davidson_dressing_iterations"
                        : "no_iterations",
                dressed ? tp.dress_no_davidson_iterations : tp.no_iterations);
        }

        unconverged.throw_if_any();
    }
}
