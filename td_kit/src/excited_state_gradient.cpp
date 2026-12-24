/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/excited_state_gradient.hpp"

#include "core_kit/basis_set_info.hpp"
#include "core_kit/os1_integral_gradient_engine.hpp"
#include "core_kit/parallel_shell_quartets.hpp"
#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "core_kit/schwartz_estimator.hpp"
#include "core_kit/significant_shell_pairs_generator.hpp"
#include "core_kit/significant_shell_quartet_index_generator.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/linear_algebra.hpp"
#include "scf_kit/scf_utils.hpp"
#include "td_kit/response_builder.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <format>
#include <stdexcept>

namespace la = niedoida::la;

namespace niedoida {
    namespace td {
        namespace {
            typedef Eigen::Matrix<double,
                                  Eigen::Dynamic,
                                  Eigen::Dynamic,
                                  Eigen::RowMajor>
                RowMajorMatrix;

            Eigen::VectorXd flatten(const Eigen::MatrixXd& m)
            {
                const RowMajorMatrix r = m;
                return Eigen::Map<const Eigen::VectorXd>(r.data(), r.size());
            }

            Eigen::MatrixXd
            unflatten(const Eigen::VectorXd& v, Eigen::Index rows, Eigen::Index cols)
            {
                return Eigen::Map<const RowMajorMatrix>(v.data(), rows, cols);
            }

            /*
             * J[M], K[M] (with K[M]_{mu nu} = sum (mu la|nu si) M_{la si},
             * the exchange integrals with a positive sign) and the XC
             * kernel blocks f_aa[M_s] and f_ab[M_s] of the symmetric part
             * M_s of each matrix M.
             */
            struct Potentials {
                std::vector<Eigen::MatrixXd> J, K, f_aa, f_ab;
            };

            Potentials potentials(const std::vector<Eigen::MatrixXd>& M,
                                  core::PseudoFockMultiMatrixGenerator& fm_gen,
                                  XCMultiKernelGenerator* kernel,
                                  const Eigen::MatrixXd& P0,
                                  bool exchange)
            {
                const Eigen::Index n = P0.rows();
                const Eigen::Index k = Eigen::Index(M.size());

                std::vector<la::Tensor3> P(2);
                P[core::SPIN_ALPHA].resize(n, n, k);
                for (Eigen::Index i = 0; i < k; ++i)
                    la::slice(P[core::SPIN_ALPHA], i) = M[std::size_t(i)];
                P[core::SPIN_BETA] = P[core::SPIN_ALPHA];

                fm_gen.set_density_matrix(P);

                Potentials p;
                for (Eigen::Index i = 0; i < k; ++i) {
                    // the Coulomb matrix of both spins, J[2 M]
                    p.J.push_back(0.5 * fm_gen.coulomb_matrix(std::size_t(i)));
                    p.K.push_back(
                        exchange ? Eigen::MatrixXd(-fm_gen.exchange_matrix(
                                       std::size_t(i), core::SPIN_ALPHA))
                                 : Eigen::MatrixXd(Eigen::MatrixXd::Zero(n, n)));
                }

                if (kernel) {
                    std::vector<la::Tensor3> S(2);
                    S[core::SPIN_ALPHA].resize(n, n, k);
                    for (Eigen::Index i = 0; i < k; ++i)
                        la::slice(S[core::SPIN_ALPHA], i) =
                            0.5 * (M[std::size_t(i)] +
                                   M[std::size_t(i)].transpose());
                    S[core::SPIN_BETA] = S[core::SPIN_ALPHA];

                    kernel->set_density_matrix(P0, P0, S);

                    for (Eigen::Index i = 0; i < k; ++i) {
                        p.f_aa.push_back(kernel->integrals(
                            std::size_t(i), core::SPIN_ALPHA, core::SPIN_ALPHA));
                        p.f_ab.push_back(kernel->integrals(
                            std::size_t(i), core::SPIN_ALPHA, core::SPIN_BETA));
                    }
                } else {
                    p.f_aa.assign(std::size_t(k), Eigen::MatrixXd::Zero(n, n));
                    p.f_ab.assign(std::size_t(k), Eigen::MatrixXd::Zero(n, n));
                }

                return p;
            }

            /*
             * Solves (A + B) z = r for the singlet orbital Hessian A + B
             * of the closed-shell ground state by conjugate gradients
             * preconditioned with the orbital energy differences (A + B is
             * positive definite for a stable reference).
             *
             * The screening of the integrals drops contributions below an
             * absolute threshold, so the error of a product is about the
             * same for every vector.  It grows about as the square of the
             * number of basis functions: 1e-8 for benzene (66 functions)
             * and a threshold of 1e-12.  For the short vectors of the last
             * iterations it would exceed the product itself, and the
             * residual would stall.  So a vector shorter than 1 is scaled
             * to the norm 1 before the screening, which makes the errors
             * relative to it.
             *
             * The residual is recomputed and the iteration restarted every
             * 20 steps.
             */
            Eigen::VectorXd solve_z_vector(const ResponseBuilder& builder,
                                           const Eigen::VectorXd& r,
                                           double threshold,
                                           unsigned max_no_iterations)
            {
                const Eigen::VectorXd& d = builder.delta_eps();

                auto apply = [&builder](const Eigen::VectorXd& v) {
                    const double norm = v.norm();
                    // a longer vector is screened as it is: scaling it down
                    // would loosen the screening
                    const double scale =
                        norm > 0 && norm < 1 ? 1 / norm : 1;
                    Eigen::MatrixXd apb, amb;
                    builder.apb_amb(scale * v, apb, amb);
                    return Eigen::VectorXd(apb.col(0) / scale);
                };

                io::Log::Section section("z-vector");

                const unsigned restart = 20;

                Eigen::VectorXd x = r.cwiseQuotient(d);
                Eigen::VectorXd res, z, p;
                double rz = 0;
                double norm = 0;

                for (unsigned it = 0; it < max_no_iterations; ++it) {
                    if (it % restart == 0) {
                        res = r - apply(x);
                        z = res.cwiseQuotient(d);
                        p = z;
                        rz = res.dot(z);
                    }

                    norm = res.norm();
                    io::Log::instance().write(
                        io::Logger::VERBOSE, "residuum_norm", norm, "%.3e");
                    if (norm < threshold) {
                        io::Log::instance().write(
                            io::Logger::NORMAL, "no_iterations", it);
                        return x;
                    }

                    const Eigen::VectorXd ap = apply(p);
                    const double alpha = rz / p.dot(ap);
                    x += alpha * p;
                    res -= alpha * ap;

                    z = res.cwiseQuotient(d);
                    const double rz_new = res.dot(z);
                    p = z + (rz_new / rz) * p;
                    rz = rz_new;
                }

                throw std::runtime_error(
                    std::format("td gradient: the Z-vector equations did not "
                                "converge in {} iterations (residual norm "
                                "{:.2e}, threshold {:.2e})",
                                max_no_iterations,
                                norm,
                                threshold));
            }
        }

        Eigen::MatrixXd
        two_electron_gradient(std::shared_ptr<const core::System> system,
                              const std::vector<unsigned>& atoms,
                              const std::vector<DensityProduct>& terms,
                              double threshold,
                              const core::TwoElectronOperator& op)
        {
            const core::BasisSetInfo bs_info(system->basis_set);
            const core::SchwartzEstimator& schwartz =
                *(system->basis_set.schwartz_estimator);
            const std::size_t no_shells = bs_info.m_shell_sizes.size();

            std::vector<std::size_t> shell_atom;
            for (std::size_t A = 0; A < system->atoms.size(); ++A) {
                const core::AtomicBasisSet& Abs =
                    *system->basis_set.atomic_basis_sets()[A];
                for (std::size_t s = 0; s < Abs.valence_shells().size(); ++s)
                    shell_atom.push_back(A);
            }
            assert(shell_atom.size() == no_shells);

            std::vector<int> atom_position(system->atoms.size(), -1);
            for (std::size_t k = 0; k < atoms.size(); ++k)
                atom_position[atoms[k]] = int(k);

            // Coulomb terms see only the symmetric parts of a and b
            std::vector<DensityProduct> t = terms;
            double sum_coefficients = 0;
            for (DensityProduct& p : t) {
                if (p.kind == DensityProduct::COULOMB) {
                    p.a = 0.5 * (p.a + p.a.transpose()).eval();
                    p.b = 0.5 * (p.b + p.b.transpose()).eval();
                }
                sum_coefficients += std::abs(p.coefficient);
            }

            // shell-pair maxima of all the matrices, for screening
            Eigen::MatrixXd max_shells = Eigen::MatrixXd::Zero(no_shells, no_shells);
            for (std::size_t I = 0; I < no_shells; ++I)
                for (std::size_t J = 0; J < no_shells; ++J) {
                    const std::size_t bI = bs_info.m_first_contraction_in_shell[I];
                    const std::size_t bJ = bs_info.m_first_contraction_in_shell[J];
                    const std::size_t nI = bs_info.m_shell_sizes[I];
                    const std::size_t nJ = bs_info.m_shell_sizes[J];
                    double m = 0;
                    for (const DensityProduct& p : t) {
                        m = std::max(m, p.a.block(bI, bJ, nI, nJ).cwiseAbs().maxCoeff());
                        m = std::max(m, p.b.block(bI, bJ, nI, nJ).cwiseAbs().maxCoeff());
                    }
                    max_shells(I, J) = m;
                }
            max_shells = max_shells.cwiseMax(max_shells.transpose()).eval();

            core::OS1TwoElectronIntegralGradientEngine engine(system, op);

            const core::SignificantShellPairsGenerator sspg(
                no_shells, schwartz, threshold * 0.01);
            const core::SignificantShellQuartetIndexGenerator q_begin(sspg);
            const core::SignificantShellQuartetIndexGenerator q_end =
                q_begin.make_end();

            // each process goes through its share of the quartets, and each
            // of its tasks adds to a gradient of its own
            const boost::mpi::communicator comm;
            std::vector<Eigen::MatrixXd> task_gradient(
                core::no_shell_quartet_tasks(), Eigen::MatrixXd::Zero(atoms.size(), 3));

            core::for_each_shell_quartet(q_begin, q_end, [&](const core::ShellQuartetIndex& q,
                                                             const std::size_t task) {
                Eigen::MatrixXd& gradient = task_gradient[task];
                thread_local std::vector<double> g, gx, gy, gz, w;

                const std::size_t I = q[0];
                const std::size_t J = q[1];
                const std::size_t K = q[2];
                const std::size_t L = q[3];

                const double max_density =
                    std::max({max_shells(I, J) * max_shells(K, L),
                              max_shells(I, K) * max_shells(J, L),
                              max_shells(I, L) * max_shells(J, K)});
                if (8 * sum_coefficients * max_density *
                        schwartz.max_integral(q) <
                    threshold)
                    return;

                // the atoms of the quartet whose gradient is wanted
                std::vector<std::size_t> quartet_atoms;
                for (std::size_t s : {I, J, K, L}) {
                    const std::size_t A = shell_atom[s];
                    if (atom_position[A] >= 0 &&
                        std::find(quartet_atoms.begin(),
                                  quartet_atoms.end(),
                                  A) == quartet_atoms.end())
                        quartet_atoms.push_back(A);
                }
                // all four functions on one atom: zero by translational
                // invariance
                if (quartet_atoms.empty() ||
                    (shell_atom[I] == shell_atom[J] &&
                     shell_atom[J] == shell_atom[K] &&
                     shell_atom[K] == shell_atom[L]))
                    return;

                const std::size_t bI = bs_info.m_first_contraction_in_shell[I];
                const std::size_t bJ = bs_info.m_first_contraction_in_shell[J];
                const std::size_t bK = bs_info.m_first_contraction_in_shell[K];
                const std::size_t bL = bs_info.m_first_contraction_in_shell[L];
                const std::size_t nI = bs_info.m_shell_sizes[I];
                const std::size_t nJ = bs_info.m_shell_sizes[J];
                const std::size_t nK = bs_info.m_shell_sizes[K];
                const std::size_t nL = bs_info.m_shell_sizes[L];

                // each unique shell quartet stands for its 8 permutations,
                // of which this many are the same quartet
                double stabilizer = 1;
                if (I == J)
                    stabilizer *= 2;
                if (K == L)
                    stabilizer *= 2;
                if (I == K && J == L)
                    stabilizer *= 2;

                const std::size_t size = nI * nJ * nK * nL;
                w.assign(size, 0);
                for (std::size_t i = bI; i < bI + nI; ++i)
                    for (std::size_t j = bJ; j < bJ + nJ; ++j)
                        for (std::size_t k = bK; k < bK + nK; ++k)
                            for (std::size_t l = bL; l < bL + nL; ++l) {
                                double s = 0;
                                for (const DensityProduct& p : t) {
                                    const Eigen::MatrixXd& a = p.a;
                                    const Eigen::MatrixXd& b = p.b;
                                    if (p.kind == DensityProduct::COULOMB)
                                        s += p.coefficient * 4 *
                                             (a(i, j) * b(k, l) +
                                              a(k, l) * b(i, j));
                                    else
                                        s += p.coefficient *
                                             (a(i, k) * b(j, l) +
                                              a(j, k) * b(i, l) +
                                              a(i, l) * b(j, k) +
                                              a(j, l) * b(i, k) +
                                              a(k, i) * b(l, j) +
                                              a(l, i) * b(k, j) +
                                              a(k, j) * b(l, i) +
                                              a(l, j) * b(k, i));
                                }
                                w[(((i - bI) * nJ + (j - bJ)) * nK + (k - bK)) *
                                      nL +
                                  (l - bL)] = s / stabilizer;
                            }

                // the derivatives with respect to all four centres at once
                g.resize(12 * size);
                engine.calc(I, J, K, L, g.data());

                for (std::size_t A : quartet_atoms) {
                    gx.assign(size, 0);
                    gy.assign(size, 0);
                    gz.assign(size, 0);
                    engine.atom_gradient(A, I, J, K, L, g.data(), gx.data(), gy.data(), gz.data());

                    double sx = 0, sy = 0, sz = 0;
                    for (std::size_t m = 0; m < size; ++m) {
                        sx += gx[m] * w[m];
                        sy += gy[m] * w[m];
                        sz += gz[m] * w[m];
                    }

                    const int r = atom_position[A];
                    gradient(r, 0) += sx;
                    gradient(r, 1) += sy;
                    gradient(r, 2) += sz;
                }
            }, core::shell_quartet_share(comm));

            return core::sum_shares(comm, task_gradient);
        }

        Eigen::MatrixXd excitation_energy_gradient(
            std::shared_ptr<const core::System> system,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& eps,
            RestrictedTD::Multiplicity multiplicity,
            const Eigen::MatrixXd& X,
            const Eigen::MatrixXd& Y,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            std::shared_ptr<XCMultiKernelGenerator> kernel_generator,
            const core::TwoElectronOperator& hf_exchange,
            const std::vector<unsigned>& atoms,
            double integral_threshold,
            double z_vector_threshold,
            unsigned max_no_z_vector_iterations)
        {
            const bool singlet = multiplicity == RestrictedTD::SINGLET;

            if (kernel_generator && !singlet)
                throw std::logic_error(
                    "td gradient: the XC terms of triplet states need the "
                    "spin-polarized XC energy gradient, which is not "
                    "implemented");

            io::Log::Section section("excitation energy gradient");

            const Eigen::Index no = system->no_electrons(core::SPIN_ALPHA);
            const Eigen::Index nmo = mo_coeffs.cols();
            const Eigen::Index nv = nmo - no;

            assert(X.rows() == no && X.cols() == nv);
            assert(Y.rows() == no && Y.cols() == nv);

            // the factor of the exchange matrices and integrals below, which
            // are those of this operator
            const double cx = hf_exchange.factor();
            const core::TwoElectronOperator exchange_operator =
                hf_exchange.integral_operator();

            const Eigen::MatrixXd Co = mo_coeffs.leftCols(no);
            const Eigen::MatrixXd Cv = mo_coeffs.rightCols(nv);
            const Eigen::VectorXd eo = eps.head(no);
            const Eigen::VectorXd ev = eps.tail(nv);

            const Eigen::MatrixXd XpY = X + Y;
            const Eigen::MatrixXd XmY = X - Y;

            // the unrelaxed difference density
            const Eigen::MatrixXd Too =
                -0.5 * (XpY * XpY.transpose() + XmY * XmY.transpose());
            const Eigen::MatrixXd Tvv =
                0.5 * (XpY.transpose() * XpY + XmY.transpose() * XmY);
            const Eigen::MatrixXd T = Co * Too * Co.transpose() +
                                      Cv * Tvv * Cv.transpose();

            // the transition densities in the AO basis, the symmetric part
            // of X + Y and the antisymmetric part of X - Y
            const Eigen::MatrixXd Xp = Co * XpY * Cv.transpose();
            const Eigen::MatrixXd Xm = Co * XmY * Cv.transpose();
            const Eigen::MatrixXd Xps = 0.5 * (Xp + Xp.transpose());
            const Eigen::MatrixXd Xma = 0.5 * (Xm - Xm.transpose());

            const Eigen::MatrixXd P0 = scf::density_matrix(mo_coeffs, no);
            const Eigen::MatrixXd D = 2 * P0;

            // the response builds screen the integrals more tightly than
            // the excitation energies need
            const double threshold = std::min(integral_threshold, 1e-12);

            core::PseudoFockMultiMatrixGenerator fm_gen(
                system, ie_factory, threshold, exchange_operator);

            const Potentials pot = potentials(
                {T, Xps, Xma}, fm_gen, kernel_generator.get(), P0, cx != 0);

            // 4 F'[T]: the response of the Fock matrix, J - c_x K / 2 +
            // f_xc, to the density T, times 4; with the XC kernel, also 4
            // times the derivative of the kernel term of the excitation
            // energy with respect to the ground-state density
            Eigen::MatrixXd FT = 4 * pot.J[0] - 2 * cx * pot.K[0] +
                                 2 * (pot.f_aa[0] + pot.f_ab[0]);
            if (kernel_generator)
                FT += 4 * kernel_generator->excitation_potential(D, Xps);

            // dG/d(X + Y) and dG/d(X - Y) in the AO basis, G the two-electron
            // and XC part of the excitation energy
            Eigen::MatrixXd Hp = -2 * cx * pot.K[1];
            if (singlet)
                Hp += 4 * pot.J[1] + 2 * (pot.f_aa[1] + pot.f_ab[1]);
            else
                Hp += 2 * (pot.f_aa[1] - pot.f_ab[1]);
            const Eigen::MatrixXd Hm = -2 * cx * pot.K[2];

            const Eigen::MatrixXd Hp_oo = Co.transpose() * Hp * Co;
            const Eigen::MatrixXd Hp_ov = Co.transpose() * Hp * Cv;
            const Eigen::MatrixXd Hp_vv = Cv.transpose() * Hp * Cv;
            const Eigen::MatrixXd Hm_oo = Co.transpose() * Hm * Co;
            const Eigen::MatrixXd Hm_ov = Co.transpose() * Hm * Cv;
            const Eigen::MatrixXd Hm_vv = Cv.transpose() * Hm * Cv;

            // the Z-vector equations (A + B) Z = -R
            const Eigen::MatrixXd R = Co.transpose() * FT * Cv + XpY * Hp_vv -
                                      Hp_oo * XpY - XmY * Hm_vv + Hm_oo * XmY;

            const ResponseBuilder builder(system,
                                          mo_coeffs,
                                          eps,
                                          0,
                                          0,
                                          RestrictedTD::SINGLET,
                                          fm_gen,
                                          kernel_generator,
                                          cx);

            const Eigen::MatrixXd Z = unflatten(
                solve_z_vector(builder,
                               -flatten(R),
                               std::max(z_vector_threshold, 1e3 * threshold),
                               max_no_z_vector_iterations),
                no,
                nv);

            const Eigen::MatrixXd Zs =
                0.5 * (Co * Z * Cv.transpose() + Cv * Z.transpose() * Co.transpose());

            const Potentials pot_z =
                potentials({Zs}, fm_gen, kernel_generator.get(), P0, cx != 0);
            const Eigen::MatrixXd FZ = 4 * pot_z.J[0] - 2 * cx * pot_z.K[0] +
                                       2 * (pot_z.f_aa[0] + pot_z.f_ab[0]);

            // the energy-weighted density W = Lambda / 2, Lambda the
            // derivative of the Lagrangian with respect to orbital
            // rotations, which is symmetric when Z solves its equations
            const Eigen::MatrixXd L_oo = Co.transpose() * (FT + FZ) * Co +
                                         2 * eo.asDiagonal() * Too +
                                         Hp_ov * XpY.transpose() +
                                         Hm_ov * XmY.transpose();
            // C_v^T H C_o is H_ov^T for the symmetric Hp and -H_ov^T for
            // the antisymmetric Hm
            const Eigen::MatrixXd L_vv = 2 * ev.asDiagonal() * Tvv +
                                         Hp_ov.transpose() * XpY +
                                         Hm_ov.transpose() * XmY;
            const Eigen::MatrixXd L_ov =
                eo.asDiagonal() * Z + Hp_oo * XpY - Hm_oo * XmY;
            const Eigen::MatrixXd L_vo = Cv.transpose() * (FT + FZ) * Co +
                                         ev.asDiagonal() * Z.transpose() +
                                         Hp_vv * XpY.transpose() +
                                         Hm_vv * XmY.transpose();

            io::Log::instance().write(
                io::Logger::VERBOSE,
                "lagrangian asymmetry",
                std::max({la::norm_inf(Eigen::MatrixXd(L_oo - L_oo.transpose())),
                          la::norm_inf(Eigen::MatrixXd(L_vv - L_vv.transpose())),
                          la::norm_inf(Eigen::MatrixXd(L_ov - L_vo.transpose()))}));

            const Eigen::MatrixXd W_oo = 0.25 * (L_oo + L_oo.transpose());
            const Eigen::MatrixXd W_vv = 0.25 * (L_vv + L_vv.transpose());
            const Eigen::MatrixXd W_ov = 0.25 * (L_ov + L_vo.transpose());

            const Eigen::MatrixXd W = Co * W_oo * Co.transpose() +
                                      Cv * W_vv * Cv.transpose() +
                                      Co * W_ov * Cv.transpose() +
                                      Cv * W_ov.transpose() * Co.transpose();

            // the relaxed difference density
            const Eigen::MatrixXd P = T + Zs;

            Eigen::MatrixXd gradient = Eigen::MatrixXd::Zero(atoms.size(), 3);

            // one-electron terms
            {
                const core::OS1OneElectronIntegralGradientEngine engine(system);

                for (std::size_t r = 0; r < atoms.size(); ++r) {
                    Eigen::MatrixXd s[3], t[3], v[3];
                    engine.overlap_gradient(atoms[r], s[0], s[1], s[2]);
                    engine.kinetic_gradient(atoms[r], t[0], t[1], t[2]);
                    engine.ne_gradient(atoms[r], v[0], v[1], v[2]);

                    for (int x = 0; x < 3; ++x)
                        gradient(r, x) += (t[x] - v[x]).cwiseProduct(P).sum() -
                                          s[x].cwiseProduct(W).sum();
                }
            }

            // two-electron terms
            std::vector<DensityProduct> terms = {
                {DensityProduct::COULOMB, 1, D, P}};
            if (singlet)
                terms.push_back({DensityProduct::COULOMB, 2, Xps, Xps});
            std::vector<DensityProduct> exchange_terms;
            if (cx != 0)
                exchange_terms = {{DensityProduct::EXCHANGE, -0.5 * cx, D, P},
                                  {DensityProduct::EXCHANGE, -cx, Xps, Xps},
                                  {DensityProduct::EXCHANGE, -cx, Xma, Xma}};

            // the integrals are common to all the terms, unless the exchange
            // is range-separated
            if (!hf_exchange.range_separated()) {
                terms.insert(
                    terms.end(), exchange_terms.begin(), exchange_terms.end());
                exchange_terms.clear();
            }

            gradient += two_electron_gradient(system, atoms, terms, threshold);
            if (!exchange_terms.empty())
                gradient += two_electron_gradient(system,
                                                  atoms,
                                                  exchange_terms,
                                                  threshold,
                                                  exchange_operator);

            // XC terms: d/dx of dE_xc[D + e P]/de and of
            // 2 d^2E_xc[D + e Xps]/de^2 (singlets) at e = 0
            if (kernel_generator)
                gradient += kernel_generator->excitation_gradient(
                    D, P, Xps, atoms);

            return gradient;
        }
    }
}
