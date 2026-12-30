/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/gradient_symmetry.hpp"

#include "core_kit/ao_group_action.hpp"
#include "core_kit/basis_set.hpp"
#include "core_kit/system.hpp"
#include "symmetry_kit/symmetry_info.hpp"

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/communicator.hpp>
#include <boost/mpi/operations.hpp>

#include <algorithm>
#include <stdexcept>

namespace niedoida {
    namespace core {
        namespace {
            // how much element g of the group changes the matrices, relative
            // to their largest elements; see GradientSymmetry
            double change(const AOGroupAction& group,
                          std::size_t g,
                          const std::vector<const Eigen::MatrixXd*>& densities,
                          const std::vector<std::vector<const Eigen::MatrixXd*>>&
                              transition_densities)
            {
                double result = 0;
                for (const Eigen::MatrixXd* P : densities) {
                    if (P->size() == 0)
                        continue;
                    const double largest = P->cwiseAbs().maxCoeff();
                    if (largest > 0)
                        result = std::max(
                            result,
                            (group.apply(g, *P) - *P).cwiseAbs().maxCoeff() / largest);
                }

                for (const std::vector<const Eigen::MatrixXd*>& state :
                     transition_densities) {
                    // the images, and the sign they share
                    std::vector<const Eigen::MatrixXd*> X;
                    std::vector<Eigen::MatrixXd> gX;
                    double overlap = 0;
                    double largest = 0;
                    for (const Eigen::MatrixXd* x : state) {
                        if (x->size() == 0)
                            continue;
                        X.push_back(x);
                        gX.push_back(group.apply(g, *x));
                        overlap += gX.back().cwiseProduct(*x).sum();
                        largest = std::max(largest, x->cwiseAbs().maxCoeff());
                    }
                    const double sign = overlap < 0 ? -1 : 1;
                    if (largest > 0)
                        for (std::size_t i = 0; i < X.size(); ++i)
                            result = std::max(
                                result,
                                (gX[i] - sign * *X[i]).cwiseAbs().maxCoeff() /
                                    largest);
                }

                return result;
            }
        }

        GradientSymmetry::GradientSymmetry(
            const System& system,
            const std::vector<const Eigen::MatrixXd*>& densities,
            const std::vector<std::vector<const Eigen::MatrixXd*>>& transition_densities,
            double tol) :
            m_no_atoms(system.atoms.size())
        {
            const std::vector<Eigen::MatrixXd>& M =
                system.symmetry_info->finite_symmetry_group().elements();
            const std::vector<std::vector<unsigned>>& perm_rep =
                system.symmetry_info->perm_rep();
            const std::vector<AtomicBasisSet*>& abs =
                system.basis_set.atomic_basis_sets();

            std::vector<std::size_t> elements;
            for (std::size_t e = 0; e < M.size(); ++e) {
                bool same = true;
                for (std::size_t a = 0; a < m_no_atoms && same; ++a)
                    same = same_shells(*abs[a], *abs[perm_rep[e][a]]);
                if (same)
                    elements.push_back(e);
            }

            const AOGroupAction group(system, elements, "G");
            const std::size_t n = group.order();

            for (std::size_t g = 0; g < n; ++g) {
                Operation operation{M[group.element(g)], {}};
                for (std::size_t a = 0; a < m_no_atoms; ++a)
                    operation.atom_image.push_back(group.atom_image(g, a));
                m_operations.push_back(std::move(operation));
            }

            // S. The products of its elements are in S, and those of one of
            // them and an operation outside S are outside it, so that only a
            // few operations have to be tried.
            enum State { UNKNOWN, INSIDE, OUTSIDE };
            std::vector<State> state(n, UNKNOWN);
            state[0] = INSIDE;
            const boost::mpi::communicator comm;
            for (std::size_t g = 0; g < n; ++g) {
                if (state[g] != UNKNOWN)
                    continue;
                // the same choice on every process, whose matrices may
                // differ in the last bits
                const double here = change(group, g, densities, transition_densities);
                if (boost::mpi::all_reduce(comm, here, boost::mpi::maximum<double>()) <= tol) {
                    state[g] = INSIDE;
                    for (bool grown = true; grown;) {
                        grown = false;
                        for (std::size_t x = 0; x < n; ++x)
                            for (std::size_t y = 0; y < n; ++y)
                                if (state[x] == INSIDE && state[y] == INSIDE &&
                                    state[group.product(x, y)] != INSIDE) {
                                    state[group.product(x, y)] = INSIDE;
                                    grown = true;
                                }
                    }
                } else
                    for (std::size_t x = 0; x < n; ++x)
                        if (state[x] == INSIDE)
                            state[group.product(g, x)] = OUTSIDE;
            }
            for (std::size_t g = 0; g < n; ++g)
                if (state[g] == INSIDE)
                    m_state_operations.push_back(g);

            std::vector<bool> done(m_no_atoms, false);
            for (std::size_t a = 0; a < m_no_atoms; ++a) {
                if (done[a])
                    continue;
                m_unique_atoms.push_back(unsigned(a));
                for (const std::size_t g : m_state_operations)
                    done[m_operations[g].atom_image[a]] = true;
            }
        }

        Eigen::MatrixXd
        GradientSymmetry::all_atoms(const Eigen::MatrixXd& unique_atoms_gradient) const
        {
            if (std::size_t(unique_atoms_gradient.rows()) != m_unique_atoms.size() ||
                unique_atoms_gradient.cols() != 3)
                throw std::invalid_argument(
                    "GradientSymmetry: not a gradient on the unique atoms");

            Eigen::MatrixXd gradient(m_no_atoms, 3);
            std::vector<bool> done(m_no_atoms, false);
            for (std::size_t i = 0; i < m_unique_atoms.size(); ++i)
                for (const std::size_t g : m_state_operations) {
                    const Operation& operation = m_operations[g];
                    const std::size_t b = operation.atom_image[m_unique_atoms[i]];
                    if (done[b])
                        continue;
                    gradient.row(b) =
                        unique_atoms_gradient.row(i) * operation.matrix.transpose();
                    done[b] = true;
                }
            return gradient;
        }

        Eigen::MatrixXd GradientSymmetry::average(const Eigen::MatrixXd& gradient) const
        {
            if (std::size_t(gradient.rows()) != m_no_atoms || gradient.cols() != 3)
                throw std::invalid_argument(
                    "GradientSymmetry: not a gradient on all the atoms");

            Eigen::MatrixXd sum = Eigen::MatrixXd::Zero(m_no_atoms, 3);
            for (const Operation& operation : m_operations)
                for (std::size_t a = 0; a < m_no_atoms; ++a)
                    sum.row(operation.atom_image[a]) +=
                        gradient.row(a) * operation.matrix.transpose();
            return sum / double(m_operations.size());
        }
    }
}
