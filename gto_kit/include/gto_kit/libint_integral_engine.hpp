/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GTO_KIT_LIBINT_INTEGRAL_ENGINE_HPP
#define NIEDOIDA_GTO_KIT_LIBINT_INTEGRAL_ENGINE_HPP

#include <memory>

#include "core_kit/integral_engine.hpp"
#include "core_kit/system.hpp"
#include "core_kit/two_electron_operator.hpp"

namespace niedoida {
    namespace gto {
        /**
         * @defgroup libint Libint engines
         * @ingroup gto_kit
         *
         * Integral engines built on libint
         * (https://github.com/evaleev/libint), available when niedoida is
         * configured with NIEDOIDA_USE_LIBINT.  They follow the conventions
         * of the OS1 engines (function ordering, normalization), so either
         * can be used with the rest of the code.
         * @{
         */

        /// Overlap, kinetic energy and point-charge potential matrices.
        class LibintOneElectronIntegralEngine
            : public core::OneElectronIntegralEngine {
        public:
            explicit LibintOneElectronIntegralEngine(const core::System&);

            const Eigen::MatrixXd& overlap_matrix() const override
            {
                return m_overlap_matrix;
            }

            const Eigen::MatrixXd& kinetic_matrix() const override
            {
                return m_kinetic_matrix;
            }

            const Eigen::MatrixXd&
            external_potential_matrix_from_ext_chrgs() const override
            {
                return m_external_potential_matrix_from_ext_chrgs;
            }

            const Eigen::MatrixXd&
            external_potential_matrix_from_nucl() const override
            {
                return m_external_potential_matrix_from_nucl;
            }

            /// The nuclear attraction matrix alone, without computing the
            /// other matrices.
            static Eigen::MatrixXd
            nuclear_potential_matrix(const core::System&);

            /// The potential matrix of the external point charges alone.
            static Eigen::MatrixXd
            ext_chrgs_potential_matrix(const core::System&);

        private:
            Eigen::MatrixXd m_overlap_matrix;
            Eigen::MatrixXd m_kinetic_matrix;
            Eigen::MatrixXd m_external_potential_matrix_from_ext_chrgs;
            Eigen::MatrixXd m_external_potential_matrix_from_nucl;
        };

        /// Four-centre electron repulsion integrals (AB|CD).
        class LibintTwoElectronIntegralEngine
            : public core::TwoElectronIntegralEngine {
        public:
            /// The integrals are those of the electron repulsion 1 / r
            /// unless another operator is given.
            LibintTwoElectronIntegralEngine(
                const core::BasisSet&,
                double threshold,
                const core::TwoElectronOperator& = {});
            ~LibintTwoElectronIntegralEngine();

            std::size_t preferred_no_requests() const override;
            void calc(std::vector<core::Request>&) const override;

        private:
            struct Impl;
            std::unique_ptr<Impl> m_impl;
        };

        /// Two- and three-centre integrals for density fitting:
        /// (A|C) over the auxiliary basis set, (A|C) over the regular
        /// basis set, and (A|CD) with A from the auxiliary and C, D from
        /// the regular basis set.
        class LibintQuasiTwoElectronIntegralEngine
            : public core::QuasiTwoElectronIntegralEngine {
        public:
            LibintQuasiTwoElectronIntegralEngine(const core::BasisSet& bs,
                                                 const core::BasisSet& aux_bs,
                                                 double threshold);
            ~LibintQuasiTwoElectronIntegralEngine();

            std::size_t preferred_no_pair_requests() const override;
            std::size_t preferred_no_ACD_requests() const override;
            void calc_AC(std::vector<core::PairRequest>&) const override;
            void calc_pair(std::vector<core::PairRequest>&) const override;
            void calc_ACD(std::vector<core::ACDRequest>&) const override;

        private:
            struct Impl;
            std::unique_ptr<Impl> m_impl;
        };

        /**
         * @}
         */
    }
}

#endif
