/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/excitation_irreps.hpp"

#include "core_kit/symmetry_data.hpp"
#include "core_kit/system.hpp"
#include "io_kit/log.hpp"

#include <algorithm>
#include <cassert>
#include <map>
#include <numeric>

namespace niedoida {
    namespace td {
        std::vector<std::size_t> excitation_irreps(const core::System& system,
                                                   const Eigen::MatrixXd& C_occ,
                                                   const Eigen::MatrixXd& C_virt)
        {
            const core::SymmetryData* symmetry = system.scf_symmetry.get();
            if (!symmetry)
                return {};

            const std::vector<std::size_t> occ = symmetry->orbital_irreps(C_occ);
            const std::vector<std::size_t> virt = symmetry->orbital_irreps(C_virt);

            std::vector<std::size_t> irreps;
            irreps.reserve(occ.size() * virt.size());
            for (const std::size_t i : occ)
                for (const std::size_t a : virt)
                    irreps.push_back(symmetry->irrep_product(i, a));
            return irreps;
        }

        void log_excitation_irreps(const core::System& system,
                                   const std::vector<std::size_t>& irreps)
        {
            if (!irreps.empty())
                io::Log::instance().write(io::Logger::NORMAL,
                                          "excitations by irrep of",
                                          system.scf_symmetry->group_name());
        }

        Eigen::MatrixXd starting_vectors(const Eigen::VectorXd& delta_eps,
                                         unsigned no_roots,
                                         const std::vector<std::size_t>& irreps)
        {
            const std::size_t min_no_vectors = 2;
            const std::size_t n = std::size_t(delta_eps.size());
            assert(no_roots <= n);
            assert(irreps.empty() || irreps.size() == n);

            std::vector<Eigen::Index> order(n);
            std::iota(order.begin(), order.end(), Eigen::Index(0));
            std::stable_sort(order.begin(),
                             order.end(),
                             [&](Eigen::Index i, Eigen::Index j) {
                                 return delta_eps(i) < delta_eps(j);
                             });

            std::map<std::size_t, std::size_t> no_vectors;
            std::vector<Eigen::Index> chosen;
            for (std::size_t k = 0; k < n; ++k) {
                if (k >= no_roots &&
                    (irreps.empty() ||
                     no_vectors[irreps[std::size_t(order[k])]] >= min_no_vectors))
                    continue;
                chosen.push_back(order[k]);
                if (!irreps.empty())
                    no_vectors[irreps[std::size_t(order[k])]] += 1;
            }

            Eigen::MatrixXd v = Eigen::MatrixXd::Zero(delta_eps.size(),
                                                      Eigen::Index(chosen.size()));
            for (std::size_t k = 0; k < chosen.size(); ++k)
                v(chosen[k], Eigen::Index(k)) = 1;
            return v;
        }
    }
}
