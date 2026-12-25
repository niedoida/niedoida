/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/r_adaptive_product_grid.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <map>
#include <numbers>
#include <numeric>
#include <utility>
#include <vector>

namespace {
    using namespace niedoida;

    // The numbers of radial shells to try.  A quadrature with 2 n + 1 points
    // has all the points of the one with n: from 15 on a half to two thirds of
    // the shells of each have been integrated before.
    constexpr std::size_t sizes[] = {7,
                                     9,
                                     11,
                                     15,
                                     19,
                                     23,
                                     31,
                                     39,
                                     47,
                                     63,
                                     79,
                                     95,
                                     127,
                                     159,
                                     191,
                                     255,
                                     319,
                                     383};

    // misc::gauss_chebyshev_0_quadrature with n points on (0, 1), mapped to
    // the radii.  Points that two of them share have identical radii.
    misc::Quadrature radial_quadrature(std::size_t n,
                                       const grid::RadialMapping& mapping)
    {
        misc::Quadrature q;
        q.reserve(n);
        for (std::size_t i = 1; i <= n; ++i) {
            const std::size_t d = std::gcd(i, n + 1);
            const double t =
                std::numbers::pi * double(i / d) / double((n + 1) / d);
            const double x = (1 + std::cos(t)) / 2;
            const double w = std::numbers::pi / double(n + 1) * std::sin(t) / 2;
            q.emplace_back(mapping.radius(x), w * mapping.derivative(x));
        }
        return q;
    }
}

namespace niedoida {
    namespace grid {
        RAdaptiveProductGrid::RAdaptiveProductGrid(
            std::shared_ptr<const core::System> system,
            std::unique_ptr<PartitionFunction> pf,
            std::unique_ptr<RadialGrid> rg,
            RadialMappingFactory radial_mapping,
            std::unique_ptr<SphericalGrid> sg,
            std::shared_ptr<const core::AOValueEngineFactory>
                ao_value_engine_factory,
            double accuracy,
            std::size_t max_no_radial_grid_points,
            std::size_t max_spherical_grid_size,
            const xc::XCFunctional& xc_functional) :
            Rho0AdaptiveGrid(system,
                             std::move(pf),
                             std::move(rg),
                             std::move(sg),
                             ao_value_engine_factory,
                             accuracy,
                             max_no_radial_grid_points,
                             max_spherical_grid_size,
                             xc_functional),
            _system(system),
            _radial_mapping(std::move(radial_mapping)),
            _accuracy(accuracy)
        {
        }

        misc::Quadrature RAdaptiveProductGrid::radial_grid(
            std::size_t a,
            const PartitionFunction& pf,
            const SphericalGrid& sg,
            std::optional<std::size_t> no_shells) const
        {
            const misc::Quadrature largest =
                ProductGrid::radial_grid(a, pf, sg, no_shells);
            const std::unique_ptr<RadialMapping> mapping = _radial_mapping(
                _system->atoms[a]->isotope->element->atomic_number);

            if (no_shells)
                return *no_shells == largest.size()
                           ? largest
                           : radial_quadrature(*no_shells, *mapping);

            // The integrals over the shells tried, by radius.  Their angular
            // grids are not kept: the search for that of a shell starts from
            // the size of the shell before, which is far away in the small
            // quadratures, and may end at more points than the shell needs.
            std::map<double, ShellIntegrals> shells;

            const auto integrate = [&](const misc::Quadrature& q) {
                ShellIntegrals sum;
                for (const auto& [r, w] : q) {
                    if (!sg.in_range(a, r, ao_threshold(q.size(), r, w)))
                        continue;
                    auto i = shells.find(r);
                    if (i == shells.end()) {
                        const std::size_t k = spherical_grid_size(a, r, pf, sg);
                        i = shells.emplace(r, shell_integrals(a, r, k, pf, sg))
                                .first;
                    }
                    sum.density += w * i->second.density;
                    sum.xc_energy += w * i->second.xc_energy;
                }
                return sum;
            };

            // the numbers of shells to try, below that of the largest grid
            const std::vector<std::size_t> numbers(
                std::begin(sizes),
                std::lower_bound(
                    std::begin(sizes), std::end(sizes), largest.size()));

            // Two consecutive sizes alone can agree by chance: for Ni in
            // NiCl2 the densities with 79 and 95 shells do within 1e-7, and
            // the energy with 95 is 20 microhartree off.
            misc::Quadrature previous;
            ShellIntegrals previous_integrals;
            bool previous_agrees = false;
            for (std::size_t k = 0; k <= numbers.size(); ++k) {
                misc::Quadrature q =
                    k < numbers.size() ? radial_quadrature(numbers[k], *mapping)
                                       : largest;
                const ShellIntegrals integrals = integrate(q);
                const bool agrees =
                    !previous.empty() &&
                    std::abs(integrals.density - previous_integrals.density) <
                        _accuracy &&
                    std::abs(integrals.xc_energy -
                             previous_integrals.xc_energy) < _accuracy;
                if (agrees && previous_agrees)
                    return previous;
                previous = std::move(q);
                previous_integrals = integrals;
                previous_agrees = agrees;
            }

            return largest;
        }
    }
}
