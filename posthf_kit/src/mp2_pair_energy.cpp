/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "mp2_pair_energy.hpp"

#include <cmath>

#include "io_kit/log.hpp"

namespace niedoida {
    namespace posthf {

        double pair_energy(PairType type,
                           double e_ij,
                           bool i_is_j,
                           std::size_t h,
                           const Orbitals& orbitals_a,
                           const Orbitals& orbitals_b,
                           const Eigen::MatrixXd& K,
                           Eigen::MatrixXd& scratch)
        {
            const Range& range_a = orbitals_a.virtuals;
            const Range& range_b = orbitals_b.virtuals;
            const double* e_a = orbitals_a.e_virtual.data();
            const double* e_b = orbitals_b.e_virtual.data();

            double energy = 0;
            for (std::size_t ga = 0; ga < range_a.no_irreps(); ++ga) {
                const std::size_t gb = ga ^ h;
                const std::size_t a0 = range_a.offset(ga);
                const std::size_t b0 = range_b.offset(gb);
                const std::size_t no_a = range_a.size(ga);
                const std::size_t no_b = range_b.size(gb);
                // (bi|aj) at (a,b)
                if (type != PairType::OPPOSITE_SPIN)
                    scratch = K.block(b0, a0, no_b, no_a).transpose();

                for (std::size_t b = 0; b < no_b; ++b) {
                    const double* k = K.data() + (b0 + b) * K.rows() + a0;
                    const double* x = type == PairType::OPPOSITE_SPIN
                                          ? k
                                          : scratch.data() + b * no_a;
                    const double* e = e_a + a0;
                    const double e_ijb = e_ij - e_b[b0 + b];
                    double sum = 0;
                    switch (type) {
                    case PairType::CLOSED_SHELL:
                        for (std::size_t a = 0; a < no_a; ++a)
                            sum += k[a] * (2 * k[a] - x[a]) / (e_ijb - e[a]);
                        break;
                    case PairType::DEGENERACY_CORRECTED:
                        for (std::size_t a = 0; a < no_a; ++a) {
                            const double d = e_ijb - e[a];
                            const double y = k[a] - x[a];
                            sum += 0.5 * (-d -
                                          std::sqrt(d * d + 4 * k[a] * k[a])) +
                                   0.25 * (-d - std::sqrt(d * d + 4 * y * y));
                        }
                        break;
                    case PairType::SAME_SPIN:
                        for (std::size_t a = 0; a < no_a; ++a) {
                            const double y = k[a] - x[a];
                            sum += 0.5 * y * y / (e_ijb - e[a]);
                        }
                        break;
                    case PairType::OPPOSITE_SPIN:
                        for (std::size_t a = 0; a < no_a; ++a)
                            sum += k[a] * k[a] / (e_ijb - e[a]);
                        break;
                    }
                    energy += sum;
                }
            }

            const bool twice = (type == PairType::CLOSED_SHELL ||
                                type == PairType::DEGENERACY_CORRECTED) &&
                               !i_is_j;
            return twice ? 2 * energy : energy;
        }

        std::vector<OccupiedPair>
        closed_shell_pairs(const boost::mpi::communicator& comm,
                           const core::System& system,
                           const Orbitals& orbitals,
                           PairType type,
                           bool use_levels)
        {
            // DCPT2 is not linear in the products of the integrals, so that
            // its energy depends on the orbitals chosen in a level and
            // differs from one of them to the other
            if (use_levels && type != PairType::DEGENERACY_CORRECTED)
                if (auto levels = occupied_levels(comm, system, orbitals))
                    return distinct_pairs({*levels});
            return distinct_pairs({single_orbitals(orbitals.occupied.total())});
        }

        void log_pairs(const std::vector<OccupiedPair>& pairs)
        {
            double no_pairs = 0;
            for (const OccupiedPair& p : pairs)
                no_pairs += p.weight;
            io::Logger& log = io::Log::instance();
            log.write(io::Logger::NORMAL, "no_pairs", std::size_t(std::lround(no_pairs)));
            log.write(io::Logger::NORMAL, "no_distinct_pairs", pairs.size());
        }
    }
}
