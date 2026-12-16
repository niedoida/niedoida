/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/os1_integral_engine.hpp"

#include "gto_kit/transfer.hpp"
#include "gto_kit/vr.hpp"

#include <cmath>
#include <iterator>
#include <numbers>

namespace niedoida {
    namespace gto {
        OS1Implementation::FlatBasisSet::FlatBasisSet(
            const core::BasisSet& bs) :
            max_l(0),
            max_primitive_size(0),
            max_naive_size(0),
            AAAA_max_size(0),
            BBBBBB_max_size(0),
            spherical(true)
        {
            using namespace std;

            unsigned contraction_number = 0;
            double shell_exps_max = 0;
            double shell_exps_min = 0;
            double exps_max = 0;
            double exps_min = 1e10; // quick hack
            for (unsigned i = 0; i < bs.atomic_basis_sets().size(); ++i) {
                core::AtomicBasisSet* abs = bs.atomic_basis_sets()[i];
                const core::Atom* atom = &(abs->atom());
                for (unsigned j = 0; j < abs->valence_shells().size(); ++j) {
                    core::Shell* shell = abs->valence_shells()[j];
                    shell_exps_min = 1e10; // quick hack
                    shell_exps_max = 0;
                    unsigned shell_AAAA_size =
                        shell->naive_size() * shell->naive_size() *
                        (2 * shell->l_max() + 1) * (2 * shell->l_max() + 2) *
                        (2 * shell->l_max() + 3) * (2 * shell->l_max() + 1) *
                        (2 * shell->l_max() + 2) * (2 * shell->l_max() + 3);
                    unsigned shell_BBBBBB_size =
                        shell->naive_size() * shell->naive_size() *
                        shell->naive_size() * shell->naive_size() *
                        (2 * shell->l_max() + 1) * (2 * shell->l_max() + 2) *
                        (2 * shell->l_max() + 3) * (2 * shell->l_max() + 1) *
                        (2 * shell->l_max() + 2) * (2 * shell->l_max() + 3);
                    if (shell_AAAA_size > AAAA_max_size)
                        AAAA_max_size = shell_AAAA_size;
                    if (shell_BBBBBB_size > BBBBBB_max_size)
                        BBBBBB_max_size = shell_BBBBBB_size;
                    if (shell->naive_size() > max_naive_size)
                        max_naive_size = shell->naive_size();
                    if (shell->primitive_exps().size() > max_primitive_size)
                        max_primitive_size = shell->primitive_exps().size();
                    if (shell->l_max() > max_l)
                        max_l = shell->l_max();
                    std::vector<double> s_type_primitive_norms(
                        shell->primitive_exps().size());
                    const Eigen::VectorXd& primitive_exps = shell->primitive_exps();
                    for (unsigned k = 0; k < shell->primitive_exps().size();
                         ++k) {
                        s_type_primitive_norms[k] =
                            pow(2 * primitive_exps[k] /
                                    std::numbers::pi,
                                0.75) *
                            max(1.0,
                                pow(4 * primitive_exps[k],
                                    shell->l_max() / 2.0));
                        if (shell->primitive_exps()[k] > shell_exps_max)
                            shell_exps_max = shell->primitive_exps()[k];
                        if (shell->primitive_exps()[k] > exps_max)
                            exps_max = shell->primitive_exps()[k];
                        if (shell->primitive_exps()[k] < shell_exps_min)
                            shell_exps_min = shell->primitive_exps()[k];
                        if (shell->primitive_exps()[k] < exps_min)
                            exps_min = shell->primitive_exps()[k];
                    }

                    // prenorming contraction_coeffs in radial part
                    Eigen::MatrixXd prenormed_contraction_coeffs =
                        shell->contraction_coeffs();
                    const std::vector<unsigned>& l = shell->l();
                    for (unsigned p = 0;
                         p < prenormed_contraction_coeffs.rows();
                         ++p)
                        for (unsigned q = 0;
                             q < prenormed_contraction_coeffs.cols();
                             ++q)
                            prenormed_contraction_coeffs(p, q) *=
                                std::sqrt(2 / std::tgamma(1.5 + l[p])) *
                                std::pow(2 * primitive_exps[q],
                                         0.75 + l[p] / 2.0) *
                                std::sqrt(
                                    (2 * l[p] + 1) /
                                    (4 * std::numbers::pi));

                    Shell es = {true,
                                shell_exps_min,
                                shell_exps_max,
                                contraction_number,
                                atom,
                                shell->l_min(),
                                shell->l_max(),
                                l,
                                primitive_exps,
                                prenormed_contraction_coeffs,
                                shell->real_size(),
                                shell->cartesian_size(),
                                shell->naive_size()};
                    shells.push_back(es);
                    contraction_number += shell->real_size();
                }
            }

            primitive_exps_max = exps_max;
            primitive_exps_min = exps_min;
            size = (spherical ? bs.real_size() : bs.cartesian_size());
        }

        // the recursions building [e0|f0], see os1_integral_engine.hpp
        void OS1Implementation::vertical_recursion(const bool same_centre,
                                                   const double alpha_over_p,
                                                   const double one_over_two_p,
                                                   const unsigned m,
                                                   const double X_PA,
                                                   const double Y_PA,
                                                   const double Z_PA,
                                                   const double X_WP,
                                                   const double Y_WP,
                                                   const double Z_WP,
                                                   double* NIEDOIDA_RESTRICT b)
        {
            using SameCentreVR = void (*)(const double,
                                          const double,
                                          const unsigned,
                                          const double,
                                          const double,
                                          const double,
                                          double* NIEDOIDA_RESTRICT);
            using VR = void (*)(const double,
                                const double,
                                const unsigned,
                                const double,
                                const double,
                                const double,
                                const double,
                                const double,
                                const double,
                                double* NIEDOIDA_RESTRICT);
            // kernel i is needed if m > after[i]
            static constexpr unsigned after[] = {
                0, 4, 8, 12, 14, 16, 17, 18, 19};
            static constexpr SameCentreVR svrs[] = {svr1_4,
                                                    svr5_8,
                                                    svr9_12,
                                                    svr13_14,
                                                    svr15_16,
                                                    svr17,
                                                    svr18,
                                                    svr19,
                                                    svr20};
            static constexpr VR vrs[] = {
                vr1_4, vr5_8, vr9_12, vr13_14, vr15_16, vr17, vr18, vr19, vr20};
            for (unsigned i = 0; i < std::size(after) && m > after[i]; ++i)
                if (same_centre)
                    svrs[i](
                        alpha_over_p, one_over_two_p, m, X_WP, Y_WP, Z_WP, b);
                else
                    vrs[i](alpha_over_p,
                           one_over_two_p,
                           m,
                           X_PA,
                           Y_PA,
                           Z_PA,
                           X_WP,
                           Y_WP,
                           Z_WP,
                           b);
        }

        void OS1Implementation::electron_transfer(const unsigned n,
                                                  const unsigned pair_min,
                                                  const unsigned pair_max,
                                                  const double prefactor_x,
                                                  const double prefactor_y,
                                                  const double prefactor_z,
                                                  const double p_over_q,
                                                  const double one_over_two_q,
                                                  double* NIEDOIDA_RESTRICT b)
        {
            using Transfer = void (*)(const unsigned,
                                      const unsigned,
                                      const double,
                                      const double,
                                      const double,
                                      const double,
                                      const double,
                                      double* NIEDOIDA_RESTRICT);
            static constexpr Transfer transfers[] = {transfer_1,
                                                     transfer_2,
                                                     transfer_3,
                                                     transfer_4,
                                                     transfer_5,
                                                     transfer_6,
                                                     transfer_7,
                                                     transfer_8,
                                                     transfer_9,
                                                     transfer_10};
            for (unsigned t = 0; t < n; ++t) {
                const unsigned underflow = n - 1 - t;
                transfers[t]((pair_min > underflow ? pair_min - underflow : 0),
                             pair_max + underflow,
                             prefactor_x,
                             prefactor_y,
                             prefactor_z,
                             p_over_q,
                             one_over_two_q,
                             b);
            }
        }

        void OS1Implementation::build_from_ket(const bool same_CD,
                                               const unsigned l_12,
                                               const unsigned l_34,
                                               const unsigned second_pair_min,
                                               const double p,
                                               const double q,
                                               const double alpha,
                                               const double X_QC,
                                               const double Y_QC,
                                               const double Z_QC,
                                               const double X_PQ,
                                               const double Y_PQ,
                                               const double Z_PQ,
                                               const double prefactor_num_x,
                                               const double prefactor_num_y,
                                               const double prefactor_num_z,
                                               double* NIEDOIDA_RESTRICT AF)
        {
            const double alpha_over_q = alpha / q;
            vertical_recursion(same_CD,
                               alpha_over_q,
                               0.5 / q,
                               l_12 + l_34,
                               X_QC,
                               Y_QC,
                               Z_QC,
                               alpha_over_q * X_PQ,
                               alpha_over_q * Y_PQ,
                               alpha_over_q * Z_PQ,
                               AF);
            electron_transfer(l_12,
                              second_pair_min,
                              l_34,
                              prefactor_num_x / p,
                              prefactor_num_y / p,
                              prefactor_num_z / p,
                              q / p,
                              0.5 / p,
                              AF);
        }
    }
}
