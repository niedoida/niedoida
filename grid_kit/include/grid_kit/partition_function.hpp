/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef PARTITION_FUNCTION_HPP
#define PARTITION_FUNCTION_HPP

#include "core_kit/system.hpp"
#include "core_kit/grid.hpp"

#include <cstdint>
#include <memory>
#include <vector>

namespace niedoida {
    namespace grid {

        class PartitionFunction {
        public:
            virtual ~PartitionFunction() {}

            virtual void operator()(
                std::size_t atom, 
                std::size_t n, 
                const double* coords, 
                double* weights) const = 0;

            // Adds sum_p f[p] dw_p/dR_b to g.col(b) for every atom b, where
            // w_p = weights[p] are the weights of the n points at coords
            // (x1 y1 z1 x2 ...) that operator() partitioned for atom, and
            // R_b the coordinates of atom b; the points move together with
            // atom.  g is 3 x the number of atoms.
            virtual void add_gradient(std::size_t atom,
                                      std::size_t n,
                                      const double* coords,
                                      const double* weights,
                                      const double* f,
                                      Eigen::Ref<Eigen::MatrixXd> g) const = 0;
        };

        class SSPartitionFunction: public PartitionFunction {
        public:
            SSPartitionFunction(std::shared_ptr<const core::System>);

            virtual void operator()(
                std::size_t atom, 
                std::size_t n, 
                const double* coords, 
                double* weights) const;

            virtual void add_gradient(std::size_t atom,
                                      std::size_t n,
                                      const double* coords,
                                      const double* weights,
                                      const double* f,
                                      Eigen::Ref<Eigen::MatrixXd> g) const;

        private:
            // a factor s(mu_ki) of the cell function of atom k that is
            // neither 0 nor 1 and so depends on the geometry
            struct Factor {
                std::size_t i;
                double mu;
                double r_i;
                double ds_over_s;
            };

            double w(const std::size_t k, const double* rg, const std::size_t atom, const double ratom) const;

            // w() that also appends the factors of the cell function of atom
            // k that depend on the geometry to factors; they are meaningful
            // only if the cell function returned is not 0
            double w(const std::size_t k,
                     const double* rg,
                     const std::size_t atom,
                     const double ratom,
                     double& rk,
                     std::vector<Factor>& factors) const;

            std::size_t _n;
            std::unique_ptr<double[]> _coords;
            std::unique_ptr<double[]> _inv_distances;
            // _neighbours[k * _n + j]: the j-th nearest atom to atom k; k
            // itself comes last
            std::vector<std::uint32_t> _neighbours;
        };

    }
}

#endif
