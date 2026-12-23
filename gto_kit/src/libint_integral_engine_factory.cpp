/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/libint_integral_engine_factory.hpp"

namespace niedoida {
    namespace gto {
        LibintOneElectronIntegralEngineFactory::
            LibintOneElectronIntegralEngineFactory(double threshold) :
            _threshold(threshold)
        {
        }

        LibintOneElectronIntegralEngineFactory::Product
        LibintOneElectronIntegralEngineFactory::make(
            std::shared_ptr<const core::System> system) const
        {
            return Product(new LibintOneElectronIntegralEngine(*system));
        }

        LibintTwoElectronIntegralEngineFactory::
            LibintTwoElectronIntegralEngineFactory(double threshold) :
            _threshold(threshold)
        {
        }

        LibintTwoElectronIntegralEngineFactory::Product
        LibintTwoElectronIntegralEngineFactory::make(
            std::shared_ptr<const core::System> system) const
        {
            return make(system, core::TwoElectronOperator());
        }

        LibintTwoElectronIntegralEngineFactory::Product
        LibintTwoElectronIntegralEngineFactory::make(
            std::shared_ptr<const core::System> system,
            const core::TwoElectronOperator& op) const
        {
            return Product(new LibintTwoElectronIntegralEngine(
                system->basis_set, _threshold, op));
        }

        LibintQuasiTwoElectronIntegralEngineFactory::
            LibintQuasiTwoElectronIntegralEngineFactory(double threshold) :
            _threshold(threshold)
        {
        }

        LibintQuasiTwoElectronIntegralEngineFactory::Product
        LibintQuasiTwoElectronIntegralEngineFactory::make(
            std::shared_ptr<const core::System> system) const
        {
            return Product(new LibintQuasiTwoElectronIntegralEngine(
                system->basis_set, *system->aux_basis_set, _threshold));
        }

        PostHFLibintQuasiTwoElectronIntegralEngineFactory::
            PostHFLibintQuasiTwoElectronIntegralEngineFactory(
                double threshold) :
            _threshold(threshold)
        {
        }

        PostHFLibintQuasiTwoElectronIntegralEngineFactory::Product
        PostHFLibintQuasiTwoElectronIntegralEngineFactory::make(
            std::shared_ptr<const core::System> system) const
        {
            return Product(new LibintQuasiTwoElectronIntegralEngine(
                system->basis_set, *system->posthf_aux_basis_set, _threshold));
        }

        LibintNucPotential::LibintNucPotential(
            std::shared_ptr<const core::System> system) :
            _v(LibintOneElectronIntegralEngine::nuclear_potential_matrix(
                *system))
        {
        }

        LibintExtChrgsPotential::LibintExtChrgsPotential(
            std::shared_ptr<const core::System> system) :
            _v(LibintOneElectronIntegralEngine::ext_chrgs_potential_matrix(
                *system))
        {
        }
    }
}
