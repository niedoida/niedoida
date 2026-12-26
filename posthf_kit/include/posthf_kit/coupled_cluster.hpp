/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_COUPLED_CLUSTER_HPP
#define NIEDOIDA_POSTHF_KIT_COUPLED_CLUSTER_HPP

#include <memory>

#include <Eigen/Dense>

#include "core_kit/integral_engine_factory.hpp"
#include "core_kit/system.hpp"

namespace niedoida {

    namespace posthf {

        /**
         * @brief Closed-shell coupled-cluster singles and doubles, CCSD,
         * and its perturbative triples correction, CCSD(T), for a
         * canonical RHF reference.
         *
         * The CCSD equations are the spin-adapted ones of Hirata et al.,
         * J. Chem. Phys. 120, 2581 (2004), in the form PySCF's RCCSD uses;
         * (T) follows Rendell, Lee and Komornicki, Chem. Phys. Lett. 178,
         * 462 (1991).  The MO integrals of the active orbitals, the vvvv
         * block included, are kept in memory.
         *
         * If the SCF used symmetry, the integrals and amplitudes are stored
         * and multiplied by irreps of its abelian group H: the others are
         * zero. For D2h, with 8 irreps, this divides the memory by 8 and
         * the number of operations of the steps that take the most time by
         * up to 64.  If it used the whole point group, (T) treats one
         * orbital of the most degenerate level of each triple.
         *
         * The MPI processes share the work and the largest integral blocks:
         * each keeps the (ac|bd) and (kd|ac) of its share of the virtual
         * orbitals a, and computes the amplitudes t_ij^ab of these.  The
         * amplitudes and the integrals with at most two virtual orbitals
         * are kept in every process, and so are, during (T), the integrals
         * with three.  The constructor, solve_ccsd() and
         * triples_energy_correction() have to be called by all processes,
         * and give the same results in all of them.
         */
        class RHFCoupledCluster {
        public:
            struct Options {
                /// lowest occupied orbitals left out of the correlation
                unsigned no_frozen = 0;
                /// highest virtual orbitals left out of the correlation
                unsigned no_deleted = 0;
                unsigned max_no_iterations = 100;
                /// convergence: change of the energy between iterations
                double energy_threshold = 1e-8;
                /// convergence: norm of the change of the amplitudes
                double amplitude_threshold = 1e-7;
                /// number of DIIS vectors; 0 or 1 switches DIIS off
                unsigned diis_size = 8;
                /// Schwarz screening of the AO integrals
                double integral_threshold = 1e-12;
            };

            /// Transforms the integrals.  E and C are the canonical RHF
            /// orbital energies and coefficients (one column per MO).
            RHFCoupledCluster(
                std::shared_ptr<const core::System> system,
                std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                    two_e_ie_factory,
                const Eigen::VectorXd& e,
                const Eigen::MatrixXd& C,
                const Options& options);
            ~RHFCoupledCluster();

            RHFCoupledCluster(const RHFCoupledCluster&) = delete;
            RHFCoupledCluster& operator=(const RHFCoupledCluster&) = delete;

            /// Solves the CCSD equations; returns whether they converged.
            bool solve_ccsd();

            /// The MP2 correlation energy (from the first-order doubles,
            /// with the same frozen and deleted orbitals).
            double mp2_energy_correction() const;
            /// The CCSD correlation energy (after solve_ccsd).
            double ccsd_energy_correction() const;
            bool ccsd_converged() const;
            unsigned no_ccsd_iterations() const;

            /// The (T) correction from the current amplitudes.  Frees
            /// integrals that solve_ccsd() needs, which cannot be called
            /// any more.
            double triples_energy_correction();

            /// Largest singles and doubles amplitudes, |t1| and |t2|, and
            /// the T1 diagnostic sqrt(sum t1^2 / (2 no_occ)).
            double max_t1() const;
            double max_t2() const;
            double t1_diagnostic() const;

        private:
            struct Impl;
            std::unique_ptr<Impl> m_impl;
        };
    }
}

#endif
