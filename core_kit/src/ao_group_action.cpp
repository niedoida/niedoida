/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/ao_group_action.hpp"

#include "core_kit/ao_symmetry.hpp"
#include "core_kit/basis_set.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/system.hpp"
#include "misc_kit/threadpool.hpp"
#include "symmetry_kit/symmetry_info.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <thread>

namespace niedoida {
    namespace core {

        bool same_shells(const AtomicBasisSet& a, const AtomicBasisSet& b)
        {
            if (a.valence_shells().size() != b.valence_shells().size())
                return false;
            for (std::size_t s = 0; s < a.valence_shells().size(); ++s) {
                const Shell& x = *a.valence_shells()[s];
                const Shell& y = *b.valence_shells()[s];
                if (x.l() != y.l() ||
                    x.primitive_exps().size() != y.primitive_exps().size() ||
                    x.contraction_coeffs().rows() != y.contraction_coeffs().rows() ||
                    x.contraction_coeffs().cols() != y.contraction_coeffs().cols())
                    return false;
                if ((x.primitive_exps() - y.primitive_exps()).cwiseAbs().maxCoeff() >
                        1e-12 * x.primitive_exps().cwiseAbs().maxCoeff() ||
                    (x.contraction_coeffs() - y.contraction_coeffs()).cwiseAbs().maxCoeff() >
                        1e-12 * x.contraction_coeffs().cwiseAbs().maxCoeff())
                    return false;
            }
            return true;
        }

        AOGroupAction::AOGroupAction(const System& system,
                                     const std::vector<std::size_t>& elements,
                                     std::string name,
                                     std::shared_ptr<const AOGroupAction> subgroup) :
            m_name(std::move(name)),
            m_elements(elements),
            m_subgroup(std::move(subgroup))
        {
            const symmetry::FiniteSymmetryGroup& fsg =
                system.symmetry_info->finite_symmetry_group();
            const std::vector<Eigen::MatrixXd>& M = fsg.elements();
            const std::vector<std::vector<unsigned>>& perm_rep =
                system.symmetry_info->perm_rep();
            if (perm_rep.size() != M.size())
                throw std::logic_error("AOGroupAction: the permutation "
                                       "representation does not match the group");

            // the identity first, the others in their order
            const auto is_identity = [&M](std::size_t e) {
                return (M[e] - Eigen::MatrixXd::Identity(3, 3)).cwiseAbs().maxCoeff() < 1e-8;
            };
            const auto id = std::find_if(m_elements.begin(), m_elements.end(), is_identity);
            if (id == m_elements.end())
                throw std::logic_error("AOGroupAction: no identity among the elements");
            std::rotate(m_elements.begin(), id, id + 1);

            // the products, from the matrices
            const std::size_t n = order();
            m_product.resize(n * n);
            for (std::size_t g = 0; g < n; ++g)
                for (std::size_t h = 0; h < n; ++h) {
                    const Eigen::MatrixXd gh = M[m_elements[g]] * M[m_elements[h]];
                    std::size_t k = 0;
                    while (k < n && (M[m_elements[k]] - gh).cwiseAbs().maxCoeff() > 1e-6)
                        ++k;
                    if (k == n)
                        throw std::logic_error("AOGroupAction: the elements of " + m_name +
                                               " are not closed under products");
                    m_product[g * n + h] = k;
                }
            m_inverse.resize(n);
            for (std::size_t g = 0; g < n; ++g) {
                std::size_t h = 0;
                while (product(g, h) != 0)
                    ++h;
                m_inverse[g] = h;
            }

            // the atoms
            m_no_atoms = system.atoms.size();
            m_atom_image.resize(n * m_no_atoms);
            for (std::size_t g = 0; g < n; ++g)
                for (std::size_t a = 0; a < m_no_atoms; ++a)
                    m_atom_image[g * m_no_atoms + a] = perm_rep[m_elements[g]][a];
            for (std::size_t g = 0; g < n; ++g)
                for (std::size_t h = 0; h < n; ++h)
                    for (std::size_t a = 0; a < m_no_atoms; ++a)
                        if (atom_image(product(g, h), a) != atom_image(g, atom_image(h, a)))
                            throw std::logic_error(
                                "AOGroupAction: the permutations of the atoms do "
                                "not follow the products of the elements");

            // the shells of each atom
            const BasisSetInfo bsi(system.basis_set);
            m_no_shells = bsi.m_no_shells;
            m_no_aos = bsi.m_no_contractions;
            std::vector<std::size_t> atom_of_shell(m_no_shells);
            std::vector<std::size_t> first_shell(m_no_atoms, 0);
            std::vector<std::size_t> no_shells(m_no_atoms, 0);
            {
                std::size_t a = 0;
                for (std::size_t s = 0; s < m_no_shells; ++s) {
                    const std::size_t mu = bsi.m_first_contraction_in_shell[s];
                    while (a < m_no_atoms &&
                           mu >= bsi.m_first_contraction_in_atom[a] +
                                     bsi.m_no_contractions_in_atom[a])
                        ++a;
                    if (a == m_no_atoms)
                        throw std::logic_error("AOGroupAction: a shell outside the atoms");
                    if (no_shells[a] == 0)
                        first_shell[a] = s;
                    no_shells[a] += 1;
                    atom_of_shell[s] = a;
                }
            }

            // the kinds of atoms: those with the same shells share their
            // rotations
            const std::vector<AtomicBasisSet*>& abs = system.basis_set.atomic_basis_sets();
            std::vector<std::size_t> kind(m_no_atoms);
            std::vector<std::size_t> kind_atom;
            for (std::size_t a = 0; a < m_no_atoms; ++a) {
                std::size_t k = 0;
                while (k < kind_atom.size() &&
                       !(abs[kind_atom[k]] == abs[a] || same_shells(*abs[kind_atom[k]], *abs[a])))
                    ++k;
                if (k == kind_atom.size())
                    kind_atom.push_back(a);
                kind[a] = k;
            }

            m_shell_image.resize(n * m_no_shells);
            m_first_ao.resize(m_no_shells);
            m_shell_size.resize(m_no_shells);
            m_shell_kind.resize(m_no_shells);
            m_offset_in_atom.resize(m_no_shells);
            for (std::size_t s = 0; s < m_no_shells; ++s) {
                const std::size_t a = atom_of_shell[s];
                m_first_ao[s] = bsi.m_first_contraction_in_shell[s];
                m_shell_size[s] = bsi.m_shell_sizes[s];
                m_shell_kind[s] = kind[a];
                m_offset_in_atom[s] = m_first_ao[s] - bsi.m_first_contraction_in_atom[a];
            }
            for (std::size_t g = 0; g < n; ++g)
                for (std::size_t s = 0; s < m_no_shells; ++s) {
                    const std::size_t a = atom_of_shell[s];
                    const std::size_t b = atom_image(g, a);
                    if (kind[b] != kind[a])
                        throw std::logic_error("AOGroupAction: atoms " + std::to_string(a + 1) +
                                               " and " + std::to_string(b + 1) +
                                               " are related by symmetry but have "
                                               "different basis sets");
                    m_shell_image[g * m_no_shells + s] = first_shell[b] + (s - first_shell[a]);
                }

            m_atomic_rotation.resize(n);
            for (std::size_t g = 0; g < n; ++g)
                for (std::size_t k = 0; k < kind_atom.size(); ++k)
                    m_atomic_rotation[g].push_back(
                        atomic_ao_rotation(*abs[kind_atom[k]], M[m_elements[g]]));

            // a signed permutation, if every block is diagonal with +-1
            bool signed_permutation = true;
            for (std::size_t g = 0; g < n && signed_permutation; ++g)
                for (const Eigen::MatrixXd& D : m_atomic_rotation[g])
                    if ((D.cwiseAbs() - Eigen::MatrixXd::Identity(D.rows(), D.cols()))
                            .cwiseAbs()
                            .maxCoeff() > 1e-8) {
                        signed_permutation = false;
                        break;
                    }
            if (signed_permutation) {
                m_ao_image.resize(n * m_no_aos);
                m_ao_sign.resize(n * m_no_aos);
                for (std::size_t g = 0; g < n; ++g)
                    for (std::size_t s = 0; s < m_no_shells; ++s) {
                        const Eigen::Ref<const Eigen::MatrixXd> D = shell_block(g, s);
                        const std::size_t t = shell_image(g, s);
                        for (std::size_t i = 0; i < m_shell_size[s]; ++i) {
                            m_ao_image[g * m_no_aos + m_first_ao[s] + i] = m_first_ao[t] + i;
                            m_ao_sign[g * m_no_aos + m_first_ao[s] + i] = D(i, i) > 0 ? 1 : -1;
                        }
                    }
            }

            if (!m_subgroup)
                return;

            // the subgroup's elements among ours
            std::vector<std::size_t> sub(m_subgroup->order());
            for (std::size_t h = 0; h < sub.size(); ++h) {
                const auto i = std::find(m_elements.begin(), m_elements.end(),
                                         m_subgroup->element(h));
                if (i == m_elements.end())
                    throw std::logic_error("AOGroupAction: " + m_subgroup->name() +
                                           " is not a subgroup of " + m_name);
                sub[h] = i - m_elements.begin();
            }

            // one element of each left coset g H
            std::vector<bool> covered(n, false);
            for (std::size_t g = 0; g < n; ++g) {
                if (covered[g])
                    continue;
                m_coset_representatives.push_back(g);
                for (std::size_t h : sub)
                    covered[product(g, h)] = true;
            }

            // generators: the first element not yet generated, until the
            // subgroup and they generate the group
            std::vector<std::size_t> gens = sub;
            const auto generated = [&]() {
                std::vector<bool> in(n, false);
                std::vector<std::size_t> todo{0};
                in[0] = true;
                while (!todo.empty()) {
                    const std::size_t x = todo.back();
                    todo.pop_back();
                    for (std::size_t y : gens) {
                        const std::size_t z = product(x, y);
                        if (!in[z]) {
                            in[z] = true;
                            todo.push_back(z);
                        }
                    }
                }
                return in;
            };
            for (std::vector<bool> in = generated();;) {
                const auto g = std::find(in.begin(), in.end(), false);
                if (g == in.end())
                    break;
                m_generators.push_back(g - in.begin());
                gens.push_back(g - in.begin());
                in = generated();
            }
        }

        Eigen::Ref<const Eigen::MatrixXd> AOGroupAction::shell_block(std::size_t g,
                                                                     std::size_t s) const
        {
            const Eigen::MatrixXd& D = m_atomic_rotation[g][m_shell_kind[s]];
            const Eigen::Index o = m_offset_in_atom[s];
            const Eigen::Index k = m_shell_size[s];
            return D.block(o, o, k, k);
        }

        bool AOGroupAction::same_shells_on_images(const BasisSet& basis_set) const
        {
            const std::vector<AtomicBasisSet*>& abs = basis_set.atomic_basis_sets();
            for (std::size_t g = 0; g < order(); ++g)
                for (std::size_t a = 0; a < m_no_atoms; ++a)
                    if (!same_shells(*abs[a], *abs[atom_image(g, a)]))
                        return false;
            return true;
        }

        Eigen::MatrixXd AOGroupAction::transform(std::size_t g, const Eigen::MatrixXd& C) const
        {
            assert(std::size_t(C.rows()) == m_no_aos);
            Eigen::MatrixXd Y(C.rows(), C.cols());
            for (Eigen::Index k = 0; k < C.cols(); ++k)
                for (std::size_t s = 0; s < m_no_shells; ++s)
                    Y.col(k).segment(m_first_ao[shell_image(g, s)], m_shell_size[s]).noalias() =
                        shell_block(g, s).lazyProduct(
                            C.col(k).segment(m_first_ao[s], m_shell_size[s]));
            return Y;
        }

        Eigen::MatrixXd AOGroupAction::apply(std::size_t g, const Eigen::MatrixXd& A) const
        {
            assert(std::size_t(A.rows()) == m_no_aos);
            assert(std::size_t(A.cols()) == m_no_aos);
            if (g == 0)
                return A;
            const std::size_t n = m_no_aos;
            if (signed_permutation()) {
                Eigen::MatrixXd B(n, n);
                const std::size_t* img = &m_ao_image[g * n];
                const int* s = &m_ao_sign[g * n];
                for (std::size_t nu = 0; nu < n; ++nu)
                    for (std::size_t mu = 0; mu < n; ++mu)
                        B(img[mu], img[nu]) = s[mu] * s[nu] * A(mu, nu);
                return B;
            }
            // C = A R^T, a shell of columns at a time, and R C as
            // (C^T R^T)^T, so that both passes go down whole columns; the
            // blocks are small, so the products are coefficient-based
            const auto right = [this, g, n](const Eigen::MatrixXd& X) {
                Eigen::MatrixXd Y(n, n);
                for (std::size_t t = 0; t < m_no_shells; ++t)
                    Y.middleCols(m_first_ao[shell_image(g, t)], m_shell_size[t]).noalias() =
                        X.middleCols(m_first_ao[t], m_shell_size[t])
                            .lazyProduct(shell_block(g, t).transpose());
                return Y;
            };
            return right(right(A).transpose()).transpose();
        }

        double AOGroupAction::max_difference(std::size_t g, const Eigen::MatrixXd& A) const
        {
            if (g == 0)
                return 0;
            if (!signed_permutation())
                return (apply(g, A) - A).cwiseAbs().maxCoeff();
            const std::size_t n = m_no_aos;
            const std::size_t* img = &m_ao_image[g * n];
            const int* s = &m_ao_sign[g * n];
            double max = 0;
            for (std::size_t nu = 0; nu < n; ++nu)
                for (std::size_t mu = 0; mu < n; ++mu)
                    max = std::max(max, std::abs(s[mu] * s[nu] * A(mu, nu) - A(img[mu], img[nu])));
            return max;
        }

        Eigen::MatrixXd AOGroupAction::symmetrize(const Eigen::MatrixXd& A) const
        {
            if (!m_subgroup) {
                Eigen::MatrixXd B = A;
                for (std::size_t g = 1; g < order(); ++g)
                    B += apply(g, A);
                return B / double(order());
            }

            // the average over the subgroup, then over the cosets
            const Eigen::MatrixXd S = m_subgroup->symmetrize(A);
            const std::vector<std::size_t>& reps = m_coset_representatives;
            if (reps.size() == 1)
                return S;
            const std::size_t no_threads = std::max<std::size_t>(
                1, std::min(misc::GlobalThreadPool::no_threads(), reps.size() - 1));
            std::vector<Eigen::MatrixXd> partial(
                no_threads, Eigen::MatrixXd::Zero(A.rows(), A.cols()));
            const auto work = [&](std::size_t t) {
                for (std::size_t i = 1 + t; i < reps.size(); i += no_threads)
                    partial[t] += apply(reps[i], S);
            };
            if (no_threads == 1)
                work(0);
            else {
                std::vector<std::thread> threads;
                for (std::size_t t = 0; t < no_threads; ++t)
                    threads.emplace_back(work, t);
                for (std::thread& t : threads)
                    t.join();
            }
            Eigen::MatrixXd B = S;
            for (const Eigen::MatrixXd& p : partial)
                B += p;
            return B / double(reps.size());
        }

        double AOGroupAction::generator_asymmetry(const Eigen::MatrixXd& A) const
        {
            double max = 0;
            for (std::size_t g : m_generators)
                max = std::max(max, max_difference(g, A));
            return max;
        }

        double AOGroupAction::asymmetry(const Eigen::MatrixXd& A) const
        {
            if (m_subgroup)
                return std::max(m_subgroup->asymmetry(A), generator_asymmetry(A));
            double max = 0;
            for (std::size_t g = 1; g < order(); ++g)
                max = std::max(max, max_difference(g, A));
            return max;
        }

        bool AOGroupAction::is_invariant(const Eigen::MatrixXd& A, double tol) const
        {
            const double scale = A.size() ? std::max(1.0, A.cwiseAbs().maxCoeff()) : 1.0;
            return asymmetry(A) <= tol * scale;
        }
    }
}
