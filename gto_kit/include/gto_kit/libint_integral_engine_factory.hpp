/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GTO_KIT_LIBINT_INTEGRAL_ENGINE_FACTORY_HPP
#define NIEDOIDA_GTO_KIT_LIBINT_INTEGRAL_ENGINE_FACTORY_HPP

#include "core_kit/efield.hpp"
#include "core_kit/integral_engine_factory.hpp"
#include "gto_kit/libint_integral_engine.hpp"

namespace niedoida {
    namespace gto {
        /**
         * @addtogroup libint
         * @{
         */

        class LibintOneElectronIntegralEngineFactory
            : public core::OneElectronIntegralEngineFactory {
        public:
            explicit LibintOneElectronIntegralEngineFactory(double threshold);

            Product make(std::shared_ptr<const core::System>) const override;

        private:
            double _threshold;
        };

        class LibintTwoElectronIntegralEngineFactory
            : public core::TwoElectronIntegralEngineFactory {
        public:
            explicit LibintTwoElectronIntegralEngineFactory(double threshold);

            Product make(std::shared_ptr<const core::System>) const override;
            Product make(std::shared_ptr<const core::System>,
                         const core::TwoElectronOperator&) const override;

        private:
            double _threshold;
        };

        /// Density fitting in SCF: the auxiliary basis set is
        /// System::aux_basis_set.
        class LibintQuasiTwoElectronIntegralEngineFactory
            : public core::QuasiTwoElectronIntegralEngineFactory {
        public:
            explicit LibintQuasiTwoElectronIntegralEngineFactory(
                double threshold);

            Product make(std::shared_ptr<const core::System>) const override;

        private:
            double _threshold;
        };

        /// Density fitting in post-HF methods: the auxiliary basis set is
        /// System::posthf_aux_basis_set.
        class PostHFLibintQuasiTwoElectronIntegralEngineFactory
            : public core::PostHFQuasiTwoElectronIntegralEngineFactory {
        public:
            explicit PostHFLibintQuasiTwoElectronIntegralEngineFactory(
                double threshold);

            Product make(std::shared_ptr<const core::System>) const override;

        private:
            double _threshold;
        };

        /// Potential of the nuclei, as a contribution to the external
        /// field (the libint counterpart of OS1NucPotential).
        class LibintNucPotential : public core::EFieldPotential {
        public:
            explicit LibintNucPotential(std::shared_ptr<const core::System>);

            const Eigen::MatrixXd& potential_matrix() const override
            {
                return _v;
            }

        private:
            Eigen::MatrixXd _v;
        };

        /// Potential of the external point charges (the libint
        /// counterpart of OS1ExtChrgsPotential).
        class LibintExtChrgsPotential : public core::EFieldPotential {
        public:
            explicit LibintExtChrgsPotential(
                std::shared_ptr<const core::System>);

            const Eigen::MatrixXd& potential_matrix() const override
            {
                return _v;
            }

        private:
            Eigen::MatrixXd _v;
        };

        class LibintNucPotentialFactory : public core::EFieldPotentialFactory {
        public:
            Product
            make(std::shared_ptr<const core::System> system) const override
            {
                return Product(new LibintNucPotential(system));
            }
        };

        class LibintExtChrgsPotentialFactory
            : public core::EFieldPotentialFactory {
        public:
            Product
            make(std::shared_ptr<const core::System> system) const override
            {
                return Product(new LibintExtChrgsPotential(system));
            }
        };

        /**
         * @}
         */
    }
}

#endif
