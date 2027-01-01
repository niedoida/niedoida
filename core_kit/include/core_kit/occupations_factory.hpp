/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_OCCUPATIONS_FACTORY_HPP
#define NIEDOIDA_CORE_KIT_OCCUPATIONS_FACTORY_HPP

#include "core_kit/occupations.hpp"
#include "core_kit/factory.hpp"
#include <optional>

namespace niedoida {

    namespace core {

        class OccupationsFactory: 
            public Factory<Occupations> {
        };

        class AufbauOccupationsFactory: 
            public OccupationsFactory {
        public:
            AufbauOccupationsFactory(std::optional<double> threshold):
                _threshold(threshold) {}

            Product make(std::shared_ptr<const System> system) const
                {
                    return Product(
                        new AufbauOccupations(
                            system->basis_set.no_orbitals(),
                            system->no_electrons(),
                            system->multiplicity,
                            _threshold));
                }

        private:
            std::optional<double> _threshold;
        };

        class FermiOccupationsFactory: 
            public OccupationsFactory {
        public:
            FermiOccupationsFactory(double smear):
                _smear(smear) {}

            Product make(std::shared_ptr<const System> system) const
                {
                    return Product(
                        new FermiOccupations(
                            system->basis_set.no_orbitals(),
                            system->no_electrons(),
                            system->multiplicity,
                            _smear));
                }

        private:
            double _smear;
        };

        class MaximumOverlapOccupationsFactory:
            public OccupationsFactory {
        public:
            Product make(std::shared_ptr<const System> system) const
                {
                    return Product(
                        new MaximumOverlapOccupations(
                            system->basis_set.no_orbitals(),
                            system->no_electrons(),
                            system->multiplicity,
                            *system->basis_set.overlap_matrix));
                }
        };
    }
}

#endif
