/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_CONVERGENCE_ACCELERATORS
#define NIEDOIDA_SCF_KIT_CONVERGENCE_ACCELERATORS

#include <Eigen/Dense>

#include <optional>
#include <utility>
#include <vector>

namespace niedoida {
    namespace scf {
        class ConvergenceAccelerator {
        public:
            virtual ~ConvergenceAccelerator() = default;

            /// Forgets the previous iterations.
            virtual void reset() {}

            virtual std::pair<Eigen::MatrixXd,
                              Eigen::MatrixXd>
                apply(
                    const Eigen::MatrixXd& S,
                    const Eigen::MatrixXd& h,
                    const Eigen::MatrixXd& g_alpha,
                    const Eigen::MatrixXd& P_alpha,
                    const Eigen::MatrixXd& g_beta,
                    const Eigen::MatrixXd& P_beta,
                    double E) = 0;
        };

        class NullConvergenceAccelerator: public ConvergenceAccelerator {
            std::pair<Eigen::MatrixXd,
                      Eigen::MatrixXd >
            apply(
                const Eigen::MatrixXd& S,
                const Eigen::MatrixXd& h,
                const Eigen::MatrixXd& g_alpha,
                const Eigen::MatrixXd& P_alpha,
                const Eigen::MatrixXd& g_beta,
                const Eigen::MatrixXd& P_beta,
                double E);
        };

        /**
         * @brief Pulay's DIIS, and ADIIS where it does not converge.
         *
         * DIIS makes the commutator of the Fock and the density matrix
         * small, which it also is at the saddle points of the energy.  Among
         * many of them, as in the oxides of transition metals with
         * Hartree-Fock, it can go from one to another for ever, far above
         * energies it has already seen.  Once the energy has been above the
         * lowest one in max_no_high iterations, the density of the lowest
         * energy is taken up again, and the Fock matrices are combined so as
         * to make the energy small (ADIIS: Hu, Yang, J. Chem. Phys. 132,
         * 054109 (2010)), until the commutator is small enough for DIIS to
         * converge to the state at hand.
         */
        class DIIS: public ConvergenceAccelerator {
        public:
            /// iterations with an energy above the lowest one before ADIIS.
            /// Of 500 calculations that converge without it, two had more
            /// than 21, and ended 61 and 136 millihartree above the state
            /// that ADIIS finds.
            static constexpr unsigned max_no_high = 25;
            /// the same once ADIIS has been used
            static constexpr unsigned max_no_high_again = 5;
            /// by how much, in hartree, the energy has to be above it
            static constexpr double high = 1e-3;
            /// the largest element of the commutator that ends ADIIS for the
            /// first time; every next time it is ten times smaller
            static constexpr double adiis_threshold = 1e-2;

            /// The orbitals are combinations of the columns of BASIS, which
            /// are orthonormal, or of all the basis functions without it.
            ///
            /// ADIIS needs density matrices that make the energy given to
            /// apply() stationary where they commute with the Fock matrices:
            /// not those of ROHF, nor of fractional occupations.
            explicit DIIS(double threshold,
                          const Eigen::MatrixXd& basis = Eigen::MatrixXd(),
                          bool adiis = false);

            /// whether the last matrices were those of ADIIS
            bool adiis_active() const { return adiis_active_; }

            void reset() override;

            std::pair<Eigen::MatrixXd,
                      Eigen::MatrixXd >
                apply(
                    const Eigen::MatrixXd& S,
                    const Eigen::MatrixXd& h,
                    const Eigen::MatrixXd& g_alpha,
                    const Eigen::MatrixXd& P_alpha,
                    const Eigen::MatrixXd& g_beta,
                    const Eigen::MatrixXd& P_beta,
                    double E);

        private:
            // F P S - S P F, in the basis if there is one
            Eigen::VectorXd error_vector(const Eigen::MatrixXd& S,
                                         const Eigen::MatrixXd& F,
                                         const Eigen::MatrixXd& P) const;

            // forgets the i-th of the stored iterations
            void remove(std::size_t i);

            // forgets the iterations whose error vectors depend linearly on
            // the newer ones; the newest always stays
            void remove_dependent();

            struct Iteration {
                double E;
                Eigen::MatrixXd F_alpha, P_alpha;
                Eigen::MatrixXd F_beta, P_beta;
            };

            // takes note of the energy of an iteration; whether it has been
            // above the lowest one too many times
            bool wanders(double E,
                         const Eigen::MatrixXd& F_alpha,
                         const Eigen::MatrixXd& P_alpha,
                         const Eigen::MatrixXd& F_beta,
                         const Eigen::MatrixXd& P_beta);

            // the coefficients of the stored iterations in ADIIS
            Eigen::VectorXd adiis_coefficients() const;

            // the combination of the stored Fock matrices
            std::pair<Eigen::MatrixXd, Eigen::MatrixXd>
            extrapolate(const Eigen::VectorXd& c) const;

            double threshold_;
            const bool adiis_;
            bool adiis_active_ = false;
            unsigned no_high_ = 0;
            unsigned no_adiis_ = 0;
            std::optional<Iteration> lowest_;
            // empty unless it has fewer columns than there are functions
            Eigen::MatrixXd basis_;
            bool real_diis_enabled_;
            std::vector<Eigen::VectorXd> err_vecs_alpha;
            std::vector<Eigen::VectorXd> err_vecs_beta;
            std::vector<Eigen::MatrixXd> fock_matrices_alpha;
            std::vector<Eigen::MatrixXd> fock_matrices_beta;
            // of the same iterations, during ADIIS only
            std::vector<Eigen::MatrixXd> density_matrices_alpha;
            std::vector<Eigen::MatrixXd> density_matrices_beta;
        };
    }
}

#endif
