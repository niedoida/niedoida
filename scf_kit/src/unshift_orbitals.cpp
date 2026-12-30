/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "scf_kit/scf_utils.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>

namespace niedoida {
    namespace scf {
        void unshift_orbitals(const DiagonalizeFockMatrix& diagonalize,
                              const Eigen::MatrixXd& F,
                              const Eigen::MatrixXd& S,
                              const std::vector<Eigen::VectorXd>& occupations,
                              Eigen::MatrixXd& C,
                              Eigen::VectorXd& epsilons,
                              std::vector<std::size_t>& mo_irreps)
        {
            const Eigen::Index n = C.cols();

            assert(F.rows() == C.rows());
            assert(S.rows() == C.rows());
            assert(epsilons.size() == n);

            // the sets of orbitals with the same occupation numbers
            std::vector<std::vector<Eigen::Index>> sets;
            for (Eigen::Index i = 0; i < n; ++i) {
                const auto set = std::ranges::find_if(sets, [&](const auto& s) {
                    return std::ranges::all_of(
                        occupations, [&](const Eigen::VectorXd& occ) {
                            return std::abs(occ(i) - occ(s.front())) < 1e-10;
                        });
                });
                if (set == sets.end())
                    sets.push_back({i});
                else
                    set->push_back(i);
            }

            // F between the orbitals, without the elements between the sets,
            // and with every set raised so that all its orbitals are at least
            // 1 hartree above those of the sets before it: the
            // diagonalization returns the sets one after another, unmixed.
            // The energies of a set are within the bounds of Gershgorin's
            // theorem.
            const Eigen::MatrixXd F_mo = C.transpose() * F * C;
            Eigen::MatrixXd F_sets = Eigen::MatrixXd::Zero(n, n);
            std::vector<double> raised_by;
            double top = 0;
            for (const std::vector<Eigen::Index>& set : sets) {
                Eigen::MatrixXd F_set = F_mo(set, set);
                const Eigen::VectorXd e = F_set.diagonal();
                const Eigen::VectorXd radius =
                    F_set.cwiseAbs().rowwise().sum() - e.cwiseAbs();

                const double raise =
                    raised_by.empty()
                        ? 0
                        : std::max(0.0, top + 1 - (e - radius).minCoeff());
                raised_by.push_back(raise);
                top = (e + radius).maxCoeff() + raise;

                F_set.diagonal().array() += raise;
                F_sets(set, set) = F_set;
            }

            const Eigen::MatrixXd SC = S * C;
            Eigen::MatrixXd D;
            Eigen::VectorXd e;
            diagonalize(SC * F_sets * SC.transpose(), D, e);

            assert(D.cols() == n);

            // two almost degenerate orbitals of different irreps may change
            // places
            const std::vector<std::size_t>& irreps = diagonalize.mo_blocks();
            assert(Eigen::Index(irreps.size()) == n);
            mo_irreps.resize(n);

            Eigen::Index j = 0;
            for (std::size_t s = 0; s < sets.size(); ++s)
                for (const Eigen::Index i : sets[s]) {
                    C.col(i) = D.col(j);
                    epsilons(i) = e(j) - raised_by[s];
                    mo_irreps[i] = irreps[j];
                    ++j;
                }
        }
    }
}
