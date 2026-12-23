/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/atomic_fragment.hpp"

#include "core_kit/fock_matrix_generator_factory.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/linear_algebra.hpp"
#include "scf_kit/scf_kit.hpp"
#include "symmetry_kit/symmetry_kit.hpp"

#include <algorithm>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace la = niedoida::la;

namespace niedoida {

    namespace core {

        // class AtomicFragment implementation

        AtomicFragment::AtomicFragment(
            const std::shared_ptr<const System> system,
            const std::size_t atom_idx,
            const std::shared_ptr<const OneElectronIntegralEngineFactory>
                one_e_ie_factory,
            const std::shared_ptr<const TwoElectronIntegralEngineFactory>
                two_e_ie_factory,
            const std::shared_ptr<const TotalEFieldPotentialFactory>
                ef_potential_factory,
            const std::shared_ptr<const TotalEFieldEnergyFactory>
                ef_energy_factory,
            const std::shared_ptr<const FockMatrixGeneratorFactory>
                fmg_factory) :
            Fragment(system->atoms[atom_idx]->label),
            m_no_iterations(0),
            m_hartree_fock(false)
        {
            // create new system
            std::shared_ptr<System> atomic_system =
                std::shared_ptr<System>(new System);
            atomic_system->atomic_fragment = true;

            const Isotope& isotope = *system->atoms[atom_idx]->isotope;
            const Eigen::Vector3d coords = Eigen::Vector3d::Zero();

            // with just one atom
            atomic_system->atoms.push_back(new Atom(isotope, coords, ""));

            const AtomicBasisSet& orig_abs =
                *system->basis_set.atomic_basis_sets()[atom_idx];

            AtomicBasisSet& abs = atomic_system->basis_set.add_atomic_basis_set(
                *atomic_system->atoms[0]);
            for (std::size_t s = 0; s < orig_abs.valence_shells().size(); ++s) {
                const Shell& orig_shell = *orig_abs.valence_shells()[s];
                Shell& shell = abs.add_valence_shell();
                shell.fill(orig_shell.l(),
                           orig_shell.primitive_exps(),
                           orig_shell.contraction_coeffs());
            }

            if (system->aux_basis_set) {
                atomic_system->aux_basis_set.reset(new BasisSet);
                const AtomicBasisSet& orig_abs =
                    *system->aux_basis_set->atomic_basis_sets()[atom_idx];

                AtomicBasisSet& abs =
                    atomic_system->aux_basis_set->add_atomic_basis_set(
                        *atomic_system->atoms[0]);
                for (std::size_t s = 0; s < orig_abs.valence_shells().size();
                     ++s) {
                    const Shell& orig_shell = *orig_abs.valence_shells()[s];
                    Shell& shell = abs.add_valence_shell();
                    shell.fill(orig_shell.l(),
                               orig_shell.primitive_exps(),
                               orig_shell.contraction_coeffs());
                }
            }

            atomic_system->charge = 0;

            // determine number of core (closed-shell) and degenerated
            // states, and number of electrons in degenerated states
            // currently only elements having less than 20 shells
            // are supported
            static const unsigned max_shells = 19;
            static const unsigned no_states[max_shells] = {
                1, 1, 3, 1, 3, 1, 5, 3, 1, 5, 3, 1, 7, 5, 3, 1, 7, 5, 3};
            // the angular momenta of the occupied subshells
            std::vector<unsigned> subshells;
            unsigned n = atomic_system->no_electrons();
            for (unsigned i = 0; i < max_shells; ++i) {
                subshells.push_back((no_states[i] - 1) / 2);
                if (n > no_states[i] + no_states[i])
                    n -= no_states[i] + no_states[i];
                else {
                    m_no_deg_electrons = n;
                    m_no_deg_states = no_states[i];
                    m_no_core_states = (atomic_system->no_electrons() - n) / 2;
                    break;
                }
            }

            atomic_system->multiplicity = (m_no_deg_electrons < m_no_deg_states)
                                              ? m_no_deg_electrons + 1
                                              : m_no_deg_states +
                                                    m_no_deg_states -
                                                    m_no_deg_electrons + 1;

            Eigen::MatrixXd atomic_coords = Eigen::MatrixXd::Zero(3, 1);
            std::vector<unsigned> q(1, 1);
            atomic_system->symmetry_info.reset(
                new niedoida::symmetry::SymmetryInfo(atomic_coords, q, 1e-8));

            // calculate system/basis set specific matrices
            std::unique_ptr<OneElectronIntegralEngine> one_e_ie =
                one_e_ie_factory->make(atomic_system);
            std::unique_ptr<EFieldPotential> ef_potential =
                ef_potential_factory->make(atomic_system);
            std::unique_ptr<EFieldEnergy> ef_energy =
                ef_energy_factory->make(atomic_system);

            atomic_system->external_potential_matrix.reset(
                new Eigen::MatrixXd(ef_potential->potential_matrix()));
            atomic_system->efield_energy.reset(new double(ef_energy->energy()));
            atomic_system->basis_set.overlap_matrix.reset(
                new Eigen::MatrixXd(one_e_ie->overlap_matrix()));
            atomic_system->basis_set.kinetic_matrix.reset(
                new Eigen::MatrixXd(one_e_ie->kinetic_matrix()));

            atomic_system->basis_set.schwartz_estimator.reset(
                new SchwartzEstimator(*atomic_system,
                                      *two_e_ie_factory->make(atomic_system)));

            Eigen::MatrixXd fS(one_e_ie->overlap_matrix());

            const std::size_t nn = fS.rows();
            Eigen::VectorXd lambda = Eigen::VectorXd::Zero(nn);
            Eigen::MatrixXd beta;
            la::eig_sym(lambda, beta, fS);
            fS = beta;

            for (std::size_t i = 0; i < nn; i++)
                fS.col(i) /= sqrt(lambda(i));

            atomic_system->basis_set.the_basis.reset(new Eigen::MatrixXd(fS));

            // the occupied subshells must be whole ones for the atom to be
            // spherical, also where a 3d orbital has a lower energy than 4s
            std::vector<unsigned> functions;
            for (const Shell* shell : abs.valence_shells())
                functions.insert(
                    functions.end(), shell->l().begin(), shell->l().end());

            // The potential of a functional may have no density to converge to
            // on an integration grid, mostly in the alkali atoms.  The
            // exchange potential of a GGA jumps where the gradient of the
            // density of a spin vanishes, for a single occupied s orbital on
            // the sphere of its node, and so does the Fock matrix when the
            // node crosses a radial shell of the grid.  DIIS then leaves the
            // density it was close to, and may end anywhere, depending on the
            // rounding errors.  The Hartree-Fock atom, which needs no grid,
            // is used in such cases.  It converges in all the basis sets but
            // those with h functions, whose integrals are wrong.
            //
            // The atoms that converge do it in less than 20 iterations, and
            // once the density changes by less than close, it never changes
            // by more than 0.05.  The number of iterations is bounded also
            // because NaN cannot be detected with -ffast-math.
            const double close = 1e-2;
            const double far = 0.3;

            bool converged = false;
            for (const bool hartree_fock : {false, true}) {
                m_hartree_fock = hartree_fock;
                const unsigned max_no_iterations = hartree_fock ? 100 : 30;

                const HFFockMatrixGeneratorFactory hf_factory(
                    std::make_shared<CombinedJKMatrixGeneratorFactory>(
                        two_e_ie_factory, 1e-12, 64));

                niedoida::scf::ROHF scf(
                    atomic_system,
                    std::make_unique<AverageOccupations>(
                        abs.real_size(),
                        atomic_system->no_electrons(),
                        m_no_deg_states,
                        m_no_deg_electrons),
                    hartree_fock ? hf_factory.make(atomic_system)
                                 : fmg_factory->make(atomic_system),
                    std::make_unique<
                        niedoida::scf::SphericalDiagonalizeFockMatrix>(
                        *atomic_system->basis_set.overlap_matrix,
                        functions,
                        subshells),
                    std::make_unique<niedoida::scf::DIIS>(0.5),
                    false,
                    std::nullopt,
                    std::nullopt,
                    energy_threshold,
                    density_threshold);

                // The Fock matrix of a converged iteration is that of its
                // density, not an extrapolated one, so the next iteration
                // shows whether the density has converged, or only the
                // extrapolation did not change.
                bool was_close = false;
                bool left = false;
                for (unsigned i = 0;
                     !converged && !left && i < max_no_iterations;
                     ++i) {
                    const bool converged_before = scf.is_converged();
                    double change = 0;
                    const Eigen::MatrixXd P[] = {scf.density_matrix(SPIN_ALPHA),
                                                 scf.density_matrix(SPIN_BETA)};

                    scf.next_iteration();
                    ++m_no_iterations;

                    for (const Spin s : {SPIN_ALPHA, SPIN_BETA})
                        change = std::max(change,
                                          (scf.density_matrix(s) - P[s])
                                              .cwiseAbs()
                                              .maxCoeff());
                    converged = converged_before && scf.is_converged();
                    left = !hartree_fock && was_close && change > far;
                    was_close = was_close || change < close;
                }

                if (converged) {
                    // remember fragment orbitals and average density matrix
                    C = scf.mo_coefficients(SPIN_ALPHA);
                    P_avr[SPIN_ALPHA] = scf.density_matrix(SPIN_ALPHA);
                    P_avr[SPIN_BETA] = scf.density_matrix(SPIN_BETA);
                    break;
                }

                const std::string message = "SCF of the atomic fragment " +
                                            isotope.element->symbol +
                                            " for the promolecule did not "
                                            "converge";
                if (hartree_fock)
                    throw std::runtime_error(message +
                                             ", nor did it with Hartree-Fock");
                io::Log::instance().write(
                    io::Logger::TERSE,
                    "warning",
                    message + "; the Hartree-Fock atom is used");
            }
        }
    }
}
