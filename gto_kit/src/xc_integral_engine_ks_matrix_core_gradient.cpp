/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/xc_integral_engine.hpp"

#include "core_kit/spin.hpp"

#include "io_kit/logger.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/dispatcher.hpp"
#include "misc_kit/threadpool.hpp"

#include <stdexcept>
#include <algorithm>
#include <cstring>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace gto {

        void XCIntegralEngine::Integrator::matrix_core_gradient(
            const std::vector<unsigned>& atoms)
        {
            for (;;) {
                std::size_t b;
                {
                    std::lock_guard<std::mutex> lock(_queue.mutex);
                    if (_queue.blocks.empty()) {
                        return;
                    }
                    b = _queue.blocks.front();
                    _queue.blocks.pop();
                }

                if (_polarized)
                    ks_matrix_core_gradient_update_block_polarized(atoms, b);
                else if (!_functional.needs_gradient())
                    ks_matrix_core_gradient_update_block_unpolarized(atoms, b);
                else {
                    ks_matrix_core_gradient_update_block_unpolarized_gga(atoms,
                                                                         b);
                }
            }
        }

        void XCIntegralEngine::Integrator::
            ks_matrix_core_gradient_update_block_unpolarized_gga(
                const std::vector<unsigned>& atoms, std::size_t b)
        {
            // initialize block-specific data
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            Eigen::VectorXd weights = block->weights;

            // retrieve AO data
            std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
                data = get_block_data(b, block, 2);

            std::size_t no_block_contractions =
                data->no_contractions / block->size;

            if (!no_block_contractions)
                return;

            for (std::size_t c = 0; c < no_block_contractions; ++c)
                _block_data.b2g_map[c] = data->indices[c];

            _block_data.P[core::SPIN_ALPHA].resize(no_block_contractions,
                                                     no_block_contractions);

            for (std::size_t i = 0; i < no_block_contractions; ++i)
                for (std::size_t j = 0; j <= i; ++j)
                    _block_data.P[core::SPIN_ALPHA](i, j) =
                        _P[core::SPIN_ALPHA](_block_data.b2g_map[i],
                                             _block_data.b2g_map[j]);

            _block_data.P[core::SPIN_ALPHA] =
                la::symmatl(_block_data.P[core::SPIN_ALPHA]);

            _block_data.xc_ints[core::SPIN_ALPHA].setZero(no_block_contractions,
                                                        no_block_contractions);

            // values
            Eigen::MatrixXd C = Eigen::MatrixXd::Zero(block->size, no_block_contractions);
            for (std::size_t p = 0; p < block->size; ++p)
                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    C(p, i) = data->values[p * no_block_contractions + i];

            // derivs
            Eigen::MatrixXd DX = Eigen::MatrixXd::Zero(block->size, no_block_contractions);
            Eigen::MatrixXd DY = Eigen::MatrixXd::Zero(block->size, no_block_contractions);
            Eigen::MatrixXd DZ = Eigen::MatrixXd::Zero(block->size, no_block_contractions);

            Eigen::MatrixXd DXX;
            Eigen::MatrixXd DXY;
            Eigen::MatrixXd DXZ;
            Eigen::MatrixXd DYY;
            Eigen::MatrixXd DYZ;
            Eigen::MatrixXd DZZ;

            for (std::size_t p = 0; p < block->size; ++p)
                for (std::size_t i = 0; i < no_block_contractions; ++i) {
                    DX(p, i) = data->derivs_x[p * no_block_contractions + i];
                    DY(p, i) = data->derivs_y[p * no_block_contractions + i];
                    DZ(p, i) = data->derivs_z[p * no_block_contractions + i];
                }

            la::resize(DXX, block->size, no_block_contractions);
            la::resize(DXY, block->size, no_block_contractions);
            la::resize(DXZ, block->size, no_block_contractions);
            la::resize(DYY, block->size, no_block_contractions);
            la::resize(DYZ, block->size, no_block_contractions);
            la::resize(DZZ, block->size, no_block_contractions);

            for (std::size_t p = 0; p < block->size; ++p)
                for (std::size_t i = 0; i < no_block_contractions; ++i) {
                    DXX(p, i) = data->derivs_xx[p * no_block_contractions + i];
                    DXY(p, i) = data->derivs_xy[p * no_block_contractions + i];
                    DXZ(p, i) = data->derivs_xz[p * no_block_contractions + i];
                    DYY(p, i) = data->derivs_yy[p * no_block_contractions + i];
                    DYZ(p, i) = data->derivs_yz[p * no_block_contractions + i];
                    DZZ(p, i) = data->derivs_zz[p * no_block_contractions + i];
                }

            const Eigen::MatrixXd G = C * _block_data.P[core::SPIN_ALPHA];

            // density
            Eigen::VectorXd d = Eigen::VectorXd::Zero(block->size);

            for (std::size_t p = 0; p < block->size; ++p)
                d(p) = G.row(p).dot(C.row(p));

            // density gradient
            Eigen::VectorXd dx = Eigen::VectorXd::Zero(block->size);
            Eigen::VectorXd dy = Eigen::VectorXd::Zero(block->size);
            Eigen::VectorXd dz = Eigen::VectorXd::Zero(block->size);

            for (std::size_t p = 0; p < block->size; ++p) {
                dx(p) = 2 * G.row(p).dot(DX.row(p));
                dy(p) = 2 * G.row(p).dot(DY.row(p));
                dz(p) = 2 * G.row(p).dot(DZ.row(p));
            }

            Eigen::MatrixXd diagonalWeights = block->weights.asDiagonal();
            Eigen::MatrixXd AOproduct = C.transpose() * diagonalWeights * C;

            const std::size_t no_atoms = atoms.size();
            const std::size_t no_orbitals = _P->rows();

            std::vector<la::Tensor3> d_matrix(no_atoms,
                                             la::zeros(no_block_contractions, no_block_contractions, 3));

            for (std::size_t p = 0; p < block->size; ++p) {
                Eigen::MatrixXd rho_deriv = Eigen::MatrixXd::Zero(3, no_atoms);
                la::Tensor3 grad_rho_deriv = la::zeros(3, no_atoms, 3);
                double rho = std::max(d(p), 0.0);
                double gamma = dx(p) * dx(p) + dy(p) * dy(p) + dz(p) * dz(p);
                const xc::XCFunctionalData functional =
                    _functional({rho, rho, gamma, gamma, gamma, 0, 0}, 2);

                for (std::size_t a = 0; a < no_atoms; ++a) {
                    const std::size_t atom = atoms[a];
                    std::size_t fc =
                        m_bs_info.m_first_contraction_in_atom[atom];
                    std::size_t lc =
                        fc + m_bs_info.m_no_contractions_in_atom[atom];

                    for (std::size_t k = 0; k < no_block_contractions; ++k) {
                        std::size_t gk = _block_data.b2g_map[k];

                        const double Cpk = C(p, k);

                        for (std::size_t l = 0; l < no_block_contractions;
                             ++l) {
                            std::size_t gl = _block_data.b2g_map[l];

                            const double Cpl = C(p, l);

                            const double Pkl =
                                _block_data.P[core::SPIN_ALPHA](k, l);

                            if (gk >= fc && gk < lc) {

                                rho_deriv(0, a) += Pkl * Cpl * DX(p, k);
                                rho_deriv(1, a) += Pkl * Cpl * DY(p, k);
                                rho_deriv(2, a) += Pkl * Cpl * DZ(p, k);

                                grad_rho_deriv(2, a, 0) -=
                                    Pkl *
                                    (Cpl * DXZ(p, k) + DX(p, l) * DZ(p, k));
                                grad_rho_deriv(2, a, 1) -=
                                    Pkl *
                                    (Cpl * DYZ(p, k) + DY(p, l) * DZ(p, k));
                                grad_rho_deriv(2, a, 2) -=
                                    Pkl *
                                    (Cpl * DZZ(p, k) + DZ(p, l) * DZ(p, k));
                                // lda d phi phi
                                la::slice(d_matrix[a], 0)(l, k) +=
                                    functional.de_dra * Cpl * DX(p, k) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 1)(l, k) +=
                                    functional.de_dra * Cpl * DY(p, k) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 2)(l, k) +=
                                    functional.de_dra * Cpl * DZ(p, k) *
                                    block->weights[p];

                                la::slice(d_matrix[a], 0)(k, l) +=
                                    functional.de_dra * Cpl * DX(p, k) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 1)(k, l) +=
                                    functional.de_dra * Cpl * DY(p, k) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 2)(k, l) +=
                                    functional.de_dra * Cpl * DZ(p, k) *
                                    block->weights[p];

                                // gga d grad phi phi
                                la::slice(d_matrix[a], 0)(l, k) +=
                                    2 *
                                    (2 * functional.de_dgaa +
                                     functional.de_dgab) *
                                    (dx(p) * (DXX(p, k) * Cpl +
                                              DX(p, k) * DX(p, l)) +
                                     dy(p) * (DXY(p, k) * Cpl +
                                              DX(p, k) * DY(p, l)) +
                                     dz(p) * (DXZ(p, k) * Cpl +
                                              DX(p, k) * DZ(p, l))) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 1)(l, k) +=
                                    2 *
                                    (2 * functional.de_dgaa +
                                     functional.de_dgab) *
                                    (dx(p) * (DXY(p, k) * Cpl +
                                              DY(p, k) * DX(p, l)) +
                                     dy(p) * (DYY(p, k) * Cpl +
                                              DY(p, k) * DY(p, l)) +
                                     dz(p) * (DYZ(p, k) * Cpl +
                                              DY(p, k) * DZ(p, l))) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 2)(l, k) -=
                                    (2 * functional.de_dgaa +
                                     functional.de_dgab) *
                                    (dx(p) * (DXZ(p, k) * Cpl +
                                              DZ(p, k) * DX(p, l)) +
                                     dy(p) * (DYZ(p, k) * Cpl +
                                              DZ(p, k) * DY(p, l)) +
                                     dz(p) * (DZZ(p, k) * Cpl +
                                              DZ(p, k) * DZ(p, l))) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 2)(k, l) -=
                                    (2 * functional.de_dgaa +
                                     functional.de_dgab) *
                                    (dx(p) * (DXZ(p, k) * Cpl +
                                              DZ(p, k) * DX(p, l)) +
                                     dy(p) * (DYZ(p, k) * Cpl +
                                              DZ(p, k) * DY(p, l)) +
                                     dz(p) * (DZZ(p, k) * Cpl +
                                              DZ(p, k) * DZ(p, l))) *
                                    block->weights[p];
                            }

                            if (gl >= fc && gl < lc) {
                                rho_deriv(0, a) += Pkl * Cpk * DX(p, l);
                                rho_deriv(1, a) += Pkl * Cpk * DY(p, l);
                                rho_deriv(2, a) += Pkl * Cpk * DZ(p, l);

                                grad_rho_deriv(2, a, 0) -=
                                    Pkl *
                                    (Cpk * DXZ(p, l) + DZ(p, l) * DX(p, k));
                                grad_rho_deriv(2, a, 1) -=
                                    Pkl *
                                    (Cpk * DYZ(p, l) + DZ(p, l) * DY(p, k));
                                grad_rho_deriv(2, a, 2) -=
                                    Pkl *
                                    (Cpk * DZZ(p, l) + DZ(p, l) * DZ(p, k));
                            }
                        }
                    }

                    for (std::size_t k = 0; k < no_block_contractions; ++k) {

                        const double Cpk = C(p, k);

                        for (std::size_t l = 0; l < no_block_contractions;
                             ++l) {

                            const double Cpl = C(p, l);

                            // LDA d rho
                            la::slice(d_matrix[a], 0)(k, l) +=
                                functional.d2e_drara * rho_deriv(0, a) * Cpk *
                                Cpl * block->weights[p];
                            la::slice(d_matrix[a], 1)(k, l) +=
                                functional.d2e_drara * rho_deriv(1, a) * Cpk *
                                Cpl * block->weights[p];
                            la::slice(d_matrix[a], 2)(k, l) +=
                                (functional.d2e_drara + functional.d2e_drarb) *
                                rho_deriv(2, a) * Cpk * Cpl * block->weights[p];
                            // gga d gamma rho deriv
                            la::slice(d_matrix[a], 2)(k, l) -=
                                (2 * functional.d2e_dragaa +
                                 functional.d2e_dragab +
                                 2 * functional.d2e_drbgaa +
                                 functional.d2e_drbgab) *
                                rho_deriv(2, a) * block->weights[p] *
                                ((dx(p) * DX(p, k) + dy(p) * DY(p, k) +
                                  dz(p) * DZ(p, k)) *
                                     Cpl +
                                 (dx(p) * DX(p, l) + dy(p) * DY(p, l) +
                                  dz(p) * DZ(p, l)) *
                                     Cpk);

                            la::slice(d_matrix[a], 2)(k, l) -=
                                (2 * functional.de_dgaa + functional.de_dgab) *
                                block->weights[p] *
                                (grad_rho_deriv(2, a, 0) *
                                     (DX(p, k) * Cpl + Cpk * DX(p, l)) +
                                 grad_rho_deriv(2, a, 1) *
                                     (DY(p, k) * Cpl + Cpk * DY(p, l)) +
                                 grad_rho_deriv(2, a, 2) *
                                     (DZ(p, k) * Cpl + Cpk * DZ(p, l)));
                        }
                    }

                    if (true)
                        for (std::size_t k = 0; k < no_block_contractions;
                             ++k) {

                            const double Cpk = C(p, k);

                            for (std::size_t l = 0; l < no_block_contractions;
                                 ++l) {

                                const double Cpl = C(p, l);

                                la::slice(d_matrix[a], 2)(k, l) -=
                                    (2 * functional.de_dgaa +
                                     functional.de_dgab) *
                                    block->weights[p] *
                                    (grad_rho_deriv(2, a, 0) *
                                         (DX(p, k) * Cpl + Cpk * DX(p, l)) +
                                     grad_rho_deriv(2, a, 1) *
                                         (DY(p, k) * Cpl + Cpk * DY(p, l)) +
                                     grad_rho_deriv(2, a, 2) *
                                         (DZ(p, k) * Cpl + Cpk * DZ(p, l)));
                            }
                        }
                }

                Eigen::MatrixXd gamma_deriv = Eigen::MatrixXd::Zero(3, no_atoms);

                for (std::size_t a = 0; a < no_atoms; ++a) {
                    const std::size_t atom = atoms[a];
                    std::size_t fc =
                        m_bs_info.m_first_contraction_in_atom[atom];
                    std::size_t lc =
                        fc + m_bs_info.m_no_contractions_in_atom[atom];

                    for (std::size_t k = 0; k < no_block_contractions; ++k) {
                        std::size_t gk = _block_data.b2g_map[k];

                        const double Cpk = C(p, k);

                        for (std::size_t l = 0; l < no_block_contractions;
                             ++l) {
                            std::size_t gl = _block_data.b2g_map[l];

                            const double Cpl = C(p, l);

                            const double Pkl =
                                _block_data.P[core::SPIN_ALPHA](k, l);

                            if (gk >= fc && gk < lc) {
                                gamma_deriv(0, a) -= 2 * dx(p) *
                                                     (Pkl * DXX(p, k) * Cpl +
                                                      DX(p, k) * DX(p, l));
                                gamma_deriv(0, a) -= 2 * dy(p) *
                                                     (Pkl * DXY(p, k) * Cpl +
                                                      DX(p, k) * DY(p, l));
                                gamma_deriv(0, a) -= 2 * dz(p) *
                                                     (Pkl * DXZ(p, k) * Cpl +
                                                      DX(p, k) * DZ(p, l));

                                gamma_deriv(1, a) -= 2 * dx(p) *
                                                     (Pkl * DXY(p, k) * Cpl +
                                                      DY(p, k) * DX(p, l));
                                gamma_deriv(1, a) -= 2 * dy(p) *
                                                     (Pkl * DYY(p, k) * Cpl +
                                                      DY(p, k) * DY(p, l));
                                gamma_deriv(1, a) -= 2 * dz(p) *
                                                     (Pkl * DYZ(p, k) * Cpl +
                                                      DY(p, k) * DZ(p, l));

                                gamma_deriv(2, a) -= 2 * dx(p) *
                                                     (Pkl * DXZ(p, k) * Cpl +
                                                      DZ(p, k) * DX(p, l));
                                gamma_deriv(2, a) -= 2 * dy(p) *
                                                     (Pkl * DYZ(p, k) * Cpl +
                                                      DZ(p, k) * DY(p, l));
                                gamma_deriv(2, a) -= 2 * dz(p) *
                                                     (Pkl * DZZ(p, k) * Cpl +
                                                      DZ(p, k) * DZ(p, l));
                            }

                            if (gl >= fc && gl < lc) {
                                gamma_deriv(0, a) -= 2 * dx(p) *
                                                     (Pkl * DXX(p, l) * Cpk +
                                                      DX(p, l) * DX(p, k));
                                gamma_deriv(0, a) -= 2 * dy(p) *
                                                     (Pkl * DXY(p, l) * Cpk +
                                                      DX(p, l) * DY(p, k));
                                gamma_deriv(0, a) -= 2 * dz(p) *
                                                     (Pkl * DXZ(p, l) * Cpk +
                                                      DX(p, l) * DZ(p, k));

                                gamma_deriv(1, a) -= 2 * dx(p) *
                                                     (Pkl * DXY(p, l) * Cpk +
                                                      DY(p, l) * DX(p, k));
                                gamma_deriv(1, a) -= 2 * dy(p) *
                                                     (Pkl * DYY(p, l) * Cpk +
                                                      DY(p, l) * DY(p, k));
                                gamma_deriv(1, a) -= 2 * dz(p) *
                                                     (Pkl * DYZ(p, l) * Cpk +
                                                      DY(p, l) * DZ(p, k));

                                gamma_deriv(2, a) -= 2 * dx(p) *
                                                     (Pkl * DXZ(p, l) * Cpk +
                                                      DZ(p, l) * DX(p, k));
                                gamma_deriv(2, a) -= 2 * dy(p) *
                                                     (Pkl * DYZ(p, l) * Cpk +
                                                      DZ(p, l) * DY(p, k));
                                gamma_deriv(2, a) -= 2 * dz(p) *
                                                     (Pkl * DZZ(p, l) * Cpk +
                                                      DZ(p, l) * DZ(p, k));
                            }
                        }
                    }

                    for (std::size_t k = 0; k < no_block_contractions; ++k) {
                        const double Cpk = C(p, k);
                        for (std::size_t l = 0; l < no_block_contractions;
                             ++l) {
                            const double Cpl = C(p, l);

                            // gga d gamma gamma deriv
                            la::slice(d_matrix[a], 0)(k, l) +=
                                (2 * functional.d2e_dgaagaa +
                                 2 * functional.d2e_dgaagab +
                                 functional.d2e_dgabgab) *
                                gamma_deriv(0, a) * block->weights[p] *
                                (dx(p) * DX(p, k) + dy(p) * DY(p, k) +
                                 dz(p) * DZ(p, k)) *
                                Cpl;

                            la::slice(d_matrix[a], 1)(k, l) +=
                                (2 * functional.d2e_dgaagaa +
                                 2 * functional.d2e_dgaagab +
                                 functional.d2e_dgabgab) *
                                gamma_deriv(1, a) * block->weights[p] *
                                (dx(p) * DX(p, k) + dy(p) * DY(p, k) +
                                 dz(p) * DZ(p, k)) *
                                Cpl;

                            la::slice(d_matrix[a], 2)(k, l) +=
                                (2 * functional.d2e_dgaagaa +
                                 functional.d2e_dgaagab +
                                 functional.d2e_dgabgab +
                                 2 * functional.d2e_dgaagbb +
                                 functional.d2e_dgbbgab) *
                                gamma_deriv(2, a) * block->weights[p] *
                                ((dx(p) * DX(p, k) + dy(p) * DY(p, k) +
                                  dz(p) * DZ(p, k)) *
                                     Cpl +
                                 (dx(p) * DX(p, l) + dy(p) * DY(p, l) +
                                  dz(p) * DZ(p, l)) *
                                     Cpk);
                            // gga d rho
                            la::slice(d_matrix[a], 2)(k, l) +=
                                (functional.d2e_dragaa + functional.d2e_dragab +
                                 functional.d2e_dragbb) *
                                gamma_deriv(2, a) * block->weights[p] * Cpl *
                                Cpk;
                        }
                    }
                }
            }

            std::vector<la::Tensor3> d_matrix_real_size(
                no_atoms,
                la::zeros(no_orbitals, no_orbitals, 3));

            for (std::size_t a = 0; a < no_atoms; ++a) {
                for (std::size_t k = 0; k < no_block_contractions; ++k) {
                    std::size_t gk = _block_data.b2g_map[k];

                    for (std::size_t l = 0; l < no_block_contractions; ++l) {
                        std::size_t gl = _block_data.b2g_map[l];

                        la::slice(d_matrix_real_size[a], 0)(gk, gl) =
                            la::slice(d_matrix[a], 0)(k, l);
                        la::slice(d_matrix_real_size[a], 1)(gk, gl) =
                            la::slice(d_matrix[a], 1)(k, l);
                        la::slice(d_matrix_real_size[a], 2)(gk, gl) =
                            la::slice(d_matrix[a], 2)(k, l);
                    }
                }
            }

            // propagate the block integrals to global matrices
            std::lock_guard<std::mutex> lock(_result.mutex);

            for (std::size_t atomInd = 0; atomInd < no_atoms; atomInd++)
                _result.ks_matrix_core_gradient[atomInd] +=
                    d_matrix_real_size[atomInd];
        }

        void XCIntegralEngine::Integrator::
            ks_matrix_core_gradient_update_block_unpolarized(
                const std::vector<unsigned>& atoms, std::size_t b)
        {
            // initialize block-specific data
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            // retrieve AO data
            std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
                data = get_block_data(b, block, 1);

            std::size_t no_block_contractions =
                data->no_contractions / block->size;

            if (!no_block_contractions)
                return;

            for (std::size_t c = 0; c < no_block_contractions; ++c)
                _block_data.b2g_map[c] = data->indices[c];

            _block_data.P[core::SPIN_ALPHA].resize(no_block_contractions,
                                                     no_block_contractions);

            for (std::size_t i = 0; i < no_block_contractions; ++i)
                for (std::size_t j = 0; j <= i; ++j)
                    _block_data.P[core::SPIN_ALPHA](i, j) =
                        _P[core::SPIN_ALPHA](_block_data.b2g_map[i],
                                             _block_data.b2g_map[j]);

            _block_data.P[core::SPIN_ALPHA] =
                la::symmatl(_block_data.P[core::SPIN_ALPHA]);

            _block_data.xc_ints[core::SPIN_ALPHA].setZero(no_block_contractions,
                                                        no_block_contractions);

            // values
            Eigen::MatrixXd C = Eigen::MatrixXd::Zero(block->size, no_block_contractions);
            for (std::size_t p = 0; p < block->size; ++p)
                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    C(p, i) = data->values[p * no_block_contractions + i];

            // derivs
            Eigen::MatrixXd DX = Eigen::MatrixXd::Zero(block->size, no_block_contractions);
            Eigen::MatrixXd DY = Eigen::MatrixXd::Zero(block->size, no_block_contractions);
            Eigen::MatrixXd DZ = Eigen::MatrixXd::Zero(block->size, no_block_contractions);

            for (std::size_t p = 0; p < block->size; ++p)
                for (std::size_t i = 0; i < no_block_contractions; ++i) {
                    DX(p, i) = data->derivs_x[p * no_block_contractions + i];
                    DY(p, i) = data->derivs_y[p * no_block_contractions + i];
                    DZ(p, i) = data->derivs_z[p * no_block_contractions + i];
                }

            const Eigen::MatrixXd G = C * _block_data.P[core::SPIN_ALPHA];

            // density
            Eigen::VectorXd d = Eigen::VectorXd::Zero(block->size);

            for (std::size_t p = 0; p < block->size; ++p)
                d(p) = G.row(p).dot(C.row(p));

            Eigen::MatrixXd diagonalWeights = block->weights.asDiagonal();
            Eigen::MatrixXd AOproduct = C.transpose() * diagonalWeights * C;

            const std::size_t no_atoms = atoms.size();
            const std::size_t no_orbitals = _P->rows();

            std::vector<la::Tensor3> d_matrix(no_atoms,
                                             la::zeros(no_block_contractions, no_block_contractions, 3));

            for (std::size_t p = 0; p < block->size; ++p) {

                const double rho = std::max(d(p), 0.0);

                const xc::XCFunctionalData functional =
                    _functional({rho, rho, 0, 0, 0, 0, 0}, 2);

                Eigen::MatrixXd rho_deriv = Eigen::MatrixXd::Zero(3, no_atoms);

                for (std::size_t a = 0; a < no_atoms; ++a) {
                    const std::size_t atom = atoms[a];
                    std::size_t fc =
                        m_bs_info.m_first_contraction_in_atom[atom];
                    std::size_t lc =
                        fc + m_bs_info.m_no_contractions_in_atom[atom];

                    for (std::size_t k = 0; k < no_block_contractions; ++k) {
                        std::size_t gk = _block_data.b2g_map[k];

                        const double Cpk = C(p, k);

                        for (std::size_t l = 0; l < no_block_contractions;
                             ++l) {
                            std::size_t gl = _block_data.b2g_map[l];

                            const double Cpl = C(p, l);

                            const double Pkl =
                                _block_data.P[core::SPIN_ALPHA](k, l);

                            if (gk >= fc && gk < lc) {
                                rho_deriv(0, a) += Pkl * Cpl * DX(p, k);
                                rho_deriv(1, a) += Pkl * Cpl * DY(p, k);
                                rho_deriv(2, a) += Pkl * Cpl * DZ(p, k);

                                la::slice(d_matrix[a], 0)(l, k) +=
                                    functional.de_dra * Cpl * DX(p, k) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 1)(l, k) +=
                                    functional.de_dra * Cpl * DY(p, k) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 2)(l, k) +=
                                    functional.de_dra * Cpl * DZ(p, k) *
                                    block->weights[p];

                                la::slice(d_matrix[a], 0)(k, l) +=
                                    functional.de_dra * Cpl * DX(p, k) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 1)(k, l) +=
                                    functional.de_dra * Cpl * DY(p, k) *
                                    block->weights[p];
                                la::slice(d_matrix[a], 2)(k, l) +=
                                    functional.de_dra * Cpl * DZ(p, k) *
                                    block->weights[p];
                            }

                            if (gl >= fc && gl < lc) {
                                rho_deriv(0, a) += Pkl * Cpk * DX(p, l);
                                rho_deriv(1, a) += Pkl * Cpk * DY(p, l);
                                rho_deriv(2, a) += Pkl * Cpk * DZ(p, l);
                            }
                        }
                    }
                    // rho_deriv.print("Pochodna gestosci");
                    for (std::size_t k = 0; k < no_block_contractions; ++k) {

                        const double Cpk = C(p, k);

                        for (std::size_t l = 0; l < no_block_contractions;
                             ++l) {

                            const double Cpl = C(p, l);

                            la::slice(d_matrix[a], 0)(k, l) +=
                                (functional.d2e_drara + functional.d2e_drarb) *
                                rho_deriv(0, a) * Cpk * Cpl * block->weights[p];
                            la::slice(d_matrix[a], 1)(k, l) +=
                                (functional.d2e_drara + functional.d2e_drarb) *
                                rho_deriv(1, a) * Cpk * Cpl * block->weights[p];
                            la::slice(d_matrix[a], 2)(k, l) +=
                                (functional.d2e_drara + functional.d2e_drarb) *
                                rho_deriv(2, a) * Cpk * Cpl * block->weights[p];
                        }
                    }
                }
            }

            std::vector<la::Tensor3> d_matrix_real_size(
                no_atoms,
                la::zeros(no_orbitals, no_orbitals, 3));

            for (std::size_t a = 0; a < no_atoms; ++a) {
                for (std::size_t k = 0; k < no_block_contractions; ++k) {
                    std::size_t gk = _block_data.b2g_map[k];

                    for (std::size_t l = 0; l < no_block_contractions; ++l) {
                        std::size_t gl = _block_data.b2g_map[l];

                        la::slice(d_matrix_real_size[a], 0)(gk, gl) =
                            la::slice(d_matrix[a], 0)(k, l);
                        la::slice(d_matrix_real_size[a], 1)(gk, gl) =
                            la::slice(d_matrix[a], 1)(k, l);
                        la::slice(d_matrix_real_size[a], 2)(gk, gl) =
                            la::slice(d_matrix[a], 2)(k, l);
                    }
                }
            }

            // propagate the block integrals to global matrices
            std::lock_guard<std::mutex> lock(_result.mutex);

            for (std::size_t atomInd = 0; atomInd < no_atoms; atomInd++)
                _result.ks_matrix_core_gradient[atomInd] +=
                    d_matrix_real_size[atomInd];
        }
        void XCIntegralEngine::Integrator::
            ks_matrix_core_gradient_update_block_polarized(
                const std::vector<unsigned>& atoms, std::size_t b)
        {
        }

        void XCIntegralEngine::calc_matrix_core_gradient(
            const Eigen::MatrixXd& P, const std::vector<unsigned>& atoms)
        {
            if (m_xc_functional.needs_tau())
                throw std::logic_error(
                    "KS matrix core gradient of a meta-GGA functional");

            m_P[core::SPIN_ALPHA] = P;
            std::size_t no_orbitals = m_P->rows();
            m_result.ks_matrix_core_gradient = std::vector<la::Tensor3>(
                atoms.size(),
                la::zeros(no_orbitals, no_orbitals, 3));
            m_result.density_integral = 0;
            m_result.energy = 0;
            {
                boost::mpi::communicator comm;
                std::unique_ptr<misc::Dispatcher> d(
                    misc::dispatcher(comm, m_grid->no_blocks()));

                while (const misc::Dispatcher::TaskInfo task_info =
                           d->get_task()) {
                    {
                        std::lock_guard<std::mutex> queue_lock(m_queue.mutex);

                        for (std::size_t b = task_info->first;
                             b < task_info->second;
                             ++b)
                            m_queue.blocks.push(b);
                    }

                    // m_result.ks_matrix_core_gradient is shared by all
                    // integrators and was zeroed above; resetting it here
                    // raced with integrators already running.
                    for (Integrator& w : m_integrators) {
                        misc::ThreadPool::Task t(std::bind(
                            &Integrator::matrix_core_gradient, &w, atoms));
                        misc::GlobalThreadPool::instance().schedule(t);
                    }

                    misc::GlobalThreadPool::instance().wait();
                }
            }
        }
    }
}
