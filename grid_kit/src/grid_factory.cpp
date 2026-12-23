/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/grid_factory.hpp"

#include "grid_kit/angular_pruning.hpp"
#include "grid_kit/gl_spherical_grid.hpp"
#include "grid_kit/grid_utils.hpp"
#include "grid_kit/ll_spherical_grid.hpp"
#include "grid_kit/pruned_grid.hpp"
#include "grid_kit/r_adaptive_product_grid.hpp"
#include "grid_kit/radial_grids.hpp"
#include "grid_kit/rho0_adaptive_grid.hpp"
#include "grid_kit/s_adaptive_grid.hpp"
#include "grid_kit/simple_grid.hpp"
#include "grid_kit/vxc0_adaptive_grid.hpp"

#include "io_kit/log.hpp"

#include <algorithm>
#include <functional>
#include <vector>

namespace {
    using namespace niedoida;

    class GridProxy : public core::Grid {
    public:
        GridProxy(std::shared_ptr<core::Grid> g) : _g(g) {}

        inline std::size_t no_blocks() const override
        {
            return _g->no_blocks();
        }

        inline std::shared_ptr<const Block>
        get_block(std::size_t block) const override
        {
            return _g->get_block(block);
        }

        inline bool has_weight_gradient() const override
        {
            return _g->has_weight_gradient();
        }

        inline void
        add_weight_gradient(const Block& block,
                            const double* f,
                            Eigen::Ref<Eigen::MatrixXd> g) const override
        {
            _g->add_weight_gradient(block, f, g);
        }

    private:
        std::shared_ptr<core::Grid> _g;
    };

    // The angular size for an atom of a promolecule.  Its density is
    // spherical, so the integrals over a sphere are those of the products of
    // two basis functions, of a degree up to twice the largest angular
    // momentum: 50 points are exact to degree 11 (Lebedev; 9 for
    // Gauss-Legendre), 110 to 17 (13).  In the d and f elements the average
    // is taken over the orbitals next in energy, which need not be a whole
    // shell, so they get the points they need in a molecule.
    std::size_t fragment_angular_size(const core::System& system)
    {
        unsigned max_l = 0;
        for (const core::Shell* shell :
             system.basis_set.atomic_basis_sets()[0]->valence_shells())
            for (const unsigned l : shell->l())
                max_l = std::max(max_l, l);

        const unsigned z = system.atoms[0]->isotope->element->atomic_number;
        const double outside_the_core = 1;

        return std::max<std::size_t>(
            max_l <= 4 ? 50 : 110,
            grid::angular_bounds(z, outside_the_core).min);
    }
}

namespace niedoida {
    namespace grid {
        // The atoms of the system, in order, with their atomic numbers and
        // basis sets: the systems a run makes at the geometries of an
        // optimization or of a finite-difference gradient share it.  An atom
        // does not share that of the atom of its promolecule.
        std::vector<double> GridFactory::layout_key(const core::System& system)
        {
            std::vector<double> key;
            const std::size_t no_atoms = system.atoms.size();
            key.push_back(double(no_atoms));
            key.push_back(system.atomic_fragment);
            for (std::size_t a = 0; a < no_atoms; ++a) {
                key.push_back(system.atoms[a]->isotope->element->atomic_number);
                const core::AtomicBasisSet& abs =
                    *system.basis_set.atomic_basis_sets()[a];
                key.push_back(double(abs.valence_shells().size()));
                for (const core::Shell* shell : abs.valence_shells()) {
                    key.push_back(double(shell->l().size()));
                    key.insert(key.end(), shell->l().begin(), shell->l().end());
                    const Eigen::VectorXd& exps = shell->primitive_exps();
                    const Eigen::MatrixXd& coeffs = shell->contraction_coeffs();
                    key.push_back(double(coeffs.rows()));
                    key.push_back(double(coeffs.cols()));
                    key.insert(
                        key.end(), exps.data(), exps.data() + exps.size());
                    key.insert(key.end(),
                               coeffs.data(),
                               coeffs.data() + coeffs.size());
                }
            }
            return key;
        }

        GridFactory::GridFactory(
            std::shared_ptr<const core::AOValueEngineFactory> aove_factory,
            std::function<double(const core::Shell&, double)> shell_range,
            xc::LocalXCFunctional lda,
            GridType grid_type,
            AngularGridType angular_grid_type,
            double accuracy,
            unsigned max_no_radial_points,
            std::optional<unsigned> max_no_angular_points) :
            _aove_factory(aove_factory),
            _shell_range(shell_range),
            _lda(lda),
            _gga(0),
            _grid_type(grid_type),
            _angular_grid_type(angular_grid_type),
            _accuracy(accuracy),
            _max_no_radial_points(max_no_radial_points),
            _max_no_angular_points(max_no_angular_points)
        {
        }

        GridFactory::GridFactory(
            std::shared_ptr<const core::AOValueEngineFactory> aove_factory,
            std::function<double(const core::Shell&, double)> shell_range,
            xc::GGAXCFunctional gga,
            GridType grid_type,
            AngularGridType angular_grid_type,
            double accuracy,
            unsigned max_no_radial_points,
            std::optional<unsigned> max_no_angular_points) :
            _aove_factory(aove_factory),
            _shell_range(shell_range),
            _lda(0),
            _gga(gga),
            _grid_type(grid_type),
            _angular_grid_type(angular_grid_type),
            _accuracy(accuracy),
            _max_no_radial_points(max_no_radial_points),
            _max_no_angular_points(max_no_angular_points)
        {
        }

        GridFactory::Product
        GridFactory::make(std::shared_ptr<const core::System> system) const
        {
            const SystemGridMap::const_iterator i = _sg_map.find(system);
            if (i != _sg_map.end()) {
                std::unique_ptr<core::Grid> proxy(new GridProxy((*i).second));
                return proxy;
            }
            std::shared_ptr<core::Grid> grid;
            std::shared_ptr<ProductGrid> product_grid;

            std::unique_ptr<PartitionFunction> pf(
                new SSPartitionFunction(system));

            io::Log::instance().write(
                io::Logger::NORMAL, "radial grid generator", "gc-logm");
            std::unique_ptr<RadialGrid> radial_grid(new LogmRadialGrid(
                misc::gauss_chebyshev_0_quadrature, _max_no_radial_points));
            io::Log::instance().write(io::Logger::NORMAL,
                                      "max_no_radial_points",
                                      _max_no_radial_points);

            // By default the grids are those of the time when the Lebedev
            // grids stopped at 974 points and max_no_angular_points was
            // 1500: the pruned grid takes the sizes near the nuclei as
            // fractions of 1500, and no Lebedev grid has more than 974
            // points.
            const unsigned no_angular_points =
                _max_no_angular_points.value_or(1500);
            unsigned max_no_angular_points = no_angular_points;
            if (!_max_no_angular_points &&
                _angular_grid_type == LEBEDEV_LAIKOV_ANGULAR_GRID)
                max_no_angular_points = 974;

            std::unique_ptr<SphericalGrid> spherical_grid;
            switch (_angular_grid_type) {
            case GAUSS_LEGENDRE_ANGULAR_GRID:
                io::Log::instance().write(io::Logger::NORMAL,
                                          "spherical grid generator",
                                          "Gauss-Legendre");
                spherical_grid.reset(new GLSphericalGrid(system, _shell_range));
                break;
            case LEBEDEV_LAIKOV_ANGULAR_GRID:
                io::Log::instance().write(io::Logger::NORMAL,
                                          "spherical grid generator",
                                          "Lebedev-Laikov");
                spherical_grid.reset(new LLSphericalGrid(system, _shell_range));
                break;
            }
            io::Log::instance().write(io::Logger::NORMAL,
                                      "max_no_angular_points",
                                      max_no_angular_points);

            GridType grid_type = _grid_type;

            // The grids that adapt to the promolecular density need one.
            // Systems without one get a fixed pruned grid.
            if (!system->promolecule && grid_type > ANGULAR_S_ADAPTIVE_GRID)
                grid_type = PRUNED_GRID;

            // The promolecular density of a single atom is spherical, and
            // the grids adapted to it would have their smallest angular
            // grids everywhere, while the density of the atom may be not.
            if (system->atoms.size() == 1 &&
                (grid_type == ANGULAR_RHO0_ADAPTIVE_GRID ||
                 grid_type == ANGULAR_VXC0_ADAPTIVE_GRID))
                grid_type = PRUNED_GRID;

            // the size max_no_angular_points comes to: the smallest angular
            // grid with at least that many points.  Without one this throws,
            // also for the atoms of the promolecule, which come first and
            // need fewer points.
            const std::vector<std::size_t> sizes =
                spherical_grid->allowed_sizes();
            std::size_t angular_size =
                sizes[spherical_grid->size_index(max_no_angular_points)];
            if (system->atomic_fragment) {
                grid_type = SIMPLE_GRID;
                angular_size =
                    std::min(angular_size,
                             sizes[spherical_grid->size_index(
                                 fragment_angular_size(*system))]);
            }
            io::Log::instance().write(
                io::Logger::NORMAL, "largest angular grid", angular_size);

            switch (grid_type) {
            case SIMPLE_GRID:
                io::Log::instance().write(
                    io::Logger::NORMAL, "grid type", "simple");
                product_grid.reset(new SimpleGrid(system,
                                                  std::move(pf),
                                                  std::move(radial_grid),
                                                  std::move(spherical_grid),
                                                  _aove_factory,
                                                  angular_size));
                break;

            case PRUNED_GRID:
                io::Log::instance().write(
                    io::Logger::NORMAL, "grid type", "pruned");
                product_grid.reset(new PrunedGrid(system,
                                                  std::move(pf),
                                                  std::move(radial_grid),
                                                  std::move(spherical_grid),
                                                  _aove_factory,
                                                  no_angular_points,
                                                  max_no_angular_points));
                break;

            case ANGULAR_S_ADAPTIVE_GRID:
                io::Log::instance().write(
                    io::Logger::NORMAL, "grid type", "angular-S-adaptive");
                io::Log::instance().write(io::Logger::NORMAL,
                                          "requested_accuracy",
                                          -std::log10(_accuracy));
                product_grid.reset(new SAdaptiveGrid(system,
                                                     std::move(pf),
                                                     std::move(radial_grid),
                                                     std::move(spherical_grid),
                                                     _aove_factory,
                                                     _accuracy,
                                                     _max_no_radial_points,
                                                     max_no_angular_points));
                break;

            case ANGULAR_RHO0_ADAPTIVE_GRID:
                io::Log::instance().write(
                    io::Logger::NORMAL, "grid type", "angular-rho0-adaptive");
                io::Log::instance().write(io::Logger::NORMAL,
                                          "requested_accuracy",
                                          -std::log10(_accuracy));
                product_grid.reset(
                    new Rho0AdaptiveGrid(system,
                                         std::move(pf),
                                         std::move(radial_grid),
                                         std::move(spherical_grid),
                                         _aove_factory,
                                         _accuracy,
                                         _max_no_radial_points,
                                         max_no_angular_points));
                break;

            case ANGULAR_VXC0_ADAPTIVE_GRID:
                io::Log::instance().write(
                    io::Logger::NORMAL, "grid type", "angular-vxc0-adaptive");
                io::Log::instance().write(io::Logger::NORMAL,
                                          "requested_accuracy",
                                          -std::log10(_accuracy));
                if (_lda)
                    product_grid.reset(
                        new Vxc0AdaptiveGrid(system,
                                             _lda,
                                             std::move(pf),
                                             std::move(radial_grid),
                                             std::move(spherical_grid),
                                             _aove_factory,
                                             _accuracy,
                                             _max_no_radial_points,
                                             max_no_angular_points));
                else
                    product_grid.reset(
                        new Vxc0AdaptiveGrid(system,
                                             _gga,
                                             std::move(pf),
                                             std::move(radial_grid),
                                             std::move(spherical_grid),
                                             _aove_factory,
                                             _accuracy,
                                             _max_no_radial_points,
                                             max_no_angular_points));
                break;
            case FULL_RHO0_ADAPTIVE_GRID:
                io::Log::instance().write(
                    io::Logger::NORMAL, "grid type", "full-rho0-adaptive");
                io::Log::instance().write(io::Logger::NORMAL,
                                          "requested_accuracy",
                                          -std::log10(_accuracy));
                grid.reset(new RAdaptiveProductGrid(system,
                                                    std::move(pf),
                                                    std::move(spherical_grid),
                                                    _aove_factory->make(system),
                                                    _accuracy,
                                                    _max_no_radial_points,
                                                    max_no_angular_points));
                break;
            }

            if (product_grid) {
                std::shared_ptr<AngularLayout>& layout =
                    _layouts[layout_key(*system)];
                if (layout && layout->complete) {
                    io::Log::instance().write(io::Logger::NORMAL,
                                              "angular grids",
                                              "those of the first geometry");
                } else {
                    layout = std::make_shared<AngularLayout>();
                }
                product_grid->set_angular_layout(layout);
                grid = product_grid;
            }

            // keep the grids of the last few systems
            if (_sg_map.size() > 3) {
                _sg_map.erase(_sg_order.front());
                _sg_order.pop_front();
            }

            _sg_map[system] = grid;
            _sg_order.push_back(system);

            return make(system);
        }
    }
}
