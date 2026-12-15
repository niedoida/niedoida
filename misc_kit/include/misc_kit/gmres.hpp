/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_GMRES_HPP
#define NIEDOIDA_MISC_KIT_GMRES_HPP

#include <functional>
#include <string>

#include <Eigen/Core>

namespace niedoida {
    namespace misc {

        // y = op(x) for an operator given only by its action
        using LinearMap =
            std::function<void(const Eigen::VectorXd& x, Eigen::VectorXd& y)>;

        // Restart length, tolerance and iteration limit of Eigen's GMRES.
        // The iteration stops once |M (b - A x)| < tolerance |M (b - A x0)|,
        // M being the preconditioner.
        struct GMRESOptions {
            double tolerance = 1e-5;
            Eigen::Index restart = 30;
            Eigen::Index max_iterations = 10000;
        };

        enum class GMRESStatus { CONVERGED, NOT_CONVERGED, NUMERICAL_ISSUE };

        std::string to_string(GMRESStatus status);

        struct GMRESResult {
            GMRESStatus status;
            Eigen::Index iterations;
            // relative preconditioned residual reached
            double error;

            bool converged() const { return status == GMRESStatus::CONVERGED; }
        };

        // Solves A x = b with Eigen's restarted, left-preconditioned GMRES,
        // the operator A and the preconditioner M given as functions.  x
        // holds the initial guess on entry and the solution on exit.
        GMRESResult gmres(const LinearMap& apply_A,
                          const LinearMap& apply_M,
                          const Eigen::VectorXd& b,
                          Eigen::VectorXd& x,
                          const GMRESOptions& options = GMRESOptions());
    }
}

#endif
