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

    typedef Eigen::
        Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>
            RowMatrix;
    // a vector per point
    typedef Eigen::Matrix<double, Eigen::Dynamic, 3> PointVectors;

    // the values and the gradients (only for a functional that needs them)
    // of the functions of a block, a row per point
    struct Functions {
        typedef Eigen::Map<const RowMatrix> Matrix;

        Functions(const grid::GridIntegralImplementation::BlockAOData& data,
                  const xc::XCFunctional& xc_functional) :
            no_points(la::idx(data.no_points)),
            no_functions(la::idx(data.no_contractions / data.no_points)),
            C(data.values.get(), no_points, no_functions)
        {
            if (xc_functional.needs_gradient())
                for (const auto* m :
                     {&data.derivs_x, &data.derivs_y, &data.derivs_z})
                    D.emplace_back(m->get(), no_points, no_functions);
        }

        Eigen::Index no_points;
        Eigen::Index no_functions;
        Matrix C;
        std::vector<Matrix> D;
    };

    // the density of a matrix, its gradient and its kinetic energy density
    // at the points, zero beyond what the functional needs
    struct Density {
        template <typename Matrix>
        Density(const Functions& phi,
                const Matrix& P,
                const xc::XCFunctional& xc_functional) :
            grad(PointVectors::Zero(phi.no_points, 3)),
            tau(Eigen::VectorXd::Zero(phi.no_points))
        {
            const RowMatrix G = phi.C * P;
            rho = G.cwiseProduct(phi.C).rowwise().sum();
            if (xc_functional.needs_gradient())
                for (int x = 0; x < 3; ++x)
                    grad.col(x) =
                        2 * G.cwiseProduct(phi.D[x]).rowwise().sum();
            if (xc_functional.needs_tau())
                for (int x = 0; x < 3; ++x) {
                    const RowMatrix H = phi.D[x] * P;
                    tau += 0.5 * H.cwiseProduct(phi.D[x]).rowwise().sum();
                }
        }

        Eigen::VectorXd rho;
        PointVectors grad;
        Eigen::VectorXd tau;
    };

    // the variables of a functional, in the order of their families: the
    // first 2 for LDA, 5 for GGA, all for meta-GGA
    enum Variable { RHOA, RHOB, GAMMAAA, GAMMAAB, GAMMABB, TAUA, TAUB };
    constexpr int no_variables = 7;

    typedef Eigen::Matrix<double, no_variables, no_variables> Hessian;

    Hessian hessian(const xc::XCFunctionalData& f)
    {
        Hessian h;
#define XC_DERIVATIVE_2(member, u, v) h(u, v) = h(v, u) = f.member;
#include "xc_kit/xc_derivatives.def"
        return h;
    }

    // Per point (row), the product of the symmetric matrix h, stored as its
    // lower triangle row by row, and the vector x.
    Eigen::MatrixXd product(const Eigen::MatrixXd& h, const Eigen::MatrixXd& x)
    {
        Eigen::MatrixXd y = Eigen::MatrixXd::Zero(x.rows(), x.cols());
        for (Eigen::Index i = 0, k = 0; i < x.cols(); ++i)
            for (Eigen::Index j = 0; j <= i; ++j, ++k) {
                y.col(i) += h.col(k).cwiseProduct(x.col(j));
                if (j != i)
                    y.col(j) += h.col(k).cwiseProduct(x.col(i));
            }
        return y;
    }

    // a . b at the points
    Eigen::VectorXd dot(const PointVectors& a, const PointVectors& b)
    {
        return a.cwiseProduct(b).rowwise().sum();
    }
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
                                   m_ground_states,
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

            // the solvers call with the same ground state again and again
            const bool same_ground_state =
                spin_resolved == m_polarized &&
                m_P.dimension(0) == P_alpha.rows() &&
                la::slice(m_P, core::SPIN_ALPHA) == P_alpha &&
                la::slice(m_P, core::SPIN_BETA) == P_beta;

            if (!same_ground_state) {
                m_ground_states.clear();
                m_ground_states.resize(m_grid->no_blocks());

                m_P.resize(P_alpha.rows(), P_alpha.cols(), 2);
                la::slice(m_P, core::SPIN_ALPHA) = P_alpha;
                la::slice(m_P, core::SPIN_BETA) = P_beta;
            }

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

            // The thread that integrates the block is the only one to use its
            // ground state in this call, and the calls are separated by
            // waiting for the thread pool (update()): no lock is needed.
            std::unique_ptr<const BlockGroundState>& ground_state =
                _ground_states[b];

            if (!ground_state) {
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

                ground_state = make_ground_state(*block, *data);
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

            // calculate the integrals
            integrate_block(*data, *ground_state);

            // propagate the block integrals to global matrices
            std::unique_lock<std::mutex> lock(_result.mutex);

            _result.density_integral += ground_state->density_integral;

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
        // Spin resolved, d(.) = H (drho_a, drho_b, dg_aa, dg_ab, dg_bb,
        // dtau_a, dtau_b), H the second derivatives of e.
        //
        // For a closed shell and a perturbation density drho of one spin,
        // everything depends on x = (drho, grad rho_s . grad drho, dtau).
        // With J_s the matrix that makes the changes of the seven variables
        // out of x when drho is the density of the spin s,
        //
        //   y = J_a^T H J_s x,
        //   dV_a,uv = int y_1 phi_u phi_v
        //             + [y_2 grad rho_a + c_s grad drho] . grad(phi_u phi_v)
        //             + 1/2 y_3 grad phi_u . grad phi_v,
        //
        // c_a = 2 e_gaa and c_b = e_gab.  J_a^T H J_b is symmetric, too, as
        // e does not change when the spins are exchanged.
        std::unique_ptr<const XCMultiKernelGenerator::BlockGroundState>
        XCMultiKernelGenerator::Integrator::make_ground_state(
            const core::Grid::Block& block, const BlockAOData& data) const
        {
            const bool gga = _xc_functional.needs_gradient();
            const bool mgga = _xc_functional.needs_tau();

            const Functions phi(data, _xc_functional);
            const Eigen::Index np = phi.no_points;

            std::vector<Density> density;
            for (int s = 0; s < (_polarized ? 2 : 1); ++s)
                density.emplace_back(
                    phi, la::slice(_block_data.P, s), _xc_functional);
            const Density& a = density.front();
            const Density& b = density.back();

            // J_a and J_b
            std::array<Eigen::Matrix<double, no_variables, 3>, 2> J;
            for (auto& j : J)
                j.setZero();
            J[0](RHOA, 0) = J[1](RHOB, 0) = 1;
            J[0](GAMMAAA, 1) = J[1](GAMMABB, 1) = 2;
            J[0](GAMMAAB, 1) = J[1](GAMMAAB, 1) = 1;
            J[0](TAUA, 2) = J[1](TAUB, 2) = 1;

            // the number of variables, 7 or 3 for a meta-GGA functional
            const Eigen::Index nv = _polarized ? (mgga ? 7 : gga ? 5 : 2)
                                               : (mgga ? 3 : gga ? 2 : 1);

            auto g = std::make_unique<BlockGroundState>();
            g->density_integral = 0;
            g->second.assign(_polarized ? 1 : 2,
                             Eigen::MatrixXd(np, nv * (nv + 1) / 2));
            if (gga) {
                for (const Density& d : density)
                    g->grad.push_back(d.grad);
                g->first.resize(np, _polarized ? 3 : 2);
            }

            for (Eigen::Index p = 0; p < np; ++p) {
                const double w = block.weights[p];

                xc::XCVariables x;
                x.rhoa = std::max(a.rho(p), 0.0);
                x.rhob = std::max(b.rho(p), 0.0);
                x.gammaaa = a.grad.row(p).squaredNorm();
                x.gammaab = a.grad.row(p).dot(b.grad.row(p));
                x.gammabb = b.grad.row(p).squaredNorm();
                x.taua = a.tau(p);
                x.taub = b.tau(p);

                const xc::XCFunctionalData f = _xc_functional(x, 2);
                const Hessian H = w * hessian(f);

                const auto store = [&](const auto& h, Eigen::MatrixXd& to) {
                    for (Eigen::Index i = 0, k = 0; i < nv; ++i)
                        for (Eigen::Index j = 0; j <= i; ++j, ++k)
                            to(p, k) = h(i, j);
                };

                if (_polarized) {
                    store(H, g->second[0]);
                    if (gga)
                        g->first.row(p)
                            << w * f.de_dgaa, w * f.de_dgab, w * f.de_dgbb;
                } else {
                    for (int s = 0; s < 2; ++s)
                        store((J[0].transpose() * H * J[s]).eval(),
                              g->second[s]);
                    if (gga)
                        g->first.row(p) << 2 * w * f.de_dgaa, w * f.de_dgab;
                }

                g->density_integral += (x.rhoa + x.rhob) * w;
            }

            return g;
        }

        // Spin resolved, the xc_ints slots (alpha, alpha) and (beta, beta)
        // receive dV_alpha and dV_beta of both perturbation densities.  For a
        // closed shell with a single perturbation density, (alpha, alpha) and
        // (alpha, beta) receive dV_alpha with that density as drho_a alone
        // and as drho_b alone.
        void XCMultiKernelGenerator::Integrator::integrate_block(
            const BlockAOData& data, const BlockGroundState& g)
        {
            const bool gga = _xc_functional.needs_gradient();
            const bool mgga = _xc_functional.needs_tau();

            const Functions phi(data, _xc_functional);
            const Eigen::Index np = phi.no_points;
            const Eigen::Index nbc = phi.no_functions;

            // what multiplies phi_u phi_v, grad(phi_u phi_v) and
            // 1/2 grad phi_u . grad phi_v in a potential, times the weights
            struct Potential {
                Eigen::VectorXd v;
                PointVectors u;
                Eigen::VectorXd t;
            };

            const auto integrate = [&](const Potential& p,
                                       Eigen::Map<Eigen::MatrixXd> ints) {
                RowMatrix B = (0.5 * p.v).asDiagonal() * phi.C;
                if (gga)
                    for (int x = 0; x < 3; ++x)
                        B += p.u.col(x).asDiagonal() * phi.D[x];

                Eigen::MatrixXd V = phi.C.transpose() * B;

                for (Eigen::Index j = 0; j < nbc; ++j)
                    for (Eigen::Index i = j; i < nbc; ++i)
                        ints(i, j) = V(i, j) + V(j, i);

                if (mgga)
                    for (int x = 0; x < 3; ++x) {
                        B = (0.5 * p.t).asDiagonal() * phi.D[x];
                        V.noalias() = phi.D[x].transpose() * B;
                        ints.triangularView<Eigen::Lower>() += V;
                    }
            };

            using core::SPIN_ALPHA;
            using core::SPIN_BETA;

            const auto density = [&](core::Spin s, Eigen::Index k) {
                return Density(phi,
                               la::slice(_block_data.fake_P[s], k),
                               _xc_functional);
            };
            const auto slot = [&](core::Spin s1, core::Spin s2, Eigen::Index k) {
                return la::slice(_block_data.xc_ints[_index(s1, s2)], k);
            };

            for (Eigen::Index k = 0; k < la::idx(_no_matrices); ++k) {
                Potential p;

                if (!_polarized) {
                    const Density d = density(SPIN_ALPHA, k);

                    Eigen::MatrixXd x(np, mgga ? 3 : gga ? 2 : 1);
                    x.col(0) = d.rho;
                    if (gga)
                        x.col(1) = dot(g.grad[0], d.grad);
                    if (mgga)
                        x.col(2) = d.tau;

                    for (const core::Spin s : {SPIN_ALPHA, SPIN_BETA}) {
                        const Eigen::MatrixXd y = product(g.second[s], x);

                        p.v = y.col(0);
                        if (gga)
                            p.u = y.col(1).asDiagonal() * g.grad[0] +
                                  g.first.col(s).asDiagonal() * d.grad;
                        if (mgga)
                            p.t = y.col(2);

                        integrate(p, slot(SPIN_ALPHA, s, k));
                    }

                    continue;
                }

                const std::array<Density, 2> d = {density(SPIN_ALPHA, k),
                                                  density(SPIN_BETA, k)};

                Eigen::MatrixXd x(np, mgga ? 7 : gga ? 5 : 2);
                x.col(RHOA) = d[0].rho;
                x.col(RHOB) = d[1].rho;
                if (gga) {
                    x.col(GAMMAAA) = 2 * dot(g.grad[0], d[0].grad);
                    x.col(GAMMAAB) =
                        dot(g.grad[0], d[1].grad) + dot(g.grad[1], d[0].grad);
                    x.col(GAMMABB) = 2 * dot(g.grad[1], d[1].grad);
                }
                if (mgga) {
                    x.col(TAUA) = d[0].tau;
                    x.col(TAUB) = d[1].tau;
                }

                const Eigen::MatrixXd y = product(g.second[0], x);

                for (const int s : {0, 1}) {
                    const int t = 1 - s; // the other spin

                    p.v = y.col(RHOA + s);
                    if (gga)
                        p.u = (2 * y.col(GAMMAAA + 2 * s)).asDiagonal() *
                                  g.grad[s] +
                              y.col(GAMMAAB).asDiagonal() * g.grad[t] +
                              (2 * g.first.col(2 * s)).asDiagonal() *
                                  d[s].grad +
                              g.first.col(1).asDiagonal() * d[t].grad;
                    if (mgga)
                        p.t = y.col(TAUA + s);

                    const core::Spin spin = s == 0 ? SPIN_ALPHA : SPIN_BETA;
                    integrate(p, slot(spin, spin, k));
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
