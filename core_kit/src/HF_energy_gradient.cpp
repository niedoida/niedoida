/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/fock_matrix_generator.hpp"
#include "core_kit/os1_integral_gradient_engine.hpp"

#include <algorithm>
#include <cmath>

#include "core_kit/basis_set_info.hpp"
#include "core_kit/parallel_shell_quartets.hpp"
#include "core_kit/shell_quartet.hpp"
#include "core_kit/significant_shell_pairs_generator.hpp"
#include "core_kit/significant_shell_quartet_index_generator.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    // a bound of the weights of the integrals of a quartet in the energy
    // gradient, with or without the Coulomb energy
    double max_P2(const niedoida::core::ShellQuartetIndex& sq,
                  const Eigen::MatrixXd& max_P_shells,
                  bool coulomb)
    {
        const unsigned s1 = sq[0];
        const unsigned s2 = sq[1];
        const unsigned s3 = sq[2];
        const unsigned s4 = sq[3];

        double max = 0;

        const double P_1234 = 16 * max_P_shells(s1, s2) * max_P_shells(s3, s4);
        const double P_1324 = 4 * max_P_shells(s1, s3) * max_P_shells(s2, s4);
        const double P_1423 = 4 * max_P_shells(s1, s4) * max_P_shells(s2, s3);

        if (coulomb && P_1234 > max)
            max = P_1234;
        if (P_1324 > max)
            max = P_1324;
        if (P_1423 > max)
            max = P_1423;

        return max;
    }
}

namespace niedoida {
    namespace core {
        Eigen::MatrixXd FockMatrixGenerator::energy_gradient(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& C,
            const Eigen::VectorXd& eps,
            const std::vector<unsigned>& atoms) const
        {
            const Eigen::Index no_occ = system->no_electrons(SPIN_ALPHA);

            const Eigen::MatrixXd C_occ = C.leftCols(no_occ);

            const Eigen::MatrixXd P = C_occ * C_occ.transpose();
            const Eigen::MatrixXd W =
                2 * C_occ * eps.head(no_occ).asDiagonal() * C_occ.transpose();

            return energy_gradient(system, P, P, W, atoms);
        }

        Eigen::MatrixXd HFFockMatrixGenerator::energy_gradient(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const Eigen::MatrixXd& W,
            const std::vector<unsigned>& atoms) const
        {
            return one_electron_energy_gradient(
                       system, P_alpha + P_beta, W, atoms) +
                   m_JK_matrix_generator->two_electron_energy_gradient(
                       system, P_alpha, P_beta, 1, atoms);
        }

        Eigen::MatrixXd JMatrixGenerator::two_electron_energy_gradient(
            std::shared_ptr<const System> system,
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const TwoElectronOperator& exchange,
            const std::vector<unsigned>& atoms)
        {
            return core::two_electron_energy_gradient(
                system, P_alpha, P_beta, exchange, atoms);
        }

        // E = E_nn + tr(P h) with the derivatives of the overlap matrix S
        // entering through the orthonormality of the orbitals as
        // -tr(W dS/dR).
        Eigen::MatrixXd
        one_electron_energy_gradient(std::shared_ptr<const System> system,
                                     const Eigen::MatrixXd& P,
                                     const Eigen::MatrixXd& W,
                                     const std::vector<unsigned>& atoms)
        {
            const std::size_t n = atoms.size();
            const std::size_t no_atoms = system->atoms.size();

            Eigen::MatrixXd g = Eigen::MatrixXd::Zero(n, 3);

            const OS1OneElectronIntegralGradientEngine gradient_engine(system);

            for (std::size_t index = 0; index < n; ++index) {
                const std::size_t a = atoms[index];

                // nuclear repulsion
                Eigen::Vector3d e_gradient = Eigen::Vector3d::Zero();

                const Eigen::Vector3d ra(system->atoms[a]->coords[0],
                                         system->atoms[a]->coords[1],
                                         system->atoms[a]->coords[2]);
                const double qa =
                    system->atoms[a]->isotope->element->atomic_number;

                for (std::size_t b = 0; b < no_atoms; ++b) {
                    if (b == a)
                        continue;
                    const Eigen::Vector3d rb(system->atoms[b]->coords[0],
                                             system->atoms[b]->coords[1],
                                             system->atoms[b]->coords[2]);
                    const double qb =
                        system->atoms[b]->isotope->element->atomic_number;
                    const Eigen::Vector3d rab = rb - ra;

                    const double nrab = rab.norm();
                    e_gradient += qa * qb * rab / (nrab * nrab * nrab);
                }

                Eigen::MatrixXd dT[3];
                Eigen::MatrixXd dVne[3];
                Eigen::MatrixXd dS[3];

                gradient_engine.kinetic_gradient(a, dT[0], dT[1], dT[2]);
                gradient_engine.ne_gradient(a, dVne[0], dVne[1], dVne[2]);
                gradient_engine.overlap_gradient(a, dS[0], dS[1], dS[2]);

                for (int x = 0; x < 3; ++x) {
                    // the derivatives of the kinetic energy and the
                    // nuclear attraction
                    const Eigen::MatrixXd dh = dT[x] - dVne[x];

                    e_gradient(x) += P.cwiseProduct(dh).sum() -
                                     W.cwiseProduct(dS[x].transpose()).sum();
                }

                g.row(index) = e_gradient.transpose();
            }

            return g;
        }

        namespace {
        // E = 1/2 sum_ijkl (ij|kl) (c_J P_ij P_kl - c sum_s P_s,ik P_s,jl),
        // P = P_alpha + P_beta, c_J = 1 with the Coulomb energy, otherwise
        // 0, c = exchange_factor, (ij|kl) the integrals of the operator op,
        // differentiated at fixed density matrices over the unique shell
        // quartets (the eight permutations of (ij|kl) give the factors 4
        // and 2 below).
        Eigen::MatrixXd
        quartets_energy_gradient(std::shared_ptr<const System> system,
                                 const Eigen::MatrixXd& P_alpha,
                                 const Eigen::MatrixXd& P_beta,
                                 bool coulomb,
                                 double exchange_factor,
                                 const TwoElectronOperator& op,
                                 const std::vector<unsigned>& atoms)
        {
            const std::size_t n = atoms.size();

            OS1TwoElectronIntegralGradientEngine gradient_engine2(system, op);

            const double threshold = 1e-10;
            const BasisSetInfo bs_info(system->basis_set);
            const SchwartzEstimator& schwartz =
                *(system->basis_set.schwartz_estimator);
            const SignificantShellPairsGenerator sspg(
                bs_info.m_shell_sizes.size(), schwartz, threshold * 0.01);
            const SignificantShellQuartetIndexGenerator sq_begin(sspg);

            const Eigen::MatrixXd& Pa = P_alpha;
            const Eigen::MatrixXd& Pb = P_beta;
            const Eigen::MatrixXd P = P_alpha + P_beta;

            const double c = exchange_factor;

            // the weight of d(ij|kl)/dR in the energy gradient
            auto weight = [&](std::size_t i,
                              std::size_t j,
                              std::size_t k,
                              std::size_t l) {
                double w = coulomb ? 4 * P(i, j) * P(k, l) : 0;
                if (c != 0)
                    w -= 2 * c *
                         (Pa(i, k) * Pa(j, l) + Pa(i, l) * Pa(j, k) +
                          Pb(i, k) * Pb(j, l) + Pb(i, l) * Pb(j, k));
                return w;
            };

            const std::size_t no_shells = bs_info.m_shell_sizes.size();

            // shell compressed density matrices: the largest element of
            // the spin density matrices, of which max_P2 is a bound of the
            // weights
            Eigen::MatrixXd max_P_shells =
                Eigen::MatrixXd::Zero(no_shells, no_shells);
            for (std::size_t i = 0; i < no_shells; ++i)
                for (std::size_t j = 0; j <= i; ++j) {
                    double max = 0;
                    const std::size_t b1 =
                        bs_info.m_first_contraction_in_shell[i];
                    const std::size_t b2 =
                        bs_info.m_first_contraction_in_shell[j];
                    const std::size_t n1 = bs_info.m_shell_sizes[i];
                    const std::size_t n2 = bs_info.m_shell_sizes[j];
                    for (std::size_t k = b1; k < b1 + n1; ++k)
                        for (std::size_t l = b2; l < b2 + n2; ++l)
                            max = std::max(
                                {max, std::abs(Pa(k, l)), std::abs(Pb(k, l))});

                    max_P_shells(i, j) = max;
                    max_P_shells(j, i) = max;
                }

            const std::size_t no_atoms = system->atoms.size();
            std::vector<std::size_t> shell_atom;
            for (std::size_t A = 0; A < no_atoms; ++A) {
                const AtomicBasisSet& Abs =
                    *system->basis_set.atomic_basis_sets()[A];
                for (std::size_t Asi = 0; Asi < Abs.valence_shells().size();
                     ++Asi) {
                    shell_atom.push_back(A);
                }
            }

            const SignificantShellQuartetIndexGenerator sq_end =
                sq_begin.make_end();

            // each process goes through its share of the quartets, and each
            // of its tasks adds to a sum of its own
            const boost::mpi::communicator comm;
            std::vector<Eigen::MatrixXd> task_gradient(
                no_shell_quartet_tasks(), Eigen::MatrixXd::Zero(n, 3));

            for_each_shell_quartet(sq_begin, sq_end, [&](const ShellQuartetIndex& sq,
                                                         const std::size_t t) {
                Eigen::MatrixXd& e_gradient = task_gradient[t];
                thread_local std::vector<double> g2x, g2y, g2z, g2;

                const double max_P = max_P2(sq, max_P_shells, coulomb);
                const double max_integral = schwartz.max_integral(sq);

                if (max_P * max_integral < threshold)
                    return;

                const double current_threshold =
                    std::abs(max_P) < 1e-20 ? threshold / 1e-20
                                            : threshold / std::abs(max_P);

                const std::size_t I = sq[0];
                const std::size_t J = sq[1];
                const std::size_t K = sq[2];
                const std::size_t L = sq[3];

                const std::size_t A = shell_atom[I];
                const std::size_t B = shell_atom[J];
                const std::size_t C = shell_atom[K];
                const std::size_t D = shell_atom[L];

                const std::size_t bI = bs_info.m_first_contraction_in_shell[I];
                const std::size_t bJ = bs_info.m_first_contraction_in_shell[J];
                const std::size_t bK = bs_info.m_first_contraction_in_shell[K];
                const std::size_t bL = bs_info.m_first_contraction_in_shell[L];

                const std::size_t nI = bs_info.m_shell_sizes[I];
                const std::size_t nJ = bs_info.m_shell_sizes[J];
                const std::size_t nK = bs_info.m_shell_sizes[K];
                const std::size_t nL = bs_info.m_shell_sizes[L];

                const ShellQuartetType type = shell_quartet_type(I, J, K, L);

                std::vector<unsigned> unique;
                std::vector<unsigned>::const_iterator it;

                it = std::find(atoms.begin(), atoms.end(), A);
                if (it != atoms.end())
                    unique.push_back(std::distance(atoms.begin(), it));

                it = std::find(atoms.begin(), atoms.end(), B);
                if (it != atoms.end() && B != A)
                    unique.push_back(std::distance(atoms.begin(), it));

                it = std::find(atoms.begin(), atoms.end(), C);
                if (it != atoms.end() && C != B && C != A)
                    unique.push_back(std::distance(atoms.begin(), it));

                it = std::find(atoms.begin(), atoms.end(), D);
                if (it != atoms.end() && D != C && D != B && D != A)
                    unique.push_back(std::distance(atoms.begin(), it));

                // the derivatives with respect to all four centres at once
                if (!unique.empty()) {
                    g2.resize(12 * nI * nJ * nK * nL);
                    gradient_engine2.calc(I, J, K, L, g2.data());
                }

                for (std::size_t u = 0; u < unique.size(); ++u) {
                    const std::size_t a = unique[u];
                    g2x.assign(nI * nJ * nK * nL, 0);
                    g2y.assign(nI * nJ * nK * nL, 0);
                    g2z.assign(nI * nJ * nK * nL, 0);

                    gradient_engine2.atom_gradient(
                        atoms[a], I, J, K, L, g2.data(), g2x.data(), g2y.data(), g2z.data());

                    // summed here and added once to e_gradient, whose elements
                    // may share cache lines with those of the other tasks
                    double sum[3] = {0, 0, 0};

                    // adds f d(ij|kl)/dR_a, f being 1/2 for each pair of
                    // equal indices counted once by the loops below
                    auto add = [&](std::size_t i,
                                   std::size_t j,
                                   std::size_t k,
                                   std::size_t l,
                                   double f) {
                        const std::size_t q =
                            (((i - bI) * nJ + (j - bJ)) * nK + (k - bK)) * nL +
                            (l - bL);

                        const double gx = g2x[q];
                        const double gy = g2y[q];
                        const double gz = g2z[q];

                        if (std::abs(gx) < current_threshold &&
                            std::abs(gy) < current_threshold &&
                            std::abs(gz) < current_threshold)
                            return;

                        const double w = f * weight(i, j, k, l);

                        sum[0] += w * gx;
                        sum[1] += w * gy;
                        sum[2] += w * gz;
                    };

                    switch (type) {
                    case SHELL_QUARTET_TYPE_ABCD: {
                        for (std::size_t i = bI; i < bI + nI; ++i)
                            for (std::size_t j = bJ; j < bJ + nJ; ++j)
                                for (std::size_t k = bK; k < bK + nK; ++k)
                                    for (std::size_t l = bL; l < bL + nL; ++l)
                                        add(i, j, k, l, 1);
                        break;
                    }
                    case SHELL_QUARTET_TYPE_AACD: {
                        for (std::size_t i = bI; i < bI + nI; ++i)
                            for (std::size_t j = std::max(i, bJ); j < bJ + nJ;
                                 ++j)
                                for (std::size_t k = bK; k < bK + nK; ++k)
                                    for (std::size_t l = bL; l < bL + nL; ++l)
                                        add(i, j, k, l, i == j ? 0.5 : 1);
                        break;
                    }
                    case SHELL_QUARTET_TYPE_ABCC: {
                        for (std::size_t i = bI; i < bI + nI; ++i)
                            for (std::size_t j = bJ; j < bJ + nJ; ++j)
                                for (std::size_t k = bK; k < bK + nK; ++k)
                                    for (std::size_t l = std::max(k, bL);
                                         l < bL + nL;
                                         ++l)
                                        add(i, j, k, l, k == l ? 0.5 : 1);
                        break;
                    }
                    default: {
                        for (std::size_t i = bI; i < bI + nI; ++i)
                            for (std::size_t j = std::max(i, bJ); j < bJ + nJ;
                                 ++j)
                                for (std::size_t k = std::max(i, bK);
                                     k < bK + nK;
                                     ++k) {
                                    const std::size_t l0 =
                                        k == i ? std::max(j, bL)
                                               : std::max(k, bL);
                                    for (std::size_t l = l0; l < bL + nL; ++l) {
                                        double f = 1;
                                        if (i == j)
                                            f *= 0.5;
                                        if (k == l)
                                            f *= 0.5;
                                        if (i == k && j == l)
                                            f *= 0.5;
                                        add(i, j, k, l, f);
                                    }
                                }
                        break;
                    }
                    }

                    for (int x = 0; x < 3; ++x)
                        e_gradient(a, x) += sum[x];
                }
            }, shell_quartet_share(comm));

            return sum_shares(comm, task_gradient);
        }
        }

        Eigen::MatrixXd
        two_electron_energy_gradient(std::shared_ptr<const System> system,
                                     const Eigen::MatrixXd& P_alpha,
                                     const Eigen::MatrixXd& P_beta,
                                     const TwoElectronOperator& exchange,
                                     const std::vector<unsigned>& atoms)
        {
            // the Coulomb and the exchange energy have the integrals in
            // common, unless the latter is range-separated
            if (!exchange.range_separated())
                return quartets_energy_gradient(system,
                                                P_alpha,
                                                P_beta,
                                                true,
                                                exchange.factor(),
                                                exchange.integral_operator(),
                                                atoms);

            return quartets_energy_gradient(system,
                                            P_alpha,
                                            P_beta,
                                            true,
                                            0,
                                            TwoElectronOperator(),
                                            atoms) +
                   exchange_energy_gradient(
                       system, P_alpha, P_beta, exchange, atoms);
        }

        Eigen::MatrixXd
        exchange_energy_gradient(std::shared_ptr<const System> system,
                                 const Eigen::MatrixXd& P_alpha,
                                 const Eigen::MatrixXd& P_beta,
                                 const TwoElectronOperator& exchange,
                                 const std::vector<unsigned>& atoms)
        {
            return quartets_energy_gradient(system,
                                            P_alpha,
                                            P_beta,
                                            false,
                                            exchange.factor(),
                                            exchange.integral_operator(),
                                            atoms);
        }
    }
}
