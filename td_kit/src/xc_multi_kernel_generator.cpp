/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/xc_kernel_generator.hpp"

#include "io_kit/log.hpp"
#include "misc_kit/blackbox.hpp"
#include "misc_kit/dispatcher.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    using namespace niedoida;

    inline std::size_t _index(core::Spin s1, core::Spin s2) { return s1 + s2; }
}

namespace niedoida {
    namespace td {
        XCMultiKernelGenerator::XCMultiKernelGenerator(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<core::Grid> grid,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            xc::XCFunctional xc_functional,
            std::size_t max_cache_size,
            bool grid_response) :
            GridIntegralImplementation(system,
                                       ao_value_engine_factory->make(system)),
            m_system(system),
            m_grid(std::move(grid)),
            m_ao_value_engine_factory(ao_value_engine_factory),
            m_xc_functional(xc_functional),
            m_grid_response(grid_response),
            m_polarized(false),
            m_cache(max_cache_size)
        {
            for (std::size_t i = 0; i < misc::GlobalThreadPool::no_threads();
                 ++i)
                m_integrators.emplace_back(system,
                                   *m_grid,
                                   xc_functional,
                                   ao_value_engine_factory->make(system),
                                   m_P,
                                   m_fake_P,
                                   m_cache,
                                   m_queue,
                                   m_result);
        }

        void XCMultiKernelGenerator::set_density_matrix(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const std::vector<la::Tensor3>& fake_P,
            bool spin_resolved)
        {
            io::Log::Section section("grid integration");

            m_P.resize(P_alpha.rows(), P_alpha.cols(), 2);
            la::slice(m_P, core::SPIN_ALPHA) = P_alpha;
            la::slice(m_P, core::SPIN_BETA) = P_beta;

            m_no_matrices = fake_P[core::SPIN_ALPHA].dimension(2);

            m_fake_P.resize(2);
            m_result.xc_ints.resize(3);

            m_fake_P = fake_P;

            m_result.xc_ints[0] =
                la::zeros(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions, m_no_matrices);
            m_result.xc_ints[1] =
                la::zeros(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions, m_no_matrices);
            m_result.xc_ints[2] =
                la::zeros(m_bs_info.m_no_contractions, m_bs_info.m_no_contractions, m_no_matrices);

            m_result.density_integral = 0;

            // the closed-shell kernel blocks apply to one perturbation
            // density and an unpolarized ground state; anything else needs
            // the spin-resolved response potentials
            if (!spin_resolved && la::norm_inf(P_alpha - P_beta) != 0)
                throw std::logic_error(
                    "XCMultiKernelGenerator: a spin-polarized ground state "
                    "needs the spin-resolved response potentials");

            m_polarized = spin_resolved;

            for (Integrator& i : m_integrators)
                i.reset(m_polarized);

            update();

            // For an unpolarized density the integrators compute only the
            // alpha-alpha and alpha-beta blocks; the beta-beta block equals
            // the alpha-alpha one.  Spin resolved, the alpha-alpha and
            // beta-beta slots hold dV_alpha and dV_beta.
            if (!m_polarized)
                m_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)] =
                    m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)];

            const double cache_hit_ratio = m_cache.hit_ratio();

            io::Log::instance().write(
                io::Logger::DEBUG, "ao_cache_hit_ratio", cache_hit_ratio);

            const std::size_t no_electrons = m_system->no_electrons();
            const double d = m_result.density_integral - no_electrons;

            io::Log::instance().write(io::Logger::NORMAL,
                                      "absolute_grid_accuracy",
                                      -std::log10(std::abs(d)));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "relative_grid_accuracy",
                                      -std::log10(std::abs(d) / no_electrons));
        }

        void XCMultiKernelGenerator::update()
        {
            {
                std::unique_ptr<misc::Dispatcher> d(
                    misc::dispatcher(m_grid->no_blocks()));

                while (const misc::Dispatcher::TaskInfo task_info =
                           d->get_task()) {
                    {
                        std::lock_guard<std::mutex> queue_lock(m_queue.mutex);

                        for (std::size_t b = task_info->first;
                             b < task_info->second;
                             ++b)
                            m_queue.blocks.push(b);
                    }

                    for (Integrator& w : m_integrators) {
                        misc::ThreadPool::Task t(
                            std::bind(&Integrator::run, &w));
                        misc::GlobalThreadPool::instance().schedule(t);
                    }

                    misc::GlobalThreadPool::instance().wait();
                }
            }

            reduce();
        }

        void XCMultiKernelGenerator::reduce()
        {
            boost::mpi::communicator comm;

            // the integrators fill the lower triangles
            for (core::Spin s1 : {core::SPIN_ALPHA, core::SPIN_BETA})
                for (core::Spin s2 : {core::SPIN_ALPHA, core::SPIN_BETA}) {
                    if (s2 < s1 || (s1 == core::SPIN_BETA && !m_polarized))
                        continue;
                    la::Tensor3& t = m_result.xc_ints[_index(s1, s2)];
                    for (Eigen::Index n = 0; n < la::idx(m_no_matrices); ++n)
                        la::slice(t, n) = la::symmatl(la::slice(t, n));
                }

            const std::size_t no_ints = m_no_matrices *
                                        m_bs_info.m_no_contractions *
                                        m_bs_info.m_no_contractions;

            la::Tensor3 tmp =
                m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)];
            boost::mpi::all_reduce(
                comm,
                tmp.data(),
                no_ints,
                m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)]
                    .data(),
                std::plus<double>());

            tmp = m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)];
            boost::mpi::all_reduce(
                comm,
                tmp.data(),
                no_ints,
                m_result.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)]
                    .data(),
                std::plus<double>());

            if (m_polarized) {
                tmp =
                    m_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)];
                boost::mpi::all_reduce(
                    comm,
                    tmp.data(),
                    no_ints,
                    m_result.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)]
                        .data(),
                    std::plus<double>());
            }

            const double partial_density_integral = m_result.density_integral;
            boost::mpi::all_reduce(comm,
                                   partial_density_integral,
                                   m_result.density_integral,
                                   std::plus<double>());

            m_cache.total_no_hits = boost::mpi::all_reduce(
                comm, m_cache.no_hits.load(), std::plus<unsigned long>());
            m_cache.total_no_misses = boost::mpi::all_reduce(
                comm, m_cache.no_misses.load(), std::plus<unsigned long>());
        }

        Eigen::Map<const Eigen::MatrixXd> XCMultiKernelGenerator::integrals(std::size_t n,
                                                           core::Spin s1,
                                                           core::Spin s2) const
        {
            assert(!m_polarized);
            return la::slice(m_result.xc_ints[_index(s1, s2)], n);
        }

        Eigen::Map<const Eigen::MatrixXd>
        XCMultiKernelGenerator::response_potential(std::size_t n,
                                                   core::Spin s) const
        {
            assert(m_polarized);
            return la::slice(m_result.xc_ints[_index(s, s)], n);
        }

        void XCMultiKernelGenerator::Integrator::reset(bool polarized)
        {
            _polarized = polarized;

            _no_matrices = _fake_P[0].dimension(2);
            _block_data.fake_P.resize(_polarized ? 2 : 1);
            _block_data.xc_ints.resize(_polarized ? 3 : 2);

            _cycle += 1;
        }

        void XCMultiKernelGenerator::Integrator::run()
        {
            for (;;) {
                std::size_t b;
                {
                    std::lock_guard<std::mutex> lock(_queue.mutex);
                    if (_queue.blocks.empty())
                        return;
                    b = _queue.blocks.front();
                    _queue.blocks.pop();
                }

                update_block(b);
            }
        }

        void XCMultiKernelGenerator::Integrator::update_block(std::size_t b)
        {
            // initialize block-specific data
            std::shared_ptr<const core::Grid::Block> block = _grid.get_block(b);

            // retrieve AO data
            std::shared_ptr<const BlockAOData> data = get_block_data(b, block);

            const std::size_t no_block_contractions =
                data->no_contractions / block->size;

            if (!no_block_contractions)
                return;

            for (std::size_t c = 0; c < no_block_contractions; ++c)
                _block_data.b2g_map[c] = data->indices[c];

            _block_data.P.resize(la::idx(no_block_contractions),
                                   la::idx(no_block_contractions),
                                   _polarized ? 2 : 1);

            for (std::size_t i = 0; i < no_block_contractions; ++i)
                for (std::size_t j = 0; j <= i; ++j)
                    _block_data.P(i, j, core::SPIN_ALPHA) =
                        _P(_block_data.b2g_map[i],
                           _block_data.b2g_map[j],
                           core::SPIN_ALPHA);

            la::slice(_block_data.P, core::SPIN_ALPHA) =
                la::symmatl(la::slice(_block_data.P, core::SPIN_ALPHA));

            if (_polarized) {
                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _block_data.P(i, j, core::SPIN_BETA) =
                            _P(_block_data.b2g_map[i],
                               _block_data.b2g_map[j],
                               core::SPIN_BETA);

                la::slice(_block_data.P, core::SPIN_BETA) =
                    la::symmatl(la::slice(_block_data.P, core::SPIN_BETA));
            }

            _block_data.fake_P[core::SPIN_ALPHA].resize(
                la::idx(no_block_contractions), la::idx(no_block_contractions), la::idx(_no_matrices));
            _block_data.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_ALPHA)]
                 = la::zeros(no_block_contractions, no_block_contractions, _no_matrices);
            _block_data.xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)]
                 = la::zeros(no_block_contractions, no_block_contractions, _no_matrices);

            if (_polarized) {
                _block_data.fake_P[core::SPIN_BETA].resize(
                    la::idx(no_block_contractions), la::idx(no_block_contractions), la::idx(_no_matrices));
                _block_data.xc_ints[_index(core::SPIN_BETA, core::SPIN_BETA)]
                     = la::zeros(no_block_contractions, no_block_contractions, _no_matrices);
            }

            for (Eigen::Index n = 0; n < la::idx(_no_matrices); ++n) {

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _block_data.fake_P[core::SPIN_ALPHA](i, j, n) =
                            _fake_P[core::SPIN_ALPHA](_block_data.b2g_map[i],
                                                      _block_data.b2g_map[j],
                                                      n);

                la::slice(_block_data.fake_P[core::SPIN_ALPHA], n) = la::symmatl(
                    la::slice(_block_data.fake_P[core::SPIN_ALPHA], n));

                if (_polarized) {
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            _block_data.fake_P[core::SPIN_BETA](i, j, n) =
                                _fake_P[core::SPIN_BETA](_block_data.b2g_map[i],
                                                         _block_data.b2g_map[j],
                                                         n);

                    la::slice(_block_data.fake_P[core::SPIN_BETA], n) =
                        la::symmatl(
                            la::slice(_block_data.fake_P[core::SPIN_BETA], n));
                }
            }

            _density_integral = 0;

            // calculate the integrals
            integrate_block(*block, *data);

            // propagate the block integrals to global matrices
            std::unique_lock<std::mutex> lock(_result.mutex);

            _result.density_integral += _density_integral;

            for (Eigen::Index n = 0; n < la::idx(_no_matrices); ++n) {

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _result.xc_ints[_index(core::SPIN_ALPHA,
                                               core::SPIN_ALPHA)](
                            _block_data.b2g_map[i],
                            _block_data.b2g_map[j],
                            n) +=
                            _block_data.xc_ints[_index(
                                core::SPIN_ALPHA, core::SPIN_ALPHA)](i, j, n);

                for (std::size_t i = 0; i < no_block_contractions; ++i)
                    for (std::size_t j = 0; j <= i; ++j)
                        _result
                            .xc_ints[_index(core::SPIN_ALPHA, core::SPIN_BETA)](
                                _block_data.b2g_map[i],
                                _block_data.b2g_map[j],
                                n) +=
                            _block_data.xc_ints[_index(
                                core::SPIN_ALPHA, core::SPIN_BETA)](i, j, n);

                if (_polarized) {
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            _result.xc_ints[_index(core::SPIN_BETA,
                                                   core::SPIN_BETA)](
                                _block_data.b2g_map[i],
                                _block_data.b2g_map[j],
                                n) +=
                                _block_data.xc_ints[_index(
                                    core::SPIN_BETA, core::SPIN_BETA)](i, j, n);
                }
            }
        }

        // The first-order XC potential of the spin s,
        //
        //   dV_s,uv = int d(e_rho_s) phi_u phi_v
        //             + [2 d(e_gss) grad rho_s + 2 e_gss grad drho_s
        //                + d(e_gab) grad rho_t + e_gab grad drho_t]
        //               . grad(phi_u phi_v)              (t = other spin)
        //             + 1/2 d(e_tau_s) grad phi_u . grad phi_v,
        //
        // where d(.) is the change of a first derivative of e(rho_a, rho_b,
        // g_aa, g_ab, g_bb, tau_a, tau_b) with the perturbation densities
        // drho_a, drho_b (dg_aa = 2 grad rho_a . grad drho_a, dg_ab =
        // grad rho_a . grad drho_b + grad rho_b . grad drho_a, dg_bb =
        // 2 grad rho_b . grad drho_b).  LDA keeps the first term, GGA the
        // first two.
        //
        // Spin resolved, the xc_ints slots (alpha, alpha) and (beta, beta)
        // receive dV_alpha and dV_beta of both perturbation densities.  For a
        // closed shell with a single perturbation density, (alpha, alpha) and
        // (alpha, beta) receive dV_alpha with that density as drho_a alone
        // and as drho_b alone.
        void XCMultiKernelGenerator::Integrator::integrate_block(
            const core::Grid::Block& block, const BlockAOData& data)
        {
            typedef Eigen::Matrix<double,
                                  Eigen::Dynamic,
                                  Eigen::Dynamic,
                                  Eigen::RowMajor>
                RowMatrix;
            typedef Eigen::Map<const RowMatrix> AOMatrix;

            const bool gga = _xc_functional.needs_gradient();
            const bool mgga = _xc_functional.needs_tau();

            const Eigen::Index np = la::idx(block.size);
            const Eigen::Index nbc = la::idx(data.no_contractions) / np;
            const Eigen::Index nk = la::idx(_no_matrices);
            const int no_spins = _polarized ? 2 : 1;

            // values and gradients of the functions, a row per point
            const AOMatrix C(data.values.get(), np, nbc);
            std::vector<AOMatrix> D;
            if (gga)
                for (const auto* m :
                     {&data.derivs_x, &data.derivs_y, &data.derivs_z})
                    D.emplace_back(m->get(), np, nbc);

            // the density of a matrix, its gradient and its kinetic energy
            // density at the points, zero beyond what the functional needs
            struct Density {
                Eigen::VectorXd rho;
                Eigen::Matrix<double, 3, Eigen::Dynamic> grad;
                Eigen::VectorXd tau;
            };

            const auto density = [&](const auto& P) {
                Density r;
                const RowMatrix G = C * P;
                r.rho = G.cwiseProduct(C).rowwise().sum();
                r.grad.setZero(3, np);
                r.tau.setZero(np);
                if (gga)
                    for (int x = 0; x < 3; ++x)
                        r.grad.row(x) =
                            2 * G.cwiseProduct(D[x]).rowwise().sum();
                if (mgga)
                    for (int x = 0; x < 3; ++x) {
                        const RowMatrix H = D[x] * P;
                        r.tau += 0.5 * H.cwiseProduct(D[x]).rowwise().sum();
                    }
                return r;
            };

            // the ground state and the functional at the points
            std::array<Density, 2> ground;
            for (int s = 0; s < no_spins; ++s)
                ground[s] = density(la::slice(_block_data.P, s));
            const Density& ground_a = ground[0];
            const Density& ground_b = ground[no_spins - 1];

            std::vector<xc::XCFunctionalData> functional(np);

            for (Eigen::Index p = 0; p < np; ++p) {
                xc::XCVariables x;
                x.rhoa = std::max(ground_a.rho(p), 0.0);
                x.rhob = std::max(ground_b.rho(p), 0.0);
                x.gammaaa = ground_a.grad.col(p).squaredNorm();
                x.gammaab = ground_a.grad.col(p).dot(ground_b.grad.col(p));
                x.gammabb = ground_b.grad.col(p).squaredNorm();
                x.taua = ground_a.tau(p);
                x.taub = ground_b.tau(p);

                functional[p] = _xc_functional(x, 2);
                _density_integral += (x.rhoa + x.rhob) * block.weights[p];
            }

            // Put into slot the potential of the spin s for the perturbation
            // densities drho_a and drho_b, either of which may be null.
            const auto potential = [&](core::Spin s,
                                       const Density* pa,
                                       const Density* pb,
                                       Eigen::Map<Eigen::MatrixXd> ints) {
                // half the weighted change of e_rho_s, the weighted vector
                // multiplying grad(phi_u phi_v) and half the weighted change
                // of e_tau_s
                Eigen::VectorXd v(np), t(np);
                Eigen::Matrix<double, 3, Eigen::Dynamic> u(3, np);

                const Eigen::Vector3d zero = Eigen::Vector3d::Zero();

                for (Eigen::Index p = 0; p < np; ++p) {
                    const xc::XCFunctionalData& f = functional[p];
                    const double w = block.weights[p];

                    const Eigen::Vector3d ga = ground_a.grad.col(p);
                    const Eigen::Vector3d gb = ground_b.grad.col(p);
                    const Eigen::Vector3d Ga = pa ? pa->grad.col(p) : zero;
                    const Eigen::Vector3d Gb = pb ? pb->grad.col(p) : zero;

                    const double dra = pa ? pa->rho(p) : 0;
                    const double drb = pb ? pb->rho(p) : 0;
                    const double dta = pa ? pa->tau(p) : 0;
                    const double dtb = pb ? pb->tau(p) : 0;
                    const double dgaa = 2 * ga.dot(Ga);
                    const double dgab = ga.dot(Gb) + gb.dot(Ga);
                    const double dgbb = 2 * gb.dot(Gb);

                    const double de_gab =
                        f.d2e_dragab * dra + f.d2e_drbgab * drb +
                        f.d2e_dgaagab * dgaa + f.d2e_dgabgab * dgab +
                        f.d2e_dgbbgab * dgbb + f.d2e_dgabta * dta +
                        f.d2e_dgabtb * dtb;

                    if (s == core::SPIN_ALPHA) {
                        const double de_ra =
                            f.d2e_drara * dra + f.d2e_drarb * drb +
                            f.d2e_dragaa * dgaa + f.d2e_dragab * dgab +
                            f.d2e_dragbb * dgbb + f.d2e_drata * dta +
                            f.d2e_dratb * dtb;
                        const double de_gaa =
                            f.d2e_dragaa * dra + f.d2e_drbgaa * drb +
                            f.d2e_dgaagaa * dgaa + f.d2e_dgaagab * dgab +
                            f.d2e_dgaagbb * dgbb + f.d2e_dgaata * dta +
                            f.d2e_dgaatb * dtb;
                        const double de_ta =
                            f.d2e_drata * dra + f.d2e_drbta * drb +
                            f.d2e_dgaata * dgaa + f.d2e_dgabta * dgab +
                            f.d2e_dgbbta * dgbb + f.d2e_dtata * dta +
                            f.d2e_dtatb * dtb;

                        v(p) = 0.5 * w * de_ra;
                        u.col(p) = w * (2 * de_gaa * ga + 2 * f.de_dgaa * Ga +
                                        de_gab * gb + f.de_dgab * Gb);
                        t(p) = 0.5 * w * de_ta;
                    } else {
                        const double de_rb =
                            f.d2e_drarb * dra + f.d2e_drbrb * drb +
                            f.d2e_drbgaa * dgaa + f.d2e_drbgab * dgab +
                            f.d2e_drbgbb * dgbb + f.d2e_drbta * dta +
                            f.d2e_drbtb * dtb;
                        const double de_gbb =
                            f.d2e_dragbb * dra + f.d2e_drbgbb * drb +
                            f.d2e_dgaagbb * dgaa + f.d2e_dgbbgab * dgab +
                            f.d2e_dgbbgbb * dgbb + f.d2e_dgbbta * dta +
                            f.d2e_dgbbtb * dtb;
                        const double de_tb =
                            f.d2e_dratb * dra + f.d2e_drbtb * drb +
                            f.d2e_dgaatb * dgaa + f.d2e_dgabtb * dgab +
                            f.d2e_dgbbtb * dgbb + f.d2e_dtatb * dta +
                            f.d2e_dtbtb * dtb;

                        v(p) = 0.5 * w * de_rb;
                        u.col(p) = w * (2 * de_gbb * gb + 2 * f.de_dgbb * Gb +
                                        de_gab * ga + f.de_dgab * Ga);
                        t(p) = 0.5 * w * de_tb;
                    }
                }

                RowMatrix B = v.asDiagonal() * C;
                if (gga)
                    for (int x = 0; x < 3; ++x)
                        B += u.row(x).transpose().asDiagonal() * D[x];

                Eigen::MatrixXd V = C.transpose() * B;

                for (Eigen::Index j = 0; j < nbc; ++j)
                    for (Eigen::Index i = j; i < nbc; ++i)
                        ints(i, j) = V(i, j) + V(j, i);

                if (mgga)
                    for (int x = 0; x < 3; ++x) {
                        B = t.asDiagonal() * D[x];
                        V.noalias() = D[x].transpose() * B;
                        ints.triangularView<Eigen::Lower>() += V;
                    }
            };

            const auto slot = [&](core::Spin s1, core::Spin s2, Eigen::Index k) {
                return la::slice(_block_data.xc_ints[_index(s1, s2)], k);
            };

            using core::SPIN_ALPHA;
            using core::SPIN_BETA;

            for (Eigen::Index k = 0; k < nk; ++k) {
                const Density pa =
                    density(la::slice(_block_data.fake_P[SPIN_ALPHA], k));

                if (_polarized) {
                    const Density pb =
                        density(la::slice(_block_data.fake_P[SPIN_BETA], k));
                    potential(
                        SPIN_ALPHA, &pa, &pb, slot(SPIN_ALPHA, SPIN_ALPHA, k));
                    potential(
                        SPIN_BETA, &pa, &pb, slot(SPIN_BETA, SPIN_BETA, k));
                } else {
                    potential(SPIN_ALPHA,
                              &pa,
                              nullptr,
                              slot(SPIN_ALPHA, SPIN_ALPHA, k));
                    potential(SPIN_ALPHA,
                              nullptr,
                              &pa,
                              slot(SPIN_ALPHA, SPIN_BETA, k));
                }
            }
        }

        std::shared_ptr<const grid::GridIntegralImplementation::BlockAOData>
        XCMultiKernelGenerator::Integrator::get_block_data(
            std::size_t block_idx,
            std::shared_ptr<const core::Grid::Block> block)
        {
            const double threshold = grid::xc_ao_threshold(
                block->no_atom_points, xc_kernel_ao_error);

            // fast path for all cycles except the first one
            if (_cycle > 1) {
                // retrieve or create block AO data, do not try to put it to the
                // cache
                const BlockAODataCache::const_iterator i =
                    _cache.data.find(block_idx);

                if (i != _cache.data.end()) {
                    _cache.no_hits += 1;
                    return std::shared_ptr<
                        const grid::GridIntegralImplementation::BlockAOData>(
                        (*i).second);
                }

                _cache.no_misses += 1;
                return block_ao_data(
                    *block, threshold, _xc_functional.needs_gradient() ? 1 : 0);
            }

            // slow path with synchronization and an attempt to cache new data
            {
                std::unique_lock<std::mutex> lock(_cache.mutex);

                // retrieve or create block AO data
                const BlockAODataCache::const_iterator i =
                    _cache.data.find(block_idx);

                if (i != _cache.data.end()) {
                    _cache.no_hits += 1;
                    return std::shared_ptr<
                        const grid::GridIntegralImplementation::BlockAOData>(
                        (*i).second);
                }
            }

            std::shared_ptr<const GridIntegralImplementation::BlockAOData>
                data = block_ao_data(
                    *block, threshold, _xc_functional.needs_gradient() ? 1 : 0);

            const std::size_t n =
                data->no_contractions *
                ((_xc_functional.needs_gradient() ? 4 : 1) * sizeof(double) +
                 sizeof(std::size_t));

            // put the data to cache if possible
            {
                std::unique_lock<std::mutex> lock(_cache.mutex);
                _cache.no_misses += 1;

                if (_cache.size + n < _cache.max_size) {
                    _cache.data.insert(std::make_pair(block_idx, data));
                    _cache.size += n;
                }
            }

            return data;
        }
    }
}
