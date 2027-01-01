/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GRID_KIT_ATOMIC_GRID_HPP
#define NIEDOIDA_GRID_KIT_ATOMIC_GRID_HPP

#include <memory>
#include "core_kit/grid.hpp"
#include "grid_kit/grid_symmetry.hpp"
#include "grid_kit/partition_function.hpp"

namespace niedoida {
    namespace grid {
        class AtomicGrid: public core::Grid {
        public:
            // max_ao_value: the largest absolute value of a basis function
            AtomicGrid(
                std::shared_ptr<const core::System> system,
                std::unique_ptr<PartitionFunction> pf,
                double max_ao_value):
                _max_ao_value(max_ao_value),
                _system(system),
                _pf(std::move(pf)) {}

            // Before the grid is built: it gets one point of each orbit of
            // the operations only, with the weight of the whole orbit.
            void set_symmetry(std::shared_ptr<const GridSymmetry> symmetry)
            {
                _symmetry = symmetry;
            }

            std::size_t no_blocks() const override;
            std::shared_ptr<const Block> get_block(std::size_t block) const override;

            bool has_weight_gradient() const override { return true; }

            void add_weight_gradient(
                const Block& block,
                const double* f,
                Eigen::Ref<Eigen::MatrixXd> g) const override;

        protected:
            virtual std::vector<std::shared_ptr<Block> > make_atomic_grid(std::size_t a, const PartitionFunction&) const = 0;

            // called for every atom a that make_atomic_grid has not been
            // called for, because its points are those of atom b, moved by
            // an operation of the symmetry
            virtual void image_of_atom(std::size_t /* a */, std::size_t /* b */) const {}

            // called when make_atomic_grid has been called for every atom,
            // or image_of_atom
            virtual void grid_built() const {}

            // null for the whole grid
            const GridSymmetry* symmetry() const { return _symmetry.get(); }

            // Whether make_atomic_grid may build the grids of different
            // atoms at the same time, on different threads.
            virtual bool concurrent_atoms() const { return false; }

            const double _max_ao_value;

        private:
            void create_grid() const;

            std::shared_ptr<const core::System> _system;
            std::unique_ptr<PartitionFunction> _pf;
            std::shared_ptr<const GridSymmetry> _symmetry;

            mutable std::unique_ptr<std::vector<std::shared_ptr<Block> > > _blocks;
        };
        
    }
}

#endif
