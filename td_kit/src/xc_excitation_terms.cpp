/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

/*
 * The XC terms of closed-shell singlet excited-state gradients
 * (XCMultiKernelGenerator::excitation_potential and excitation_gradient).
 *
 * At a grid point the closed-shell functional is a function of the total
 * density r and of g = |grad r|^2,
 *
 *     f(r, g) = e(r / 2, r / 2, g / 4, g / 4, g / 4),
 *
 * e the spin-resolved functional.  With r0, grad r0 the ground state,
 * rX, grad rX the transition density, rP, grad rP the relaxed difference
 * density and
 *
 *     g0 = |grad r0|^2,  u = grad r0 . grad rP,
 *     w = grad r0 . grad rX,  z = |grad rX|^2,
 *
 * the integrands are
 *
 *     T = f_r rP + 2 f_g u                       (d/de E_xc[D + e P])
 *     S = f_rr rX^2 + 4 f_rg rX w + 4 f_gg w^2 + 2 f_g z
 *                                                (d^2/de^2 E_xc[D + e X])
 *
 * and w = 2 int S.  The derivatives of f in S are those of the kernel, at the
 * kernel_variables() of r0 and g0 and times kernel_damping(); those in T, the
 * XC potential of the ground state, are at r0 and g0.
 *
 * dw/dD is int 2 [S_r0 phi phi + (2 S_g0 grad r0 + S_w grad rX) .
 * grad(phi phi)], and the nuclear derivative of int (T + 2 S) is a sum over
 * the densities M = D, P, X of int [alpha_M dr_M + beta_M . d grad r_M],
 * with dr_M and d grad r_M the changes of r_M and grad r_M when the
 * functions of an atom move.  S_r0 and S_g0 hold the third derivatives of f;
 * they are central differences of S in r0 and g0.
 *
 * With the grid response, the points of a block move with its atom and
 * the weights depend on the positions of all atoms, as in the ground-state
 * XC gradient (XCIntegralEngine::energy_gradient): the movement of the
 * points adds minus the sum over all atoms of the terms above to the atom
 * of the block, and the weights add sum_p (T + 2 S)_p dw_p/dR.
 */

#include "td_kit/xc_kernel_generator.hpp"

#include "core_kit/basis_set_info.hpp"
#include "core_kit/symmetry_data.hpp"
#include "grid_kit/grid_symmetry.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/threadpool.hpp"

#include <array>
#include <atomic>
#include <cmath>
#include <deque>
#include <numeric>
#include <stdexcept>

namespace niedoida {
    namespace td {
        namespace {
            // ground-state densities below this are skipped; the functionals
            // give zero below 4e-16
            const double density_threshold = 1e-14;

            // relative step of the differences in r0 and g0
            const double step = 1e-4;

            // derivatives of the closed-shell f(r, g)
            struct Derivatives {
                double r = 0, g = 0, rr = 0, rg = 0, gg = 0;
            };

            xc::XCVariables variables(double r, double g)
            {
                return {0.5 * r, 0.5 * r, 0.25 * g, 0.25 * g, 0.25 * g, 0, 0};
            }

            Derivatives derivatives(const xc::XCFunctional& functional,
                                    const xc::XCVariables& x)
            {
                // zero with respect to the gradient for an LDA functional
                const xc::XCFunctionalData e = functional(x, 2);

                Derivatives d;
                d.r = 0.5 * (e.de_dra + e.de_drb);
                d.g = 0.25 * (e.de_dgaa + e.de_dgab + e.de_dgbb);
                d.rr = 0.25 * (e.d2e_drara + 2 * e.d2e_drarb + e.d2e_drbrb);
                d.rg = 0.125 * (e.d2e_dragaa + e.d2e_dragab + e.d2e_dragbb +
                                e.d2e_drbgaa + e.d2e_drbgab + e.d2e_drbgbb);
                d.gg = 0.0625 *
                       (e.d2e_dgaagaa + e.d2e_dgabgab + e.d2e_dgbbgbb +
                        2 * (e.d2e_dgaagab + e.d2e_dgaagbb + e.d2e_dgbbgab));
                return d;
            }

            double s_integrand(const Derivatives& d, double rX, double w, double z)
            {
                return d.rr * rX * rX + 4 * d.rg * rX * w + 4 * d.gg * w * w +
                       2 * d.g * z;
            }

            // the integration of one thread
            class Worker {
            public:
                Worker(std::shared_ptr<const core::System> system,
                       const core::AOValueEngineFactory& ao_factory,
                       const xc::XCFunctional& functional,
                       const std::vector<int>& atom_position,
                       const std::vector<std::size_t>& contraction_atom,
                       const std::vector<const Eigen::MatrixXd*>& M,
                       bool gradient,
                       std::size_t no_atoms,
                       const core::Grid* response_grid) :
                    m_gi(system, ao_factory.make(system)),
                    m_functional(functional),
                    m_gga(functional.needs_gradient()),
                    m_atom_position(atom_position),
                    m_contraction_atom(contraction_atom),
                    m_M(M),
                    m_gradient(gradient),
                    m_response_grid(response_grid)
                {
                    const Eigen::Index n = M[0]->rows();
                    if (gradient)
                        result = Eigen::MatrixXd::Zero(Eigen::Index(no_atoms), 3);
                    else
                        result = Eigen::MatrixXd::Zero(n, n);
                }

                void block(const core::Grid::Block& block);

                Eigen::MatrixXd result;
                double density_integral = 0;

            private:
                grid::GridIntegralImplementation m_gi;
                const xc::XCFunctional& m_functional;
                bool m_gga;
                const std::vector<int>& m_atom_position;
                const std::vector<std::size_t>& m_contraction_atom;
                // D, X and, for the gradient, P
                const std::vector<const Eigen::MatrixXd*>& m_M;
                bool m_gradient;
                // the grid whose weight derivatives are added, or null
                // for a grid that stays in place
                const core::Grid* m_response_grid;
            };

            void Worker::block(const core::Grid::Block& block)
            {
                const std::shared_ptr<
                    const grid::GridIntegralImplementation::BlockAOData>
                    data = m_gi.block_ao_data(
                        block,
                        grid::xc_ao_threshold(block.no_atom_points,
                                              xc_kernel_ao_error),
                        m_gga && m_gradient ? 2 : 1);

                const Eigen::Index np = Eigen::Index(block.size);
                const Eigen::Index nb = Eigen::Index(data->no_contractions / block.size);
                if (nb == 0)
                    return;

                auto load = [&](const double* v) {
                    Eigen::MatrixXd m(np, nb);
                    for (Eigen::Index p = 0; p < np; ++p)
                        for (Eigen::Index i = 0; i < nb; ++i)
                            m(p, i) = v[p * nb + i];
                    return m;
                };

                const Eigen::MatrixXd C = load(data->values.get());
                const std::array<Eigen::MatrixXd, 3> Dj = {load(data->derivs_x.get()),
                                                           load(data->derivs_y.get()),
                                                           load(data->derivs_z.get())};
                std::array<std::array<Eigen::MatrixXd, 3>, 3> Dcj;
                if (m_gga && m_gradient) {
                    Dcj[0][0] = load(data->derivs_xx.get());
                    Dcj[0][1] = Dcj[1][0] = load(data->derivs_xy.get());
                    Dcj[0][2] = Dcj[2][0] = load(data->derivs_xz.get());
                    Dcj[1][1] = load(data->derivs_yy.get());
                    Dcj[1][2] = Dcj[2][1] = load(data->derivs_yz.get());
                    Dcj[2][2] = load(data->derivs_zz.get());
                }

                const std::size_t* idx = data->indices.get();

                // the densities: 0 = D, 1 = X, 2 = P
                const std::size_t no_m = m_M.size();
                std::vector<Eigen::MatrixXd> G(no_m);
                std::vector<std::array<Eigen::MatrixXd, 3>> Gj(no_m);
                std::vector<Eigen::VectorXd> rho(no_m);
                std::vector<std::array<Eigen::VectorXd, 3>> grad(no_m);
                for (std::size_t m = 0; m < no_m; ++m) {
                    Eigen::MatrixXd Mb(nb, nb);
                    for (Eigen::Index i = 0; i < nb; ++i)
                        for (Eigen::Index j = 0; j < nb; ++j)
                            Mb(i, j) = (*m_M[m])(Eigen::Index(idx[i]),
                                                 Eigen::Index(idx[j]));
                    G[m] = C * Mb;
                    rho[m] = G[m].cwiseProduct(C).rowwise().sum();
                    for (int j = 0; j < 3; ++j) {
                        grad[m][j] = 2 * G[m].cwiseProduct(Dj[j]).rowwise().sum();
                        if (m_gga && m_gradient)
                            Gj[m][j] = Dj[j] * Mb;
                    }
                }

                // per-point coefficients
                std::vector<Eigen::VectorXd> alpha(no_m, Eigen::VectorXd::Zero(np));
                std::vector<std::array<Eigen::VectorXd, 3>> beta(no_m);
                for (auto& b : beta)
                    for (auto& v : b)
                        v = Eigen::VectorXd::Zero(np);
                Eigen::VectorXd a = Eigen::VectorXd::Zero(np);
                // the integrand T + 2 S, for the derivatives of the weights
                Eigen::VectorXd F = Eigen::VectorXd::Zero(np);
                std::array<Eigen::VectorXd, 3> bv;
                for (auto& v : bv)
                    v = Eigen::VectorXd::Zero(np);

                for (Eigen::Index p = 0; p < np; ++p) {
                    const double r0 = rho[0](p);
                    density_integral += r0 * block.weights[p];
                    if (r0 < density_threshold)
                        continue;

                    const double rX = rho[1](p);
                    double g0 = 0, w = 0, z = 0;
                    for (int j = 0; j < 3; ++j) {
                        g0 += grad[0][j](p) * grad[0][j](p);
                        w += grad[0][j](p) * grad[1][j](p);
                        z += grad[1][j](p) * grad[1][j](p);
                    }

                    // the integrand S and its derivatives, zero where the
                    // density is too low for the kernel, also at r0 - hr
                    // below
                    double S = 0, S_r0 = 0, S_g0 = 0, S_rX = 0, S_w = 0,
                           S_z = 0;

                    if (!m_gga || r0 * (1 - step) >= xc_kernel_min_density) {
                        const auto kernel = [&](double r, double g) {
                            Derivatives d = derivatives(
                                m_functional,
                                kernel_variables(m_functional, variables(r, g)));
                            const double damping =
                                kernel_damping(m_functional, 0.5 * r);
                            for (double* const x :
                                 {&d.r, &d.g, &d.rr, &d.rg, &d.gg})
                                *x *= damping;
                            return d;
                        };
                        const auto S_at = [&](double r, double g) {
                            return s_integrand(kernel(r, g), rX, w, z);
                        };

                        const Derivatives k = kernel(r0, g0);
                        S = s_integrand(k, rX, w, z);
                        S_rX = 2 * k.rr * rX + 4 * k.rg * w;
                        S_w = 4 * k.rg * rX + 8 * k.gg * w;
                        S_z = 2 * k.g;

                        // the third derivatives
                        const double hr = step * r0;
                        S_r0 = (S_at(r0 + hr, g0) - S_at(r0 - hr, g0)) /
                               (2 * hr);

                        if (m_gga) {
                            const double hg =
                                step * (g0 + std::pow(r0, 8.0 / 3));
                            if (g0 >= hg)
                                S_g0 = (S_at(r0, g0 + hg) -
                                        S_at(r0, g0 - hg)) /
                                       (2 * hg);
                            else // one-sided, second order
                                S_g0 = (-3 * S + 4 * S_at(r0, g0 + hg) -
                                        S_at(r0, g0 + 2 * hg)) /
                                       (2 * hg);
                        }
                    }

                    if (!m_gradient) {
                        a(p) = 2 * S_r0;
                        for (int j = 0; j < 3; ++j)
                            bv[j](p) = 2 * (2 * S_g0 * grad[0][j](p) +
                                            S_w * grad[1][j](p));
                        continue;
                    }

                    // the derivatives in T
                    const Derivatives d =
                        derivatives(m_functional, variables(r0, g0));

                    const double rP = rho[2](p);
                    double u = 0;
                    for (int j = 0; j < 3; ++j)
                        u += grad[0][j](p) * grad[2][j](p);

                    F(p) = d.r * rP + 2 * d.g * u + 2 * S;

                    const double T_r0 = d.rr * rP + 2 * d.rg * u;
                    const double T_g0 = d.rg * rP + 2 * d.gg * u;
                    const double T_rP = d.r;
                    const double T_u = 2 * d.g;

                    alpha[0](p) = T_r0 + 2 * S_r0;
                    alpha[1](p) = 2 * S_rX;
                    alpha[2](p) = T_rP;
                    for (int j = 0; j < 3; ++j) {
                        beta[0][j](p) = 2 * T_g0 * grad[0][j](p) +
                                        T_u * grad[2][j](p) +
                                        4 * S_g0 * grad[0][j](p) +
                                        2 * S_w * grad[1][j](p);
                        beta[1][j](p) = 2 * S_w * grad[0][j](p) +
                                        4 * S_z * grad[1][j](p);
                        beta[2][j](p) = T_u * grad[0][j](p);
                    }
                }

                const Eigen::VectorXd& weights = block.weights;

                if (!m_gradient) {
                    // int a phi phi + b . grad(phi phi) = B^T C + C^T B
                    Eigen::MatrixXd B = (0.5 * a.cwiseProduct(weights)).asDiagonal() * C;
                    if (m_gga)
                        for (int j = 0; j < 3; ++j)
                            B += bv[j].cwiseProduct(weights).asDiagonal() * Dj[j];
                    const Eigen::MatrixXd V = C.transpose() * B + B.transpose() * C;
                    for (Eigen::Index i = 0; i < nb; ++i)
                        for (Eigen::Index j = 0; j < nb; ++j)
                            result(Eigen::Index(idx[i]), Eigen::Index(idx[j])) += V(i, j);
                    return;
                }

                // the derivatives of r_M and grad r_M when the functions
                // mu of an atom move by dA_c:
                //   dr_M = -2 sum_mu D_c phi_mu (M phi)_mu
                //   d d_j r_M = -2 sum_mu [D_cj phi_mu (M phi)_mu
                //                          + D_c phi_mu (M d_j phi)_mu]
                Eigen::MatrixXd Y0 = Eigen::MatrixXd::Zero(np, nb);
                std::array<Eigen::MatrixXd, 3> Yj;
                for (auto& y : Yj)
                    y = Eigen::MatrixXd::Zero(np, nb);
                for (std::size_t m = 0; m < no_m; ++m) {
                    Y0 += alpha[m].cwiseProduct(weights).asDiagonal() * G[m];
                    if (m_gga)
                        for (int j = 0; j < 3; ++j) {
                            const Eigen::VectorXd bw = beta[m][j].cwiseProduct(weights);
                            Y0 += bw.asDiagonal() * Gj[m][j];
                            Yj[j] += bw.asDiagonal() * G[m];
                        }
                }

                // 3 x all atoms, like the ground-state XC gradient
                const Eigen::Index no_all_atoms =
                    Eigen::Index(m_atom_position.size());
                Eigen::MatrixXd de = Eigen::MatrixXd::Zero(3, no_all_atoms);

                for (int c = 0; c < 3; ++c) {
                    Eigen::VectorXd s = Dj[c].cwiseProduct(Y0).colwise().sum().transpose();
                    if (m_gga)
                        for (int j = 0; j < 3; ++j)
                            s += Dcj[c][j].cwiseProduct(Yj[j]).colwise().sum().transpose();
                    for (Eigen::Index i = 0; i < nb; ++i)
                        de(c, Eigen::Index(m_contraction_atom[idx[i]])) -=
                            2 * s(i);
                }

                if (m_response_grid && block.atom != core::Grid::NO_ATOM) {
                    // movement of the points
                    const Eigen::Vector3d total = de.rowwise().sum();
                    de.col(Eigen::Index(block.atom)) -= total;

                    // derivatives of the weights
                    m_response_grid->add_weight_gradient(block, F.data(), de);
                }

                for (Eigen::Index A = 0; A < no_all_atoms; ++A) {
                    const int r = m_atom_position[std::size_t(A)];
                    if (r >= 0)
                        result.row(r) += de.col(A).transpose();
                }
            }
        }

        void XCMultiKernelGenerator::excitation_terms(
            const Eigen::MatrixXd& D,
            const Eigen::MatrixXd* P,
            const Eigen::MatrixXd& X,
            const std::vector<unsigned>& atoms,
            bool unique_points,
            Eigen::MatrixXd& result) const
        {
            if (!m_xc_functional)
                throw std::logic_error("excitation XC terms without a functional");
            if (m_xc_functional.needs_tau())
                throw std::logic_error(
                    "excitation XC terms of a meta-GGA functional");

            io::Log::Section section("grid integration");

            const core::BasisSetInfo bs_info(m_system->basis_set);

            std::vector<std::size_t> contraction_atom(bs_info.m_no_contractions);
            for (std::size_t A = 0; A < m_system->atoms.size(); ++A)
                for (std::size_t k = 0; k < bs_info.m_no_contractions_in_atom[A]; ++k)
                    contraction_atom[bs_info.m_first_contraction_in_atom[A] + k] = A;

            std::vector<int> atom_position(m_system->atoms.size(), -1);
            for (std::size_t k = 0; k < atoms.size(); ++k)
                atom_position[atoms[k]] = int(k);

            std::vector<const Eigen::MatrixXd*> M = {&D, &X};
            if (P)
                M.push_back(P);

            const core::Grid& grid = *integration_grid(unique_points).grid;
            m_used_unique_points = unique_points;

            const std::size_t no_threads = misc::GlobalThreadPool::no_threads();
            std::deque<Worker> workers;
            for (std::size_t t = 0; t < no_threads; ++t)
                workers.emplace_back(m_system,
                                     *m_ao_value_engine_factory,
                                     m_xc_functional,
                                     atom_position,
                                     contraction_atom,
                                     M,
                                     P != nullptr,
                                     atoms.size(),
                                     P && m_grid_response &&
                                             grid.has_weight_gradient()
                                         ? &grid
                                         : nullptr);

            std::atomic<std::size_t> next(0);
            const std::size_t no_blocks = grid.no_blocks();
            misc::GlobalThreadPool::instance().run(
                workers.size(), [&](std::size_t t) {
                    for (;;) {
                        const std::size_t b = next++;
                        if (b >= no_blocks)
                            return;
                        workers[t].block(*grid.get_block(b));
                    }
                });

            result = workers[0].result;
            double density_integral = workers[0].density_integral;
            for (std::size_t t = 1; t < workers.size(); ++t) {
                result += workers[t].result;
                density_integral += workers[t].density_integral;
            }

            io::Log::instance().write(io::Logger::VERBOSE,
                                      "excitation xc density integral",
                                      density_integral);
        }

        // The terms are quadratic in X, so with a transition density of any
        // irrep of H they are invariant under H as the other densities are.
        bool XCMultiKernelGenerator::excitation_terms_are_invariant(
            std::initializer_list<const Eigen::MatrixXd*> densities,
            const Eigen::MatrixXd& X) const
        {
            const core::SymmetryData* const symmetry =
                m_system->scf_symmetry.get();
            const boost::mpi::communicator comm;
            return m_grid_symmetry &&
                   core::choose_reduction(symmetry, densities, comm) !=
                       core::Reduction::none &&
                   !core::agreed_irreps({symmetry->common_irrep({&X})}, comm).empty();
        }

        Eigen::MatrixXd XCMultiKernelGenerator::excitation_potential(
            const Eigen::MatrixXd& D, const Eigen::MatrixXd& X) const
        {
            const bool unique_points = excitation_terms_are_invariant({&D}, X);
            Eigen::MatrixXd V;
            excitation_terms(D, nullptr, X, {}, unique_points, V);
            return unique_points ? m_system->scf_symmetry->symmetrize(V) : V;
        }

        Eigen::MatrixXd XCMultiKernelGenerator::excitation_gradient(
            const Eigen::MatrixXd& D,
            const Eigen::MatrixXd& P,
            const Eigen::MatrixXd& X,
            const std::vector<unsigned>& atoms) const
        {
            Eigen::MatrixXd g;
            if (!excitation_terms_are_invariant({&D, &P}, X)) {
                excitation_terms(D, &P, X, atoms, false, g);
                return g;
            }

            // the unique points give the atoms the parts of the others, too
            std::vector<unsigned> all_atoms(m_system->atoms.size());
            std::iota(all_atoms.begin(), all_atoms.end(), 0u);
            excitation_terms(D, &P, X, all_atoms, true, g);
            const Eigen::MatrixXd average =
                m_grid_symmetry->average_gradient(g.transpose());
            return average(Eigen::all, atoms).transpose();
        }
    }
}
