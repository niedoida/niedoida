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
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>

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
             * J[M] and K[M] (with K[M]_{mu nu} = sum (mu la|nu si) M_{la si},
             * the exchange integrals with a positive sign) of each matrix M.
             */
            struct Potentials {
                std::vector<Eigen::MatrixXd> J, K;
            };

            Potentials potentials(const std::vector<Eigen::MatrixXd>& M,
                                  core::PseudoFockMultiMatrixGenerator& fm_gen,
                                  bool exchange)
            {
                const Eigen::Index n = M.front().rows();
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

                return p;
            }

            /*
             * The XC kernel f[M] = (f_aa + f_ab)[M] of a symmetric matrix M,
             * zero without a kernel: that of the excitation (SINGLET) for a
             * transition density, that of the ground state (GROUND_STATE)
             * for a change of the ground-state density.
             */
            Eigen::MatrixXd
            xc_potential(const Eigen::MatrixXd& M,
                         XCMultiKernelGenerator* kernel,
                         XCMultiKernelGenerator::Perturbation perturbation,
                         const Eigen::MatrixXd& P0)
            {
                const Eigen::Index n = M.rows();
                if (!kernel)
                    return Eigen::MatrixXd::Zero(n, n);

                std::vector<la::Tensor3> S(1);
                S[core::SPIN_ALPHA].resize(n, n, 1);
                la::slice(S[core::SPIN_ALPHA], 0) = M;
                kernel->set_density_matrix(P0, P0, S, perturbation);

                return kernel->response_potential(0, core::SPIN_ALPHA);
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
                    const double scale = norm > 0 && norm < 1 ? 1 / norm : 1;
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

            /*
             * What the couplings sum_D sum_kc V^D_kc <S(k -> c)|H|D> add to
             * the gradient.  With the matrix elements x(ia,jb) of
             * DoubleCouplings::Term they are a sum over the single
             * excitations j -> b of
             *
             *     (Q_jb|R_jb) + g_jb F_jb,
             *
             * where R_jb = c_j c_b^T, Q_jb is the sum of u c_a^T - w c_i^T
             * over the terms with j -> b, times their coefficients, with
             * u = sum_c V_ic c_c and w = sum_k V_ka c_k, and g_jb that of
             * V_ia.
             */
            struct CouplingTerms {
                // The derivative with respect to a change of the orbitals
                // dC_q = sum_p C_p U_pq, also through the density in F
                Eigen::MatrixXd L;
                // That with respect to a change of the orbitals of the
                // configurations only, with those of the single excitations
                // k -> c and the density fixed: p and q both occupied or both
                // virtual.  The amplitudes make the energy independent of
                // the choice of the latter, so L_pq - L_qp of the whole
                // energy is N_pq - N_qp in these two blocks.
                Eigen::MatrixXd N;
                // sum_jb g_jb R_jb, symmetrized
                Eigen::MatrixXd P;
                // (Q_jb|R_jb)
                std::vector<DensityProduct> products;
            };

            CouplingTerms
            coupling_terms(const std::vector<ExcitationEnergyTerms::Coupling>& couplings,
                           const core::System& system,
                           const Eigen::MatrixXd& C,
                           Eigen::Index no,
                           const Eigen::MatrixXd& P0,
                           core::PseudoFockMultiMatrixGenerator& fm_gen)
            {
                const Eigen::Index nmo = C.cols();
                const Eigen::Index nv = nmo - no;

                CouplingTerms r;
                r.L = Eigen::MatrixXd::Zero(nmo, nmo);
                r.N = Eigen::MatrixXd::Zero(nmo, nmo);
                r.P = Eigen::MatrixXd::Zero(C.rows(), C.rows());

                // the terms x(ia,jb), by j -> b
                struct Term {
                    double coefficient;
                    Eigen::Index i, a;
                    const Eigen::MatrixXd* V;
                };
                std::map<DoubleCouplings::Single, std::vector<Term>> singles;
                for (const ExcitationEnergyTerms::Coupling& c : couplings) {
                    assert(c.V.rows() == no && c.V.cols() == nv);
                    const std::vector<std::vector<DoubleCouplings::Term>> singlets =
                        DoubleCouplings::expansion(c.configuration);
                    for (const auto& [coefficient, ia, jb] :
                         singlets.at(c.triplet_pair ? 1 : 0))
                        singles[jb].push_back({coefficient,
                                               Eigen::Index(ia.first),
                                               Eigen::Index(ia.second),
                                               &c.V});
                }

                // R and Q of each j -> b, symmetrized, then P and half of the
                // ground-state density
                const auto symmetrized = [](const Eigen::MatrixXd& m) {
                    return Eigen::MatrixXd(0.5 * (m + m.transpose()));
                };
                std::vector<Eigen::MatrixXd> M;
                std::vector<double> g;
                for (const auto& [jb, terms] : singles) {
                    const Eigen::MatrixXd R =
                        symmetrized(C.col(Eigen::Index(jb.first)) *
                                    C.col(no + Eigen::Index(jb.second)).transpose());
                    Eigen::MatrixXd Q = Eigen::MatrixXd::Zero(C.rows(), C.rows());
                    double g_jb = 0;
                    for (const auto& [coefficient, i, a, V] : terms) {
                        const Eigen::VectorXd u =
                            C.rightCols(nv) * V->row(i).transpose();
                        const Eigen::VectorXd w = C.leftCols(no) * V->col(a);
                        Q += coefficient * (u * C.col(no + a).transpose() -
                                            w * C.col(i).transpose());
                        g_jb += coefficient * (*V)(i, a);
                    }
                    M.push_back(R);
                    M.push_back(symmetrized(Q));
                    r.products.push_back(
                        {DensityProduct::COULOMB, 1, M.back(), R});
                    r.P += g_jb * R;
                    g.push_back(g_jb);
                }
                M.push_back(r.P);
                M.push_back(P0);

                const Potentials pot = potentials(M, fm_gen, true);
                const auto mo = [&C](const Eigen::MatrixXd& m) {
                    return Eigen::MatrixXd(C.transpose() * m * C);
                };

                const Eigen::MatrixXd F =
                    mo(*system.basis_set.kinetic_matrix +
                       *system.external_potential_matrix + 2 * pot.J.back() -
                       pot.K.back());

                std::size_t n = 0;
                for (const auto& [jb, terms] : singles) {
                    const Eigen::Index j = Eigen::Index(jb.first);
                    const Eigen::Index b = no + Eigen::Index(jb.second);
                    const Eigen::MatrixXd J = mo(pot.J[2 * n]);
                    const Eigen::MatrixXd A = mo(pot.J[2 * n + 1]) + g[n] * F;

                    for (const auto& [coefficient, i, a, V] : terms) {
                        const Eigen::VectorXd J_u =
                            J.rightCols(nv) * V->row(i).transpose();
                        const Eigen::VectorXd J_w = J.leftCols(no) * V->col(a);

                        r.L.col(no + a) += coefficient * J_u;
                        r.L.rightCols(nv) +=
                            coefficient * J.col(no + a) * V->row(i);
                        r.L.col(i) -= coefficient * J_w;
                        r.L.leftCols(no) -=
                            coefficient * J.col(i) * V->col(a).transpose();

                        // x_kc is also linear in <k|i> and <a|c>
                        r.N.col(no + a).tail(nv) +=
                            coefficient *
                            (J_u.tail(nv) -
                             V->transpose() * J.col(i).head(no) +
                             F(j, b) * V->row(i).transpose());
                        r.N.col(i).head(no) +=
                            coefficient *
                            (-J_w.head(no) + *V * J.col(no + a).tail(nv) +
                             F(j, b) * V->col(a));
                    }

                    r.L.col(j) += A.col(b);
                    r.L.col(b) += A.col(j);
                    r.N.col(j).head(no) += A.col(b).head(no);
                    r.N.col(b).tail(nv) += A.col(j).tail(nv);

                    ++n;
                }

                // g F through the density
                r.L.leftCols(no) +=
                    mo(4 * pot.J[2 * n] - 2 * pot.K[2 * n]).leftCols(no);

                return r;
            }

            /*
             * The multipliers Z of the conditions F_pq = 0 for the orbitals
             * first <= p, q < first + size, which make the derivative of the
             * Lagrangian symmetric: with sum_pq Z_pq F_pq it changes by
             * 2 eps_p Z_pq.
             */
            Eigen::MatrixXd canonical_multipliers(const Eigen::MatrixXd& N,
                                                  const Eigen::VectorXd& eps,
                                                  Eigen::Index first,
                                                  Eigen::Index size)
            {
                Eigen::MatrixXd Z = Eigen::MatrixXd::Zero(size, size);

                for (Eigen::Index p = 0; p < size; ++p)
                    for (Eigen::Index q = 0; q < p; ++q) {
                        const double d = N(first + p, first + q) -
                                         N(first + q, first + p);
                        const double delta = eps(first + p) - eps(first + q);

                        // Orbitals of one level.  The energy does not depend
                        // on their choice if the configurations have all of
                        // them, and to the first order if a symmetry forbids
                        // it; d is not exactly zero then.
                        if (std::abs(delta) < 1e-4 && std::abs(d) < 1e-5)
                            continue;

                        if (std::abs(delta) < 1e-6)
                            throw std::runtime_error(std::format(
                                "td gradient: the energy of the dressed state "
                                "depends on the choice of the degenerate "
                                "orbitals {} and {}, so it has no gradient; "
                                "use dress_method linear, and dress_double with "
                                "all the combinations of these orbitals",
                                first + q + 1,
                                first + p + 1));

                        Z(p, q) = Z(q, p) = -0.5 * d / delta;
                    }

                return Z;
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
            const ExcitationEnergyTerms& terms,
            RestrictedTD::Multiplicity multiplicity,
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

            assert(!terms.states.empty() && terms.states.front().weight != 0);

            io::Log::Section section("excitation energy gradient");

            const Eigen::Index no = system->no_electrons(core::SPIN_ALPHA);
            const Eigen::Index nmo = mo_coeffs.cols();
            const Eigen::Index nv = nmo - no;

            // the factor of the exchange matrices and integrals below, which
            // are those of this operator
            const double cx = hf_exchange.factor();
            const core::TwoElectronOperator exchange_operator =
                hf_exchange.integral_operator();

            const Eigen::MatrixXd Co = mo_coeffs.leftCols(no);
            const Eigen::MatrixXd Cv = mo_coeffs.rightCols(nv);
            const Eigen::VectorXd eo = eps.head(no);
            const Eigen::VectorXd ev = eps.tail(nv);

            const Eigen::MatrixXd P0 = scf::density_matrix(mo_coeffs, no);
            const Eigen::MatrixXd D = 2 * P0;

            // the response builds screen the integrals more tightly than
            // the excitation energies need
            const double threshold = std::min(integral_threshold, 1e-12);

            // the unrelaxed difference density
            Eigen::MatrixXd Too = Eigen::MatrixXd::Zero(no, no);
            Eigen::MatrixXd Tvv = Eigen::MatrixXd::Zero(nv, nv);

            if (terms.orbital_weights.size() != 0) {
                Too.diagonal() = terms.orbital_weights.head(no);
                Tvv.diagonal() = terms.orbital_weights.tail(nv);
            }

            // the transition densities of each state in the AO basis, the
            // symmetric part of X + Y and the antisymmetric part of X - Y
            std::vector<Eigen::MatrixXd> transition_densities;

            for (const ExcitationEnergyTerms::State& state : terms.states) {
                assert(state.X.rows() == no && state.X.cols() == nv);
                assert(state.Y.rows() == no && state.Y.cols() == nv);

                const Eigen::MatrixXd XpY = state.X + state.Y;
                const Eigen::MatrixXd XmY = state.X - state.Y;

                Too -= 0.5 * state.weight *
                       (XpY * XpY.transpose() + XmY * XmY.transpose());
                Tvv += 0.5 * state.weight *
                       (XpY.transpose() * XpY + XmY.transpose() * XmY);

                const Eigen::MatrixXd Xp = Co * XpY * Cv.transpose();
                const Eigen::MatrixXd Xm = Co * XmY * Cv.transpose();
                transition_densities.push_back(0.5 * (Xp + Xp.transpose()));
                transition_densities.push_back(0.5 * (Xm - Xm.transpose()));
            }

            // the couplings with doubly excited configurations, with the
            // Fock matrix of Hartree-Fock whatever the functional
            std::optional<CouplingTerms> couplings;
            if (!terms.couplings.empty()) {
                core::PseudoFockMultiMatrixGenerator hf_fm_gen(
                    system, ie_factory, threshold);
                couplings = coupling_terms(
                    terms.couplings, *system, mo_coeffs, no, P0, hf_fm_gen);

                Too += canonical_multipliers(couplings->N, eps, 0, no);
                Tvv += canonical_multipliers(couplings->N, eps, no, nv);
            }

            const Eigen::MatrixXd T = Co * Too * Co.transpose() +
                                      Cv * Tvv * Cv.transpose();

            core::PseudoFockMultiMatrixGenerator fm_gen(
                system, ie_factory, threshold, exchange_operator);

            std::vector<Eigen::MatrixXd> densities = {T};
            densities.insert(densities.end(),
                             transition_densities.begin(),
                             transition_densities.end());
            const Potentials pot = potentials(densities, fm_gen, cx != 0);

            using Perturbation = XCMultiKernelGenerator::Perturbation;

            // 4 F'[T]: the response of the Fock matrix, J - c_x K / 2 +
            // f_xc, to the density T, times 4; with the XC kernel, also 4
            // times the derivative of the kernel terms of the excitation
            // energy with respect to the ground-state density
            Eigen::MatrixXd FT = 4 * pot.J[0] - 2 * cx * pot.K[0] +
                                 2 * xc_potential(T,
                                                  kernel_generator.get(),
                                                  Perturbation::GROUND_STATE,
                                                  P0);

            // The derivative Lambda of the Lagrangian with respect to
            // orbital rotations dC_q = sum_p C_p U_pq, in blocks: first all
            // but the terms with FT and with Z.
            Eigen::MatrixXd L_oo = 2 * eo.asDiagonal() * Too;
            Eigen::MatrixXd L_vv = 2 * ev.asDiagonal() * Tvv;
            Eigen::MatrixXd L_ov = Eigen::MatrixXd::Zero(no, nv);
            Eigen::MatrixXd L_vo = Eigen::MatrixXd::Zero(nv, no);

            for (std::size_t n = 0; n < terms.states.size(); ++n) {
                const auto& [weight, X, Y] = terms.states[n];
                const Eigen::MatrixXd XpY = X + Y;
                const Eigen::MatrixXd XmY = X - Y;
                const Eigen::MatrixXd& Xps = transition_densities[2 * n];

                // dG/d(X + Y) and dG/d(X - Y) in the AO basis, G the
                // two-electron and XC part of the energy of the state
                Eigen::MatrixXd Hp = -2 * cx * pot.K[2 * n + 1];
                if (singlet)
                    Hp += 4 * pot.J[2 * n + 1] +
                          2 * xc_potential(Xps,
                                           kernel_generator.get(),
                                           Perturbation::SINGLET,
                                           P0);
                const Eigen::MatrixXd Hm = -2 * cx * pot.K[2 * n + 2];

                if (kernel_generator)
                    FT += 4 * weight *
                          kernel_generator->excitation_potential(D, Xps);

                const Eigen::MatrixXd Hp_oo = Co.transpose() * Hp * Co;
                const Eigen::MatrixXd Hp_ov = Co.transpose() * Hp * Cv;
                const Eigen::MatrixXd Hp_vv = Cv.transpose() * Hp * Cv;
                const Eigen::MatrixXd Hm_oo = Co.transpose() * Hm * Co;
                const Eigen::MatrixXd Hm_ov = Co.transpose() * Hm * Cv;
                const Eigen::MatrixXd Hm_vv = Cv.transpose() * Hm * Cv;

                // C_v^T H C_o is H_ov^T for the symmetric Hp and -H_ov^T for
                // the antisymmetric Hm
                L_oo += weight * (Hp_ov * XpY.transpose() +
                                  Hm_ov * XmY.transpose());
                L_vv += weight * (Hp_ov.transpose() * XpY +
                                  Hm_ov.transpose() * XmY);
                L_ov += weight * (Hp_oo * XpY - Hm_oo * XmY);
                L_vo += weight * (Hp_vv * XpY.transpose() +
                                  Hm_vv * XmY.transpose());
            }

            if (couplings) {
                L_oo += couplings->L.topLeftCorner(no, no);
                L_vv += couplings->L.bottomRightCorner(nv, nv);
                L_ov += couplings->L.topRightCorner(no, nv);
                L_vo += couplings->L.bottomLeftCorner(nv, no);
            }

            L_oo += Co.transpose() * FT * Co;
            L_vo += Cv.transpose() * FT * Co;

            // the Z-vector equations (A + B) Z = -R
            const Eigen::MatrixXd R = L_vo.transpose() - L_ov;

            const ResponseBuilder builder(system,
                                          mo_coeffs,
                                          eps,
                                          0,
                                          0,
                                          RestrictedTD::SINGLET,
                                          fm_gen,
                                          kernel_generator,
                                          cx,
                                          true);

            const Eigen::MatrixXd Z = unflatten(
                solve_z_vector(builder,
                               -flatten(R),
                               std::max(z_vector_threshold, 1e3 * threshold),
                               max_no_z_vector_iterations),
                no,
                nv);

            const Eigen::MatrixXd Zs =
                0.5 * (Co * Z * Cv.transpose() + Cv * Z.transpose() * Co.transpose());

            const Potentials pot_z = potentials({Zs}, fm_gen, cx != 0);
            const Eigen::MatrixXd FZ =
                4 * pot_z.J[0] - 2 * cx * pot_z.K[0] +
                2 * xc_potential(Zs, kernel_generator.get(),
                                 Perturbation::GROUND_STATE, P0);

            L_oo += Co.transpose() * FZ * Co;
            L_ov += eo.asDiagonal() * Z;
            L_vo += Cv.transpose() * FZ * Co + ev.asDiagonal() * Z.transpose();

            // Lambda is symmetric when Z solves its equations
            io::Log::instance().write(
                io::Logger::VERBOSE,
                "lagrangian asymmetry",
                std::max({la::norm_inf(Eigen::MatrixXd(L_oo - L_oo.transpose())),
                          la::norm_inf(Eigen::MatrixXd(L_vv - L_vv.transpose())),
                          la::norm_inf(Eigen::MatrixXd(L_ov - L_vo.transpose()))}));

            // the energy-weighted density W = Lambda / 2
            const Eigen::MatrixXd W_oo = 0.25 * (L_oo + L_oo.transpose());
            const Eigen::MatrixXd W_vv = 0.25 * (L_vv + L_vv.transpose());
            const Eigen::MatrixXd W_ov = 0.25 * (L_ov + L_vo.transpose());

            const Eigen::MatrixXd W = Co * W_oo * Co.transpose() +
                                      Cv * W_vv * Cv.transpose() +
                                      Co * W_ov * Cv.transpose() +
                                      Cv * W_ov.transpose() * Co.transpose();

            // the relaxed difference density
            const Eigen::MatrixXd P = T + Zs;

            // that of the terms without the XC energy, i.e. with the Fock
            // matrix of the couplings too
            Eigen::MatrixXd P_all = P;
            if (couplings)
                P_all += couplings->P;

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
                        gradient(r, x) +=
                            (t[x] - v[x]).cwiseProduct(P_all).sum() -
                            s[x].cwiseProduct(W).sum();
                }
            }

            // two-electron terms
            std::vector<DensityProduct> products = {
                {DensityProduct::COULOMB, 1, D, P_all}};
            std::vector<DensityProduct> exchange_products;
            if (cx != 0)
                exchange_products = {
                    {DensityProduct::EXCHANGE, -0.5 * cx, D, P}};

            for (std::size_t n = 0; n < terms.states.size(); ++n) {
                const double weight = terms.states[n].weight;
                const Eigen::MatrixXd& Xps = transition_densities[2 * n];
                const Eigen::MatrixXd& Xma = transition_densities[2 * n + 1];

                if (singlet)
                    products.push_back(
                        {DensityProduct::COULOMB, 2 * weight, Xps, Xps});
                if (cx != 0) {
                    exchange_products.push_back(
                        {DensityProduct::EXCHANGE, -cx * weight, Xps, Xps});
                    exchange_products.push_back(
                        {DensityProduct::EXCHANGE, -cx * weight, Xma, Xma});
                }
            }

            if (couplings) {
                products.insert(products.end(),
                                couplings->products.begin(),
                                couplings->products.end());
                products.push_back(
                    {DensityProduct::EXCHANGE, -0.5, D, couplings->P});
            }

            // the integrals are common to all the terms, unless the exchange
            // is range-separated
            if (!hf_exchange.range_separated()) {
                products.insert(products.end(),
                                exchange_products.begin(),
                                exchange_products.end());
                exchange_products.clear();
            }

            gradient += two_electron_gradient(system, atoms, products, threshold);
            if (!exchange_products.empty())
                gradient += two_electron_gradient(system,
                                                  atoms,
                                                  exchange_products,
                                                  threshold,
                                                  exchange_operator);

            // XC terms: d/dx of dE_xc[D + e P]/de and, for each state, of
            // 2 d^2E_xc[D + e Xps]/de^2 (singlets) at e = 0.  The former is
            // linear in P, and goes with the first state.
            if (kernel_generator)
                for (std::size_t n = 0; n < terms.states.size(); ++n) {
                    const double weight = terms.states[n].weight;
                    const Eigen::MatrixXd P_n =
                        n == 0 ? Eigen::MatrixXd(P / weight)
                               : Eigen::MatrixXd(Eigen::MatrixXd::Zero(
                                     P.rows(), P.cols()));
                    gradient += weight * kernel_generator->excitation_gradient(
                                             D,
                                             P_n,
                                             transition_densities[2 * n],
                                             atoms);
                }

            return gradient;
        }
    }
}
