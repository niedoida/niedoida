/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <algorithm>
#include <functional>
#include <map>
#include <numeric>
#include <utility>
#include <vector>

#include <Eigen/QR>

#include "core_kit/pseudo_fock_matrix_generator.hpp"
#include "core_kit/symmetry_data.hpp"
#include "cphf_kit/cphf_linear_response.hpp"
#include "io_kit/log.hpp"
#include "misc_kit/linear_algebra.hpp"
#include "misc_kit/subspace_linear_solver.hpp"
#include "misc_kit/threadpool.hpp"
#include "scf_kit/scf_kit.hpp"

namespace la = niedoida::la;

namespace {
    using namespace niedoida;

    // the threshold of the integrals
    constexpr double integral_threshold = 1e-11;

    // The equations are solved until the residual, divided by the orbital
    // energy differences, is this small relative to the right-hand side
    // divided by them. The error of a polarizability is quadratic in it.
    constexpr double solver_tolerance = 1e-5;
    constexpr int max_no_iterations = 100;

    // The memory (in numbers) for the matrices of one pass over the integrals
    // and the grid, and for the subspaces of the equations solved together:
    // with more perturbations than fit there are several passes.
    constexpr Eigen::Index max_size = 128 * 1024 * 1024;

    // the vectors of a subspace per right-hand side, at most about so many
    constexpr Eigen::Index max_vectors_per_column = 10;

    // The changes of the Fock matrices of the spins, without the terms of the
    // orbital energies and those of TwoElectronResponse::xc, with many changes
    // of the density matrices: dP[s] has a slice for each, and only the alpha
    // spin for a closed shell. So has the result.
    using FockResponse =
        std::function<std::vector<la::Tensor3>(const std::vector<la::Tensor3>&)>;

    FockResponse make_fock_response(
        std::shared_ptr<const core::System> system,
        std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory,
        double exact_exchange)
    {
        const auto jk = std::make_shared<core::PseudoFockMultiMatrixGenerator>(
            system, ie_factory, integral_threshold);

        return [system, jk, exact_exchange](const std::vector<la::Tensor3>& dP) {
            jk->set_density_matrix({dP.front(), dP.back()});
            if (system->scf_symmetry)
                io::Log::instance().write(
                    io::Logger::NORMAL,
                    "symmetry",
                    jk->used_distinct_quartets()
                        ? system->scf_symmetry->group_name()
                        : std::string("C1"));

            std::vector<la::Tensor3> dF = dP;
            for (std::size_t s = 0; s < dF.size(); ++s)
                for (Eigen::Index n = 0; n < dF[s].dimension(2); ++n)
                    // the exchange matrix is -K
                    la::slice(dF[s], n) =
                        jk->coulomb_matrix(std::size_t(n)) +
                        exact_exchange *
                            jk->exchange_matrix(std::size_t(n), core::Spin(s));

            return dF;
        };
    }

    // that of a closed shell with the matrices of the generator, which takes
    // one density at a time
    FockResponse
    make_fock_response(std::shared_ptr<core::FockMatrixGenerator> generator,
                       const Eigen::MatrixXd& P)
    {
        return [generator, P](const std::vector<la::Tensor3>& dP) {
            std::vector<la::Tensor3> dF = dP;
            for (Eigen::Index n = 0; n < dP[0].dimension(2); ++n) {
                const Eigen::MatrixXd dPn = la::slice(dP[0], n);
                generator->set_density_matrix_for_CPHF(P, P, dPn, dPn);
                la::slice(dF[0], n) =
                    generator->coulomb_matrix() +
                    generator->exchange_matrix_deriv_C(core::SPIN_ALPHA);
            }
            return dF;
        };
    }
}

namespace niedoida {
    namespace cphf {
        // The equations A x = b. The unknowns are Nocc x Nvirt matrices, one
        // per spin in the unrestricted case, packed column by column, alpha
        // before beta.
        struct CPHF_linearResponse::Equations {
            struct Orbitals {
                Orbitals(const Eigen::MatrixXd& C,
                         const Eigen::VectorXd& eps,
                         Eigen::Index no_occ) :
                    C(C), eps(eps), no_occ(no_occ), no_virt(C.cols() - no_occ)
                {
                }

                Eigen::Index size() const { return no_occ * no_virt; }

                const Eigen::MatrixXd C;
                const Eigen::VectorXd eps;
                const Eigen::Index no_occ;
                const Eigen::Index no_virt;
            };

            Equations(std::shared_ptr<const core::System> system,
                      std::vector<Orbitals> spins,
                      FockResponse fock_response,
                      decltype(TwoElectronResponse::xc) xc_response = nullptr);

            // A X
            Eigen::MatrixXd products(const Eigen::MatrixXd& X) const;

            std::vector<std::size_t> irreps() const;

            const std::shared_ptr<const core::System> system;
            // one element for a closed shell, or those of both spins
            const std::vector<Orbitals> spins;
            const FockResponse fock_response;
            const decltype(TwoElectronResponse::xc) xc_response;
            // 2 (eps_a - eps_i), the part of A of the orbital energies
            Eigen::VectorXd diagonal;
        };

        CPHF_linearResponse::Equations::Equations(
            std::shared_ptr<const core::System> system,
            std::vector<Orbitals> spins,
            FockResponse fock_response,
            decltype(TwoElectronResponse::xc) xc_response) :
            system(std::move(system)),
            spins(std::move(spins)),
            fock_response(std::move(fock_response)),
            xc_response(std::move(xc_response))
        {
            Eigen::Index size = 0;
            for (const Orbitals& s : this->spins)
                size += s.size();
            diagonal.resize(size);
            Eigen::Index k = 0;
            for (const Orbitals& s : this->spins)
                for (Eigen::Index a = 0; a < s.no_virt; ++a)
                    for (Eigen::Index i = 0; i < s.no_occ; ++i)
                        diagonal(k++) = 2 * (s.eps(s.no_occ + a) - s.eps(i));
        }

        Eigen::MatrixXd CPHF_linearResponse::Equations::products(
            const Eigen::MatrixXd& X) const
        {
            Eigen::MatrixXd AX = diagonal.asDiagonal() * X;

            // each thread has J, K and the potentials of all the densities
            const Eigen::Index nb = spins.front().C.rows();
            const Eigen::Index size_per_column =
                nb * nb * Eigen::Index(spins.size()) *
                (4 * Eigen::Index(misc::GlobalThreadPool::no_threads()) + 6);
            const Eigen::Index max_no_columns =
                std::max<Eigen::Index>(1, max_size / size_per_column);

            for (Eigen::Index first = 0; first < X.cols();
                 first += max_no_columns) {
                const Eigen::Index n =
                    std::min(max_no_columns, X.cols() - first);

                std::vector<la::Tensor3> dP, dX;
                Eigen::Index offset = 0;
                for (const Orbitals& s : spins) {
                    dP.emplace_back(nb, nb, n);
                    dX.emplace_back(s.no_occ, s.no_virt, n);
                    for (Eigen::Index k = 0; k < n; ++k) {
                        const Eigen::Map<const Eigen::MatrixXd> x(
                            X.col(first + k).data() + offset,
                            s.no_occ,
                            s.no_virt);
                        const Eigen::MatrixXd p = s.C.leftCols(s.no_occ) * x *
                                                  s.C.rightCols(s.no_virt)
                                                      .transpose();
                        la::slice(dP.back(), k) = p + p.transpose();
                        la::slice(dX.back(), k) = x;
                    }
                    offset += s.size();
                }

                const std::vector<la::Tensor3> dF = fock_response(dP);
                std::vector<la::Tensor3> dV;
                if (xc_response)
                    dV = xc_response(dX);

                offset = 0;
                for (std::size_t i = 0; i < spins.size(); ++i) {
                    const Orbitals& s = spins[i];
                    for (Eigen::Index k = 0; k < n; ++k) {
                        Eigen::Map<Eigen::MatrixXd> ax(
                            AX.col(first + k).data() + offset,
                            s.no_occ,
                            s.no_virt);
                        ax += 2 * s.C.leftCols(s.no_occ).transpose() *
                              la::slice(dF[i], k) * s.C.rightCols(s.no_virt);
                        if (xc_response)
                            ax += 2 * la::slice(dV[i], k);
                    }
                    offset += s.size();
                }
            }

            return AX;
        }

        std::vector<std::size_t> CPHF_linearResponse::Equations::irreps() const
        {
            const core::SymmetryData* symmetry = system->scf_symmetry.get();
            if (!symmetry)
                return {};

            std::vector<std::size_t> irreps;
            for (const Orbitals& s : spins) {
                const std::vector<std::size_t> mo =
                    symmetry->orbital_irreps(s.C);
                for (std::size_t a = std::size_t(s.no_occ); a < mo.size(); ++a)
                    for (std::size_t i = 0; i < std::size_t(s.no_occ); ++i)
                        irreps.push_back(symmetry->irrep_product(mo[i], mo[a]));
            }

            // those of an MO with parts in several irreps are not known
            if (Eigen::Index(irreps.size()) != diagonal.size())
                irreps.clear();
            return irreps;
        }

        CPHF_linearResponse::CPHF_linearResponse(
            std::unique_ptr<Equations> equations) :
            equations(std::move(equations))
        {
        }

        CPHF_linearResponse::~CPHF_linearResponse() = default;

        bool CPHF_linearResponse::is_restricted() const
        {
            return equations->spins.size() == 1;
        }

        std::vector<std::size_t> CPHF_linearResponse::irreps() const
        {
            return equations->irreps();
        }

        Eigen::MatrixXd CPHF_linearResponse::responses(
            const Eigen::MatrixXd& perturbations)
        {
            Eigen::MatrixXd X =
                Eigen::MatrixXd::Zero(perturbations.rows(), perturbations.cols());

            if (perturbations.size() == 0)
                return X;
            const double max_norm = perturbations.colwise().norm().maxCoeff();
            if (max_norm == 0)
                return X;

            io::Log::Section log_section(
                is_restricted() ? "cphf linearResponse(restricted) solver"
                                : "cphf linearResponse(unrestricted) solver");

            // The unknowns of each irrep. The matrix has no elements between
            // different irreps, and the solver has to keep it so: the
            // integration grid of the exchange-correlation kernel is
            // symmetric only approximately, and with a part in another irrep
            // a response density needs all the shell quartets.
            std::map<std::size_t, std::vector<Eigen::Index>> rows;
            {
                std::vector<std::size_t> irreps = equations->irreps();
                irreps.resize(std::size_t(X.rows()), 0);
                for (std::size_t i = 0; i < irreps.size(); ++i)
                    rows[irreps[i]].push_back(Eigen::Index(i));
            }

            // some right-hand sides of an irrep: the parts of the
            // perturbations in it are the combinations Q R of orthonormal
            // columns of Q, and those are solved for
            struct Part {
                const std::vector<Eigen::Index>* rows;
                Eigen::MatrixXd Q;
                Eigen::MatrixXd R;
            };
            std::vector<Part> parts;

            for (const auto& [irrep, r] : rows) {
                const Eigen::MatrixXd B = perturbations(r, Eigen::all);
                const double norm = B.colwise().norm().maxCoeff();
                if (norm <= 1e-10 * max_norm)
                    continue;
                Eigen::ColPivHouseholderQR<Eigen::MatrixXd> qr;
                qr.setThreshold(1e-10 * max_norm / norm);
                qr.compute(B);
                const Eigen::MatrixXd Q =
                    qr.householderQ() *
                    Eigen::MatrixXd::Identity(B.rows(), qr.rank());
                const Eigen::MatrixXd R = Q.transpose() * B;

                const Eigen::Index max_no_columns = std::max<Eigen::Index>(
                    1, max_size / (2 * max_vectors_per_column * B.rows()));
                for (Eigen::Index first = 0; first < Q.cols();
                     first += max_no_columns) {
                    const Eigen::Index n =
                        std::min(max_no_columns, Q.cols() - first);
                    parts.push_back({&r,
                                     Q.middleCols(first, n),
                                     R.middleRows(first, n)});
                }
            }

            bool converged = true;
            int no_iterations = 0;
            Eigen::Index no_products = 0;
            double error = 0;

            // as many of the parts together as fit in the memory
            for (auto begin = parts.begin(), end = begin; begin != parts.end();
                 begin = end) {
                std::vector<misc::SubspaceLinearSolver> solvers;
                for (Eigen::Index size = 0; end != parts.end(); ++end) {
                    size += 2 * max_vectors_per_column * end->Q.size();
                    if (end != begin && size > max_size)
                        break;
                    solvers.emplace_back(equations->diagonal(*end->rows),
                                         -end->Q,
                                         solver_tolerance);
                }

                for (int i = 0; i < max_no_iterations; ++i) {
                    Eigen::Index n = 0;
                    for (const misc::SubspaceLinearSolver& s : solvers)
                        n += s.trial_vectors().cols();
                    if (n == 0)
                        break;

                    Eigen::MatrixXd V = Eigen::MatrixXd::Zero(X.rows(), n);
                    n = 0;
                    for (std::size_t p = 0; p < solvers.size(); ++p) {
                        const Eigen::MatrixXd& v = solvers[p].trial_vectors();
                        V(*begin[p].rows, Eigen::seqN(n, v.cols())) = v;
                        n += v.cols();
                    }

                    const Eigen::MatrixXd AV = equations->products(V);

                    n = 0;
                    for (std::size_t p = 0; p < solvers.size(); ++p) {
                        const Eigen::Index m =
                            solvers[p].trial_vectors().cols();
                        if (m > 0)
                            solvers[p].add_products(
                                AV(*begin[p].rows, Eigen::seqN(n, m)));
                        n += m;
                    }

                    no_iterations += 1;
                    no_products += n;
                }

                for (std::size_t p = 0; p < solvers.size(); ++p) {
                    converged = converged && solvers[p].converged();
                    error = std::max(error, solvers[p].error());
                    X(*begin[p].rows, Eigen::all) +=
                        solvers[p].solution() * begin[p].R;
                }
            }

            const std::string status = converged ? "converged" : "not converged";
            io::Log::instance().write(
                io::Logger::TERSE, "solver - convergence", status);
            io::Log::instance().write(
                io::Logger::TERSE, "solver - iterations number", no_iterations);
            io::Log::instance().write(io::Logger::TERSE,
                                      "solver - response densities",
                                      std::size_t(no_products));
            io::Log::instance().write(
                io::Logger::TERSE, "solver - relative residual", error);
            if (!converged)
                throw CPHF_linearResponse_solver_exception(status, no_iterations);

            return X;
        }

        void CPHF_linearResponse::solveCPHFequations_given_DDE(
            const Eigen::MatrixXd& DDE_over_DxDkappa_alpha,
            const Eigen::MatrixXd& DDE_over_DxDkappa_beta)
        {
            Eigen::VectorXd b(equations->diagonal.size());
            Eigen::Index offset = 0;
            for (std::size_t s = 0; s < equations->spins.size(); ++s) {
                const Eigen::MatrixXd& m = s == core::SPIN_ALPHA
                                               ? DDE_over_DxDkappa_alpha
                                               : DDE_over_DxDkappa_beta;
                b.segment(offset, m.size()) = m.reshaped();
                offset += m.size();
            }

            const Eigen::VectorXd x = responses(b);

            offset = 0;
            for (std::size_t s = 0; s < equations->spins.size(); ++s) {
                const Equations::Orbitals& o = equations->spins[s];
                Dkappa_over_Dx[s] =
                    x.segment(offset, o.size()).reshaped(o.no_occ, o.no_virt);
                offset += o.size();
            }
        }

        Eigen::MatrixXd CPHF_linearResponse::get_solution(core::Spin spin) const
        {
            return Dkappa_over_Dx[is_restricted() ? core::SPIN_ALPHA : spin];
        }

        CPHF_linearResponse_UHF::CPHF_linearResponse_UHF(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            const Eigen::MatrixXd& mo_coeffs_alpha,
            const Eigen::MatrixXd& mo_coeffs_beta,
            const Eigen::VectorXd& mo_energies_alpha,
            const Eigen::VectorXd& mo_energies_beta,
            const TwoElectronResponse& response) :
            CPHF_linearResponse(std::make_unique<Equations>(
                system,
                std::vector<Equations::Orbitals>{
                    {mo_coeffs_alpha,
                     mo_energies_alpha,
                     Eigen::Index(system->no_electrons(core::SPIN_ALPHA))},
                    {mo_coeffs_beta,
                     mo_energies_beta,
                     Eigen::Index(system->no_electrons(core::SPIN_BETA))}},
                make_fock_response(system, ie_factory, response.exact_exchange),
                response.xc))
        {
        }

        CPHF_linearResponse_RHF::CPHF_linearResponse_RHF(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>
                ie_factory,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& mo_energies,
            const TwoElectronResponse& response) :
            CPHF_linearResponse(std::make_unique<Equations>(
                system,
                std::vector<Equations::Orbitals>{
                    {mo_coeffs,
                     mo_energies,
                     Eigen::Index(system->no_electrons(core::SPIN_ALPHA))}},
                make_fock_response(system, ie_factory, response.exact_exchange),
                response.xc))
        {
        }

        CPHF_linearResponse_RHF::CPHF_linearResponse_RHF(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory>,
            std::shared_ptr<const core::FockMatrixGeneratorFactory>
                fm_gen_factory,
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& mo_energies) :
            CPHF_linearResponse(std::make_unique<Equations>(
                system,
                std::vector<Equations::Orbitals>{
                    {mo_coeffs,
                     mo_energies,
                     Eigen::Index(system->no_electrons(core::SPIN_ALPHA))}},
                make_fock_response(
                    fm_gen_factory->make(system),
                    scf::density_matrix(
                        mo_coeffs, system->no_electrons(core::SPIN_ALPHA)))))
        {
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
