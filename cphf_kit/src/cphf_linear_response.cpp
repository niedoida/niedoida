/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <iostream>
#include <utility>
#include <vector>

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "core_kit/symmetry_data.hpp"
#include "cphf_kit/cphf_linear_response.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/gmres.hpp"
#include "scf_kit/scf_kit.hpp"

namespace {

    // ######################################################################################################
    // ###################################### [ funkcje pomocnicze ]
    // ########################################
    // ######################################################################################################

    // The CPHF unknowns are Nocc x Nvirt matrices (one per spin in the
    // unrestricted case); the linear solver sees them as one vector, packed
    // column by column, alpha before beta.

    Eigen::VectorXd mat_to_vec(const Eigen::MatrixXd& A)
    {
        return Eigen::Map<const Eigen::VectorXd>(A.data(), A.size());
    }

    Eigen::VectorXd two_mat_to_vec(const Eigen::MatrixXd& A_alpha,
                                   const Eigen::MatrixXd& A_beta)
    {
        Eigen::VectorXd a(A_alpha.size() + A_beta.size());
        a << mat_to_vec(A_alpha), mat_to_vec(A_beta);
        return a;
    }

    void vec_to_mat(const Eigen::VectorXd& a, Eigen::MatrixXd& A)
    {
        A = Eigen::Map<const Eigen::MatrixXd>(a.data(), A.rows(), A.cols());
    }

    void vec_to_two_mat(const Eigen::VectorXd& a,
                        Eigen::MatrixXd& A_alpha,
                        Eigen::MatrixXd& A_beta)
    {
        A_alpha = Eigen::Map<const Eigen::MatrixXd>(
            a.data(), A_alpha.rows(), A_alpha.cols());
        A_beta = Eigen::Map<const Eigen::MatrixXd>(
            a.data() + A_alpha.size(), A_beta.rows(), A_beta.cols());
    }

    // ..............................................................................
    // .............................. DEFINICJA KONTEKSTOW
    // ..........................
    // ..............................................................................
    // .....  konteksty przechowuja dane potrzebne operatorowi x -> Ax
    // ...... oraz preconditionerowi x -> PCx
    // ..............................................................................

    struct cphf_context_UHF {
        cphf_context_UHF(
            Eigen::MatrixXd C_alpha,
            Eigen::MatrixXd C_beta,
            Eigen::VectorXd eps_alpha,
            Eigen::VectorXd eps_beta,
            unsigned n_occ_alpha,
            unsigned n_occ_beta,
            std::unique_ptr<niedoida::core::HFFockMatrixGenerator> fmg,
            niedoida::cphf::TwoElectronResponse response);
        Eigen::MatrixXd C_alpha;
        Eigen::MatrixXd C_beta;
        Eigen::VectorXd eps_alpha;
        Eigen::VectorXd eps_beta;
        unsigned n_occ_alpha;
        unsigned n_occ_beta;
        std::unique_ptr<niedoida::core::HFFockMatrixGenerator> fmg;
        niedoida::cphf::TwoElectronResponse response;
    };

    cphf_context_UHF::cphf_context_UHF(
        Eigen::MatrixXd C_alpha,
        Eigen::MatrixXd C_beta,
        Eigen::VectorXd eps_alpha,
        Eigen::VectorXd eps_beta,
        unsigned n_occ_alpha,
        unsigned n_occ_beta,
        std::unique_ptr<niedoida::core::HFFockMatrixGenerator> fmg,
        niedoida::cphf::TwoElectronResponse response) :
        C_alpha(C_alpha),
        C_beta(C_beta),
        eps_alpha(eps_alpha),
        eps_beta(eps_beta),
        n_occ_alpha(n_occ_alpha),
        n_occ_beta(n_occ_beta),
        fmg(std::move(fmg)),
        response(std::move(response))
    {
    }

    struct cphf_context_RHF {
        cphf_context_RHF(
            Eigen::MatrixXd C,
            Eigen::VectorXd eps,
            unsigned n_occ,
            std::unique_ptr<niedoida::core::FockMatrixGenerator> fmg,
            niedoida::cphf::TwoElectronResponse response);

        Eigen::MatrixXd C;
        Eigen::VectorXd eps;
        unsigned n_occ;
        std::unique_ptr<niedoida::core::FockMatrixGenerator> fmg;
        niedoida::cphf::TwoElectronResponse response;
    };

    cphf_context_RHF::cphf_context_RHF(
        Eigen::MatrixXd C,
        Eigen::VectorXd eps,
        unsigned n_occ,
        std::unique_ptr<niedoida::core::FockMatrixGenerator> fmg,
        niedoida::cphf::TwoElectronResponse response) :
        C(C),
        eps(eps),
        n_occ(n_occ),
        fmg(std::move(fmg)),
        response(std::move(response))
    {
    }

    // ...................................................................................
    // .....................DEFINICJA FUNKCJI POTRZEBNYVH DO
    // .............................
    // .....................PRECONDITIONINGu
    // .............................................
    // ...................................................................................

    void pcApply_UHF(const cphf_context_UHF* ctx,
                     const Eigen::VectorXd& x,
                     Eigen::VectorXd& PCx)
    {
        // Logger::Section section(Log::instance(), "pcApply_UHF");
        const Eigen::VectorXd& eps_alpha = ctx->eps_alpha;
        const Eigen::VectorXd& eps_beta = ctx->eps_beta;
        const std::size_t n = ctx->C_alpha.cols();
        const std::size_t n_occ_alpha = ctx->n_occ_alpha;
        const std::size_t n_occ_beta = ctx->n_occ_beta;
        const std::size_t n_virt_alpha = n - n_occ_alpha;
        const std::size_t n_virt_beta = n - n_occ_beta;
        Eigen::MatrixXd X_alpha = Eigen::MatrixXd::Zero(n_occ_alpha, n_virt_alpha);
        Eigen::MatrixXd X_beta = Eigen::MatrixXd::Zero(n_occ_beta, n_virt_beta);
        vec_to_two_mat(x, X_alpha, X_beta);
        Eigen::MatrixXd PCX_alpha = Eigen::MatrixXd::Zero(n_occ_alpha, n_virt_alpha);
        Eigen::MatrixXd PCX_beta = Eigen::MatrixXd::Zero(n_occ_beta, n_virt_beta);
        for (std::size_t a = 0; a < n_occ_alpha; ++a)
            for (std::size_t r = n_occ_alpha; r < n; ++r)
                PCX_alpha(a, r - n_occ_alpha) = 0.7 * 1.0 / 2.0 /
                                                (eps_alpha(r) - eps_alpha(a)) *
                                                X_alpha(a, r - n_occ_alpha);
        for (std::size_t a = 0; a < n_occ_beta; ++a)
            for (std::size_t r = n_occ_beta; r < n; ++r)
                PCX_beta(a, r - n_occ_beta) = 0.7 * 1.0 / 2.0 /
                                              (eps_beta(r) - eps_beta(a)) *
                                              X_beta(a, r - n_occ_beta);
        PCx = two_mat_to_vec(PCX_alpha, PCX_beta);
    }

    void pcApply_RHF(const cphf_context_RHF* ctx,
                     const Eigen::VectorXd& x,
                     Eigen::VectorXd& PCx)
    {
        // Logger::Section section(Log::instance(), "pcApply_RHF (cphf)");
        const Eigen::VectorXd& eps = ctx->eps;
        const Eigen::MatrixXd& C = ctx->C;
        const std::size_t n = C.cols();
        const std::size_t n_occ = ctx->n_occ;
        const std::size_t n_virt = n - n_occ;
        Eigen::MatrixXd X = Eigen::MatrixXd::Zero(n_occ, n_virt);
        vec_to_mat(x, X);
        Eigen::MatrixXd PCX = Eigen::MatrixXd::Zero(n_occ, n_virt);
        for (std::size_t a = 0; a < n_occ; ++a)
            for (std::size_t r = n_occ; r < n; r++)
                PCX(a, r - n_occ) =
                    0.7 * 1.0 / 2.0 / (eps(r) - eps(a)) * X(a, r - n_occ);
        PCx = mat_to_vec(PCX);
    }

    // ..................................................................................
    // .....................DEFINICJA FUNKCJI WYKONUJACYCH
    // .............................
    // .....................MNOZENIE: MACIERZ GLOWNA UKLADU ROWNAN CPHF (Mat A)
    // .........
    // .............................. razy
    // ..............................................
    // .............................. WEKTOR PROBNY (x)
    // .............................
    // ..................................................................................
    // ... x ma Nocc * Nvirt elementow [RHF], lub
    // ...................................
    // ... x ma Nocc_alpha * Nvirt_alpha + Nocc_beta * Nvirt_beta elementow
    // [UHF] ...
    // ..................................................................................

    void mult_UHF(const cphf_context_UHF* ctx,
                  const Eigen::VectorXd& x,
                  Eigen::VectorXd& Ax)
    {
        // Logger::Section section(Log::instance(), "mult_UHF (cphf)");
        const Eigen::VectorXd& eps_alpha = ctx->eps_alpha;
        const Eigen::VectorXd& eps_beta = ctx->eps_beta;
        const Eigen::MatrixXd& C_alpha = ctx->C_alpha;
        const Eigen::MatrixXd& C_beta = ctx->C_beta;
        const std::size_t n = C_alpha.cols();
        const std::size_t n_occ_alpha = ctx->n_occ_alpha;
        const std::size_t n_occ_beta = ctx->n_occ_beta;
        const std::size_t n_virt_alpha = n - n_occ_alpha;
        const std::size_t n_virt_beta = n - n_occ_beta;
        niedoida::core::HFFockMatrixGenerator& fmg = *ctx->fmg;
        Eigen::MatrixXd X_alpha = Eigen::MatrixXd::Zero(n_occ_alpha, n_virt_alpha);
        Eigen::MatrixXd X_beta = Eigen::MatrixXd::Zero(n_occ_beta, n_virt_beta);
        vec_to_two_mat(x, X_alpha, X_beta);
        Eigen::MatrixXd AX_alpha = Eigen::MatrixXd::Zero(n_occ_alpha, n_virt_alpha);
        Eigen::MatrixXd AX_beta = Eigen::MatrixXd::Zero(n_occ_beta, n_virt_beta);
        for (std::size_t a = 0; a < n_occ_alpha; ++a)
            for (std::size_t r = n_occ_alpha; r < n; ++r)
                AX_alpha(a, r - n_occ_alpha) = 2 *
                                               (eps_alpha(r) - eps_alpha(a)) *
                                               X_alpha(a, r - n_occ_alpha);
        for (std::size_t a = 0; a < n_occ_beta; ++a)
            for (std::size_t r = n_occ_beta; r < n; ++r)
                AX_beta(a, r - n_occ_beta) =
                    2 * (eps_beta(r) - eps_beta(a)) * X_beta(a, r - n_occ_beta);
        Eigen::MatrixXd P_alpha = C_alpha.middleCols(0, (n_occ_alpha - 1) + 1) * X_alpha *
                            C_alpha.middleCols(n_occ_alpha, (n - 1) - n_occ_alpha + 1).transpose();
        P_alpha = P_alpha + P_alpha.transpose().eval();
        Eigen::MatrixXd P_beta = C_beta.middleCols(0, (n_occ_beta - 1) + 1) * X_beta *
                           C_beta.middleCols(n_occ_beta, (n - 1) - n_occ_beta + 1).transpose();
        P_beta = P_beta + P_beta.transpose().eval();
        fmg.set_density_matrix(P_alpha, P_beta);
        const niedoida::cphf::TwoElectronResponse& response = ctx->response;
        const Eigen::MatrixXd matJ = fmg.coulomb_matrix();
        // -K, and the changes of the exchange-correlation potentials
        Eigen::MatrixXd matK_alpha =
            response.exact_exchange *
            fmg.exchange_matrix(niedoida::core::SPIN_ALPHA);
        Eigen::MatrixXd matK_beta =
            response.exact_exchange *
            fmg.exchange_matrix(niedoida::core::SPIN_BETA);
        if (response.xc) {
            const auto dV = response.xc(P_alpha, P_beta);
            matK_alpha += dV[niedoida::core::SPIN_ALPHA];
            matK_beta += dV[niedoida::core::SPIN_BETA];
        }
        AX_alpha += C_alpha.middleCols(0, (n_occ_alpha - 1) + 1).transpose() *
                    (2 * matJ + 2 * matK_alpha) *
                    C_alpha.middleCols(n_occ_alpha, (n - 1) - n_occ_alpha + 1);
        AX_beta += C_beta.middleCols(0, (n_occ_beta - 1) + 1).transpose() *
                   (2 * matJ + 2 * matK_beta) * C_beta.middleCols(n_occ_beta, (n - 1) - n_occ_beta + 1);
        Ax = two_mat_to_vec(AX_alpha, AX_beta);
    }

    // ................................................. mult_RHF
    // ..............................................

    void mult_RHF(const cphf_context_RHF* ctx,
                  const Eigen::VectorXd& x,
                  Eigen::VectorXd& Ax)
    {
        // Logger::Section section(Log::instance(), "mult_RHF (cphf)");
        const Eigen::VectorXd& eps = ctx->eps;
        const Eigen::MatrixXd& C = ctx->C;
        const std::size_t n = C.cols();
        const std::size_t n_occ = ctx->n_occ;
        const std::size_t n_virt = n - n_occ;
        niedoida::core::FockMatrixGenerator& fmg = *ctx->fmg;
        Eigen::MatrixXd X = Eigen::MatrixXd::Zero(n_occ, n_virt);
        vec_to_mat(x, X);
        Eigen::MatrixXd AX = Eigen::MatrixXd::Zero(n_occ, n_virt);
        for (std::size_t a = 0; a < n_occ; ++a)
            for (std::size_t r = n_occ; r < n; r++)
                AX(a, r - n_occ) = 2 * (eps(r) - eps(a)) * X(a, r - n_occ);
        Eigen::MatrixXd P = niedoida::scf::density_matrix(C, n_occ);
        Eigen::MatrixXd fakeP = C.middleCols(0, (n_occ - 1) + 1) * X * C.middleCols(n_occ, (n - 1) - n_occ + 1).transpose();
        fakeP = fakeP + fakeP.transpose().eval();
        fmg.set_density_matrix_for_CPHF(P, P, fakeP, fakeP);
        const Eigen::MatrixXd matJ = fmg.coulomb_matrix();
        // -K, and the change of the exchange-correlation potential
        Eigen::MatrixXd matK =
            ctx->response.exact_exchange *
            fmg.exchange_matrix_deriv_C(niedoida::core::SPIN_ALPHA);
        if (ctx->response.xc)
            matK += ctx->response.xc(fakeP, fakeP)[niedoida::core::SPIN_ALPHA];
        AX += C.middleCols(0, (n_occ - 1) + 1).transpose() * (2 * matJ + 2 * matK) *
              C.middleCols(n_occ, (n - 1) - n_occ + 1);
        Ax = mat_to_vec(AX);
    }

    // the irreps of the excitations from the no_occ first MOs of C to the
    // others, packed like the unknowns (see CPHF_linearResponse::irreps)
    std::vector<std::size_t>
    excitation_irreps(const niedoida::core::System& system,
                      const Eigen::MatrixXd& C,
                      std::size_t no_occ)
    {
        const niedoida::core::SymmetryData* symmetry = system.scf_symmetry.get();
        if (!symmetry)
            return {};

        const std::vector<std::size_t> mo = symmetry->orbital_irreps(C);
        std::vector<std::size_t> irreps;
        for (std::size_t a = no_occ; a < mo.size(); ++a)
            for (std::size_t i = 0; i < no_occ; ++i)
                irreps.push_back(symmetry->irrep_product(mo[i], mo[a]));
        return irreps;
    }

    // The unknowns of the irrep that the right-hand side b belongs to; all of
    // them if it has parts in several, or if the irreps are not known (empty).
    std::vector<Eigen::Index> coupled_unknowns(const std::vector<std::size_t>& irreps,
                                               const Eigen::VectorXd& b)
    {
        std::vector<Eigen::Index> all, coupled;
        Eigen::Index max = 0;
        if (b.size() > 0)
            b.cwiseAbs().maxCoeff(&max);
        bool pure = !irreps.empty();
        for (Eigen::Index i = 0; i < b.size(); ++i) {
            all.push_back(i);
            if (irreps.empty())
                continue;
            if (irreps[std::size_t(i)] == irreps[std::size_t(max)])
                coupled.push_back(i);
            else if (b(i) != 0)
                pure = false;
        }
        return pure ? coupled : all;
    }

    // Solves A x = b for the unknowns of the irrep of b only. The matrix has
    // no elements between different irreps, but the other unknowns would not
    // stay zero: the integration grid of the exchange-correlation kernel is
    // symmetric only approximately, and GMRES amplifies the rounding errors in
    // its vectors as the residual falls. With a part in another irrep a
    // response density needs all the shell quartets.
    niedoida::misc::GMRESResult solve(const std::vector<std::size_t>& irreps,
                                      const niedoida::misc::LinearMap& apply_A,
                                      const niedoida::misc::LinearMap& apply_M,
                                      const Eigen::VectorXd& b,
                                      Eigen::VectorXd& x)
    {
        const std::vector<Eigen::Index> rows = coupled_unknowns(irreps, b);
        const auto restricted = [&rows, &b](const niedoida::misc::LinearMap& apply) {
            return [&rows, &b, &apply](const Eigen::VectorXd& v, Eigen::VectorXd& w) {
                Eigen::VectorXd full_v = Eigen::VectorXd::Zero(b.size());
                Eigen::VectorXd full_w(b.size());
                full_v(rows) = v;
                apply(full_v, full_w);
                w = full_w(rows);
            };
        };
        const Eigen::VectorXd part_b = b(rows);
        Eigen::VectorXd part_x = x(rows);
        const niedoida::misc::GMRESResult result =
            niedoida::misc::gmres(restricted(apply_A), restricted(apply_M), part_b, part_x);
        x.setZero();
        x(rows) = part_x;
        return result;
    }

    void log_solver_result(const niedoida::misc::GMRESResult& result)
    {
        namespace io = niedoida::io;
        io::Log::instance().write(io::Logger::TERSE,
                                  "solver - convergence",
                                  niedoida::misc::to_string(result.status));
        io::Log::instance().write(io::Logger::TERSE,
                                  "solver - iterations number",
                                  int(result.iterations));
        io::Log::instance().write(io::Logger::TERSE,
                                  "solver - relative residual",
                                  result.error);
        if (!result.converged())
            throw niedoida::cphf::CPHF_linearResponse_solver_exception(
                niedoida::misc::to_string(result.status),
                result.iterations);
    }

} // Koniec anonimowej przestrzeni nazw

namespace niedoida {
    namespace cphf {

        // ###############################################################################################
        // ##################     CPHF_linearResponse_UHF
        // ###########################################
        // ###############################################################################################

        CPHF_linearResponse_UHF::CPHF_linearResponse_UHF(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            const Eigen::MatrixXd& mo_coeffs_alpha,
            const Eigen::MatrixXd& mo_coeffs_beta,
            const Eigen::VectorXd& mo_energies_alpha,
            const Eigen::VectorXd& mo_energies_beta,
            const TwoElectronResponse& response) :
            N(mo_energies_alpha.size()),
            Nocc_alpha(system->no_electrons(core::SPIN_ALPHA)),
            Nocc_beta(system->no_electrons(core::SPIN_BETA)),
            Nvirt_alpha(N - Nocc_alpha),
            Nvirt_beta(N - Nocc_beta),
            matS(*system->basis_set.overlap_matrix),
            matFreeC_alpha(mo_coeffs_alpha),
            matFreeC_beta(mo_coeffs_beta),
            vecFreeEorb_alpha(mo_energies_alpha),
            vecFreeEorb_beta(mo_energies_beta),
            system(system),
            ctx_ptr(new cphf_context_UHF(
                matFreeC_alpha,
                matFreeC_beta,
                vecFreeEorb_alpha,
                vecFreeEorb_beta,
                Nocc_alpha,
                Nocc_beta,
                std::unique_ptr<core::HFFockMatrixGenerator>(
                    new core::HFFockMatrixGenerator(
                        system,
                        std::unique_ptr<core::JKMatrixGenerator>(
                            new core::CombinedJKMatrixGenerator(
                                system,
                                ie_factory,
                                1e-11,
                                10 * 16 * 1024 * 1024,
                                std::unique_ptr<core::ShellQuartetPetiteList>(
                                    new core::NoSymmetryPetiteList()))))),
                response))

        {
        }

        CPHF_linearResponse_UHF::~CPHF_linearResponse_UHF()
        {
            delete (static_cast<cphf_context_UHF*>(ctx_ptr));
        }

        void CPHF_linearResponse_UHF::solveCPHFequations_given_DDE(
            const Eigen::MatrixXd& DDE_over_DxDkappa_alpha,
            const Eigen::MatrixXd& DDE_over_DxDkappa_beta)
        {
            io::Log::Section log_section(
                "cphf linearResponse(unrestricted) solver");
            const Eigen::VectorXd b = two_mat_to_vec(-DDE_over_DxDkappa_alpha,
                                                     -DDE_over_DxDkappa_beta);
            // Initial guess:
            Eigen::MatrixXd X_alpha = Eigen::MatrixXd::Zero(Nocc_alpha, Nvirt_alpha);
            Eigen::MatrixXd X_beta = Eigen::MatrixXd::Zero(Nocc_beta, Nvirt_beta);
            for (std::size_t a = 0; a < Nocc_alpha; ++a)
                for (std::size_t r = Nocc_alpha; r < N; r++)
                    X_alpha(a, r - Nocc_alpha) =
                        -1.0 / 2.0 /
                        (vecFreeEorb_alpha(r) - vecFreeEorb_alpha(a)) *
                        DDE_over_DxDkappa_alpha(a, r - Nocc_alpha);
            for (std::size_t a = 0; a < Nocc_beta; ++a)
                for (std::size_t r = Nocc_beta; r < N; r++)
                    X_beta(a, r - Nocc_beta) =
                        -1.0 / 2.0 /
                        (vecFreeEorb_beta(r) - vecFreeEorb_beta(a)) *
                        DDE_over_DxDkappa_beta(a, r - Nocc_beta);
            Eigen::VectorXd x = two_mat_to_vec(X_alpha, X_beta);
            // Rozwiazanie rownan CPHF
            const cphf_context_UHF* ctx =
                static_cast<const cphf_context_UHF*>(ctx_ptr);
            const misc::GMRESResult result = solve(
                irreps(),
                [ctx](const Eigen::VectorXd& v, Eigen::VectorXd& Av) {
                    mult_UHF(ctx, v, Av);
                },
                [ctx](const Eigen::VectorXd& v, Eigen::VectorXd& PCv) {
                    pcApply_UHF(ctx, v, PCv);
                },
                b,
                x);
            log_solver_result(result);
            Dkappa_over_Dx[0].resize(Nocc_alpha, Nvirt_alpha);
            Dkappa_over_Dx[1].resize(Nocc_beta, Nvirt_beta);
            vec_to_two_mat(x, Dkappa_over_Dx[0], Dkappa_over_Dx[1]);
        }

        Eigen::MatrixXd CPHF_linearResponse_UHF::get_solution(core::Spin spin) const
        {
            return Dkappa_over_Dx[spin];
        }

        bool CPHF_linearResponse_UHF::is_restricted() const { return false; }

        std::vector<std::size_t> CPHF_linearResponse_UHF::irreps() const
        {
            std::vector<std::size_t> r =
                excitation_irreps(*system, matFreeC_alpha, Nocc_alpha);
            const std::vector<std::size_t> beta =
                excitation_irreps(*system, matFreeC_beta, Nocc_beta);
            r.insert(r.end(), beta.begin(), beta.end());
            if (r.size() != Nocc_alpha * Nvirt_alpha + Nocc_beta * Nvirt_beta)
                r.clear();
            return r;
        }

        // ###############################################################################################
        // ##################     CPHF_linearResponse_RHF
        // ###########################################
        // ###############################################################################################

        CPHF_linearResponse_RHF::CPHF_linearResponse_RHF(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& mo_energies,
            const TwoElectronResponse& response) :
            N(mo_energies.size()),
            Nocc(system->no_electrons(core::SPIN_ALPHA)),
            Nvirt(mo_energies.size() - Nocc),
            matS(*system->basis_set.overlap_matrix),
            matFreeC(mo_coeffs),
            vecFreeEorb(mo_energies),
            system(system),
            Dkappa_over_Dx(Eigen::MatrixXd::Zero(Nocc, Nvirt)),
            ctx_ptr(new cphf_context_RHF(
                matFreeC,
                vecFreeEorb,
                Nocc,
                std::unique_ptr<core::HFFockMatrixGenerator>(
                    new core::HFFockMatrixGenerator(
                        system,
                        std::unique_ptr<core::JKMatrixGenerator>(
                            new core::CombinedJKMatrixGenerator(
                                system,
                                ie_factory,
                                1e-11,
                                10 * 16 * 1024 * 1024,
                                std::unique_ptr<core::ShellQuartetPetiteList>(
                                    new core::NoSymmetryPetiteList()))))),
                response))
        {
        }

        CPHF_linearResponse_RHF::CPHF_linearResponse_RHF(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            std::shared_ptr<const core::FockMatrixGeneratorFactory>
                fm_gen_factory,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& mo_energies) :
            N(mo_energies.size()),
            Nocc(system->no_electrons(core::SPIN_ALPHA)),
            Nvirt(mo_energies.size() - Nocc),
            matS(*system->basis_set.overlap_matrix),
            matFreeC(mo_coeffs),
            vecFreeEorb(mo_energies),
            system(system),
            Dkappa_over_Dx(Eigen::MatrixXd::Zero(Nocc, Nvirt)),
            ctx_ptr(
                new cphf_context_RHF(matFreeC,
                                     vecFreeEorb,
                                     Nocc,
                                     fm_gen_factory->make(system),
                                     TwoElectronResponse()))
        {
        }

        CPHF_linearResponse_RHF::~CPHF_linearResponse_RHF()
        {
            delete (static_cast<cphf_context_RHF*>(ctx_ptr));
        }

        void CPHF_linearResponse_RHF::solveCPHFequations_given_DDE(
            const Eigen::MatrixXd& DDE_over_DxDkappa_alpha,
            const Eigen::MatrixXd& DDE_over_DxDkappa_beta)
        {
            io::Log::Section log_section(
                "cphf linearResponse(restricted) solver");
            const Eigen::VectorXd b = mat_to_vec(-DDE_over_DxDkappa_alpha);
            // Initial guess:
            Eigen::MatrixXd X = Eigen::MatrixXd::Zero(Nocc, Nvirt);
            for (std::size_t a = 0; a < Nocc; ++a)
                for (std::size_t r = Nocc; r < N; r++)
                    X(a, r - Nocc) = -1.0 / 2.0 /
                                     (vecFreeEorb(r) - vecFreeEorb(a)) *
                                     DDE_over_DxDkappa_alpha(a, r - Nocc);
            Eigen::VectorXd x = mat_to_vec(X);
            // Rozwiazanie rownan CPHF
            const cphf_context_RHF* ctx =
                static_cast<const cphf_context_RHF*>(ctx_ptr);
            const misc::GMRESResult result = solve(
                irreps(),
                [ctx](const Eigen::VectorXd& v, Eigen::VectorXd& Av) {
                    mult_RHF(ctx, v, Av);
                },
                [ctx](const Eigen::VectorXd& v, Eigen::VectorXd& PCv) {
                    pcApply_RHF(ctx, v, PCv);
                },
                b,
                x);
            log_solver_result(result);
            Dkappa_over_Dx.resize(Nocc, Nvirt);
            vec_to_mat(x, Dkappa_over_Dx);
        }

        Eigen::MatrixXd CPHF_linearResponse_RHF::get_solution(core::Spin spin) const
        {
            return Dkappa_over_Dx;
        }

        bool CPHF_linearResponse_RHF::is_restricted() const { return true; }

        std::vector<std::size_t> CPHF_linearResponse_RHF::irreps() const
        {
            return excitation_irreps(*system, matFreeC, Nocc);
        }

        // ###############################################################################################
        // ##################     funkcja: make_CPHF_linearResponse(....)
        // ##############################
        // ###############################################################################################

        std::shared_ptr<CPHF_linearResponse> make_CPHF_linearResponse(
            std::shared_ptr<const core::System> system,
            const scf::SCF& free_scf,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            const TwoElectronResponse& response)
        {
            if (free_scf.is_restricted())
                return std::shared_ptr<CPHF_linearResponse>(
                    new CPHF_linearResponse_RHF(
                        system,
                        ie_factory,
                        free_scf.mo_coefficients(core::SPIN_ALPHA),
                        free_scf.mo_energies(core::SPIN_ALPHA),
                        response));
            else
                return std::shared_ptr<CPHF_linearResponse>(
                    new CPHF_linearResponse_UHF(
                        system,
                        ie_factory,
                        free_scf.mo_coefficients(core::SPIN_ALPHA),
                        free_scf.mo_coefficients(core::SPIN_BETA),
                        free_scf.mo_energies(core::SPIN_ALPHA),
                        free_scf.mo_energies(core::SPIN_BETA),
                        response));
        }

        // ###############################################################################################
        // ##################     funkcja:
        // transform_HperturbAO_to_DDE_over_DxDkappa(...)   ##############
        // ###############################################################################################

        std::pair<Eigen::MatrixXd, Eigen::MatrixXd>
        transform_HperturbAO_to_DDE_over_DxDkappa(
            const Eigen::MatrixXd& HperturbAO,
            const Eigen::MatrixXd& matFreeC_alpha,
            const Eigen::MatrixXd& matFreeC_beta,
            unsigned Nocc_alpha,
            unsigned Nocc_beta)
        {

            const unsigned N = matFreeC_alpha.cols();
            const Eigen::MatrixXd mat_DDE_over_DxDkappa_alpha =
                2 * matFreeC_alpha.middleCols(0, (Nocc_alpha - 1) + 1).transpose() * HperturbAO *
                matFreeC_alpha.middleCols(Nocc_alpha, (N - 1) - Nocc_alpha + 1);
            const Eigen::MatrixXd mat_DDE_over_DxDkappa_beta =
                2 * matFreeC_beta.middleCols(0, (Nocc_beta - 1) + 1).transpose() * HperturbAO *
                matFreeC_beta.middleCols(Nocc_beta, (N - 1) - Nocc_beta + 1);
            return std::pair<Eigen::MatrixXd, Eigen::MatrixXd>(mat_DDE_over_DxDkappa_alpha,
                                                   mat_DDE_over_DxDkappa_beta);
        }
    }
}
