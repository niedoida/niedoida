/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_GRADIENT_QUARTETS_HPP
#define NIEDOIDA_CORE_KIT_GRADIENT_QUARTETS_HPP

#include <array>
#include <cstddef>
#include <memory>
#include <vector>

#include <Eigen/Dense>
#include <boost/mpi/communicator.hpp>

#include "core_kit/ao_group_action.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/parallel_shell_quartets.hpp"
#include "core_kit/shell_quartet.hpp"
#include "core_kit/symmetric_shell_pairs.hpp"

namespace niedoida {
    namespace core {

        class System;

        /**
         * @ingroup core_kit
         *
         * @brief The shell quartets of the two-electron part of an energy
         * gradient, one of each orbit under a group of point operations.
         *
         * The two-electron part is a sum over the shell quartets of the
         * derivatives of their integrals, times weights made of density
         * matrices. If an operation g leaves the weights unchanged, the
         * quartet g q gives atom g a what q gives atom a, rotated by g. The
         * gradient is then the average over the group of the sum over one
         * quartet of each orbit, each times the size of its orbit and with
         * the derivatives with respect to all of its atoms (Dupuis and King,
         * J. Chem. Phys. 68, 3998 (1978)).
         *
         * Without a group these are all the quartets with an atom whose
         * gradient is wanted.
         */
        class GradientQuartets {
        public:
            /// a quartet of a sum
            struct Quartet {
                ShellQuartetIndex shells;
                /// the size of its orbit, 1 without a group
                double weight;
                /// the Schwarz bound of its integrals, the largest of its
                /// orbit
                double max_integral;
                /// its different atoms with a gradient that is wanted, or
                /// has an image that is: the first no_atoms of these
                std::array<std::size_t, 4> atoms;
                std::size_t no_atoms;
            };

            /**
             * threshold: that of the pairs of shells, see
             * SignificantShellPairsGenerator. group: has to leave the
             * weights of the integrals unchanged, and has to exist as long
             * as this; nullptr for none. atoms: those whose gradient is
             * wanted, any of the system.
             */
            GradientQuartets(std::shared_ptr<const System> system,
                             const BasisSetInfo& bs_info,
                             double threshold,
                             const AOGroupAction* group,
                             const std::vector<unsigned>& atoms);

            /// M(I, J) <- the largest M(g I, g J) of the group, for a matrix
            /// over the shells: with such bounds of the densities all the
            /// quartets of an orbit are screened alike
            void orbit_max(Eigen::MatrixXd& M) const { m_pairs.orbit_max(M); }

            /**
             * The gradient, one row for each of the atoms: body(quartet, g)
             * adds the derivatives of one quartet with respect to each of
             * quartet.atoms, times quartet.weight, to the rows of these
             * atoms in g, which has one for every atom of the system. The
             * calls run on the threads of the global thread pool
             * (for_each_shell_quartet), and are distributed among the MPI
             * processes, all of which have to call this.
             *
             * Quartets on a single atom are left out: their integrals do not
             * change when it moves.
             */
            template <typename Body>
            Eigen::MatrixXd sum(Body body) const
            {
                const boost::mpi::communicator comm;
                std::vector<Eigen::MatrixXd> task_gradient(
                    no_shell_quartet_tasks(),
                    Eigen::MatrixXd::Zero(Eigen::Index(m_wanted.size()), 3));

                const Iterator begin(
                    DistinctShellQuartetIndexGenerator(m_pairs, m_pairs.group() != nullptr));

                for_each_shell_quartet(
                    begin,
                    begin.make_end(),
                    [&](const WeightedQuartet& q, std::size_t task) {
                        Quartet quartet = {q.shells, q.weight, q.max_integral, {}, 0};
                        if (find_atoms(quartet))
                            body(quartet, task_gradient[task]);
                    },
                    shell_quartet_share(comm));

                return finish(sum_shares(comm, task_gradient));
            }

        private:
            struct WeightedQuartet {
                ShellQuartetIndex shells;
                double weight;
                double max_integral;
            };

            // the quartets with what the generator knows about them
            class Iterator {
            public:
                using value_type = WeightedQuartet;

                explicit Iterator(const DistinctShellQuartetIndexGenerator& q) : m_q(q) {}

                bool operator==(const Iterator& rhs) const { return m_q == rhs.m_q; }
                bool operator!=(const Iterator& rhs) const { return m_q != rhs.m_q; }

                WeightedQuartet operator*() const
                {
                    return {*m_q, m_q.weight(), m_q.max_integral()};
                }

                Iterator& operator++()
                {
                    ++m_q;
                    return *this;
                }

                Iterator& operator+=(std::size_t n)
                {
                    m_q += n;
                    return *this;
                }

                Iterator make_end() const { return Iterator(m_q.make_end()); }

            private:
                DistinctShellQuartetIndexGenerator m_q;
            };

            // sets the atoms of the quartet; false if it is to be left out
            bool find_atoms(Quartet& quartet) const;

            // the average over the group, and the rows of the atoms
            Eigen::MatrixXd finish(const Eigen::MatrixXd& sum) const;

            std::shared_ptr<const System> m_system;
            SymmetricShellPairs m_pairs;
            std::vector<unsigned> m_atoms;
            std::vector<std::size_t> m_shell_atom;
            // whether the gradient of the atom, or of an image, is wanted
            std::vector<bool> m_wanted;
        };
    }
}

#endif
