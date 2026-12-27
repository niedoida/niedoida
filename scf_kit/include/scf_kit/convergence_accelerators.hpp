/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_CONVERGENCE_ACCELERATORS
#define NIEDOIDA_SCF_KIT_CONVERGENCE_ACCELERATORS

#include <Eigen/Dense>


#include <vector>
#include <utility>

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

        class DIIS: public ConvergenceAccelerator {
        public:
            DIIS(double threshold);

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
            // forgets the i-th of the stored iterations
            void remove(std::size_t i);

            // forgets the iterations whose error vectors depend linearly on
            // the newer ones; the newest always stays
            void remove_dependent();

            double threshold_;
            bool real_diis_enabled_;
            std::vector<Eigen::VectorXd> err_vecs_alpha;
            std::vector<Eigen::VectorXd> err_vecs_beta;
            std::vector<Eigen::MatrixXd> fock_matrices_alpha;
            std::vector<Eigen::MatrixXd> fock_matrices_beta;
        };
    }
}

#endif
