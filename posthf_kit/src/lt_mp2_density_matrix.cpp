/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "posthf_kit/lt_mp2_utils.hpp"

#include <cassert>
#include <memory>
#include <vector>

#include <boost/mpi.hpp>

#include "misc_kit/dispatcher.hpp"

namespace niedoida {
    namespace posthf {

        Eigen::MatrixXd X_density_matrix(const Eigen::MatrixXd& C,
                                   unsigned no_occ,
                                   unsigned no_frozen,
                                   const Eigen::VectorXd& epsilon,
                                   const double t_alpha)
        {
            const unsigned n = C.rows();
            Eigen::VectorXd occ = Eigen::VectorXd::Zero(n);

            for (unsigned i = no_frozen; i < no_occ; ++i)
                occ(i) = 1.0;

            return general_density_matrix(C, occ, epsilon, t_alpha);
        }

        Eigen::MatrixXd Y_density_matrix(const Eigen::MatrixXd& C,
                                   unsigned no_occ,
                                   unsigned no_deleted,
                                   const Eigen::VectorXd& epsilon,
                                   const double t_alpha)
        {
            const unsigned n = C.rows();
            Eigen::VectorXd occ = Eigen::VectorXd::Zero(n);

            for (unsigned i = no_occ; i < n - no_deleted; ++i)
                occ(i) = 1.0;

            return general_density_matrix(C, occ, -epsilon, t_alpha);
        }

        Eigen::MatrixXd general_density_matrix(const Eigen::MatrixXd& C,
                                         const Eigen::VectorXd& occ,
                                         const Eigen::VectorXd& epsilon,
                                         const double t_alpha)
        {
            const unsigned n = C.rows();

            assert(C.cols() == n);
            assert(occ.size() == n);

            Eigen::MatrixXd P = Eigen::MatrixXd::Zero(n, n);

            {

                std::unique_ptr<niedoida::misc::Dispatcher> d =
                    niedoida::misc::dispatcher(n);

                while (niedoida::misc::Dispatcher::TaskInfo task_info =
                           d->get_task()) {

                    for (unsigned i = task_info->first; i < task_info->second;
                         ++i)
                        for (unsigned k = 0; k < n; ++k)
                            for (unsigned l = 0; l < n; ++l)
                                P(k, l) += occ(i) * C(k, i) * C(l, i) *
                                           std::exp(epsilon(i) * t_alpha);
                }
            }

            Eigen::MatrixXd complete_P = Eigen::MatrixXd::Zero(n, n);

            boost::mpi::communicator m_comm;

            boost::mpi::all_reduce(m_comm,
                                   P.data(),
                                   n * n,
                                   complete_P.data(),
                                   std::plus<double>());

            return complete_P;
        }
    }
}
