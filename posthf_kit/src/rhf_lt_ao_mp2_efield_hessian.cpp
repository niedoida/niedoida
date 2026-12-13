/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/shell_pair_index_generator.hpp"
#include "core_kit/shell_quartet_index_generator.hpp"
#include "cphf_kit/dcphf.hpp"
#include "gto_kit/os1_integral_engine.hpp"
#include "io_kit/logger.hpp"
#include "misc/dispatcher.hpp"
#include "misc/quadratures.hpp"
#include "posthf_kit/lt_mp2_efield_hessian.hpp"
#include "posthf_kit/lt_mp2_utils.hpp"
#include "scf_kit/scf_kit.hpp"
#include <iterator>
#include <boost/numeric/ublas/banded.hpp>

#include <cstring>

#include <utility>
#include <vector>

#include <ext/numeric>

#include <mpi.h>

#ifdef HAVE_MALLOC_H
extern "C" {
#    include <malloc.h>
}
#endif

#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    Eigen::MatrixXd PRn(const Eigen::MatrixXd& tPF,
                  const Eigen::MatrixXd& P,
                  const Eigen::MatrixXd& R,
                  unsigned n)
    {
        if (n == 0)
            return P * R;

        const Eigen::MatrixXd PRn1 = PRn(tPF, P, R, n - 1);
        const Eigen::MatrixXd e = exp(tPF / std::pow(2.0, double(n)));

        return e * PRn1 + PRn1 * e;
    }

    Eigen::MatrixXd P_xi_series(const Eigen::MatrixXd& P,
                          const Eigen::MatrixXd& F,
                          const Eigen::MatrixXd& R,
                          const double t)
    {
        const std::size_t size = P.rows();

        Eigen::MatrixXd G = Eigen::MatrixXd::Zero(size, size);

        const Eigen::MatrixXd PF = P * F;

        const Eigen::MatrixXd tPF = t * PF;

        const double tPF_norm = la::norm_inf(tPF);

        const unsigned n =
            tPF_norm < 1 ? 0
                         : std::ceil(std::log(tPF_norm / 1e-6) / std::log(2.0));

        const Eigen::MatrixXd PR = PRn(tPF, P, R, n);

        std::vector<Eigen::MatrixXd> PF_powers;
        PF_powers.push_back(Eigen::MatrixXd::Identity(size, size));

        double fk = 1;
        bool done = false;
        for (unsigned k = 1; !done; ++k) {

            fk *= t;
            fk /= k;
            fk /= std::pow(2.0, double(n));

            PF_powers.push_back(PF_powers.back() * PF);

            Eigen::MatrixXd S = Eigen::MatrixXd::Zero(size, size);

            for (unsigned l = 0; l < k; ++l) {
                const Eigen::MatrixXd FPFkl1 = F * PF_powers[k - l - 1];
                const Eigen::MatrixXd FPFkl1PR = FPFkl1 * PR;
                const Eigen::MatrixXd& PFl = PF_powers[l];
                const Eigen::MatrixXd FPFkl1PRPFl = FPFkl1PR * PFl;
                S += fk * FPFkl1PRPFl;
            }

            G += S;

            done = la::norm_inf(S) < 1e-16;
        }

        return G;
    }

    Eigen::MatrixXd F_xi_series(const Eigen::MatrixXd& P,
                          const Eigen::MatrixXd& F,
                          const Eigen::MatrixXd& R,
                          const double t)
    {
        const std::size_t size = P.rows();

        Eigen::MatrixXd G = Eigen::MatrixXd::Zero(size, size);

        const Eigen::MatrixXd PF = P * F;
        const Eigen::MatrixXd tPF = t * PF;

        const double tPF_norm = la::norm_inf(tPF);

        const unsigned n =
            tPF_norm < 1 ? 0
                         : std::ceil(std::log(tPF_norm / 1e-2) / std::log(2.0));

        const Eigen::MatrixXd PR = PRn(tPF, P, R, n);

        std::vector<Eigen::MatrixXd> PF_powers;
        PF_powers.push_back(Eigen::MatrixXd::Identity(size, size));

        double fk = 1;
        bool done = false;
        for (unsigned k = 1; !done; ++k) {

            fk *= t;
            fk /= k;
            fk /= std::pow(2.0, double(n));

            PF_powers.push_back(PF_powers.back() * PF);

            Eigen::MatrixXd S = Eigen::MatrixXd::Zero(size, size);

            for (unsigned l = 0; l < k; ++l) {
                const Eigen::MatrixXd& PFkl1 = PF_powers[k - l - 1];
                const Eigen::MatrixXd PFlP = PF_powers[l] * P;
                const Eigen::MatrixXd PFkl1PR = PFkl1 * PR;
                const Eigen::MatrixXd PFkl1PRPFlP = PFkl1PR * PFlP;
                S += fk * PFkl1PRPFlP;
            }

            G += S;

            done = la::norm_inf(S) < 1e-16;
        }

        return G;
    }

    Eigen::MatrixXd create_Y1(const Eigen::MatrixXd& P,
                        const Eigen::MatrixXd& F,
                        const Eigen::MatrixXd& R,
                        double t)
    {
        const std::size_t n = P.rows();

        const Eigen::MatrixXd tFP = t * F * P;
        const Eigen::MatrixXd tPF = t * P * F;

        const double tPF_norm = la::norm_inf(tPF);

        Eigen::MatrixXd Y1 = Eigen::MatrixXd::Zero(n, n);

        Eigen::MatrixXd Yk = Eigen::MatrixXd::Zero(n, n);

        Eigen::MatrixXd tPFk = Eigen::MatrixXd::Identity(n, n);

        const Eigen::MatrixXd tFPR = tFP * R;

        int k = 1;
        do {
            Eigen::MatrixXd Yp = Yk;
            Yk = 1.0 / k * (tFPR * tPFk + tFP * Yp);
            Y1 += Yk;
            tPFk = tPF * tPFk / k;
            k += 1;
        } while (Yk.norm() > 1e-16);

        return Y1;
    }

    Eigen::MatrixXd create_Y2(const Eigen::MatrixXd& P,
                        const Eigen::MatrixXd& F,
                        const Eigen::MatrixXd& R,
                        double t)
    {
        const std::size_t n = P.rows();

        const Eigen::MatrixXd tFP = t * F * P;
        const Eigen::MatrixXd tPR = t * P * R;
        const Eigen::MatrixXd tPRP = tPR * P;
        const Eigen::MatrixXd tPF = t * P * F;

        Eigen::MatrixXd Y2 = Eigen::MatrixXd::Zero(n, n);

        Eigen::MatrixXd Yk = Eigen::MatrixXd::Zero(n, n);

        Eigen::MatrixXd tFPk = Eigen::MatrixXd::Identity(n, n);

        int k = 1;
        do {
            Eigen::MatrixXd Yp = Yk;
            Yk = 1.0 / k * (tPRP * tFPk + tPF * Yp);
            Y2 += Yk;
            tFPk = tFPk * tFP / k;
            k += 1;
        } while (Yk.norm() > 1e-16);

        return Y2;
    }
}

RHF_LT_AO_MP2_EFieldHessian::RHF_LT_AO_MP2_EFieldHessian(
    std::shared_ptr<const System> system,
    std::unique_ptr<OneElectronIntegralEngine> one_e_int_eng,
    std::shared_ptr<const TwoElectronIntegralEngineFactory>
        two_e_int_eng_factory,
    const Eigen::VectorXd& e,
    const Eigen::MatrixXd& C,
    unsigned long memory_pool,
    unsigned no_frozen,
    unsigned no_deleted,
    const Quadrature& quadrature,
    const double eps) :
    LT_AO_MP2_SchwartzPrescreening(
        system, two_e_int_eng_factory->make(system), eps),
    m_e(e),
    m_memory_pool(memory_pool),
    m_indices_buf2(new std::size_t[m_n]),
    m_indices_buf3(new std::size_t[m_n]),
    m_indices_buf4(new std::size_t[m_n])
{
    m_eps = 0;

    const Eigen::MatrixXd& S = one_e_int_eng->overlap_matrix();

    const Eigen::MatrixXd P = density_matrix(C, system->no_electrons(SPIN_ALPHA));
    const Eigen::MatrixXd Q =
        hole_density_matrix(C, system->no_electrons(SPIN_ALPHA));

    Eigen::MatrixXd F;
    {
        const Eigen::MatrixXd E = m_e.asDiagonal();

        const Eigen::MatrixXd SC = S * C;
        const Eigen::MatrixXd SCE = SC * E;

        F = SCE * SC.transpose();
    }

    const Eigen::MatrixXd PF = P * F;
    const Eigen::MatrixXd QF = Q * F;

    const Eigen::MatrixXd PS = P * S;
    const Eigen::MatrixXd SP = PS.transpose();

    std::unique_ptr<PseudoFockMatrixGenerator> pfm(
        new PseudoFockMatrixGenerator(
            system, two_e_int_eng_factory->make(system), 1e-8));

    generate_A();

    m_e2 = 0;

    const unsigned no_occ = system->no_electrons(SPIN_ALPHA);

    double eps_homo = e(no_occ - 1);
    double eps_lumo = e(no_occ);

    const double ef = (eps_homo + eps_lumo) / 2;
    m_ef.resize(m_e.size());

    for (std::size_t i = 0; i < m_ef.size(); ++i)
        m_ef(i) = m_e(i) - ef;

    //  double delta_eps_min = 2 * (eps_lumo - eps_homo);
    //  double delta_eps_max = e(m_n - 1) - e(0);
    //  Quadrature quadrature =
    //    fitted_lt_mp2_quadrature(3, delta_eps_min, delta_eps_max);
    //  Quadrature quadrature = em_static_lt_mp2_quadrature(10);

    Eigen::MatrixXd cal_P = Eigen::MatrixXd::Zero(m_n, m_n);
    Eigen::MatrixXd cal_F = Eigen::MatrixXd::Zero(m_n, m_n);

    OS1MultipoleIntegralEngine mie(*system);

    Eigen::MatrixXd h_xi[3];
    for (int i = 0; i < 3; ++i) {
        h_xi[i] = -mie.dipole_matrices()[i];
    }

    PDCPHF pdcphf(system, two_e_int_eng_factory->make(system), S, P, F, 1e-6);

    // first derivative of the density matrix
    Eigen::MatrixXd P_xi[3];
    for (int i = 0; i < 3; ++i) {
        const Eigen::MatrixXd h_xiPS = h_xi[i] * PS;

        const Eigen::MatrixXd B_xi = -h_xiPS - SP * h_xi[i] + 2 * SP * h_xiPS;

        P_xi[i] = pdcphf.solve(B_xi);
    }

    Eigen::MatrixXd Q_xi[3] = {-P_xi[0], -P_xi[1], -P_xi[2]};

    // first derivative of the Fock matrix
    Eigen::MatrixXd F_xi[3];
    for (int i = 0; i < 3; ++i) {
        pfm->set_density_matrix(P_xi[i], P_xi[i]);

        const Eigen::MatrixXd J_xi = pfm->coulomb_matrix();
        const Eigen::MatrixXd K_xi = pfm->exchange_matrix(SPIN_ALPHA);
        const Eigen::MatrixXd G_xi = J_xi + K_xi;
        F_xi[i] = h_xi[i] + G_xi;
    }

    // second derivative of the density matrix
    Eigen::MatrixXd P_xy[3][3];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            Eigen::MatrixXd FxPy = F_xi[i] * P_xi[j];
            Eigen::MatrixXd FyPx = F_xi[j] * P_xi[i];

            Eigen::MatrixXd PxFy = P_xi[i] * F_xi[j];
            Eigen::MatrixXd PyFx = P_xi[j] * F_xi[i];

            Eigen::MatrixXd FxPySP = FxPy * SP;
            Eigen::MatrixXd FxPySPS = FxPySP * S;

            Eigen::MatrixXd FyPxSP = FyPx * SP;
            Eigen::MatrixXd FyPxSPS = FyPxSP * S;

            Eigen::MatrixXd SPS = SP * S;
            Eigen::MatrixXd SPSPyFx = SPS * PyFx;
            Eigen::MatrixXd SPSPxFy = SPS * PxFy;

            Eigen::MatrixXd SPxFy = S * PxFy;
            Eigen::MatrixXd SPxFyPS = SPxFy * PS;

            Eigen::MatrixXd SPyFx = S * PyFx;
            Eigen::MatrixXd SPyFxPS = SPyFx * PS;

            Eigen::MatrixXd SPFxPy = SP * FxPy;
            Eigen::MatrixXd SPFxPyS = SPFxPy * S;

            Eigen::MatrixXd SPFyPx = SP * FyPx;
            Eigen::MatrixXd SPFyPxS = SPFyPx * S;

            //                                 Eigen::MatrixXd hxy =
            //                                     prod(2 * P_xi[i],
            //                                     -mie.dipole_matrices()[j]);

            //                                 Eigen::MatrixXd hxyPS = prod(hxy, PS);
            //                                 Eigen::MatrixXd SPhxyPS = prod(SP,
            //                                 hxyPS); Eigen::MatrixXd SPhxy =
            //                                 prod(SP, hxy);

            const Eigen::MatrixXd B_xi =
                //-hxyPS - SPhxy + 2 * SPhxyPS // beyond dipole approximation
                -FxPySPS - SPSPyFx - FyPxSPS - SPSPxFy + SPxFyPS + SPFyPxS +
                SPyFxPS + SPFxPyS;

            Eigen::MatrixXd SPx = S * P_xi[i];
            Eigen::MatrixXd SPy = S * P_xi[j];
            Eigen::MatrixXd PSPx = P * SPx;
            Eigen::MatrixXd SPySP = SPy * SP;
            Eigen::MatrixXd PSPxSPySP = PSPx * SPySP;

            Eigen::MatrixXd PSPy = P * SPy;
            Eigen::MatrixXd SPxSP = SPx * SP;
            Eigen::MatrixXd PSPySPxSP = PSPy * SPxSP;
            Eigen::MatrixXd PxS = P_xi[i] * S;
            Eigen::MatrixXd PxSPy = PxS * P_xi[j];
            Eigen::MatrixXd PyS = P_xi[j] * S;
            Eigen::MatrixXd PySPx = PyS * P_xi[i];

            const Eigen::MatrixXd P_xy_oo = -PSPxSPySP - PSPySPxSP;
            const Eigen::MatrixXd P_xy_vv =
                P_xi[i] * SPy + P_xi[j] * SPx - PSPxSPySP - PSPySPxSP;

            const Eigen::MatrixXd P_xy_oovv = P_xy_oo + P_xy_vv;

            P_xy[i][j] = pdcphf.solve(B_xi, P_xy_oovv);
        }
    }

    for (int i = 0; i < 3; ++i) {
        Log::instance().write("asymetria1",
                              la::norm_inf(P_xi[i] - P_xi[i].transpose()));
    };

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            Log::instance().write("asymetria2",
                                  la::norm_inf(P_xy[i][j] - P_xy[i][j].transpose()));
        }
    }
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            Log::instance().write("asymetriaxy",
                                  la::norm_inf(P_xy[i][j] - P_xy[j][i]));
        }
    }

    Eigen::MatrixXd Q_xy[3][3] = {{-P_xy[0][0], -P_xy[0][1], -P_xy[0][2]},
                            {-P_xy[1][0], -P_xy[1][1], -P_xy[1][2]},
                            {-P_xy[2][0], -P_xy[2][1], -P_xy[2][2]}};

    // second derivatives of the Fock matrix
    Eigen::MatrixXd GP_xi2[3][3];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {

            pfm->set_density_matrix(P_xy[i][j], P_xy[i][j]);

            const Eigen::MatrixXd fake_J = pfm->coulomb_matrix();
            const Eigen::MatrixXd fake_K = pfm->exchange_matrix(SPIN_ALPHA);
            GP_xi2[i][j] = fake_J + fake_K;
        }
    }

    Eigen::MatrixXd alpha = Eigen::MatrixXd::Zero(3, 3);

    Logger::Section lt_mp2_section(Log::instance(), "lt-mp2");
    for (unsigned iii = 0; iii < quadrature.size(); iii++) {
        Logger::Section section(Log::instance(), "lt-mp2 iteration");

        double t = quadrature[iii].first;
        double w = quadrature[iii].second;

        Eigen::MatrixXd Pdn_x[3];
        Eigen::MatrixXd Pup_x[3];

        Eigen::MatrixXd Pdn_xy[3][3];
        Eigen::MatrixXd Pup_xy[3][3];

        {
            Logger::Section section(Log::instance(),
                                    "creating common matrices");
            //             m_X = X_density_matrix(C, no_occ,
            //                                    m_no_frozen,
            //                                    m_ef, t);
            //             m_Y = Y_density_matrix(C, no_occ,
            //                                    m_no_deleted,
            //                                    m_ef, t);

            const Eigen::MatrixXd tPF = t * PF;
            const Eigen::MatrixXd tQF = -t * QF;

            const Eigen::MatrixXd exp_tPF = exp(tPF);
            const Eigen::MatrixXd exp_tQF = exp(tQF);

            m_X = exp_tPF * P;

            Log::instance().write("m_X", m_X);

            m_Y = exp_tQF * Q;

            Log::instance().write("m_Y", m_Y);

            const Eigen::MatrixXd tPF_x[3] = {t * (P_xi[0] * F + P * F_xi[0]),
                                        t * (P_xi[1] * F + P * F_xi[1]),
                                        t * (P_xi[2] * F + P * F_xi[2])};

            const Eigen::MatrixXd exp_tPF_deriv[3] = {exp_deriv(tPF, tPF_x[0], 1e-6),
                                                exp_deriv(tPF, tPF_x[1], 1e-6),
                                                exp_deriv(tPF, tPF_x[2], 1e-6)};

            const Eigen::MatrixXd tQF_x[3] = {-t * (Q_xi[0] * F + Q * F_xi[0]),
                                        -t * (Q_xi[1] * F + Q * F_xi[1]),
                                        -t * (Q_xi[2] * F + Q * F_xi[2])};

            const Eigen::MatrixXd exp_tQF_deriv[3] = {exp_deriv(tQF, tQF_x[0], 1e-6),
                                                exp_deriv(tQF, tQF_x[1], 1e-6),
                                                exp_deriv(tQF, tQF_x[2], 1e-6)};

            for (int coord = 0; coord < 3; ++coord) {
                Pdn_x[coord] = exp_tPF_deriv[coord] * P + exp_tPF * P_xi[coord];
                Pup_x[coord] = exp_tQF_deriv[coord] * Q + exp_tQF * Q_xi[coord];
            }

            Log::instance().write("Pdn_x[0]", Pdn_x[0]);
            Log::instance().write("Pdn_x[1]", Pdn_x[1]);
            Log::instance().write("Pdn_x[2]", Pdn_x[2]);

            Log::instance().write("Pup_x[0]", Pup_x[0]);
            Log::instance().write("Pup_x[1]", Pup_x[1]);
            Log::instance().write("Pup_x[2]", Pup_x[2]);

            Eigen::MatrixXd tPF_xy[3][3];
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    tPF_xy[i][j] = t * (P_xy[i][j] * F + P_xi[i] * F_xi[j] +
                                        P_xi[j] * F_xi[i] + P * GP_xi2[i][j]);

            Eigen::MatrixXd exp_tPF_xy[3][3];
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)

                    exp_tPF_xy[i][j] =
                        exp_deriv2(tPF, tPF_x[i], tPF_x[j], tPF_xy[i][j], 1e-6);

            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    Pdn_xy[i][j] =
                        exp_tPF_xy[i][j] * P + exp_tPF_deriv[i] * P_xi[j] +
                        exp_tPF_deriv[j] * P_xi[i] + exp_tPF * P_xy[i][j];

            Log::instance().write("Pdn_xy[0][0]", Pdn_xy[0][0]);
            Log::instance().write("Pdn_xy[0][1]", Pdn_xy[0][1]);
            Log::instance().write("Pdn_xy[0][2]", Pdn_xy[0][2]);
            Log::instance().write("Pdn_xy[1][0]", Pdn_xy[1][0]);
            Log::instance().write("Pdn_xy[1][1]", Pdn_xy[1][1]);
            Log::instance().write("Pdn_xy[1][2]", Pdn_xy[1][2]);
            Log::instance().write("Pdn_xy[2][0]", Pdn_xy[2][0]);
            Log::instance().write("Pdn_xy[2][1]", Pdn_xy[2][1]);
            Log::instance().write("Pdn_xy[2][2]", Pdn_xy[2][2]);

            Eigen::MatrixXd tQF_xy[3][3];
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    tQF_xy[i][j] = -t * (Q_xy[i][j] * F + Q_xi[i] * F_xi[j] +
                                         Q_xi[j] * F_xi[i] + Q * GP_xi2[i][j]);

            Eigen::MatrixXd exp_tQF_xy[3][3];
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)

                    exp_tQF_xy[i][j] =
                        exp_deriv2(tQF, tQF_x[i], tQF_x[j], tQF_xy[i][j], 1e-6);

            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    Pup_xy[i][j] =
                        exp_tQF_xy[i][j] * Q + exp_tQF_deriv[i] * Q_xi[j] +
                        exp_tQF_deriv[j] * Q_xi[i] + exp_tQF * Q_xy[i][j];

            Log::instance().write("Pup_xy[0][0]", Pup_xy[0][0]);
            Log::instance().write("Pup_xy[0][1]", Pup_xy[0][1]);
            Log::instance().write("Pup_xy[0][2]", Pup_xy[0][2]);
            Log::instance().write("Pup_xy[1][0]", Pup_xy[1][0]);
            Log::instance().write("Pup_xy[1][1]", Pup_xy[1][1]);
            Log::instance().write("Pup_xy[1][2]", Pup_xy[1][2]);
            Log::instance().write("Pup_xy[2][0]", Pup_xy[2][0]);
            Log::instance().write("Pup_xy[2][1]", Pup_xy[2][1]);
            Log::instance().write("Pup_xy[2][2]", Pup_xy[2][2]);

            for (int i = 0; i < 3; ++i) {
                Log::instance().write("dnasymetria1",
                                      la::norm_inf(Pdn_x[i] - Pdn_x[i].transpose()));
            };

            for (int i = 0; i < 3; ++i) {
                Log::instance().write("upasymetria1",
                                      la::norm_inf(Pup_x[i] - Pup_x[i].transpose()));
            };

            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    Log::instance().write(
                        "dnasymetria2",
                        la::norm_inf(Pdn_xy[i][j] - Pdn_xy[i][j].transpose()));
                }
            }

            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    Log::instance().write(
                        "upasymetria2",
                        la::norm_inf(Pup_xy[i][j] - Pup_xy[i][j].transpose()));
                }
            }

            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    Log::instance().write(
                        "dnasymetriaxy",
                        la::norm_inf(Pdn_xy[i][j] - Pdn_xy[j][i]));
                }
            }

            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    Log::instance().write(
                        "upasymetriaxy",
                        la::norm_inf(Pup_xy[i][j] - Pup_xy[j][i]));
                }
            }

            la::resize(m_max_Y_sh, m_no_shells);

            for (std::size_t i = 0; i < m_no_shells; ++i) {
                const unsigned pf = m_first_contraction_in_shell[i];
                const unsigned ps = m_shell_sizes[i];
                double max_Y = 0;
                for (std::size_t j = pf; j < pf + ps; ++j)
                    for (std::size_t k = 0; k < m_n; ++k)
                        if (std::abs(m_Y(j, k)) > max_Y)
                            max_Y = std::abs(m_Y(j, k));
                m_max_Y_sh(i) = max_Y;
            }

            generate_BCD(m_X, m_Y);

            Log::instance().write("t", t);
            Log::instance().write("w", w);

            //            Log::instance().write("X matrix", m_X);
            //            Log::instance().write("Y matrix", m_Y);
            //             Log::instance().write("B matrix", m_B);
            //             Log::instance().write("C matrix", m_C);
            //             Log::instance().write("D matrix", m_D);

            for (std::size_t i = 0; i < m_no_shells; ++i) {
                const unsigned pf = m_first_contraction_in_shell[i];
                const unsigned ps = m_shell_sizes[i];

                for (std::size_t j = 0; j < m_no_shells; ++j) {
                    const unsigned qf = m_first_contraction_in_shell[j];
                    const unsigned qs = m_shell_sizes[j];

                    for (std::size_t a = 0; a < m_n; ++a)
                        for (std::size_t b = 0; b < m_n; ++b)
                            if (a >= pf && a < pf + ps && b >= qf &&
                                b < qf + qs) {
                                //  m_A(a, b) = m_A_sh(i, j);
                                m_B(a, b) = m_B_sh(i, j);
                                m_C(a, b) = m_C_sh(i, j);
                                m_D(a, b) = m_D_sh(i, j);
                            }
                }
            }

            matrices_max_elements();
        }

        std::vector<std::size_t> il;
        {
            Logger::Section section(Log::instance(), "building batches");

            il = split(memory_pool, m_n);
        }

        Log::instance().write("total_no_passes", int(il.size() - 1));

        Log::instance().write(
            "master_no_passes",
            int(std::ceil(double(il.size() - 1) / MPI::COMM_WORLD.Get_size())));

        double partial_e2_contrib = 0;

        Eigen::MatrixXd partial_Rup_contrib = Eigen::MatrixXd::Zero(m_n, m_n);

        Eigen::MatrixXd partial_Rdn_contrib = Eigen::MatrixXd::Zero(m_n, m_n);

        Eigen::MatrixXd partial_Rup_x_contrib[3] = {Eigen::MatrixXd::Zero(m_n, m_n),
                                              Eigen::MatrixXd::Zero(m_n, m_n),
                                              Eigen::MatrixXd::Zero(m_n, m_n)};

        Eigen::MatrixXd partial_Rdn_x_contrib[3] = {Eigen::MatrixXd::Zero(m_n, m_n),
                                              Eigen::MatrixXd::Zero(m_n, m_n),
                                              Eigen::MatrixXd::Zero(m_n, m_n)};

        {
            std::unique_ptr<Dispatcher> d =
                dispatcher(il.size() - 1, STATIC_DISPATCHING_ALGORITHM);

            while (Dispatcher::TaskInfo task_info = d->get_task()) {

                for (std::size_t p = task_info->first; p < task_info->second;
                     ++p) {

                    Logger::Section section(Log::instance(), "pass");
                    Log::instance().write("pass", int(p));

                    const std::size_t ib = il[p];
                    const std::size_t ie = il[p + 1];

                    Log::instance().write("ib", int(ib));
                    Log::instance().write("ie", int(ie));

                    {
                        Logger::Section section(
                            Log::instance(),
                            "creating local prescreening matrices");
                        make_local_matrices(ib, ie);
                    }

                    std::unique_ptr<Integrals> d2(new Integrals);

                    {
                        Logger::Section section(Log::instance(), "creating d2");
                        make_d2(ib, ie, *d2);
                    }

                    {
                        Logger::Section section(Log::instance(),
                                                "transforming d0 -> d2");
                        trans12(ib, ie, m_X, m_Y, *d2);
                    }

                    {
                        Logger::Section section(
                            Log::instance(),
                            "transforming d2 -> d4 and calculating partial "
                            "correction");

                        std::vector<bool> j_bool(m_n);
                        for (std::size_t i = 0; i < m_n; ++i)
                            j_bool[i] = false;

                        for (std::size_t i = ib; i < ie; ++i)
                            for (std::size_t j = 0; j < m_n; ++j)
                                if (m_eps <
                                    m_D(i, j) * m_max_D *
                                        (2 * m_A(i, j) * m_max_A +
                                         m_max_A_row(i) * m_max_A_row(j)))
                                    j_bool[j] = true;

                        std::vector<std::size_t> J;
                        for (std::size_t j = 0; j < m_n; ++j)
                            if (j_bool[j]) {
                                J.push_back(j);
                            }

                        const std::size_t microbatch_size = 16;

                        std::size_t no_microbatches =
                            J.size() / microbatch_size;
                        const std::size_t overhead = J.size() % microbatch_size;
                        if (overhead)
                            no_microbatches++;

                        std::size_t first = 0;

                        for (std::size_t i = 0; i < no_microbatches; ++i) {

                            std::size_t size;
                            if (i == no_microbatches - 1 && overhead) {
                                size = overhead;
                            } else {
                                size = microbatch_size;
                            }

                            std::unique_ptr<Integrals> partial_d3(
                                new Integrals);

                            {
                                Logger::Section section(Log::instance(),
                                                        "creating partial d3");
                                make_partial_d3(
                                    ib, ie, &J[first], size, *partial_d3);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "transforming d2 -> partial d3");
                                trans_partial_3(ib,
                                                ie,
                                                &J[first],
                                                size,
                                                m_X,
                                                *d2,
                                                *partial_d3);
                            }

                            std::unique_ptr<Integrals> partial_d3up(
                                new Integrals);

                            {
                                Logger::Section section(
                                    Log::instance(), "creating partial d3up");
                                make_partial_d3up(
                                    ib, ie, &J[first], size, *partial_d3up);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "transforming d2 -> partial d3up");
                                trans_partial_3up(ib,
                                                  ie,
                                                  &J[first],
                                                  size,
                                                  *d2,
                                                  *partial_d3up);
                            }

                            std::unique_ptr<Integrals> partial_d4(
                                new Integrals);

                            {
                                Logger::Section section(Log::instance(),
                                                        "creating partial d4");
                                make_partial_d4(
                                    ib, ie, &J[first], size, *partial_d4);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "transforming partial d3 -> partial d4");
                                trans_partial_4(ib,
                                                ie,
                                                &J[first],
                                                size,
                                                m_Y,
                                                *partial_d3,
                                                *partial_d4);
                            }

                            std::unique_ptr<Integrals> partial_d4up(
                                new Integrals);

                            {
                                Logger::Section section(
                                    Log::instance(), "creating partial d4up");
                                make_partial_d4up(
                                    ib, ie, &J[first], size, *partial_d4up);
                            }

                            {
                                Logger::Section section(Log::instance(),
                                                        "transforming partial "
                                                        "d3up -> partial d4up");
                                trans_partial_4(ib,
                                                ie,
                                                &J[first],
                                                size,
                                                m_Y,
                                                *partial_d3up,
                                                *partial_d4up);
                            }

                            std::unique_ptr<Integrals> partial_d5up(
                                new Integrals);

                            {
                                Logger::Section section(Log::instance(),
                                                        "creating partial d5");
                                make_partial_d5up(
                                    ib, ie, &J[first], size, *partial_d5up);
                            }

                            {
                                Logger::Section section(Log::instance(),
                                                        "transforming partial "
                                                        "d4up -> partial d5up");
                                trans_partial_5up(ib,
                                                  ie,
                                                  &J[first],
                                                  size,
                                                  *partial_d4up,
                                                  *partial_d5up);
                            }

                            partial_d3up.reset(0);

                            std::unique_ptr<Integrals> partial_d4dn(
                                new Integrals);

                            {
                                Logger::Section section(
                                    Log::instance(), "creating partial d4dn");
                                make_partial_d4dn(
                                    ib, ie, &J[first], size, *partial_d4dn);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "transforming partial d3 -> partial d4dn");
                                trans_partial_4dn(ib,
                                                  ie,
                                                  &J[first],
                                                  size,
                                                  *partial_d3,
                                                  *partial_d4dn);
                            }

                            partial_d3.reset(0);

                            std::unique_ptr<Integrals_sh> partial_d_sh;
                            partial_d_sh.reset(new Integrals_sh);
                            {
                                Logger::Section section(
                                    Log::instance(), "creating partial d_sh");
                                make_partial_d_sh(*partial_d_sh, *partial_d4);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "calculating partial energy contribution");
                                partial_e2_contrib -=
                                    energy_partial_contribution(*partial_d_sh,
                                                                *partial_d4) *
                                    w;
                            }

                            partial_d_sh.reset(new Integrals_sh);
                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "creating partial d_sh_up");
                                make_partial_d_sh_up(*partial_d_sh,
                                                     *partial_d4up);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "calculating partial Rup contribution");
                                partial_Rup_contrib -=
                                    Rup_partial_contribution(*partial_d_sh,
                                                             *partial_d5up) *
                                    w;
                            }

                            partial_d_sh.reset(new Integrals_sh);
                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "creating partial d_sh_dn");
                                make_partial_d_sh_dn(*partial_d_sh,
                                                     *partial_d4dn);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "calculating partial Rdn contribution");
                                partial_Rdn_contrib -=
                                    Rdn_partial_contribution(*partial_d_sh,
                                                             *partial_d4dn) *
                                    w;
                            }

                            first += microbatch_size;
                        } // microbatch
                    }     // d2->d4

                    /////////////<<<<<<<<<<<<<<<<<<<<<
                    for (int coord = 0; coord < 3; ++coord) {
                        Logger::Section section(
                            Log::instance(),
                            "transforming d2 -> d4 and calculating partial "
                            "correction");

                        std::vector<bool> j_bool(m_n);
                        for (std::size_t i = 0; i < m_n; ++i)
                            j_bool[i] = false;

                        for (std::size_t i = ib; i < ie; ++i)
                            for (std::size_t j = 0; j < m_n; ++j)
                                if (m_eps <
                                    m_D(i, j) * m_max_D *
                                        (2 * m_A(i, j) * m_max_A +
                                         m_max_A_row(i) * m_max_A_row(j)))
                                    j_bool[j] = true;

                        std::vector<std::size_t> J;
                        for (std::size_t j = 0; j < m_n; ++j)
                            if (j_bool[j]) {
                                J.push_back(j);
                            }

                        const std::size_t microbatch_size = 16;

                        std::size_t no_microbatches =
                            J.size() / microbatch_size;
                        const std::size_t overhead = J.size() % microbatch_size;
                        if (overhead)
                            no_microbatches++;

                        std::size_t first = 0;

                        for (std::size_t i = 0; i < no_microbatches; ++i) {

                            std::size_t size;
                            if (i == no_microbatches - 1 && overhead) {
                                size = overhead;
                            } else {
                                size = microbatch_size;
                            }

                            std::unique_ptr<Integrals> partial_d3(
                                new Integrals);

                            {
                                Logger::Section section(Log::instance(),
                                                        "creating partial d3");
                                make_partial_d3(
                                    ib, ie, &J[first], size, *partial_d3);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "transforming d2 -> partial d3");
                                trans_partial_3(ib,
                                                ie,
                                                &J[first],
                                                size,
                                                Pdn_x[coord],
                                                *d2,
                                                *partial_d3);
                            }

                            std::unique_ptr<Integrals> partial_d3up(
                                new Integrals);

                            {
                                Logger::Section section(
                                    Log::instance(), "creating partial d3up");
                                make_partial_d3up(
                                    ib, ie, &J[first], size, *partial_d3up);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "transforming d2 -> partial d3up");
                                trans_partial_3up(ib,
                                                  ie,
                                                  &J[first],
                                                  size,
                                                  *d2,
                                                  *partial_d3up);
                            }

                            std::unique_ptr<Integrals> partial_d4(
                                new Integrals);

                            {
                                Logger::Section section(Log::instance(),
                                                        "creating partial d4");
                                make_partial_d4(
                                    ib, ie, &J[first], size, *partial_d4);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "transforming partial d3 -> partial d4");
                                trans_partial_4(ib,
                                                ie,
                                                &J[first],
                                                size,
                                                Pup_x[coord],
                                                *partial_d3,
                                                *partial_d4);
                            }

                            std::unique_ptr<Integrals> partial_d4up(
                                new Integrals);

                            {
                                Logger::Section section(
                                    Log::instance(), "creating partial d4up");
                                make_partial_d4up(
                                    ib, ie, &J[first], size, *partial_d4up);
                            }

                            {
                                Logger::Section section(Log::instance(),
                                                        "transforming partial "
                                                        "d3up -> partial d4up");
                                trans_partial_4(ib,
                                                ie,
                                                &J[first],
                                                size,
                                                Pup_x[coord],
                                                *partial_d3up,
                                                *partial_d4up);
                            }

                            std::unique_ptr<Integrals> partial_d5up(
                                new Integrals);

                            {
                                Logger::Section section(Log::instance(),
                                                        "creating partial d5");
                                make_partial_d5up(
                                    ib, ie, &J[first], size, *partial_d5up);
                            }

                            {
                                Logger::Section section(Log::instance(),
                                                        "transforming partial "
                                                        "d4up -> partial d5up");
                                trans_partial_5up(ib,
                                                  ie,
                                                  &J[first],
                                                  size,
                                                  *partial_d4up,
                                                  *partial_d5up);
                            }

                            partial_d3up.reset(0);

                            std::unique_ptr<Integrals> partial_d4dn(
                                new Integrals);

                            {
                                Logger::Section section(
                                    Log::instance(), "creating partial d4dn");
                                make_partial_d4dn(
                                    ib, ie, &J[first], size, *partial_d4dn);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "transforming partial d3 -> partial d4dn");
                                trans_partial_4dn(ib,
                                                  ie,
                                                  &J[first],
                                                  size,
                                                  *partial_d3,
                                                  *partial_d4dn);
                            }

                            partial_d3.reset(0);

                            std::unique_ptr<Integrals_sh> partial_d_sh;
                            partial_d_sh.reset(new Integrals_sh);
                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "creating partial d_sh_up");
                                make_partial_d_sh_up(*partial_d_sh,
                                                     *partial_d4up);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "calculating partial Rup contribution");
                                partial_Rup_x_contrib[coord] -=
                                    Rup_partial_contribution(*partial_d_sh,
                                                             *partial_d5up) *
                                    w;
                            }

                            partial_d_sh.reset(new Integrals_sh);
                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "creating partial d_sh_dn");
                                make_partial_d_sh_dn(*partial_d_sh,
                                                     *partial_d4dn);
                            }

                            {
                                Logger::Section section(
                                    Log::instance(),
                                    "calculating partial Rdn contribution");
                                partial_Rdn_x_contrib[coord] -=
                                    Rdn_partial_contribution(*partial_d_sh,
                                                             *partial_d4dn) *
                                    w;
                            }

                            first += microbatch_size;
                        } // microbatch
                    }     // d2->d4

                    ///////////////////////////////////////////////////////////<<<<<<<<<<

                    for (int coord = 0; coord < 3; ++coord) {
                        d2.reset(new Integrals);

                        {
                            Logger::Section section(Log::instance(),
                                                    "creating d2");
                            make_d2(ib, ie, *d2);
                        }

                        {
                            Logger::Section section(Log::instance(),
                                                    "transforming d0 -> d2");
                            trans12(ib, ie, Pdn_x[coord], m_Y, *d2);
                        }

                        {
                            Logger::Section section(
                                Log::instance(),
                                "transforming d2 -> d4 and calculating partial "
                                "correction");

                            std::vector<bool> j_bool(m_n);
                            for (std::size_t i = 0; i < m_n; ++i)
                                j_bool[i] = false;

                            for (std::size_t i = ib; i < ie; ++i)
                                for (std::size_t j = 0; j < m_n; ++j)
                                    if (m_eps <
                                        m_D(i, j) * m_max_D *
                                            (2 * m_A(i, j) * m_max_A +
                                             m_max_A_row(i) * m_max_A_row(j)))
                                        j_bool[j] = true;

                            std::vector<std::size_t> J;
                            for (std::size_t j = 0; j < m_n; ++j)
                                if (j_bool[j]) {
                                    J.push_back(j);
                                }

                            const std::size_t microbatch_size = 16;

                            std::size_t no_microbatches =
                                J.size() / microbatch_size;
                            const std::size_t overhead =
                                J.size() % microbatch_size;
                            if (overhead)
                                no_microbatches++;

                            std::size_t first = 0;

                            for (std::size_t i = 0; i < no_microbatches; ++i) {

                                std::size_t size;
                                if (i == no_microbatches - 1 && overhead) {
                                    size = overhead;
                                } else {
                                    size = microbatch_size;
                                }

                                std::unique_ptr<Integrals> partial_d3(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(), "creating partial d3");
                                    make_partial_d3(
                                        ib, ie, &J[first], size, *partial_d3);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming d2 -> partial d3");
                                    trans_partial_3(ib,
                                                    ie,
                                                    &J[first],
                                                    size,
                                                    m_X,
                                                    *d2,
                                                    *partial_d3);
                                }

                                std::unique_ptr<Integrals> partial_d3up(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d3up");
                                    make_partial_d3up(
                                        ib, ie, &J[first], size, *partial_d3up);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming d2 -> partial d3up");
                                    trans_partial_3up(ib,
                                                      ie,
                                                      &J[first],
                                                      size,
                                                      *d2,
                                                      *partial_d3up);
                                }

                                std::unique_ptr<Integrals> partial_d4up(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d4up");
                                    make_partial_d4up(
                                        ib, ie, &J[first], size, *partial_d4up);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming partial d3up -> partial "
                                        "d4up");
                                    trans_partial_4(ib,
                                                    ie,
                                                    &J[first],
                                                    size,
                                                    m_Y,
                                                    *partial_d3up,
                                                    *partial_d4up);
                                }

                                std::unique_ptr<Integrals> partial_d5up(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(), "creating partial d5");
                                    make_partial_d5up(
                                        ib, ie, &J[first], size, *partial_d5up);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming partial d4up -> partial "
                                        "d5up");
                                    trans_partial_5up(ib,
                                                      ie,
                                                      &J[first],
                                                      size,
                                                      *partial_d4up,
                                                      *partial_d5up);
                                }

                                partial_d3up.reset(0);

                                std::unique_ptr<Integrals> partial_d4dn(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d4dn");
                                    make_partial_d4dn(
                                        ib, ie, &J[first], size, *partial_d4dn);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming partial d3 -> partial "
                                        "d4dn");
                                    trans_partial_4dn(ib,
                                                      ie,
                                                      &J[first],
                                                      size,
                                                      *partial_d3,
                                                      *partial_d4dn);
                                }

                                partial_d3.reset(0);

                                std::unique_ptr<Integrals_sh> partial_d_sh;

                                partial_d_sh.reset(new Integrals_sh);
                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d_sh_up");
                                    make_partial_d_sh_up(*partial_d_sh,
                                                         *partial_d4up);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "calculating partial Rup contribution");
                                    partial_Rup_x_contrib[coord] -=
                                        Rup_partial_contribution(
                                            *partial_d_sh, *partial_d5up) *
                                        w;
                                }

                                partial_d_sh.reset(new Integrals_sh);
                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d_sh_dn");
                                    make_partial_d_sh_dn(*partial_d_sh,
                                                         *partial_d4dn);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "calculating partial Rdn contribution");
                                    partial_Rdn_x_contrib[coord] -=
                                        Rdn_partial_contribution(
                                            *partial_d_sh, *partial_d4dn) *
                                        w;
                                }

                                first += microbatch_size;
                            } // microbatch
                        }     // d2->d4
                    }         // coord

                    for (int coord = 0; coord < 3; ++coord) {
                        d2.reset(new Integrals);

                        {
                            Logger::Section section(Log::instance(),
                                                    "creating d2");
                            make_d2(ib, ie, *d2);
                        }

                        {
                            Logger::Section section(Log::instance(),
                                                    "transforming d0 -> d2");
                            trans12(ib, ie, m_X, Pup_x[coord], *d2);
                        }

                        {
                            Logger::Section section(
                                Log::instance(),
                                "transforming d2 -> d4 and calculating partial "
                                "correction");

                            std::vector<bool> j_bool(m_n);
                            for (std::size_t i = 0; i < m_n; ++i)
                                j_bool[i] = false;

                            for (std::size_t i = ib; i < ie; ++i)
                                for (std::size_t j = 0; j < m_n; ++j)
                                    if (m_eps <
                                        m_D(i, j) * m_max_D *
                                            (2 * m_A(i, j) * m_max_A +
                                             m_max_A_row(i) * m_max_A_row(j)))
                                        j_bool[j] = true;

                            std::vector<std::size_t> J;
                            for (std::size_t j = 0; j < m_n; ++j)
                                if (j_bool[j]) {
                                    J.push_back(j);
                                }

                            const std::size_t microbatch_size = 16;

                            std::size_t no_microbatches =
                                J.size() / microbatch_size;
                            const std::size_t overhead =
                                J.size() % microbatch_size;
                            if (overhead)
                                no_microbatches++;

                            std::size_t first = 0;

                            for (std::size_t i = 0; i < no_microbatches; ++i) {

                                std::size_t size;
                                if (i == no_microbatches - 1 && overhead) {
                                    size = overhead;
                                } else {
                                    size = microbatch_size;
                                }

                                std::unique_ptr<Integrals> partial_d3(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(), "creating partial d3");
                                    make_partial_d3(
                                        ib, ie, &J[first], size, *partial_d3);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming d2 -> partial d3");
                                    trans_partial_3(ib,
                                                    ie,
                                                    &J[first],
                                                    size,
                                                    m_X,
                                                    *d2,
                                                    *partial_d3);
                                }

                                std::unique_ptr<Integrals> partial_d3up(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d3up");
                                    make_partial_d3up(
                                        ib, ie, &J[first], size, *partial_d3up);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming d2 -> partial d3up");
                                    trans_partial_3up(ib,
                                                      ie,
                                                      &J[first],
                                                      size,
                                                      *d2,
                                                      *partial_d3up);
                                }

                                std::unique_ptr<Integrals> partial_d4up(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d4up");
                                    make_partial_d4up(
                                        ib, ie, &J[first], size, *partial_d4up);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming partial d3up -> partial "
                                        "d4up");
                                    trans_partial_4(ib,
                                                    ie,
                                                    &J[first],
                                                    size,
                                                    m_Y,
                                                    *partial_d3up,
                                                    *partial_d4up);
                                }

                                std::unique_ptr<Integrals> partial_d5up(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(), "creating partial d5");
                                    make_partial_d5up(
                                        ib, ie, &J[first], size, *partial_d5up);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming partial d4up -> partial "
                                        "d5up");
                                    trans_partial_5up(ib,
                                                      ie,
                                                      &J[first],
                                                      size,
                                                      *partial_d4up,
                                                      *partial_d5up);
                                }

                                partial_d3up.reset(0);

                                std::unique_ptr<Integrals> partial_d4dn(
                                    new Integrals);

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d4dn");
                                    make_partial_d4dn(
                                        ib, ie, &J[first], size, *partial_d4dn);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "transforming partial d3 -> partial "
                                        "d4dn");
                                    trans_partial_4dn(ib,
                                                      ie,
                                                      &J[first],
                                                      size,
                                                      *partial_d3,
                                                      *partial_d4dn);
                                }

                                partial_d3.reset(0);

                                std::unique_ptr<Integrals_sh> partial_d_sh;

                                partial_d_sh.reset(new Integrals_sh);
                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d_sh_up");
                                    make_partial_d_sh_up(*partial_d_sh,
                                                         *partial_d4up);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "calculating partial Rup contribution");
                                    partial_Rup_x_contrib[coord] -=
                                        Rup_partial_contribution(
                                            *partial_d_sh, *partial_d5up) *
                                        w;
                                }

                                partial_d_sh.reset(new Integrals_sh);
                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "creating partial d_sh_dn");
                                    make_partial_d_sh_dn(*partial_d_sh,
                                                         *partial_d4dn);
                                }

                                {
                                    Logger::Section section(
                                        Log::instance(),
                                        "calculating partial Rdn contribution");
                                    partial_Rdn_x_contrib[coord] -=
                                        Rdn_partial_contribution(
                                            *partial_d_sh, *partial_d4dn) *
                                        w;
                                }

                                first += microbatch_size;
                            } // microbatch
                        }     // d2->d4
                    }         // coord
                              /////////////>>>>>>>>>>>>>>>>>>>>>

                } // pass
            }     // task
        }         // parallel

        double e2_contrib = 0;

        MPI::COMM_WORLD.Allreduce(
            &partial_e2_contrib, &e2_contrib, 1, MPI::DOUBLE, MPI::SUM);
        m_e2 += e2_contrib;

        Log::instance().write("partial MP2 energy", m_e2);

        Eigen::MatrixXd Rup_contrib = Eigen::MatrixXd::Zero(m_n, m_n);

        MPI::COMM_WORLD.Allreduce(&(partial_Rup_contrib(0, 0)),
                                  &(Rup_contrib(0, 0)),
                                  m_n * m_n,
                                  MPI::DOUBLE,
                                  MPI::SUM);

        Eigen::MatrixXd Rdn_contrib = Eigen::MatrixXd::Zero(m_n, m_n);

        MPI::COMM_WORLD.Allreduce(&(partial_Rdn_contrib(0, 0)),
                                  &(Rdn_contrib(0, 0)),
                                  m_n * m_n,
                                  MPI::DOUBLE,
                                  MPI::SUM);

        double e2_u = 0;
        for (std::size_t k = 0; k < m_n; ++k)
            for (std::size_t kp = 0; kp < m_n; ++kp)
                e2_u += m_X(k, kp) * Rup_contrib(kp, k);

        double e2_d = 0;
        for (std::size_t l = 0; l < m_n; ++l)
            for (std::size_t lp = 0; lp < m_n; ++lp)
                e2_d += m_Y(l, lp) * Rdn_contrib(lp, l);

        Log::instance().write("e2c", e2_contrib);
        Log::instance().write("e2u", e2_u);
        Log::instance().write("e2d", e2_d);

        const Eigen::MatrixXd Y1_up_contrib = P_xi_series(P, F, Rup_contrib, t);
        // create_Y1(P, t, Rup_contrib);
        const Eigen::MatrixXd Y1_dn_contrib = P_xi_series(Q, F, Rdn_contrib, -t);
        // create_Y1(Q, -t, Rdn_contrib);
        const Eigen::MatrixXd Y2_up_contrib = F_xi_series(P, F, Rup_contrib, t);
        // create_Y2(P, t, Rup_contrib);
        const Eigen::MatrixXd Y2_dn_contrib = F_xi_series(Q, F, Rdn_contrib, -t);
        // create_Y2(m_Q, -t, Rdn_contrib);

        const Eigen::MatrixXd tPF = t * PF;
        const Eigen::MatrixXd tQF = t * QF;

        const Eigen::MatrixXd fake_P = Y2_up_contrib + Y2_dn_contrib;

        pfm->set_density_matrix(fake_P, fake_P);

        const Eigen::MatrixXd fake_J = pfm->coulomb_matrix();
        const Eigen::MatrixXd fake_K = pfm->exchange_matrix(SPIN_ALPHA);
        const Eigen::MatrixXd fake_F = fake_J + fake_K;

        const Eigen::MatrixXd cal_P_contrib = Y1_up_contrib - Y1_dn_contrib + fake_F +
                                        Rup_contrib * exp(tPF) -
                                        Rdn_contrib * exp(-tQF);

        const Eigen::MatrixXd cal_F_contrib = Y2_up_contrib + Y2_dn_contrib;

        cal_F += cal_F_contrib;
        cal_P += cal_P_contrib;

        Eigen::MatrixXd Rup_x_contrib[3] = {
            Eigen::MatrixXd(m_n, m_n), Eigen::MatrixXd(m_n, m_n), Eigen::MatrixXd(m_n, m_n)};

        for (int coord = 0; coord < 3; ++coord)
            MPI::COMM_WORLD.Allreduce(&(partial_Rup_x_contrib[coord](0, 0)),
                                      &(Rup_x_contrib[coord](0, 0)),
                                      m_n * m_n,
                                      MPI::DOUBLE,
                                      MPI::SUM);

        Eigen::MatrixXd Rdn_x_contrib[3] = {
            Eigen::MatrixXd(m_n, m_n), Eigen::MatrixXd(m_n, m_n), Eigen::MatrixXd(m_n, m_n)};

        for (int coord = 0; coord < 3; ++coord)
            MPI::COMM_WORLD.Allreduce(&(partial_Rdn_x_contrib[coord](0, 0)),
                                      &(Rdn_x_contrib[coord](0, 0)),
                                      m_n * m_n,
                                      MPI::DOUBLE,
                                      MPI::SUM);

        Eigen::MatrixXd alpha_contrib = Eigen::MatrixXd::Zero(3, 3);

        for (int i = 0; i < 3; ++i) {
            Log::instance().write(
                "Rup_x_contrib[i]",
                la::norm_inf(Rup_x_contrib[i] - Rup_x_contrib[i].transpose()));
        }

        for (int i = 0; i < 3; ++i) {
            Log::instance().write(
                "Rdn_x_contrib[i]",
                la::norm_inf(Rdn_x_contrib[i] - Rdn_x_contrib[i].transpose()));
        }

        for (int i = 0; i < 3; ++i) {
            Log::instance().write("Pdn_x[i]", Pdn_x[i]);
        }

        for (int i = 0; i < 3; ++i) {
            Log::instance().write("Pup_x[i]", Pup_x[i]);
        }

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                alpha_contrib(i, j) = 2 * ((Rup_contrib * Pdn_xy[i][j]).trace() +
                                           (Rdn_contrib * Pup_xy[i][j]).trace() +
                                           (Rup_x_contrib[i] * Pdn_x[j]).trace() +
                                           (Rdn_x_contrib[i] * Pup_x[j]).trace());
            }
        }

        Log::instance().write("alpha_contrib", alpha_contrib);

        alpha += alpha_contrib;

    } // quadrature point

    Log::instance().write("Polarizability", alpha);

    Log::instance().write("MP2 energy correction", m_e2);

    DCPHF dcphf(system, two_e_int_eng_factory->make(system), S, P, F, 1e-6);

    Eigen::VectorXd e_xi = Eigen::VectorXd::Zero(3);

    const Eigen::MatrixXd Z = dcphf.solve(cal_P);

    for (int i = 0; i < 3; ++i) {
        const Eigen::MatrixXd& F_xi = -mie.dipole_matrices()[i];

        const Eigen::MatrixXd F_xiPS = F_xi * PS;

        // Apparently incorrect formula from
        // schweizer2008:mp2_energy_gradients
        // const Eigen::MatrixXd B_xi =
        //    -F_xiPS - prod(PS, F_xi) - prod(SP, F_xiPS);

        // So we use formula from
        // ochsenfeld1997:reformulation_coupled_perturbed
        // instead

        const Eigen::MatrixXd B_xi = -F_xiPS - SP * F_xi + 2 * SP * F_xiPS;

        const Eigen::MatrixXd ZtB_xi = Z.transpose() * B_xi;

        e_xi(i) = 2 * ZtB_xi.trace() + 2 * (cal_F * F_xi).trace();
    }

    Log::instance().write("e_xi", e_xi);

    for (int i = 0; i < 3; ++i) {
        const Eigen::MatrixXd F_xi = -mie.dipole_matrices()[i];

        const Eigen::MatrixXd F_xiPS = F_xi * PS;

        const Eigen::MatrixXd B_xi = -F_xiPS - SP * F_xi + 2 * SP * F_xiPS;

        const Eigen::MatrixXd P_xi = dcphf.solve(B_xi);

        e_xi(i) = 2 * (cal_P * P_xi).trace() + 2 * (cal_F * F_xi).trace();
    }

    Log::instance().write("pe_xi", e_xi);

    Log::instance().write("mp2alpha", alpha);
}

unsigned long long RHF_LT_AO_MP2_EFieldHessian::subd2_size(std::size_t ib,
                                                           std::size_t ie)
{
    unsigned long long s = 0;

    Eigen::MatrixXd AD2 = Eigen::MatrixXd::Zero(ie - ib, m_n);
    for (std::size_t i = ib; i < ie; ++i)
        for (std::size_t j = 0; j < m_n; ++j)
            AD2(i - ib, j) = 2 * m_A(i, j) * m_D(i, j);

    Eigen::VectorXd maxAD2 = Eigen::VectorXd::Zero(ie - ib);
    for (std::size_t i = ib; i < ie; ++i)
        maxAD2(i - ib) = 2 * m_max_A_row(i) * m_max_D_row(i);

    {
        std::unique_ptr<Dispatcher> d = dispatcher(m_n);

        while (Dispatcher::TaskInfo task_info = d->get_task()) {

            for (std::size_t l = task_info->first; l < task_info->second; ++l) {

                std::size_t l2size = 0;

                for (std::size_t k = 0; k <= l; ++k) {
                    const double pr0 =
                        m_max_D * m_A(k, l) *
                        std::max(2 * m_max_A * m_D(k, l) +
                                     m_max_C_col(l) * m_max_B_row(k),
                                 2 * m_max_A * m_D(l, k) +
                                     m_max_C_col(k) * m_max_B_row(l));
                    if (m_eps < pr0)
                        m_indices_buf2[l2size++] = k;
                }

                if (!l2size)
                    continue;

                s += 3 * sizeof(void*&) + l2size * (sizeof(std::size_t) +
                                                    sizeof(Integrals::Level3*));

                for (std::size_t ki = 0; ki < l2size; ++ki) {
                    const std::size_t k = m_indices_buf2[ki];

                    const double Akl = m_A(k, l);
                    const double AklDlk = Akl * m_D(l, k);
                    const double AklDkl = Akl * m_D(k, l);
                    const double maxBkAkl = m_max_B_row(k) * Akl;
                    const double maxBlAkl = m_max_B_row(l) * Akl;
                    const double* maxAD2ip = &maxAD2(0);
                    const double* maxDip = &m_max_D_row(ib);

                    std::size_t l3size = 0;
                    for (std::size_t i = ib; i < ie; ++i) {
                        const double maxAD2i = *maxAD2ip++;
                        const double maxDi = *maxDip++;
                        if (m_eps < std::max(maxAD2i * AklDkl +
                                                 maxBkAkl * maxDi * m_C(i, l),
                                             maxAD2i * AklDlk +
                                                 maxBlAkl * maxDi * m_C(i, k)))
                            m_indices_buf3[l3size++] = i;
                    }

                    if (!l3size) {
                        continue;
                    }

                    s += 3 * sizeof(void*) +
                         l3size *
                             (sizeof(std::size_t) + sizeof(Integrals::Level4*));

                    for (std::size_t ii = 0; ii < l3size; ++ii) {

                        const std::size_t i = m_indices_buf3[ii];

                        std::size_t l4size = 0;
                        const double* Di = &m_D(i, 0);
                        const double Cil = m_C(i, l);
                        const double Cik = m_C(i, k);
                        const double* Bk = &m_B(k, 0);
                        const double* Bl = &m_B(l, 0);
                        const double* AD2i = &AD2(i - ib, 0);
                        const double AklCil = Akl * Cil;
                        const double AklCik = Akl * Cik;

                        for (std::size_t j = 0; j < m_n; ++j) {
                            const double AD2ij = AD2i[j];
                            const double Dij = Di[j];
                            if (m_eps <
                                std::max(AD2ij * AklDkl + Dij * AklCil * Bk[j],
                                         AD2ij * AklDlk + Dij * AklCik * Bl[j]))
                                m_indices_buf4[l4size++] = j;
                        }

                        if (l4size)
                            s +=
                                sizeof(std::size_t) + sizeof(std::size_t*) +
                                sizeof(double*) +
                                l4size * (sizeof(std::size_t) + sizeof(double));
                    }
                }
            }
        }
    }

    //     unsigned long long t;

    //     MPI::COMM_WORLD.Allreduce(&s, &t, 1, MPI::UNSIGNED_LONG_LONG,
    //     MPI::SUM);

    //     return t;

    double t;

    double ss = s;

    MPI::COMM_WORLD.Allreduce(&ss, &t, 1, MPI::DOUBLE, MPI::SUM);

    return (unsigned long long)t;
}

void RHF_LT_AO_MP2_EFieldHessian::trans12(std::size_t ib,
                                          std::size_t ie,
                                          const Eigen::MatrixXd X,
                                          const Eigen::MatrixXd Y,
                                          Integrals& d2)
{
    m_requests.clear();
    double* buf_ptr = m_buf.data();

    Eigen::MatrixXd BC2 = Eigen::MatrixXd::Zero(ie - ib, m_n);
    for (std::size_t i = ib; i < ie; ++i)
        for (std::size_t j = 0; j < m_n; ++j)
            BC2(i - ib, j) = 2 * m_B(i, j) * m_C(i, j);

    const ShellPairIndexGenerator a_begin(m_no_shells);
    const ShellPairIndexGenerator a_end = a_begin.make_end();

    for (ShellPairIndexGenerator a = a_begin; a != a_end; ++a) {
        const std::size_t r = (*a)[0];
        const std::size_t s = (*a)[1];

        if (m_eps >= m_A_sh(r, s) * m_max_A *
                         std::max(2 * m_max_D * m_D_sh(r, s) +
                                      m_max_D_col_local(s) * m_max_D_row(r),
                                  2 * m_max_D * m_D_sh(s, r) +
                                      m_max_D_col_local(r) * m_max_D_row(s)))
            continue;

        const std::size_t rs = m_shell_sizes[r];
        const std::size_t ss = m_shell_sizes[s];
        const std::size_t rf = m_first_contraction_in_shell[r];
        const std::size_t sf = m_first_contraction_in_shell[s];

        std::vector<Integrals::Level4*> partial_d1(rs * ss * m_n);

        bool rs_significant = false;

        for (std::size_t ll = 0; ll < ss; ++ll)
            for (std::size_t kk = 0; kk < rs && kk + rf <= ll + sf; ++kk) {
                const std::size_t l = ll + sf;
                const std::size_t k = kk + rf;

                const double AklDkl = m_A(k, l) * m_D(k, l);
                const double AklDlk = m_A(k, l) * m_D(l, k);

                for (std::size_t j = 0; j < m_n; ++j) {

                    const double AklDkj = m_A(k, l) * m_D(k, j);
                    const double AklDlj = m_A(k, l) * m_D(l, j);

                    std::size_t l4size = 0;
                    for (std::size_t i = ib; i < ie; ++i) {

                        const double BC2ij = BC2(i - ib, j);
                        const double Bij = m_B(i, j);

                        if (m_eps <
                            std::max(BC2ij * AklDkl + m_C(i, l) * AklDkj * Bij,
                                     BC2ij * AklDlk + m_C(i, k) * AklDlj * Bij))
                            m_indices_buf4[l4size++] = i;
                    }

                    if (l4size) {
                        rs_significant = true;
                        Integrals::Level4* l4 = new Integrals::Level4(l4size);
                        partial_d1[ll * rs * m_n + kk * m_n + j] = l4;
                        std::memcpy(l4->indices,
                                    m_indices_buf4.get(),
                                    l4size * sizeof(std::size_t));
                    }
                }
            }

        if (!rs_significant)
            continue;

        const ShellPairIndexGenerator b_begin(m_no_shells);
        const ShellPairIndexGenerator b_end = b_begin.make_end();

        for (ShellPairIndexGenerator b = b_begin; b != b_end; ++b) {
            const std::size_t p = (*b)[0];
            const std::size_t q = (*b)[1];

            const double max_XY_sh = std::max(m_X_local_sh(p) * m_max_Y_sh(q),
                                              m_X_local_sh(q) * m_max_Y_sh(p));

            if (m_eps < max_XY_sh * m_A_sh(p, q) * m_A_sh(r, s)) {

                const double D_s1 =
                    std::max(2 * m_D_sh_local(p, q) * m_D_sh(r, s) +
                                 m_D_sh_local(p, s) * m_D_sh(r, q),
                             2 * m_D_sh_local(p, q) * m_D_sh(s, r) +
                                 m_D_sh_local(p, r) * m_D_sh(s, q));

                const double D_s2 =
                    std::max(2 * m_D_sh_local(q, p) * m_D_sh(r, s) +
                                 m_D_sh_local(q, s) * m_D_sh(r, p),
                             2 * m_D_sh_local(q, p) * m_D_sh(s, r) +
                                 m_D_sh_local(q, r) * m_D_sh(s, p));

                const double D_s = std::max(D_s1, D_s2);

                ShellQuartetIndex sqi = {{static_cast<unsigned>(p),
                                          static_cast<unsigned>(q),
                                          static_cast<unsigned>(r),
                                          static_cast<unsigned>(s)}};

                if (m_schwartz.max_integral(sqi) * D_s >= m_eps) {
                    const TwoElectronIntegralEngine::Request request = {
                        sqi, false, buf_ptr};
                    m_requests.push_back(request);

                    buf_ptr += m_shell_sizes[sqi[0]] * m_shell_sizes[sqi[1]] *
                               m_shell_sizes[sqi[2]] * m_shell_sizes[sqi[3]];
                }
            }

            const std::size_t no_requests = m_requests.size();
            if (no_requests == m_max_no_requests || std::next(b) == b_end) {
                m_2ei->calc(m_requests);

                for (std::size_t j = 0; j < no_requests; ++j) {

                    const TwoElectronIntegralEngine::Request& req =
                        m_requests[j];

                    double* result = req.results;

                    const std::size_t p = req.shells[0];
                    const std::size_t q = req.shells[1];

                    const std::size_t ps = m_shell_sizes[p];
                    const std::size_t qs = m_shell_sizes[q];

                    const std::size_t pf = m_first_contraction_in_shell[p];
                    const std::size_t qf = m_first_contraction_in_shell[q];

                    for (std::size_t l = sf; l < sf + ss; ++l)
                        for (std::size_t k = rf; k < std::min(l + 1, rf + rs);
                             ++k)
                            for (std::size_t j = qf; j < qf + qs; ++j)
                                for (std::size_t i = pf;
                                     i < std::min(j + 1, pf + ps);
                                     ++i) {
                                    const double g =
                                        *(result +
                                          ((((i - pf) * qs + (j - qf)) * rs +
                                            (k - rf)) *
                                           ss) +
                                          (l - sf));

                                    const double ag = std::abs(g);

                                    if (m_eps < ag * m_X_local(i)) {
                                        Integrals::Level4* l4 =
                                            partial_d1[(l - sf) * rs * m_n +
                                                       (k - rf) * m_n + j];
                                        if (l4) {
                                            const std::size_t l4size = l4->size;
                                            const double* Xi = &X(i, 0);
                                            for (std::size_t gamma_j = 0;
                                                 gamma_j < l4size;
                                                 ++gamma_j) {
                                                const std::size_t gamma =
                                                    l4->indices[gamma_j];
                                                l4->values[gamma_j] +=
                                                    g * Xi[gamma];
                                            }
                                        }
                                    }

                                    if (i != j && m_eps < ag * m_X_local(j)) {
                                        Integrals::Level4* l4 =
                                            partial_d1[(l - sf) * rs * m_n +
                                                       (k - rf) * m_n + i];
                                        if (l4) {
                                            const std::size_t l4size = l4->size;
                                            const double* Xj = &X(j, 0);
                                            for (std::size_t gamma_j = 0;
                                                 gamma_j < l4size;
                                                 ++gamma_j) {
                                                const std::size_t gamma =
                                                    l4->indices[gamma_j];
                                                l4->values[gamma_j] +=
                                                    g * Xj[gamma];
                                            }
                                        }
                                    }
                                }
                }

                m_requests.clear();
                buf_ptr = m_buf.data();
            }
        }

        for (std::size_t l = sf; l < sf + ss; ++l) {

            Integrals::Level2* l2 = d2.roots[l];
            if (!l2)
                continue;

            for (std::size_t k = rf; k < std::min(rs + rf, l + 1); ++k) {

                const std::size_t l2size = l2->size();

                std::size_t ki;
                for (ki = 0; ki < l2size; ++ki) {
                    if ((*l2)[ki].first == k)
                        break;
                }

                if (ki == l2size)
                    continue;

                Integrals::Level3* l3 = (*l2)[ki].second;
                if (!l3)
                    continue;

                const std::size_t l3size = l3->size();

                for (std::size_t j = 0; j < m_n; ++j) {

                    const Integrals::Level4* l4 =
                        partial_d1[(l - sf) * rs * m_n + (k - rf) * m_n + j];
                    if (!l4)
                        continue;

                    for (std::size_t ii = 0; ii < l4->size; ++ii) {
                        const double g = l4->values[ii];
                        const std::size_t i = l4->indices[ii];

                        std::size_t I;
                        for (I = 0; I < l3size; ++I) {
                            if ((*l3)[I].first == i)
                                break;
                        }

                        if (I == l3size)
                            continue;

                        Integrals::Level4* ll4 = (*l3)[I].second;
                        if (!ll4)
                            continue;

                        const std::size_t l4size = ll4->size;

                        const double* Yj = &Y(j, 0);
                        for (std::size_t gamma_j = 0; gamma_j < l4size;
                             ++gamma_j) {
                            const std::size_t gamma = ll4->indices[gamma_j];
                            ll4->values[gamma_j] += g * Yj[gamma];
                        }
                    }
                }
            }
        }

        for (std::size_t i = 0; i < rs * ss * m_n; ++i)
            delete partial_d1[i];
    }
}

void RHF_LT_AO_MP2_EFieldHessian::make_d2(std::size_t ib,
                                          std::size_t ie,
                                          Integrals& d2)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif

    Eigen::MatrixXd AD2 = Eigen::MatrixXd::Zero(ie - ib, m_n);
    for (std::size_t i = ib; i < ie; ++i)
        for (std::size_t j = 0; j < m_n; ++j)
            AD2(i - ib, j) = 2 * m_A(i, j) * m_D(i, j);

    Eigen::VectorXd maxAD2 = Eigen::VectorXd::Zero(ie - ib);
    for (std::size_t i = ib; i < ie; ++i)
        maxAD2(i - ib) = 2 * m_max_A_row(i) * m_max_D_row(i);

    d2.roots.resize(m_n, 0);
    for (std::size_t l = 0; l < m_n; ++l) {

        std::size_t l2size = 0;
        for (std::size_t k = 0; k <= l; ++k) {
            const double pr0 =
                m_max_D * m_A(k, l) *
                std::max(
                    2 * m_max_A * m_D(k, l) + m_max_C_col(l) * m_max_B_row(k),
                    2 * m_max_A * m_D(l, k) + m_max_C_col(k) * m_max_B_row(l));
            if (m_eps < pr0)
                m_indices_buf2[l2size++] = k;
        }

        if (!l2size) {
            d2.roots[l] = 0;
            continue;
        }

        Integrals::Level2* l2 = new Integrals::Level2(l2size);
        d2.roots[l] = l2;

        for (std::size_t ki = 0; ki < l2size; ++ki) {
            const std::size_t k = m_indices_buf2[ki];

            const double Akl = m_A(k, l);
            const double AklDlk = Akl * m_D(l, k);
            const double AklDkl = Akl * m_D(k, l);
            const double maxBkAkl = m_max_B_row(k) * Akl;
            const double maxBlAkl = m_max_B_row(l) * Akl;
            const double* maxAD2ip = &maxAD2(0);
            const double* maxDip = &m_max_D_row(ib);

            std::size_t l3size = 0;
            for (std::size_t i = ib; i < ie; ++i) {
                const double maxAD2i = *maxAD2ip++;
                const double maxDi = *maxDip++;
                if (m_eps <
                    std::max(maxAD2i * AklDkl + maxBkAkl * maxDi * m_C(i, l),
                             maxAD2i * AklDlk + maxBlAkl * maxDi * m_C(i, k)))
                    m_indices_buf3[l3size++] = i;
            }

            if (!l3size) {
                (*l2)[ki] = std::make_pair(k, (Integrals::Level3*)0);
                continue;
            }

            Integrals::Level3* l3 = new Integrals::Level3(l3size);
            (*l2)[ki] = std::make_pair(k, l3);

            for (std::size_t ii = 0; ii < l3size; ++ii) {

                const std::size_t i = m_indices_buf3[ii];

                std::size_t l4size = 0;
                const double* Di = &m_D(i, 0);
                const double Cil = m_C(i, l);
                const double Cik = m_C(i, k);
                const double* Bk = &m_B(k, 0);
                const double* Bl = &m_B(l, 0);
                const double* AD2i = &AD2(i - ib, 0);
                const double AklCil = Akl * Cil;
                const double AklCik = Akl * Cik;

                for (std::size_t j = 0; j < m_n; ++j) {
                    const double AD2ij = AD2i[j];
                    const double Dij = Di[j];
                    if (m_eps < std::max(AD2ij * AklDkl + Dij * AklCil * Bk[j],
                                         AD2ij * AklDlk + Dij * AklCik * Bl[j]))
                        m_indices_buf4[l4size++] = j;
                }

                if (l4size) {
                    Integrals::Level4* l4 = new Integrals::Level4(l4size);
                    (*l3)[ii] = std::make_pair(i, l4);
                    std::memcpy(l4->indices,
                                m_indices_buf4.get(),
                                l4size * sizeof(std::size_t));
                } else {
                    (*l3)[ii] = std::make_pair(i, (Integrals::Level4*)0);
                }
            }
        }
    }
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d3(std::size_t ib,
                                                  std::size_t ie,
                                                  std::size_t* J,
                                                  std::size_t J_size,
                                                  Integrals& d3)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif

    d3.roots.resize(m_n, 0);
    for (std::size_t i = ib; i < ie; ++i) {

        std::size_t l2size = 0;
        for (std::size_t ji = 0; ji < J_size; ++ji) {
            const std::size_t j = J[ji];
            if (m_eps < m_D(i, j) * m_max_B *
                            (2 * m_A(i, j) * m_max_C +
                             m_max_C_row(i) * m_max_A_row(j))) {
                m_indices_buf2[l2size++] = j;
            }
        }

        if (!l2size) {
            d3.roots[i] = 0;
            continue;
        }

        Integrals::Level2* l2 = new Integrals::Level2(l2size);
        d3.roots[i] = l2;

        for (std::size_t ji = 0; ji < l2size; ++ji) {
            const std::size_t j = m_indices_buf2[ji];

            std::size_t l3size = 0;
            for (std::size_t l = 0; l < m_n; ++l) {
                if (m_eps < m_D(i, j) * m_max_B_col(l) *
                                (2 * m_A(i, j) * m_max_C_col(l) +
                                 m_C(i, l) * m_max_A_row(j))) {
                    m_indices_buf3[l3size++] = l;
                }
            }

            if (!l3size) {
                (*l2)[ji] = std::make_pair(j, (Integrals::Level3*)0);
                continue;
            }

            Integrals::Level3* l3 = new Integrals::Level3(l3size);
            (*l2)[ji] = std::make_pair(j, l3);

            for (std::size_t li = 0; li < l3size; ++li) {
                const std::size_t l = m_indices_buf3[li];

                std::size_t l4size = 0;
                for (std::size_t k = 0; k < m_n; ++k) {
                    if (m_eps < m_D(i, j) * m_B(k, l) *
                                    (2 * m_A(i, j) * m_C(k, l) +
                                     m_C(i, l) * m_A(k, j))) {
                        m_indices_buf4[l4size++] = k;
                    }
                }

                if (!l4size) {
                    (*l3)[li] = std::make_pair(l, (Integrals::Level4*)0);
                    continue;
                }

                Integrals::Level4* l4 = new Integrals::Level4(l4size);
                (*l3)[li] = std::make_pair(l, l4);

                std::memcpy(l4->indices,
                            m_indices_buf4.get(),
                            l4size * sizeof(std::size_t));
            }
        }
    }

#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d3up(std::size_t ib,
                                                    std::size_t ie,
                                                    std::size_t* J,
                                                    std::size_t J_size,
                                                    Integrals& d3)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif

    d3.roots.resize(m_n, 0);
    for (std::size_t i = ib; i < ie; ++i) {

        std::size_t l2size = 0;
        for (std::size_t ji = 0; ji < J_size; ++ji) {
            const std::size_t j = J[ji];
            if (m_eps < m_D(i, j) * m_max_A *
                            (2 * m_A(i, j) * m_max_D +
                             m_max_C_row(i) * m_max_B_col(j))) {
                m_indices_buf2[l2size++] = j;
            }
        }

        if (!l2size) {
            d3.roots[i] = 0;
            continue;
        }

        Integrals::Level2* l2 = new Integrals::Level2(l2size);
        d3.roots[i] = l2;

        for (std::size_t ji = 0; ji < l2size; ++ji) {
            const std::size_t j = m_indices_buf2[ji];

            std::size_t l3size = 0;
            for (std::size_t l = 0; l < m_n; ++l) {
                if (m_eps < m_D(i, j) * m_max_A_row(l) *
                                (2 * m_A(i, j) * m_max_D_col(l) +
                                 m_C(i, l) * m_max_B_col(j))) {
                    m_indices_buf3[l3size++] = l;
                }
            }

            if (!l3size) {
                (*l2)[ji] = std::make_pair(j, (Integrals::Level3*)0);
                continue;
            }

            Integrals::Level3* l3 = new Integrals::Level3(l3size);
            (*l2)[ji] = std::make_pair(j, l3);

            for (std::size_t li = 0; li < l3size; ++li) {
                const std::size_t l = m_indices_buf3[li];

                std::size_t l4size = 0;
                for (std::size_t k = 0; k < m_n; ++k) {
                    if (m_eps < m_D(i, j) * m_A(k, l) *
                                    (2 * m_A(i, j) * m_D(k, l) +
                                     m_C(i, l) * m_B(k, j))) {
                        m_indices_buf4[l4size++] = k;
                    }
                }

                if (!l4size) {
                    (*l3)[li] = std::make_pair(l, (Integrals::Level4*)0);
                    continue;
                }

                Integrals::Level4* l4 = new Integrals::Level4(l4size);
                (*l3)[li] = std::make_pair(l, l4);

                std::memcpy(l4->indices,
                            m_indices_buf4.get(),
                            l4size * sizeof(std::size_t));
            }
        }
    }

#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d4(std::size_t ib,
                                                  std::size_t ie,
                                                  std::size_t* J,
                                                  std::size_t J_size,
                                                  Integrals& d4)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif

    d4.roots.resize(m_n, 0);
    for (std::size_t i = ib; i < ie; ++i) {

        std::size_t l2size = 0;
        for (std::size_t ji = 0; ji < J_size; ++ji) {
            const std::size_t j = J[ji];
            if (m_eps < m_D(i, j) * m_max_D *
                            (2 * m_A(i, j) * m_max_A +
                             m_max_A_row(i) * m_max_A_row(j))) {
                m_indices_buf2[l2size++] = j;
            }
        }

        if (!l2size) {
            d4.roots[i] = 0;
            continue;
        }

        Integrals::Level2* l2 = new Integrals::Level2(l2size);
        d4.roots[i] = l2;

        for (std::size_t ji = 0; ji < l2size; ++ji) {
            const std::size_t j = m_indices_buf2[ji];

            std::size_t l3size = 0;
            for (std::size_t k = 0; k < m_n; ++k) {
                if (m_eps < m_D(i, j) * m_max_D_row(k) *
                                (2 * m_A(i, j) * m_max_A_row(k) +
                                 m_max_A_row(i) * m_A(k, j))) {
                    m_indices_buf3[l3size++] = k;
                }
            }

            if (!l3size) {
                (*l2)[ji] = std::make_pair(j, (Integrals::Level3*)0);
                continue;
            }

            Integrals::Level3* l3 = new Integrals::Level3(l3size);
            (*l2)[ji] = std::make_pair(j, l3);

            for (std::size_t ki = 0; ki < l3size; ++ki) {
                const std::size_t k = m_indices_buf3[ki];

                std::size_t l4size = 0;
                for (std::size_t l = 0; l < m_n; ++l) {
                    if (m_eps < m_D(i, j) * m_D(k, l) *
                                    (2 * m_A(i, j) * m_A(k, l) +
                                     m_A(i, l) * m_A(k, j))) {
                        m_indices_buf4[l4size++] = l;
                    }
                }

                if (!l4size) {
                    (*l3)[ki] = std::make_pair(k, (Integrals::Level4*)0);
                    continue;
                }

                Integrals::Level4* l4 = new Integrals::Level4(l4size);
                (*l3)[ki] = std::make_pair(k, l4);

                std::memcpy(l4->indices,
                            m_indices_buf4.get(),
                            l4size * sizeof(std::size_t));
            }
        }
    }

#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d4up(std::size_t ib,
                                                    std::size_t ie,
                                                    std::size_t* J,
                                                    std::size_t J_size,
                                                    Integrals& d4)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif

    d4.roots.resize(m_n, 0);
    for (std::size_t i = ib; i < ie; ++i) {

        std::size_t l2size = 0;
        for (std::size_t ji = 0; ji < J_size; ++ji) {
            const std::size_t j = J[ji];
            if (m_eps < m_D(i, j) * m_max_C *
                            (2 * m_A(i, j) * m_max_B +
                             m_max_A_row(i) * m_max_B_col(j))) {
                m_indices_buf2[l2size++] = j;
            }
        }

        if (!l2size) {
            d4.roots[i] = 0;
            continue;
        }

        Integrals::Level2* l2 = new Integrals::Level2(l2size);
        d4.roots[i] = l2;

        for (std::size_t ji = 0; ji < l2size; ++ji) {
            const std::size_t j = m_indices_buf2[ji];

            std::size_t l3size = 0;
            for (std::size_t k = 0; k < m_n; ++k) {
                if (m_eps < m_D(i, j) * m_max_C_row(k) *
                                (2 * m_A(i, j) * m_max_B_row(k) +
                                 m_max_A_row(i) * m_B(k, j))) {
                    m_indices_buf3[l3size++] = k;
                }
            }

            if (!l3size) {
                (*l2)[ji] = std::make_pair(j, (Integrals::Level3*)0);
                continue;
            }

            Integrals::Level3* l3 = new Integrals::Level3(l3size);
            (*l2)[ji] = std::make_pair(j, l3);

            for (std::size_t ki = 0; ki < l3size; ++ki) {
                const std::size_t k = m_indices_buf3[ki];

                std::size_t l4size = 0;
                for (std::size_t l = 0; l < m_n; ++l) {
                    if (m_eps < m_D(i, j) * m_C(k, l) *
                                    (2 * m_A(i, j) * m_B(k, l) +
                                     m_A(i, l) * m_B(k, j))) {
                        m_indices_buf4[l4size++] = l;
                    }
                }

                if (!l4size) {
                    (*l3)[ki] = std::make_pair(k, (Integrals::Level4*)0);
                    continue;
                }

                Integrals::Level4* l4 = new Integrals::Level4(l4size);
                (*l3)[ki] = std::make_pair(k, l4);

                std::memcpy(l4->indices,
                            m_indices_buf4.get(),
                            l4size * sizeof(std::size_t));
            }
        }
    }

#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d4dn(std::size_t ib,
                                                    std::size_t ie,
                                                    std::size_t* J,
                                                    std::size_t J_size,
                                                    Integrals& d4)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif

    d4.roots.resize(m_n, 0);
    for (std::size_t i = ib; i < ie; ++i) {

        std::size_t l2size = 0;
        for (std::size_t ji = 0; ji < J_size; ++ji) {
            const std::size_t j = J[ji];
            if (m_eps < m_D(i, j) * m_max_B *
                            (2 * m_A(i, j) * m_max_C +
                             m_max_C_row(i) * m_max_A_row(j))) {
                m_indices_buf2[l2size++] = j;
            }
        }

        if (!l2size) {
            d4.roots[i] = 0;
            continue;
        }

        Integrals::Level2* l2 = new Integrals::Level2(l2size);
        d4.roots[i] = l2;

        for (std::size_t ji = 0; ji < l2size; ++ji) {
            const std::size_t j = m_indices_buf2[ji];

            std::size_t l3size = 0;
            for (std::size_t k = 0; k < m_n; ++k) {
                if (m_eps < m_D(i, j) * m_max_B_row(k) *
                                (2 * m_A(i, j) * m_max_C_row(k) +
                                 m_max_C_row(i) * m_A(k, j))) {
                    m_indices_buf3[l3size++] = k;
                }
            }

            if (!l3size) {
                (*l2)[ji] = std::make_pair(j, (Integrals::Level3*)0);
                continue;
            }

            Integrals::Level3* l3 = new Integrals::Level3(l3size);
            (*l2)[ji] = std::make_pair(j, l3);

            for (std::size_t ki = 0; ki < l3size; ++ki) {
                const std::size_t k = m_indices_buf3[ki];

                std::size_t l4size = 0;
                for (std::size_t l = 0; l < m_n; ++l) {
                    if (m_eps < m_D(i, j) * m_B(k, l) *
                                    (2 * m_A(i, j) * m_C(k, l) +
                                     m_C(i, l) * m_A(k, j))) {
                        m_indices_buf4[l4size++] = l;
                    }
                }

                if (!l4size) {
                    (*l3)[ki] = std::make_pair(k, (Integrals::Level4*)0);
                    continue;
                }

                Integrals::Level4* l4 = new Integrals::Level4(l4size);
                (*l3)[ki] = std::make_pair(k, l4);

                std::memcpy(l4->indices,
                            m_indices_buf4.get(),
                            l4size * sizeof(std::size_t));
            }
        }
    }

#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d5up(std::size_t ib,
                                                    std::size_t ie,
                                                    std::size_t* J,
                                                    std::size_t J_size,
                                                    Integrals& d5)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif

    d5.roots.resize(m_n, 0);
    for (std::size_t i = ib; i < ie; ++i) {

        std::size_t l2size = 0;
        for (std::size_t ji = 0; ji < J_size; ++ji) {
            const std::size_t j = J[ji];
            if (m_eps < m_D(i, j) * m_max_C *
                            (2 * m_A(i, j) * m_max_B +
                             m_max_A_row(i) * m_max_B_col(j))) {
                m_indices_buf2[l2size++] = j;
            }
        }

        if (!l2size) {
            d5.roots[i] = 0;
            continue;
        }

        Integrals::Level2* l2 = new Integrals::Level2(l2size);
        d5.roots[i] = l2;

        for (std::size_t ji = 0; ji < l2size; ++ji) {
            const std::size_t j = m_indices_buf2[ji];

            std::size_t l3size = 0;
            for (std::size_t l = 0; l < m_n; ++l) {
                if (m_eps < m_D(i, j) * m_max_C_col(l) *
                                (2 * m_A(i, j) * m_max_B_col(l) +
                                 m_A(i, l) * m_max_B_col(j))) {
                    m_indices_buf3[l3size++] = l;
                }
            }

            if (!l3size) {
                (*l2)[ji] = std::make_pair(j, (Integrals::Level3*)0);
                continue;
            }

            Integrals::Level3* l3 = new Integrals::Level3(l3size);
            (*l2)[ji] = std::make_pair(j, l3);

            for (std::size_t li = 0; li < l3size; ++li) {
                const std::size_t l = m_indices_buf3[li];

                std::size_t l4size = 0;
                for (std::size_t k = 0; k < m_n; ++k) {
                    if (m_eps < m_D(i, j) * m_C(k, l) *
                                    (2 * m_A(i, j) * m_B(k, l) +
                                     m_A(i, l) * m_B(k, j))) {
                        m_indices_buf4[l4size++] = k;
                    }
                }

                if (!l4size) {
                    (*l3)[li] = std::make_pair(l, (Integrals::Level4*)0);
                    continue;
                }

                Integrals::Level4* l4 = new Integrals::Level4(l4size);
                (*l3)[li] = std::make_pair(l, l4);

                std::memcpy(l4->indices,
                            m_indices_buf4.get(),
                            l4size * sizeof(std::size_t));
            }
        }
    }

#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::trans_partial_3(std::size_t ib,
                                                  std::size_t ie,
                                                  std::size_t* J_set,
                                                  std::size_t J_size,
                                                  const Eigen::MatrixXd& X,
                                                  Integrals& d2,
                                                  Integrals& d3)
{
    const std::size_t jb = J_set[0];
    const std::size_t je = J_set[J_size - 1] + 1;

    for (std::size_t l = 0; l < d2.roots.size(); ++l) {
        Integrals::Level2* l2 = d2.roots[l];
        if (!l2)
            continue;

        for (std::size_t ki = 0; ki < l2->size(); ++ki) {
            Integrals::Level3* l3 = (*l2)[ki].second;
            if (!l3)
                continue;
            const std::size_t k = (*l2)[ki].first;

            const std::size_t l3size = l3->size();

            std::size_t I;
            for (I = 0; I < l3size; ++I)
                if ((*l3)[I].first >= ib)
                    break;

            if (I == l3size)
                continue;

            if ((*l3)[I].first >= ie)
                continue;

            for (std::size_t ii = I; (*l3)[ii].first < ie && ii < l3size;
                 ++ii) {
                Integrals::Level4* l4 = (*l3)[ii].second;
                if (!l4)
                    continue;

                const std::size_t i = (*l3)[ii].first;

                const std::size_t l4size = l4->size;

                std::size_t J;
                for (J = 0; J < l4size; ++J)
                    if (l4->indices[J] >= jb)
                        break;

                if (J == l4size)
                    continue;

                if (l4->indices[J] >= je)
                    continue;

                for (std::size_t jj = J; l4->indices[jj] < je && jj < l4size;
                     ++jj) {
                    const std::size_t j = l4->indices[jj];
                    trans3partial(i, j, k, l, l4->values[jj], X, d3);
                }
            }
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans_partial_3up(std::size_t ib,
                                                    std::size_t ie,
                                                    std::size_t* J_set,
                                                    std::size_t J_size,
                                                    Integrals& d2,
                                                    Integrals& d3)
{
    const std::size_t jb = J_set[0];
    const std::size_t je = J_set[J_size - 1] + 1;

    for (std::size_t l = 0; l < d2.roots.size(); ++l) {
        Integrals::Level2* l2 = d2.roots[l];
        if (!l2)
            continue;

        for (std::size_t ki = 0; ki < l2->size(); ++ki) {
            Integrals::Level3* l3 = (*l2)[ki].second;
            if (!l3)
                continue;
            const std::size_t k = (*l2)[ki].first;

            const std::size_t l3size = l3->size();

            std::size_t I;
            for (I = 0; I < l3size; ++I)
                if ((*l3)[I].first >= ib)
                    break;

            if (I == l3size)
                continue;

            if ((*l3)[I].first >= ie)
                continue;

            for (std::size_t ii = I; (*l3)[ii].first < ie && ii < l3size;
                 ++ii) {
                Integrals::Level4* l4 = (*l3)[ii].second;
                if (!l4)
                    continue;

                const std::size_t i = (*l3)[ii].first;

                const std::size_t l4size = l4->size;

                std::size_t J;
                for (J = 0; J < l4size; ++J)
                    if (l4->indices[J] >= jb)
                        break;

                if (J == l4size)
                    continue;

                if (l4->indices[J] >= je)
                    continue;

                for (std::size_t jj = J; l4->indices[jj] < je && jj < l4size;
                     ++jj) {
                    const std::size_t j = l4->indices[jj];
                    trans3partialup(i, j, k, l, l4->values[jj], d3);
                }
            }
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans_partial_5up(std::size_t ib,
                                                    std::size_t ie,
                                                    std::size_t* J_set,
                                                    std::size_t J_size,
                                                    Integrals& d4,
                                                    Integrals& d5)
{
    const std::size_t jb = J_set[0];
    const std::size_t je = J_set[J_size - 1] + 1;

    for (std::size_t i = ib; i < ie; ++i) {
        Integrals::Level2* l2 = d4.roots[i];
        if (!l2)
            continue;

        const std::size_t l2size = l2->size();

        std::size_t J;
        for (J = 0; J < l2size; ++J)
            if ((*l2)[J].first >= jb)
                break;

        if (J == l2size)
            continue;

        if ((*l2)[J].first >= je)
            continue;

        for (std::size_t jj = J; (*l2)[jj].first < je && jj < l2size; ++jj) {
            Integrals::Level3* l3 = (*l2)[jj].second;
            if (!l3)
                continue;

            const std::size_t j = (*l2)[jj].first;

            for (std::size_t ki = 0; ki < l3->size(); ++ki) {
                Integrals::Level4* l4 = (*l3)[ki].second;
                if (!l4)
                    continue;

                const std::size_t k = (*l3)[ki].first;
                const std::size_t l4size = l4->size;

                for (std::size_t li = 0; li < l4size; ++li)
                    trans5partialup(
                        i, j, k, l4->indices[li], l4->values[li], d5);
            }
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans_partial_4(std::size_t ib,
                                                  std::size_t ie,
                                                  std::size_t* J_set,
                                                  std::size_t J_size,
                                                  const Eigen::MatrixXd& Y,
                                                  Integrals& d3,
                                                  Integrals& d4)
{
    const std::size_t jb = J_set[0];
    const std::size_t je = J_set[J_size - 1] + 1;

    for (std::size_t i = ib; i < ie; ++i) {
        Integrals::Level2* l2 = d3.roots[i];
        if (!l2)
            continue;

        const std::size_t l2size = l2->size();

        std::size_t J;
        for (J = 0; J < l2size; ++J)
            if ((*l2)[J].first >= jb)
                break;

        if (J == l2size)
            continue;

        if ((*l2)[J].first >= je)
            continue;

        for (std::size_t jj = J; (*l2)[jj].first < je && jj < l2size; ++jj) {
            Integrals::Level3* l3 = (*l2)[jj].second;
            if (!l3)
                continue;

            const std::size_t j = (*l2)[jj].first;

            for (std::size_t li = 0; li < l3->size(); ++li) {
                Integrals::Level4* l4 = (*l3)[li].second;
                if (!l4)
                    continue;

                const std::size_t l = (*l3)[li].first;
                const std::size_t l4size = l4->size;

                for (std::size_t ki = 0; ki < l4size; ++ki)
                    trans4partial(
                        i, j, l4->indices[ki], l, l4->values[ki], Y, d4);
            }
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans_partial_4dn(std::size_t ib,
                                                    std::size_t ie,
                                                    std::size_t* J_set,
                                                    std::size_t J_size,
                                                    Integrals& d3,
                                                    Integrals& d4)
{
    const std::size_t jb = J_set[0];
    const std::size_t je = J_set[J_size - 1] + 1;

    for (std::size_t i = ib; i < ie; ++i) {
        Integrals::Level2* l2 = d3.roots[i];
        if (!l2)
            continue;

        const std::size_t l2size = l2->size();

        std::size_t J;
        for (J = 0; J < l2size; ++J)
            if ((*l2)[J].first >= jb)
                break;

        if (J == l2size)
            continue;

        if ((*l2)[J].first >= je)
            continue;

        for (std::size_t jj = J; (*l2)[jj].first < je && jj < l2size; ++jj) {
            Integrals::Level3* l3 = (*l2)[jj].second;
            if (!l3)
                continue;

            const std::size_t j = (*l2)[jj].first;

            for (std::size_t li = 0; li < l3->size(); ++li) {
                Integrals::Level4* l4 = (*l3)[li].second;
                if (!l4)
                    continue;

                const std::size_t l = (*l3)[li].first;
                const std::size_t l4size = l4->size;

                for (std::size_t ki = 0; ki < l4size; ++ki)
                    trans4partialdn(
                        i, j, l4->indices[ki], l, l4->values[ki], d4);
            }
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans3partial(std::size_t i,
                                                std::size_t j,
                                                std::size_t k,
                                                std::size_t l,
                                                double g,
                                                const Eigen::MatrixXd& X,
                                                Integrals& d3)
{
    Integrals::Level2* l2 = d3.roots[i];
    if (!l2)
        return;

    const std::size_t l2size = l2->size();

    std::size_t ji;
    for (ji = 0; ji < l2size; ++ji) {
        if ((*l2)[ji].first == j)
            break;
    }

    if (ji == l2size)
        return;

    Integrals::Level3* l3 = (*l2)[ji].second;
    if (!l3)
        return;

    const std::size_t l3size = l3->size();

    std::size_t li;

    for (li = 0; li < l3size; ++li) {
        if ((*l3)[li].first == l)
            break;
    }

    if (li != l3size) {
        Integrals::Level4* l4 = (*l3)[li].second;
        if (l4) {
            const double* Xk = &X(k, 0);
            for (std::size_t gamma_k = 0; gamma_k < l4->size; ++gamma_k) {
                const std::size_t gamma = l4->indices[gamma_k];
                l4->values[gamma_k] += g * Xk[gamma];
            }
        }
    }

    if (k != l) {
        for (li = 0; li < l3size; ++li) {
            if ((*l3)[li].first == k)
                break;
        }
        if (li != l3size) {
            Integrals::Level4* l4 = (*l3)[li].second;
            if (l4) {
                const double* Xl = &X(l, 0);
                for (std::size_t gamma_k = 0; gamma_k < l4->size; ++gamma_k) {
                    const std::size_t gamma = l4->indices[gamma_k];
                    l4->values[gamma_k] += g * Xl[gamma];
                }
            }
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans3partialup(std::size_t i,
                                                  std::size_t j,
                                                  std::size_t k,
                                                  std::size_t l,
                                                  double g,
                                                  Integrals& d3)
{
    Integrals::Level2* l2 = d3.roots[i];
    if (!l2)
        return;

    const std::size_t l2size = l2->size();

    std::size_t ji;
    for (ji = 0; ji < l2size; ++ji) {
        if ((*l2)[ji].first == j)
            break;
    }

    if (ji == l2size)
        return;

    Integrals::Level3* l3 = (*l2)[ji].second;
    if (!l3)
        return;

    const std::size_t l3size = l3->size();

    std::size_t li;

    for (li = 0; li < l3size; ++li) {
        if ((*l3)[li].first == l)
            break;
    }

    if (li != l3size) {
        Integrals::Level4* l4 = (*l3)[li].second;
        if (l4) {
            const double* Xk = &m_X(k, 0);
            for (std::size_t gamma_k = 0; gamma_k < l4->size; ++gamma_k) {
                const std::size_t gamma = l4->indices[gamma_k];
                // l4->values[gamma_k] += g * Xk[gamma];
                if (gamma == k) {
                    l4->values[gamma_k] += g;
                    break;
                }
            }
        }
    }

    if (k != l) {
        for (li = 0; li < l3size; ++li) {
            if ((*l3)[li].first == k)
                break;
        }
        if (li != l3size) {
            Integrals::Level4* l4 = (*l3)[li].second;
            if (l4) {
                const double* Xl = &m_X(l, 0);
                for (std::size_t gamma_k = 0; gamma_k < l4->size; ++gamma_k) {
                    const std::size_t gamma = l4->indices[gamma_k];
                    // l4->values[gamma_k] += g * Xl[gamma];
                    if (gamma == l) {
                        l4->values[gamma_k] += g;
                        break;
                    }
                }
            }
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans4partial(std::size_t i,
                                                std::size_t j,
                                                std::size_t k,
                                                std::size_t l,
                                                double g,
                                                const Eigen::MatrixXd& Y,
                                                Integrals& d4)
{
    Integrals::Level2* l2 = d4.roots[i];
    if (!l2)
        return;

    const std::size_t l2size = l2->size();

    std::size_t ji;
    for (ji = 0; ji < l2size; ++ji) {
        if ((*l2)[ji].first == j)
            break;
    }

    if (ji == l2size)
        return;

    Integrals::Level3* l3 = (*l2)[ji].second;
    if (!l3)
        return;

    const std::size_t l3size = l3->size();

    std::size_t ki;

    for (ki = 0; ki < l3size; ++ki) {
        if ((*l3)[ki].first == k)
            break;
    }

    if (ki == l3size)
        return;

    Integrals::Level4* l4 = (*l3)[ki].second;

    if (!l4)
        return;
    const double* Yl = &Y(l, 0);
    for (std::size_t gamma_l = 0; gamma_l < l4->size; ++gamma_l) {
        const std::size_t gamma = l4->indices[gamma_l];
        l4->values[gamma_l] += g * Yl[gamma];
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans4partialdn(std::size_t i,
                                                  std::size_t j,
                                                  std::size_t k,
                                                  std::size_t l,
                                                  double g,
                                                  Integrals& d4)
{
    Integrals::Level2* l2 = d4.roots[i];
    if (!l2)
        return;

    const std::size_t l2size = l2->size();

    std::size_t ji;
    for (ji = 0; ji < l2size; ++ji) {
        if ((*l2)[ji].first == j)
            break;
    }

    if (ji == l2size)
        return;

    Integrals::Level3* l3 = (*l2)[ji].second;
    if (!l3)
        return;

    const std::size_t l3size = l3->size();

    std::size_t ki;

    for (ki = 0; ki < l3size; ++ki) {
        if ((*l3)[ki].first == k)
            break;
    }

    if (ki == l3size)
        return;

    Integrals::Level4* l4 = (*l3)[ki].second;

    if (!l4)
        return;
    const double* Yl = &m_Y(l, 0);
    for (std::size_t gamma_l = 0; gamma_l < l4->size; ++gamma_l) {
        const std::size_t gamma = l4->indices[gamma_l];
        // l4->values[gamma_l] += g * Yl[gamma];
        if (gamma == l) {
            l4->values[gamma_l] += g;
            break;
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::trans5partialup(std::size_t i,
                                                  std::size_t j,
                                                  std::size_t k,
                                                  std::size_t l,
                                                  double g,
                                                  Integrals& d4)
{
    Integrals::Level2* l2 = d4.roots[i];
    if (!l2)
        return;

    const std::size_t l2size = l2->size();

    std::size_t ji;
    for (ji = 0; ji < l2size; ++ji) {
        if ((*l2)[ji].first == j)
            break;
    }

    if (ji == l2size)
        return;

    Integrals::Level3* l3 = (*l2)[ji].second;
    if (!l3)
        return;

    const std::size_t l3size = l3->size();

    std::size_t li;

    for (li = 0; li < l3size; ++li) {
        if ((*l3)[li].first == l)
            break;
    }

    if (li == l3size)
        return;

    Integrals::Level4* l4 = (*l3)[li].second;

    if (!l4)
        return;

    for (std::size_t gamma_k = 0; gamma_k < l4->size; ++gamma_k) {
        const std::size_t gamma = l4->indices[gamma_k];
        // l4->values[gamma_l] += g * Yl[gamma];
        if (gamma == k) {
            l4->values[gamma_k] += g;
            break;
        }
    }
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d_sh(Integrals_sh& d_sh,
                                                    const Integrals& d4)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif
    d_sh.roots.resize(m_no_shells, 0);
    std::vector<std::size_t> tmp_sh(m_n);

    for (std::size_t i = 0; i < m_no_shells; ++i) {
        const unsigned pf = m_first_contraction_in_shell[i];
        const unsigned ps = m_shell_sizes[i];
        for (std::size_t j = pf; j < pf + ps; ++j)
            tmp_sh[j] = i;
    }

    for (std::size_t i = 0; i < d4.roots.size(); ++i) {
        Integrals::Level2* l2 = d4.roots[i];
        if (!l2)
            continue;
        for (std::size_t jj = 0; jj < l2->size(); ++jj) {
            Integrals::Level3* l3 = (*l2)[jj].second;
            if (!l3)
                continue;
            const std::size_t j = (*l2)[jj].first;
            for (std::size_t kk = 0; kk < l3->size(); ++kk) {
                Integrals::Level4* l4 = (*l3)[kk].second;
                if (!l4)
                    continue;
                const std::size_t k = (*l3)[kk].first;
                for (std::size_t ll = 0; ll < l4->size; ++ll) {
                    const std::size_t l = l4->indices[ll];
                    const double g = l4->values[ll];

                    const std::size_t I = tmp_sh[i];
                    const std::size_t J = tmp_sh[j];
                    const std::size_t K = tmp_sh[k];
                    const std::size_t L = tmp_sh[l];

                    const ShellQuartetIndex sqi = {{static_cast<unsigned>(I),
                                                    static_cast<unsigned>(J),
                                                    static_cast<unsigned>(K),
                                                    static_cast<unsigned>(L)}};
                    const ShellQuartetIndex sqi_2 = {
                        {static_cast<unsigned>(I),
                         static_cast<unsigned>(L),
                         static_cast<unsigned>(K),
                         static_cast<unsigned>(J)}};

                    std::size_t b;
                    std::size_t c;
                    std::size_t d;

                    Integrals_sh::Level2* ls2;
                    Integrals_sh::Level3* ls3;
                    Integrals_sh::Level4* ls4;

                    if (m_eps / 2 <
                        std::abs(g) * 2 * m_schwartz.max_integral(sqi)) {

                        if (d_sh.roots[I] == 0) {
                            ls2 = new Integrals_sh::Level2;
                            d_sh.roots[I] = ls2;
                        } else
                            ls2 = d_sh.roots[I];

                        for (b = 0; b < ls2->size(); ++b) {
                            if ((*ls2)[b].first == J)
                                break;
                        }
                        if (b == ls2->size()) {
                            ls3 = new Integrals_sh::Level3;
                            ls2->push_back(std::make_pair(J, ls3));
                        } else
                            ls3 = (*ls2)[b].second;

                        for (c = 0; c < ls3->size(); ++c) {
                            if ((*ls3)[c].first == K)
                                break;
                        }
                        if (c == ls3->size()) {
                            ls4 = new Integrals_sh::Level4;
                            ls3->push_back(std::make_pair(K, ls4));
                        } else
                            ls4 = (*ls3)[c].second;

                        for (d = 0; d < ls4->size(); ++d)
                            if ((*ls4)[d] == L)
                                break;
                        if (d == ls4->size())
                            ls4->push_back(L);
                    }

                    if (m_eps / 2 <
                        std::abs(g) * m_schwartz.max_integral(sqi_2)) {
                        if (d_sh.roots[I] == 0) {
                            ls2 = new Integrals_sh::Level2;
                            d_sh.roots[I] = ls2;
                        } else
                            ls2 = d_sh.roots[I];

                        for (b = 0; b < ls2->size(); ++b) {
                            if ((*ls2)[b].first == L)
                                break;
                        }
                        if (b == ls2->size()) {
                            ls3 = new Integrals_sh::Level3;
                            ls2->push_back(std::make_pair(L, ls3));
                        } else
                            ls3 = (*ls2)[b].second;

                        for (c = 0; c < ls3->size(); ++c) {
                            if ((*ls3)[c].first == K)
                                break;
                        }
                        if (c == ls3->size()) {
                            ls4 = new Integrals_sh::Level4;
                            ls3->push_back(std::make_pair(K, ls4));
                        } else
                            ls4 = (*ls3)[c].second;

                        for (d = 0; d < ls4->size(); ++d)
                            if ((*ls4)[d] == J)
                                break;
                        if (d == ls4->size())
                            ls4->push_back(J);
                    }
                }
            }
        }
    }
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d_sh_up(Integrals_sh& d_sh,
                                                       const Integrals& d4)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif
    d_sh.roots.resize(m_no_shells);
    std::vector<std::size_t> tmp_sh(m_n);

    for (std::size_t i = 0; i < m_no_shells; ++i) {
        const unsigned pf = m_first_contraction_in_shell[i];
        const unsigned ps = m_shell_sizes[i];
        for (std::size_t j = pf; j < pf + ps; ++j)
            tmp_sh[j] = i;
    }

    for (std::size_t i = 0; i < d4.roots.size(); ++i) {
        Integrals::Level2* l2 = d4.roots[i];
        if (!l2)
            continue;
        for (std::size_t jj = 0; jj < l2->size(); ++jj) {
            Integrals::Level3* l3 = (*l2)[jj].second;
            if (!l3)
                continue;
            const std::size_t j = (*l2)[jj].first;
            for (std::size_t kk = 0; kk < l3->size(); ++kk) {
                Integrals::Level4* l4 = (*l3)[kk].second;
                if (!l4)
                    continue;
                const std::size_t k = (*l3)[kk].first;
                for (std::size_t ll = 0; ll < l4->size; ++ll) {
                    const std::size_t l = l4->indices[ll];
                    const double g = l4->values[ll];

                    const std::size_t I = tmp_sh[i];
                    const std::size_t J = tmp_sh[j];
                    // const std::size_t K = tmp_sh[k];
                    const std::size_t L = tmp_sh[l];

                    std::size_t b;
                    std::size_t c;
                    std::size_t d;

                    Integrals_sh::Level2* ls2;
                    Integrals_sh::Level3* ls3;
                    Integrals_sh::Level4* ls4;

                    std::size_t nk = 0;
                    for (std::size_t K = 0; K < m_no_shells; ++K)
                        if (m_eps / 2 <
                            std::abs(g) * 2 * m_A_sh(I, J) * m_A_sh(K, L))
                            m_indices_buf2[nk++] = K;

                    if (nk) {

                        if (d_sh.roots[I] == 0) {
                            ls2 = new Integrals_sh::Level2;
                            d_sh.roots[I] = ls2;
                        } else
                            ls2 = d_sh.roots[I];

                        for (b = 0; b < ls2->size(); ++b) {
                            if ((*ls2)[b].first == J)
                                break;
                        }
                        if (b == ls2->size()) {
                            ls3 = new Integrals_sh::Level3;
                            ls2->push_back(std::make_pair(J, ls3));
                        } else
                            ls3 = (*ls2)[b].second;

                        for (std::size_t Ki = 0; Ki < nk; ++Ki) {
                            std::size_t K = m_indices_buf2[Ki];

                            for (c = 0; c < ls3->size(); ++c) {
                                if ((*ls3)[c].first == K)
                                    break;
                            }
                            if (c == ls3->size()) {
                                ls4 = new Integrals_sh::Level4;
                                ls3->push_back(std::make_pair(K, ls4));
                            } else
                                ls4 = (*ls3)[c].second;

                            for (d = 0; d < ls4->size(); ++d)
                                if ((*ls4)[d] == L)
                                    break;
                            if (d == ls4->size())
                                ls4->push_back(L);
                        }
                    }

                    nk = 0;
                    for (std::size_t K = 0; K < m_no_shells; ++K)
                        if (m_eps / 2 <
                            std::abs(g) * m_A_sh(I, L) * m_A_sh(J, K))
                            m_indices_buf2[nk++] = K;

                    if (nk) {
                        if (d_sh.roots[I] == 0) {
                            ls2 = new Integrals_sh::Level2;
                            d_sh.roots[I] = ls2;
                        } else
                            ls2 = d_sh.roots[I];

                        for (b = 0; b < ls2->size(); ++b) {
                            if ((*ls2)[b].first == L)
                                break;
                        }
                        if (b == ls2->size()) {
                            ls3 = new Integrals_sh::Level3;
                            ls2->push_back(std::make_pair(L, ls3));
                        } else
                            ls3 = (*ls2)[b].second;

                        for (std::size_t Ki = 0; Ki < nk; ++Ki) {
                            std::size_t K = m_indices_buf2[Ki];
                            for (c = 0; c < ls3->size(); ++c) {
                                if ((*ls3)[c].first == K)
                                    break;
                            }
                            if (c == ls3->size()) {
                                ls4 = new Integrals_sh::Level4;
                                ls3->push_back(std::make_pair(K, ls4));
                            } else
                                ls4 = (*ls3)[c].second;

                            for (d = 0; d < ls4->size(); ++d)
                                if ((*ls4)[d] == J)
                                    break;
                            if (d == ls4->size())
                                ls4->push_back(J);
                        }
                    }
                }
            }
        }
    }
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

void RHF_LT_AO_MP2_EFieldHessian::make_partial_d_sh_dn(Integrals_sh& d_sh,
                                                       const Integrals& d4)
{
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo0 = mallinfo2();
#endif
    d_sh.roots.resize(m_no_shells);
    std::vector<std::size_t> tmp_sh(m_n);

    for (std::size_t i = 0; i < m_no_shells; ++i) {
        const unsigned pf = m_first_contraction_in_shell[i];
        const unsigned ps = m_shell_sizes[i];
        for (std::size_t j = pf; j < pf + ps; ++j)
            tmp_sh[j] = i;
    }

    for (std::size_t i = 0; i < d4.roots.size(); ++i) {
        Integrals::Level2* l2 = d4.roots[i];
        if (!l2)
            continue;
        for (std::size_t jj = 0; jj < l2->size(); ++jj) {
            Integrals::Level3* l3 = (*l2)[jj].second;
            if (!l3)
                continue;
            const std::size_t j = (*l2)[jj].first;
            for (std::size_t kk = 0; kk < l3->size(); ++kk) {
                Integrals::Level4* l4 = (*l3)[kk].second;
                if (!l4)
                    continue;
                const std::size_t k = (*l3)[kk].first;
                for (std::size_t ll = 0; ll < l4->size; ++ll) {
                    const std::size_t l = l4->indices[ll];
                    const double g = l4->values[ll];

                    const std::size_t I = tmp_sh[i];
                    const std::size_t J = tmp_sh[j];
                    const std::size_t K = tmp_sh[k];
                    //                    const std::size_t L = tmp_sh[l];

                    std::size_t b;
                    std::size_t c;
                    std::size_t d;

                    Integrals_sh::Level2* ls2;
                    Integrals_sh::Level3* ls3;
                    Integrals_sh::Level4* ls4;

                    std::size_t nl = 0;

                    for (std::size_t L = 0; L < m_no_shells; ++L) {
                        if (m_eps / 2 <
                            std::abs(g) * 2 * m_A_sh(I, J) * m_A_sh(K, L))
                            m_indices_buf2[nl++] = L;
                    }

                    if (nl) {

                        if (d_sh.roots[I] == 0) {
                            ls2 = new Integrals_sh::Level2;
                            d_sh.roots[I] = ls2;
                        } else
                            ls2 = d_sh.roots[I];

                        for (b = 0; b < ls2->size(); ++b) {
                            if ((*ls2)[b].first == J)
                                break;
                        }
                        if (b == ls2->size()) {
                            ls3 = new Integrals_sh::Level3;
                            ls2->push_back(std::make_pair(J, ls3));
                        } else
                            ls3 = (*ls2)[b].second;

                        for (c = 0; c < ls3->size(); ++c) {
                            if ((*ls3)[c].first == K)
                                break;
                        }
                        if (c == ls3->size()) {
                            ls4 = new Integrals_sh::Level4;
                            ls3->push_back(std::make_pair(K, ls4));
                        } else
                            ls4 = (*ls3)[c].second;

                        for (std::size_t Li = 0; Li < nl; ++Li) {
                            std::size_t L = m_indices_buf2[Li];
                            for (d = 0; d < ls4->size(); ++d)
                                if ((*ls4)[d] == L)
                                    break;
                            if (d == ls4->size())
                                ls4->push_back(L);
                        }
                    }

                    nl = 0;
                    for (std::size_t L = 0; L < m_no_shells; ++L) {
                        if (m_eps / 2 <
                            std::abs(g) * m_A_sh(K, J) * m_A_sh(I, L))
                            m_indices_buf2[nl++] = L;
                    }

                    if (nl) {
                        if (d_sh.roots[I] == 0) {
                            ls2 = new Integrals_sh::Level2;
                            d_sh.roots[I] = ls2;
                        } else
                            ls2 = d_sh.roots[I];

                        for (std::size_t Li = 0; Li < nl; ++Li) {
                            std::size_t L = m_indices_buf2[Li];

                            for (b = 0; b < ls2->size(); ++b) {
                                if ((*ls2)[b].first == L)
                                    break;
                            }
                            if (b == ls2->size()) {
                                ls3 = new Integrals_sh::Level3;
                                ls2->push_back(std::make_pair(L, ls3));
                            } else
                                ls3 = (*ls2)[b].second;

                            for (c = 0; c < ls3->size(); ++c) {
                                if ((*ls3)[c].first == K)
                                    break;
                            }
                            if (c == ls3->size()) {
                                ls4 = new Integrals_sh::Level4;
                                ls3->push_back(std::make_pair(K, ls4));
                            } else
                                ls4 = (*ls3)[c].second;

                            for (d = 0; d < ls4->size(); ++d)
                                if ((*ls4)[d] == J)
                                    break;
                            if (d == ls4->size())
                                ls4->push_back(J);
                        }
                    }
                }
            }
        }
    }
#ifdef HAVE_MALLINFO
    struct mallinfo2 minfo1 = mallinfo2();

    Log::instance().write("tree size (MB)",
                          (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
}

double
RHF_LT_AO_MP2_EFieldHessian::energy_partial_contribution(Integrals_sh& d_sh,
                                                         const Integrals& d4)
{

    m_requests.clear();
    double e2 = 0;
    double* buf_ptr = m_buf.data();

    const IJKLShellQuartetIndexIterator i_begin(&d_sh);
    const IJKLShellQuartetIndexIterator i_end = i_begin.make_end();
    for (IJKLShellQuartetIndexIterator i = i_begin; i != i_end; ++i) {
        const ShellQuartetIndex sqi = *i;
        const TwoElectronIntegralEngine::Request request = {
            sqi, false, buf_ptr};
        m_requests.push_back(request);

        buf_ptr += m_shell_sizes[sqi[0]] * m_shell_sizes[sqi[1]] *
                   m_shell_sizes[sqi[2]] * m_shell_sizes[sqi[3]];

        if (m_requests.size() == m_max_no_requests || std::next(i) == i_end) {
            m_2ei->calc(m_requests);

            for (std::size_t j = 0; j < m_requests.size(); ++j) {
                const TwoElectronIntegralEngine::Request& r = m_requests[j];
                double* result = r.results;

                const std::size_t P = r.shells[0];
                const std::size_t Q = r.shells[1];
                const std::size_t R = r.shells[2];
                const std::size_t S = r.shells[3];

                const unsigned ps = m_shell_sizes[P];
                const unsigned qs = m_shell_sizes[Q];
                const unsigned rs = m_shell_sizes[R];
                const unsigned ss = m_shell_sizes[S];

                const unsigned pf = m_first_contraction_in_shell[P];
                const unsigned qf = m_first_contraction_in_shell[Q];
                const unsigned rf = m_first_contraction_in_shell[R];
                const unsigned sf = m_first_contraction_in_shell[S];

                for (std::size_t i = pf; i < pf + ps; ++i) {
                    for (std::size_t j = qf; j < qf + qs; ++j) {
                        for (std::size_t k = rf; k < rf + rs; ++k) {
                            for (std::size_t l = sf; l < sf + ss; ++l) {
                                double g = *result++;

                                Integrals::Level2* l2 = d4.roots[i];
                                if (!l2)
                                    continue;

                                if (m_eps / 2 <
                                    2 * std::abs(g) * m_D(i, j) * m_D(k, l)) {
                                    std::size_t dji;
                                    for (dji = 0; dji < l2->size(); ++dji)
                                        if ((*l2)[dji].first == j)
                                            break;
                                    if (dji != l2->size()) {
                                        std::size_t dki;
                                        Integrals::Level3* l3 =
                                            (*l2)[dji].second;
                                        if (l3) {
                                            for (dki = 0; dki < l3->size();
                                                 ++dki)
                                                if ((*l3)[dki].first == k)
                                                    break;
                                            if (dki != l3->size()) {
                                                std::size_t dli;
                                                Integrals::Level4* l4 =
                                                    (*l3)[dki].second;
                                                if (l4) {
                                                    for (dli = 0;
                                                         dli < l4->size;
                                                         ++dli)
                                                        if (l4->indices[dli] ==
                                                            l)
                                                            break;
                                                    if (dli != l4->size)
                                                        e2 += 2 * g *
                                                              l4->values[dli];
                                                }
                                            }
                                        }
                                    }
                                }

                                if (m_eps / 2 <
                                    std::abs(g) * m_D(i, l) * m_D(k, j)) {
                                    std::size_t dli;
                                    for (dli = 0; dli < l2->size(); ++dli)
                                        if ((*l2)[dli].first == l)
                                            break;
                                    if (dli != l2->size()) {
                                        std::size_t dki;
                                        Integrals::Level3* l3 =
                                            (*l2)[dli].second;
                                        if (l3) {
                                            for (dki = 0; dki < l3->size();
                                                 ++dki)
                                                if ((*l3)[dki].first == k)
                                                    break;
                                            if (dki != l3->size()) {
                                                std::size_t dji;
                                                Integrals::Level4* l4 =
                                                    (*l3)[dki].second;
                                                if (l4) {
                                                    for (dji = 0;
                                                         dji < l4->size;
                                                         ++dji)
                                                        if (l4->indices[dji] ==
                                                            j)
                                                            break;
                                                    if (dji != l4->size)
                                                        e2 += -g *
                                                              l4->values[dji];
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            m_requests.clear();
            buf_ptr = m_buf.data();
        }
    }
    return e2;
}

Eigen::MatrixXd
RHF_LT_AO_MP2_EFieldHessian::Rup_partial_contribution(Integrals_sh& d_sh,
                                                      const Integrals& d4)
{
    Eigen::MatrixXd Rup = Eigen::MatrixXd::Zero(m_n, m_n);

    m_requests.clear();
    double* buf_ptr = m_buf.data();

    const IJKLShellQuartetIndexIterator i_begin(&d_sh);
    const IJKLShellQuartetIndexIterator i_end = i_begin.make_end();
    for (IJKLShellQuartetIndexIterator i = i_begin; i != i_end; ++i) {
        const ShellQuartetIndex sqi = *i;
        const TwoElectronIntegralEngine::Request request = {
            sqi, false, buf_ptr};
        m_requests.push_back(request);

        buf_ptr += m_shell_sizes[sqi[0]] * m_shell_sizes[sqi[1]] *
                   m_shell_sizes[sqi[2]] * m_shell_sizes[sqi[3]];

        if (m_requests.size() == m_max_no_requests || std::next(i) == i_end) {
            m_2ei->calc(m_requests);

            for (std::size_t j = 0; j < m_requests.size(); ++j) {
                const TwoElectronIntegralEngine::Request& r = m_requests[j];
                double* result = r.results;

                const std::size_t P = r.shells[0];
                const std::size_t Q = r.shells[1];
                const std::size_t R = r.shells[2];
                const std::size_t S = r.shells[3];

                const unsigned ps = m_shell_sizes[P];
                const unsigned qs = m_shell_sizes[Q];
                const unsigned rs = m_shell_sizes[R];
                const unsigned ss = m_shell_sizes[S];

                const unsigned pf = m_first_contraction_in_shell[P];
                const unsigned qf = m_first_contraction_in_shell[Q];
                const unsigned rf = m_first_contraction_in_shell[R];
                const unsigned sf = m_first_contraction_in_shell[S];

                for (std::size_t i = pf; i < pf + ps; ++i) {
                    for (std::size_t j = qf; j < qf + qs; ++j) {
                        for (std::size_t k = rf; k < rf + rs; ++k) {
                            for (std::size_t l = sf; l < sf + ss; ++l) {
                                const double g = *result++;

                                Integrals::Level2* l2 = d4.roots[i];
                                if (!l2)
                                    continue;

                                if (m_eps / 2 < 2 * std::abs(g) * m_D(i, j) *
                                                    m_max_C_col(l)) {
                                    std::size_t dji;
                                    for (dji = 0; dji < l2->size(); ++dji)
                                        if ((*l2)[dji].first == j)
                                            break;
                                    if (dji != l2->size()) {
                                        std::size_t dli;
                                        Integrals::Level3* l3 =
                                            (*l2)[dji].second;
                                        if (l3) {
                                            for (dli = 0; dli < l3->size();
                                                 ++dli)
                                                if ((*l3)[dli].first == l)
                                                    break;
                                            if (dli != l3->size()) {
                                                std::size_t dki;
                                                Integrals::Level4* l4 =
                                                    (*l3)[dli].second;
                                                if (l4) {
                                                    for (dki = 0;
                                                         dki < l4->size;
                                                         ++dki) {
                                                        std::size_t kp =
                                                            l4->indices[dki];
                                                        Rup(kp, k) +=
                                                            2 * g *
                                                            l4->values[dki];
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }

                                if (m_eps / 2 <
                                    std::abs(g) * m_D(i, l) * m_max_D_row(j)) {
                                    std::size_t dji;
                                    for (dji = 0; dji < l2->size(); ++dji)
                                        if ((*l2)[dji].first == l)
                                            break;
                                    if (dji != l2->size()) {
                                        Integrals::Level3* l3 =
                                            (*l2)[dji].second;
                                        if (l3) {
                                            std::size_t dli;
                                            for (dli = 0; dli < l3->size();
                                                 ++dli)
                                                if ((*l3)[dli].first == j)
                                                    break;
                                            if (dli != l3->size()) {
                                                std::size_t dki;
                                                Integrals::Level4* l4 =
                                                    (*l3)[dli].second;
                                                if (l4) {
                                                    for (dki = 0;
                                                         dki < l4->size;
                                                         ++dki) {
                                                        std::size_t kp =
                                                            l4->indices[dki];
                                                        Rup(kp, k) -=
                                                            g * l4->values[dki];
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            m_requests.clear();
            buf_ptr = m_buf.data();
        }
    }

    return Rup;
}

Eigen::MatrixXd
RHF_LT_AO_MP2_EFieldHessian::Rdn_partial_contribution(Integrals_sh& d_sh,
                                                      const Integrals& d4)
{
    Eigen::MatrixXd Rdn = Eigen::MatrixXd::Zero(m_n, m_n);

    m_requests.clear();
    double* buf_ptr = m_buf.data();

    const IJKLShellQuartetIndexIterator i_begin(&d_sh);
    const IJKLShellQuartetIndexIterator i_end = i_begin.make_end();
    for (IJKLShellQuartetIndexIterator i = i_begin; i != i_end; ++i) {
        const ShellQuartetIndex sqi = *i;
        const TwoElectronIntegralEngine::Request request = {
            sqi, false, buf_ptr};
        m_requests.push_back(request);

        buf_ptr += m_shell_sizes[sqi[0]] * m_shell_sizes[sqi[1]] *
                   m_shell_sizes[sqi[2]] * m_shell_sizes[sqi[3]];

        if (m_requests.size() == m_max_no_requests || std::next(i) == i_end) {
            m_2ei->calc(m_requests);

            for (std::size_t j = 0; j < m_requests.size(); ++j) {
                const TwoElectronIntegralEngine::Request& r = m_requests[j];
                double* result = r.results;

                const std::size_t P = r.shells[0];
                const std::size_t Q = r.shells[1];
                const std::size_t R = r.shells[2];
                const std::size_t S = r.shells[3];

                const unsigned ps = m_shell_sizes[P];
                const unsigned qs = m_shell_sizes[Q];
                const unsigned rs = m_shell_sizes[R];
                const unsigned ss = m_shell_sizes[S];

                const unsigned pf = m_first_contraction_in_shell[P];
                const unsigned qf = m_first_contraction_in_shell[Q];
                const unsigned rf = m_first_contraction_in_shell[R];
                const unsigned sf = m_first_contraction_in_shell[S];

                for (std::size_t i = pf; i < pf + ps; ++i) {

                    const double max_D_row_i = m_max_D_row(i);
                    const double* const D_i = &m_D(i, 0);

                    const Integrals::Level2* const l2 = d4.roots[i];

                    for (std::size_t j = qf; j < qf + qs; ++j) {

                        const double D_ij = m_D(i, j);

                        double* const Rdn_j = &Rdn(j, 0);

                        for (std::size_t k = rf; k < rf + rs; ++k) {

                            const double max_B_row_k = m_max_B_row(k);
                            const double D_kj = m_D(k, j);
                            const double* const B_k = &m_B(k, 0);

                            for (std::size_t l = sf; l < sf + ss; ++l) {

                                const double g = *result++;

                                if (!l2)
                                    continue;

                                const double ag = std::abs(g);

                                double* const Rdn_l = &Rdn(l, 0);

                                if (m_eps / 2 < 2 * ag * D_ij * max_B_row_k) {
                                    std::size_t dji;
                                    for (dji = 0; dji < l2->size(); ++dji)
                                        if ((*l2)[dji].first == j)
                                            break;
                                    if (dji != l2->size()) {
                                        std::size_t dki;
                                        Integrals::Level3* l3 =
                                            (*l2)[dji].second;
                                        if (l3) {
                                            for (dki = 0; dki < l3->size();
                                                 ++dki)
                                                if ((*l3)[dki].first == k)
                                                    break;
                                            if (dki != l3->size()) {
                                                std::size_t dli;
                                                Integrals::Level4* l4 =
                                                    (*l3)[dki].second;
                                                if (l4) {
                                                    const std::size_t* indices =
                                                        l4->indices;
                                                    const double* values =
                                                        l4->values;
                                                    for (dli = 0;
                                                         dli < l4->size;
                                                         ++dli) {
                                                        const std::size_t lp =
                                                            *indices++;
                                                        const double vp =
                                                            *values++;
                                                        // if (m_eps/2 < 2 * ag
                                                        // * D_ij * B_k[lp])
                                                        /*Rdn(lp, l)*/ Rdn_l
                                                            [lp] +=
                                                            2 * g *
                                                            l4->values[dli];
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }

                                if (m_eps / 2 < ag * max_D_row_i * D_kj) {
                                    std::size_t dji;
                                    for (dji = 0; dji < l2->size(); ++dji)
                                        if ((*l2)[dji].first == l)
                                            break;
                                    if (dji != l2->size()) {
                                        std::size_t dki;
                                        Integrals::Level3* l3 =
                                            (*l2)[dji].second;
                                        if (l3) {
                                            for (dki = 0; dki < l3->size();
                                                 ++dki)
                                                if ((*l3)[dki].first == k)
                                                    break;
                                            if (dki != l3->size()) {
                                                std::size_t dli;
                                                Integrals::Level4* l4 =
                                                    (*l3)[dki].second;
                                                if (l4) {
                                                    const std::size_t* indices =
                                                        l4->indices;
                                                    const double* values =
                                                        l4->values;
                                                    for (dli = 0;
                                                         dli < l4->size;
                                                         ++dli) {
                                                        const std::size_t lp =
                                                            *indices++;
                                                        const double vp =
                                                            *values++;
                                                        // if (m_eps/2 < ag *
                                                        // D_i[lp] * D_kj)
                                                        /*Rdn(lp, j)*/ Rdn_j
                                                            [lp] -= g * vp;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            m_requests.clear();
            buf_ptr = m_buf.data();
        }
    }

    return Rdn;
}

void RHF_LT_AO_MP2_EFieldHessian::make_local_matrices(const std::size_t ib,
                                                      const std::size_t ie)
{

    la::resize(m_X_local, m_n);
    la::resize(m_X_local_sh, m_no_shells);

    for (std::size_t ii = 0; ii < m_n; ++ii) {
        double max = 0;
        for (std::size_t i = ib; i < ie; ++i)
            if (std::abs(m_X(ii, i)) > max)
                max = std::abs(m_X(ii, i));
        m_X_local(ii) = max;
    }

    for (std::size_t j = 0; j < m_no_shells; ++j) {
        const unsigned qf = m_first_contraction_in_shell[j];
        const unsigned qs = m_shell_sizes[j];
        double max = 0;
        for (std::size_t l = qf; l < qf + qs; ++l)
            if (m_X_local(l) > max)
                max = m_X_local(l);
        m_X_local_sh(j) = max;
    }

    la::resize(m_D_local, m_n, m_n);
    la::resize(m_D_sh_local, m_no_shells, m_no_shells);

    for (std::size_t mi = 0; mi < m_n; ++mi)
        for (std::size_t ni = 0; ni < m_n; ++ni) {
            double D_mi_ni = 0;
            for (std::size_t sigma = ib; sigma < ie; ++sigma)
                D_mi_ni += std::abs(m_X(mi, sigma)) * m_C(sigma, ni);
            m_D_local(mi, ni) = std::min(m_D1(mi, ni), D_mi_ni);
        }

    for (std::size_t i = 0; i < m_no_shells; ++i) {
        const unsigned pf = m_first_contraction_in_shell[i];
        const unsigned ps = m_shell_sizes[i];
        for (std::size_t j = 0; j < m_no_shells; ++j) {
            const unsigned qf = m_first_contraction_in_shell[j];
            const unsigned qs = m_shell_sizes[j];
            double max_D = m_D_local(pf, qf);
            for (std::size_t k = pf; k < pf + ps; ++k)
                for (std::size_t l = qf; l < qf + qs; ++l)
                    if (max_D < m_D_local(k, l))
                        max_D = m_D_local(k, l);
            m_D_sh_local(i, j) = max_D;
        }
    }

    m_max_C_local = 0;
    m_max_C_col_local = Eigen::VectorXd::Zero(m_n);

    for (std::size_t mi = 0; mi < m_n; ++mi) {
        double max = 0;
        for (std::size_t i = ib; i < ie; ++i)
            if (max < m_C(i, mi))
                max = m_C(i, mi);
        m_max_C_col_local(mi) = max;

        if (m_max_C_local < max)
            m_max_C_local = max;
    }

    m_max_B_local = 0;
    m_max_B_col_local = Eigen::VectorXd::Zero(m_n);

    for (std::size_t mi = 0; mi < m_n; ++mi) {
        double max = 0;
        for (std::size_t i = ib; i < ie; ++i)
            if (max < m_B(i, mi))
                max = m_B(i, mi);
        m_max_B_col_local(mi) = max;

        if (m_max_B_local < max)
            m_max_B_local = max;
    }

    m_max_A_local = 0;
    m_max_A_row_local = Eigen::VectorXd::Zero(m_n);

    for (std::size_t mi = 0; mi < m_n; ++mi) {
        double max = 0;
        for (std::size_t i = ib; i < ie; ++i)
            if (max < m_A(mi, i))
                max = m_A(mi, i);
        m_max_A_row_local(mi) = max;

        if (m_max_A_local < max)
            m_max_A_local = max;
    }

    m_max_D_col_local = Eigen::VectorXd::Zero(m_n);

    for (std::size_t mi = 0; mi < m_n; ++mi) {
        double max = 0;
        for (std::size_t i = ib; i < ie; ++i)
            if (max < m_D(i, mi))
                max = m_D(i, mi);
        m_max_D_col_local(mi) = max;
    }
}
