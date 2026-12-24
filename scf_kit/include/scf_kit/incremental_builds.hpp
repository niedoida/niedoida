/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SCF_KIT_INCREMENTAL_BUILDS_HPP
#define NIEDOIDA_SCF_KIT_INCREMENTAL_BUILDS_HPP

namespace niedoida {
    namespace scf {
        /**
         * @ingroup scf_kit
         *
         * @brief Decides which two-electron builds of the SCF are
         * incremental, made from the change of the density matrix.
         *
         * An incremental build leaves out the terms dP_kl (ij|kl) smaller
         * than the integral threshold. Near convergence dP is so small that
         * this is most of the terms, and the error of every build, up to
         * about 5e-9 hartree in the energy of SF6/6-31G*, adds up over the
         * incremental builds that follow one another. The energy then
         * wanders by more than a tight threshold allows, and whether the
         * SCF converges, and when, depends on rounding noise. So the
         * builds are full once the largest change of the density matrix
         * falls below ten times the density threshold, and stay full to
         * the end of the SCF: its last iterations, and its convergence,
         * see only full builds.
         */
        class IncrementalBuilds {
        public:
            /// enabled: whether incremental builds are allowed at all
            IncrementalBuilds(bool enabled, double density_threshold) :
                m_enabled(enabled), m_final_level(10 * density_threshold)
            {
            }

            /// Whether the next build is incremental, given the largest
            /// element of the change of the density matrix and its
            /// Frobenius norm (the larger of the two spins); allowed is
            /// false when the caller wants a full build anyway.
            bool next(bool allowed, double dP_max, double dP_norm)
            {
                if (m_enabled && dP_max < m_final_level)
                    m_final = true;

                const bool incremental = allowed && m_enabled && !m_final &&
                                         m_no_incremental < max_no_incremental &&
                                         dP_norm < max_dP_norm;

                m_no_incremental = incremental ? m_no_incremental + 1 : 0;

                return incremental;
            }

        private:
            // at most this many incremental builds in a row
            static constexpr unsigned max_no_incremental = 11;
            // no incremental build for a larger change of the density
            static constexpr double max_dP_norm = 0.1;

            const bool m_enabled;
            const double m_final_level;
            bool m_final = false;
            unsigned m_no_incremental = 0;
        };
    }
}

#endif
