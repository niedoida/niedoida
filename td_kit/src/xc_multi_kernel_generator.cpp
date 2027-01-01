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
#include <functional>
#include <optional>
#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    using namespace niedoida;

    typedef Eigen::
        Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>
            RowMatrix;
    // a vector per point
    typedef Eigen::Matrix<double, Eigen::Dynamic, 3> PointVectors;
    typedef td::PointDensity Density;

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

    // the density of a matrix at the points
    template <typename Matrix>
    Density point_density(const Functions& phi,
                          const Matrix& P,
                          const xc::XCFunctional& xc_functional)
    {
        Density d{{},
                  PointVectors::Zero(phi.no_points, 3),
                  Eigen::VectorXd::Zero(phi.no_points)};

        const RowMatrix G = phi.C * P;
        d.rho = G.cwiseProduct(phi.C).rowwise().sum();
        if (xc_functional.needs_gradient())
            for (int x = 0; x < 3; ++x)
                d.grad.col(x) = 2 * G.cwiseProduct(phi.D[x]).rowwise().sum();
        if (xc_functional.needs_tau())
            for (int x = 0; x < 3; ++x) {
                const RowMatrix H = phi.D[x] * P;
                d.tau += 0.5 * H.cwiseProduct(phi.D[x]).rowwise().sum();
            }

        return d;
    }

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
    Eigen::MatrixXd product(const Eigen::Ref<const Eigen::MatrixXd>& h,
                            const Eigen::MatrixXd& x)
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
    Eigen::VectorXd dot(const Eigen::Ref<const PointVectors>& a,
                        const PointVectors& b)
    {
        return a.cwiseProduct(b).rowwise().sum();
    }
}

namespace niedoida {
    namespace td {
        double kernel_damping(const xc::XCFunctional& functional, double rho)
        {
            if (!functional.needs_gradient())
                return 1;

            if (2 * rho <= xc_kernel_min_density)
                return 0;
            if (2 * rho >= xc_kernel_full_density)
                return 1;

            // with two continuous derivatives
            const double u =
                std::log(2 * rho / xc_kernel_min_density) /
                std::log(xc_kernel_full_density / xc_kernel_min_density);
            return u * u * u * (10 + u * (6 * u - 15));
        }

        xc::XCVariables kernel_variables(const xc::XCFunctional& functional,
                                         xc::XCVariables x)
        {
            if (!functional.needs_gradient())
                return x;

            const double min_rho = 0.5 * xc_kernel_min_density;
            if (x.rhoa < min_rho)
                x.rhoa = x.gammaaa = x.gammaab = x.taua = 0;
            if (x.rhob < min_rho)
                x.rhob = x.gammabb = x.gammaab = x.taub = 0;

            if (functional.needs_tau())
                return x;

            const auto min_gamma = [](double rho) {
                const double g =
                    xc_kernel_min_gradient * rho *
                    std::max(0.0, 1 - rho / xc_kernel_normal_density);
                return g * g;
            };
            const double aa = std::max(x.gammaaa, min_gamma(x.rhoa));
            const double bb = std::max(x.gammabb, min_gamma(x.rhob));

            // The gradients keep the angle between them.  Where one
            // vanishes, they are taken as parallel, as in a closed shell.
            if (aa != x.gammaaa || bb != x.gammabb) {
                const double old = std::sqrt(x.gammaaa) * std::sqrt(x.gammabb);
                const double cosine =
                    old > 0 ? std::clamp(x.gammaab / old, -1.0, 1.0) : 1.0;
                x.gammaab = cosine * std::sqrt(aa) * std::sqrt(bb);
                x.gammaaa = aa;
                x.gammabb = bb;
            }

            return x;
        }

        XCMultiKernelGenerator::XCMultiKernelGenerator(
            std::shared_ptr<const core::System> system,
            std::shared_ptr<const grid::GridFactory> grid_factory,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            xc::XCFunctional xc_functional,
            std::size_t max_cache_size,
            bool grid_response) :
            GridIntegralImplementation(system,
                                       ao_value_engine_factory->make(system)),
            m_system(system),
            m_grid_factory(grid_factory),
            m_grid_symmetry(
                grid_factory->symmetry(*system, core::Reduction::subgroup)),
            m_ao_value_engine_factory(ao_value_engine_factory),
            m_xc_functional(xc_functional),
            m_grid_response(grid_response),
            m_perturbation(Perturbation::SINGLET),
            m_max_cache_size(max_cache_size)
        {
            // the one that most calls need
            integration_grid(m_grid_symmetry != nullptr);

            for (std::size_t i = 0; i < misc::GlobalThreadPool::no_threads();
                 ++i)
                m_integrators.emplace_back(*this,
                                   system,
                                   xc_functional,
                                   ao_value_engine_factory->make(system),
                                   m_P,
                                   m_fake_P,
                                   m_queue,
                                   m_result);
        }

        XCMultiKernelGenerator::IntegrationGrid&
        XCMultiKernelGenerator::integration_grid(bool unique_points) const
        {
            assert(!unique_points || m_grid_symmetry);

            std::unique_ptr<IntegrationGrid>& g =
                unique_points ? m_unique_points : m_whole_grid;
            if (!g)
                g = std::make_unique<IntegrationGrid>(
                    m_grid_factory->make(
                        m_system, unique_points ? m_grid_symmetry : nullptr),
                    m_max_cache_size);
            return *g;
        }

        bool XCMultiKernelGenerator::use_unique_points(
            bool densities_have_irreps) const
        {
            return m_grid_symmetry && m_ground_state_is_invariant &&
                   boost::mpi::all_reduce(boost::mpi::communicator(),
                                          densities_have_irreps,
                                          std::logical_and<bool>());
        }

        void XCMultiKernelGenerator::set_ground_state(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            Perturbation perturbation)
        {
            // a singlet or triplet perturbation is that of an unpolarized
            // ground state
            if (!is_spin_resolved(perturbation) &&
                la::norm_inf(P_alpha - P_beta) != 0)
                throw std::logic_error(
                    "XCMultiKernelGenerator: a spin-polarized ground state "
                    "needs the spin-resolved response potentials");

            // the solvers call with the same ground state again and again
            const bool same_ground_state =
                perturbation == m_perturbation &&
                m_P.dimension(0) == P_alpha.rows() &&
                la::slice(m_P, core::SPIN_ALPHA) == P_alpha &&
                la::slice(m_P, core::SPIN_BETA) == P_beta;

            if (!same_ground_state) {
                for (IntegrationGrid* g :
                     {m_unique_points.get(), m_whole_grid.get()})
                    if (g)
                        g->ground_states.clear();

                m_ground_state_is_invariant =
                    core::choose_reduction(m_system->scf_symmetry.get(),
                                           {&P_alpha, &P_beta},
                                           boost::mpi::communicator()) !=
                    core::Reduction::none;

                m_P.resize(P_alpha.rows(), P_alpha.cols(), 2);
                la::slice(m_P, core::SPIN_ALPHA) = P_alpha;
                la::slice(m_P, core::SPIN_BETA) = P_beta;
            }

            m_perturbation = perturbation;
            m_result.density_integral = 0;
        }

        void XCMultiKernelGenerator::reset_potentials()
        {
            m_result.potentials.assign(
                is_spin_resolved(m_perturbation) ? 2 : 1,
                la::zeros(m_bs_info.m_no_contractions,
                          m_bs_info.m_no_contractions,
                          std::size_t(m_fake_P.front().dimension(2))));
        }

        void XCMultiKernelGenerator::set_density_matrix(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const std::vector<la::Tensor3>& fake_P,
            Perturbation perturbation)
        {
            set_ground_state(P_alpha, P_beta, perturbation);
            m_transitions.reset();
            m_fake_P = fake_P;
            reset_potentials();

            const std::vector<std::size_t> irreps = density_irreps();
            IntegrationGrid& g =
                integration_grid(use_unique_points(!irreps.empty()));

            io::Log::Section section("grid integration");

            update(g);
            reduce();

            if (m_used_unique_points)
                for (la::Tensor3& t : m_result.potentials)
                    for (Eigen::Index n = 0; n < t.dimension(2); ++n)
                        la::slice(t, n) = m_system->scf_symmetry->project(
                            irreps[std::size_t(n)], la::slice(t, n));

            reduce_statistics(g);
            log_statistics(g);
        }

        std::vector<std::size_t> XCMultiKernelGenerator::density_irreps() const
        {
            if (!m_grid_symmetry || !m_ground_state_is_invariant)
                return {};

            std::vector<std::optional<std::size_t>> irreps;
            for (Eigen::Index n = 0; n < m_fake_P.front().dimension(2); ++n) {
                std::array<Eigen::MatrixXd, 2> P;
                for (std::size_t s = 0; s < m_result.potentials.size(); ++s)
                    P[s] = la::symmatl(la::slice(m_fake_P[s], n));
                irreps.push_back(
                    m_system->scf_symmetry->common_irrep({&P[0], &P[1]}));
            }

            return core::agreed_irreps(irreps, boost::mpi::communicator());
        }

        std::vector<la::Tensor3> XCMultiKernelGenerator::response(
            const Eigen::MatrixXd& P_alpha,
            const Eigen::MatrixXd& P_beta,
            const std::vector<OrbitalSpaces>& orbitals,
            const std::vector<la::Tensor3>& X,
            Perturbation perturbation)
        {
            set_ground_state(P_alpha, P_beta, perturbation);

            const std::size_t no_spins = is_spin_resolved(perturbation) ? 2 : 1;
            assert(orbitals.size() == no_spins);

            m_transitions = std::make_unique<const TransitionDensities>(
                m_system->scf_symmetry.get(), orbitals, X);
            m_matrices_ready = false;

            IntegrationGrid& g =
                integration_grid(
                    use_unique_points(m_transitions->uses_symmetry()));

            io::Log::Section section("grid integration");

            update(g);

            boost::mpi::communicator comm;

            std::vector<la::Tensor3> result;
            for (std::size_t s = 0; s < no_spins; ++s) {
                la::Tensor3 v(X[s].dimensions());
                v.setZero();

                for (const Integrator& i : m_integrators)
                    if (i.transitions())
                        m_transitions->add_potentials(
                            i.transitions()->potentials(), s, v);

                if (m_matrices_ready)
                    m_transitions->add_matrices(m_result.potentials[s], s, v);

                result.push_back(v);
                boost::mpi::all_reduce(comm,
                                       v.data(),
                                       int(v.size()),
                                       result.back().data(),
                                       std::plus<double>());
            }

            reduce_statistics(g);
            log_statistics(g);

            return result;
        }

        void XCMultiKernelGenerator::prepare_matrices()
        {
            const std::lock_guard<std::mutex> lock(m_matrices_mutex);
            if (m_matrices_ready)
                return;

            m_fake_P.clear();
            for (std::size_t s = 0;
                 s < (is_spin_resolved(m_perturbation) ? 2 : 1);
                 ++s)
                m_fake_P.push_back(m_transitions->matrices(s));
            reset_potentials();

            m_matrices_ready = true;
        }

        void XCMultiKernelGenerator::log_statistics(
            const IntegrationGrid& grid) const
        {
            io::Log::instance().write(io::Logger::DEBUG,
                                      "ao_cache_hit_ratio",
                                      grid.cache.hit_ratio());

            const std::size_t no_electrons = m_system->no_electrons();
            const double d = m_result.density_integral - no_electrons;

            io::Log::instance().write(io::Logger::NORMAL,
                                      "absolute_grid_accuracy",
                                      -std::log10(std::abs(d)));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "relative_grid_accuracy",
                                      -std::log10(std::abs(d) / no_electrons));
        }

        void XCMultiKernelGenerator::update(IntegrationGrid& grid)
        {
            m_used_unique_points = &grid == m_unique_points.get();
            grid.no_passes += 1;
            grid.ground_states.resize(grid.grid->no_blocks());

            for (Integrator& i : m_integrators)
                i.reset(m_perturbation, grid);

            {
                std::unique_ptr<misc::Dispatcher> d(
                    misc::dispatcher(grid.grid->no_blocks()));

                while (const misc::Dispatcher::TaskInfo task_info =
                           d->get_task()) {
                    {
                        std::lock_guard<std::mutex> queue_lock(m_queue.mutex);

                        for (std::size_t b = task_info->first;
                             b < task_info->second;
                             ++b)
                            m_queue.blocks.push(b);
                    }

                    misc::GlobalThreadPool::instance().run(
                        m_integrators.size(),
                        [&](std::size_t i) { m_integrators[i].run(); });
                }
            }
        }

        void XCMultiKernelGenerator::reduce()
        {
            boost::mpi::communicator comm;

            for (la::Tensor3& t : m_result.potentials) {
                // the integrators fill the lower triangles
                for (Eigen::Index n = 0; n < t.dimension(2); ++n)
                    la::slice(t, n) = la::symmatl(la::slice(t, n));

                const la::Tensor3 tmp = t;
                boost::mpi::all_reduce(
                    comm, tmp.data(), tmp.size(), t.data(), std::plus<double>());
            }
        }

        void XCMultiKernelGenerator::reduce_statistics(IntegrationGrid& grid)
        {
            boost::mpi::communicator comm;

            const double partial_density_integral = m_result.density_integral;
            boost::mpi::all_reduce(comm,
                                   partial_density_integral,
                                   m_result.density_integral,
                                   std::plus<double>());

            Cache& cache = grid.cache;
            cache.total_no_hits = boost::mpi::all_reduce(
                comm, cache.no_hits.load(), std::plus<unsigned long>());
            cache.total_no_misses = boost::mpi::all_reduce(
                comm, cache.no_misses.load(), std::plus<unsigned long>());
        }

        Eigen::Map<const Eigen::MatrixXd>
        XCMultiKernelGenerator::response_potential(std::size_t n,
                                                   core::Spin s) const
        {
            assert(s < m_result.potentials.size());
            return la::slice(m_result.potentials[s], n);
        }

        void XCMultiKernelGenerator::Integrator::reset(
            Perturbation perturbation, IntegrationGrid& grid)
        {
            _grid = &grid;
            _perturbation = perturbation;
            _no_spins = is_spin_resolved(perturbation) ? 2 : 1;

            _block_data.fake_P.resize(_no_spins);
            _block_data.potentials.resize(_no_spins);
            _transitions.reset();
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
            std::shared_ptr<const core::Grid::Block> block =
                _grid->grid->get_block(b);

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
                _grid->ground_states[b];

            if (!ground_state) {
                _block_data.P.resize(la::idx(no_block_contractions),
                                     la::idx(no_block_contractions),
                                     la::idx(_no_spins));

                for (std::size_t s = 0; s < _no_spins; ++s) {
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            _block_data.P(i, j, la::idx(s)) =
                                _P(_block_data.b2g_map[i],
                                   _block_data.b2g_map[j],
                                   la::idx(s));

                    la::slice(_block_data.P, s) =
                        la::symmatl(la::slice(_block_data.P, s));
                }

                ground_state = make_ground_state(*block, *data);
            }

            if (_generator.m_transitions) {
                if (!_transitions)
                    _transitions = std::make_unique<TransitionDensityIntegrator>(
                        *_generator.m_transitions,
                        _xc_functional.needs_tau()        ? 2
                        : _xc_functional.needs_gradient() ? 1
                                                          : 0);

                if (_transitions->set_block(*data)) {
                    integrate_transitions(*data, *ground_state);

                    const std::lock_guard<std::mutex> lock(_result.mutex);
                    _result.density_integral += ground_state->density_integral;
                    return;
                }

                _generator.prepare_matrices();
            }

            const Eigen::Index no_matrices = _fake_P[0].dimension(2);

            for (std::size_t s = 0; s < _no_spins; ++s) {
                la::Tensor3& fake_P = _block_data.fake_P[s];

                fake_P.resize(la::idx(no_block_contractions),
                              la::idx(no_block_contractions),
                              no_matrices);
                _block_data.potentials[s] = la::zeros(
                    no_block_contractions, no_block_contractions, no_matrices);

                for (Eigen::Index n = 0; n < no_matrices; ++n) {
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            fake_P(i, j, n) =
                                _fake_P[s](_block_data.b2g_map[i],
                                           _block_data.b2g_map[j],
                                           n);

                    la::slice(fake_P, n) = la::symmatl(la::slice(fake_P, n));
                }
            }

            // calculate the integrals
            integrate_matrices(*data, *ground_state);

            // propagate the block integrals to global matrices
            std::unique_lock<std::mutex> lock(_result.mutex);

            _result.density_integral += ground_state->density_integral;

            for (std::size_t s = 0; s < _no_spins; ++s)
                for (Eigen::Index n = 0; n < no_matrices; ++n)
                    for (std::size_t i = 0; i < no_block_contractions; ++i)
                        for (std::size_t j = 0; j <= i; ++j)
                            _result.potentials[s](_block_data.b2g_map[i],
                                                  _block_data.b2g_map[j],
                                                  n) +=
                                _block_data.potentials[s](i, j, n);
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
        // For a closed shell and drho_a = drho, drho_b = drho (singlet) or
        // -drho (triplet), everything depends on x = (drho, grad rho_a .
        // grad drho, dtau) of the alpha spin.  With J_s the matrix that
        // makes the changes of the seven variables out of x when drho is the
        // density of the spin s alone, and J = J_a + J_b or J_a - J_b,
        //
        //   y = J_a^T H J x,
        //   dV_a,uv = int y_1 phi_u phi_v
        //             + [y_2 grad rho_a + c grad drho] . grad(phi_u phi_v)
        //             + 1/2 y_3 grad phi_u . grad phi_v,
        //
        // c = 2 e_gaa + e_gab or 2 e_gaa - e_gab.  J_a^T H J is symmetric, as
        // e does not change when the spins are exchanged.
        std::unique_ptr<const XCMultiKernelGenerator::BlockGroundState>
        XCMultiKernelGenerator::Integrator::make_ground_state(
            const core::Grid::Block& block, const BlockAOData& data) const
        {
            const bool gga = _xc_functional.needs_gradient();
            const bool mgga = _xc_functional.needs_tau();
            const bool spin_resolved = is_spin_resolved(_perturbation);
            const bool ground_state = is_of_ground_state(_perturbation);

            const Functions phi(data, _xc_functional);
            const Eigen::Index np = phi.no_points;

            std::vector<Density> density;
            for (std::size_t s = 0; s < _no_spins; ++s)
                density.push_back(point_density(
                    phi, la::slice(_block_data.P, s), _xc_functional));
            const Density& a = density.front();
            const Density& b = density.back();

            // the change of the beta density for a change of the alpha one
            const double beta =
                _perturbation == Perturbation::TRIPLET ? -1 : 1;

            // J_a and J
            Eigen::Matrix<double, no_variables, 3> Ja, J;
            Ja.setZero();
            Ja(RHOA, 0) = 1;
            Ja(GAMMAAA, 1) = 2;
            Ja(GAMMAAB, 1) = 1;
            Ja(TAUA, 2) = 1;
            J = Ja;
            J(RHOB, 0) = beta;
            J(GAMMABB, 1) = 2 * beta;
            J(GAMMAAB, 1) = 1 + beta;
            J(TAUB, 2) = beta;

            // the number of variables, 7 or 3 for a meta-GGA functional
            const Eigen::Index nv = spin_resolved ? (mgga ? 7 : gga ? 5 : 2)
                                                  : (mgga ? 3 : gga ? 2 : 1);

            auto g = std::make_unique<BlockGroundState>();
            g->density_integral = 0;
            g->second.resize(np, nv * (nv + 1) / 2);
            if (gga) {
                for (const Density& d : density)
                    g->grad.push_back(d.grad);
                g->first.resize(np, spin_resolved ? 3 : 1);
            }
            if (spin_resolved)
                g->damping.resize(np, 2);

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

                const xc::XCFunctionalData f = _xc_functional(
                    ground_state ? x : kernel_variables(_xc_functional, x), 2);
                const Hessian H = w * hessian(f);
                const auto damping = [&](double rho) {
                    return ground_state ? 1
                                        : kernel_damping(_xc_functional, rho);
                };

                const auto store = [&](const auto& h) {
                    for (Eigen::Index i = 0, k = 0; i < nv; ++i)
                        for (Eigen::Index j = 0; j <= i; ++j, ++k)
                            g->second(p, k) = h(i, j);
                };

                if (spin_resolved) {
                    g->damping.row(p)
                        << std::sqrt(damping(x.rhoa)),
                        std::sqrt(damping(x.rhob));
                    store(H);
                    if (gga)
                        g->first.row(p)
                            << w * f.de_dgaa, w * f.de_dgab, w * f.de_dgbb;
                } else {
                    store((damping(x.rhoa) * Ja.transpose() * H * J).eval());
                    if (gga)
                        g->first(p, 0) = damping(x.rhoa) * w *
                                         (2 * f.de_dgaa + beta * f.de_dgab);
                }

                g->density_integral += (x.rhoa + x.rhob) * w;
            }

            return g;
        }

        void XCMultiKernelGenerator::Integrator::potentials(
            const BlockGroundState& ground_state,
            Eigen::Index first_point,
            PointDensity* d,
            PointPotential* p) const
        {
            const bool gga = _xc_functional.needs_gradient();
            const bool mgga = _xc_functional.needs_tau();
            const Eigen::Index np = d[0].rho.size();

            // of the ground state at these points
            const auto second = ground_state.second.middleRows(first_point, np);
            const auto first = [&](int k) {
                return ground_state.first.col(k).segment(first_point, np);
            };
            const auto grad = [&](int s) {
                return ground_state.grad[std::size_t(s)].middleRows(first_point,
                                                                    np);
            };

            if (!is_spin_resolved(_perturbation)) {
                Eigen::MatrixXd x(np, mgga ? 3 : gga ? 2 : 1);
                x.col(0) = d[0].rho;
                if (gga)
                    x.col(1) = dot(grad(0), d[0].grad);
                if (mgga)
                    x.col(2) = d[0].tau;

                const Eigen::MatrixXd y = product(second, x);

                p[0].v = y.col(0);
                if (gga)
                    p[0].u = y.col(1).asDiagonal() * grad(0) +
                             first(0).asDiagonal() * d[0].grad;
                if (mgga)
                    p[0].t = y.col(2);

                return;
            }

            for (const int s : {0, 1}) {
                const auto damping = ground_state.damping.col(s)
                                         .segment(first_point, np)
                                         .asDiagonal();
                d[s].rho = damping * d[s].rho;
                d[s].grad = damping * d[s].grad;
                d[s].tau = damping * d[s].tau;
            }

            Eigen::MatrixXd x(np, mgga ? 7 : gga ? 5 : 2);
            x.col(RHOA) = d[0].rho;
            x.col(RHOB) = d[1].rho;
            if (gga) {
                x.col(GAMMAAA) = 2 * dot(grad(0), d[0].grad);
                x.col(GAMMAAB) =
                    dot(grad(0), d[1].grad) + dot(grad(1), d[0].grad);
                x.col(GAMMABB) = 2 * dot(grad(1), d[1].grad);
            }
            if (mgga) {
                x.col(TAUA) = d[0].tau;
                x.col(TAUB) = d[1].tau;
            }

            const Eigen::MatrixXd y = product(second, x);

            for (const int s : {0, 1}) {
                const int t = 1 - s; // the other spin

                p[s].v = y.col(RHOA + s);
                if (gga)
                    p[s].u =
                        (2 * y.col(GAMMAAA + 2 * s)).asDiagonal() * grad(s) +
                        y.col(GAMMAAB).asDiagonal() * grad(t) +
                        (2 * first(2 * s)).asDiagonal() * d[s].grad +
                        first(1).asDiagonal() * d[t].grad;
                if (mgga)
                    p[s].t = y.col(TAUA + s);

                const auto damping = ground_state.damping.col(s)
                                         .segment(first_point, np)
                                         .asDiagonal();
                p[s].v = damping * p[s].v;
                if (gga)
                    p[s].u = damping * p[s].u;
                if (mgga)
                    p[s].t = damping * p[s].t;
            }
        }

        // dV_alpha and, spin resolved, dV_beta of each perturbation
        void XCMultiKernelGenerator::Integrator::integrate_matrices(
            const BlockAOData& data, const BlockGroundState& g)
        {
            const Functions phi(data, _xc_functional);
            const Eigen::Index nbc = phi.no_functions;

            const auto integrate = [&](const PointPotential& p,
                                       Eigen::Map<Eigen::MatrixXd> ints) {
                RowMatrix B = (0.5 * p.v).asDiagonal() * phi.C;
                if (_xc_functional.needs_gradient())
                    for (int x = 0; x < 3; ++x)
                        B += p.u.col(x).asDiagonal() * phi.D[x];

                Eigen::MatrixXd V = phi.C.transpose() * B;

                for (Eigen::Index j = 0; j < nbc; ++j)
                    for (Eigen::Index i = j; i < nbc; ++i)
                        ints(i, j) = V(i, j) + V(j, i);

                if (_xc_functional.needs_tau())
                    for (int x = 0; x < 3; ++x) {
                        B = (0.5 * p.t).asDiagonal() * phi.D[x];
                        V.noalias() = phi.D[x].transpose() * B;
                        ints.triangularView<Eigen::Lower>() += V;
                    }
            };

            std::vector<PointDensity> d(_no_spins);
            std::vector<PointPotential> p(_no_spins);

            for (Eigen::Index k = 0; k < _fake_P[0].dimension(2); ++k) {
                for (std::size_t s = 0; s < _no_spins; ++s)
                    d[s] = point_density(
                        phi, la::slice(_block_data.fake_P[s], k), _xc_functional);

                potentials(g, 0, d.data(), p.data());

                for (std::size_t s = 0; s < _no_spins; ++s)
                    integrate(p[s], la::slice(_block_data.potentials[s], k));
            }
        }

        void XCMultiKernelGenerator::Integrator::integrate_transitions(
            const BlockAOData& data, const BlockGroundState& g)
        {
            std::vector<PointDensity> d;
            std::vector<PointPotential> p;

            const auto& groups = _generator.m_transitions->groups();
            const Eigen::Index no_points = la::idx(data.no_points);
            const Eigen::Index max_np = TransitionDensityIntegrator::max_no_points;

            for (Eigen::Index p0 = 0; p0 < no_points; p0 += max_np) {
                _transitions->set_points(
                    data, p0, std::min(max_np, no_points - p0));

                for (std::size_t i = 0; i < groups.size(); ++i) {
                    const Eigen::Index n = la::idx(groups[i].densities.size());
                    const Eigen::Index chunk = _transitions->chunk_size(i);

                    for (Eigen::Index first = 0; first < n; first += chunk) {
                        const Eigen::Index m = std::min(chunk, n - first);

                        _transitions->densities(i, first, m, d);
                        p.resize(d.size());
                        for (std::size_t k = 0; k < d.size(); k += _no_spins)
                            potentials(g, p0, &d[k], &p[k]);
                        _transitions->add_potentials(i, first, m, p);
                    }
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

            Cache& cache = _grid->cache;

            // fast path for all passes except the first one
            if (_grid->no_passes > 1) {
                // retrieve or create block AO data, do not try to put it to the
                // cache
                const BlockAODataCache::const_iterator i =
                    cache.data.find(block_idx);

                if (i != cache.data.end()) {
                    cache.no_hits += 1;
                    return std::shared_ptr<
                        const grid::GridIntegralImplementation::BlockAOData>(
                        (*i).second);
                }

                cache.no_misses += 1;
                return block_ao_data(
                    *block, threshold, _xc_functional.needs_gradient() ? 1 : 0);
            }

            // slow path with synchronization and an attempt to cache new data
            {
                std::unique_lock<std::mutex> lock(cache.mutex);

                // retrieve or create block AO data
                const BlockAODataCache::const_iterator i =
                    cache.data.find(block_idx);

                if (i != cache.data.end()) {
                    cache.no_hits += 1;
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
                std::unique_lock<std::mutex> lock(cache.mutex);
                cache.no_misses += 1;

                if (cache.size + n < cache.max_size) {
                    cache.data.insert(std::make_pair(block_idx, data));
                    cache.size += n;
                }
            }

            return data;
        }
    }
}
