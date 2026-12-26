/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_AO_GROUP_ACTION_HPP
#define NIEDOIDA_CORE_KIT_AO_GROUP_ACTION_HPP

#include <Eigen/Dense>

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace niedoida {
    namespace core {

        class AtomicBasisSet;
        class BasisSet;
        class System;

        /// whether two atomic basis sets have the same shells (angular
        /// momenta, exponents and contraction coefficients)
        bool same_shells(const AtomicBasisSet& a, const AtomicBasisSet& b);

        /**
         * @ingroup core_kit
         *
         * @brief A group of point operations of the molecule acting on its
         * AOs.
         *
         * An element g takes atom a to atom g a, the shells of a to the
         * same shells of g a, and the AOs of a shell to combinations of the
         * AOs of its image: R(g) is a permutation of shells times one
         * Wigner block per shell and angular momentum
         * (atomic_ao_rotation). For the elements that are diagonal in the
         * standard frame the blocks are diagonal with entries +-1, and R(g)
         * is a signed permutation of the AOs.
         *
         * The group may be given a subgroup whose elements are among its
         * own. symmetrize() then averages over the subgroup first and over
         * one element of each left coset after, and asymmetry() tests the
         * subgroup and a few elements that generate the group with it.
         */
        class AOGroupAction {
        public:
            /**
             * elements: indices into the elements of the finite symmetry
             * group of the system, the identity among them; name: the name
             * of the group; subgroup: an action of a subgroup of it, or
             * nullptr. The atoms the elements relate must have the same
             * shells.
             */
            AOGroupAction(const System& system,
                          const std::vector<std::size_t>& elements,
                          std::string name,
                          std::shared_ptr<const AOGroupAction> subgroup = nullptr);

            const std::string& name() const { return m_name; }

            std::size_t order() const { return m_elements.size(); }

            /// the index of element g (the identity is 0) in the elements
            /// of the finite symmetry group
            std::size_t element(std::size_t g) const { return m_elements[g]; }

            /// the index of the element g h (h first)
            std::size_t product(std::size_t g, std::size_t h) const
            {
                return m_product[g * order() + h];
            }

            std::size_t inverse(std::size_t g) const { return m_inverse[g]; }

            std::size_t no_atoms() const { return m_no_atoms; }
            std::size_t no_shells() const { return m_no_shells; }
            std::size_t no_aos() const { return m_no_aos; }

            std::size_t atom_image(std::size_t g, std::size_t a) const
            {
                return m_atom_image[g * m_no_atoms + a];
            }

            std::size_t shell_image(std::size_t g, std::size_t s) const
            {
                return m_shell_image[g * m_no_shells + s];
            }

            /// whether every element acts as a signed permutation of the AOs
            bool signed_permutation() const { return !m_ao_image.empty(); }

            /// R(g) e_mu = ao_sign(g, mu) e_ao_image(g, mu); only for a
            /// signed permutation
            std::size_t ao_image(std::size_t g, std::size_t mu) const
            {
                return m_ao_image[g * m_no_aos + mu];
            }

            int ao_sign(std::size_t g, std::size_t mu) const
            {
                return m_ao_sign[g * m_no_aos + mu];
            }

            /// the block of R(g) on shell s: column i is the image of AO i
            /// of s, in the AOs of shell_image(g, s)
            Eigen::Ref<const Eigen::MatrixXd> shell_block(std::size_t g,
                                                          std::size_t s) const;

            /// R(g) C: the images under g of the orbitals that are the
            /// columns of C
            Eigen::MatrixXd transform(std::size_t g, const Eigen::MatrixXd& C) const;

            /// R(g) A R(g)^T for a square matrix in the AO basis
            Eigen::MatrixXd apply(std::size_t g, const Eigen::MatrixXd& A) const;

            /// the average of R(g) A R(g)^T over the group
            Eigen::MatrixXd symmetrize(const Eigen::MatrixXd& A) const;

            /// max over the group of max |R(g) A R(g)^T - A|; with a
            /// subgroup, the larger of its asymmetry and that under the
            /// generators(), which is zero exactly when the former is
            double asymmetry(const Eigen::MatrixXd& A) const;

            /// with a subgroup, max over the generators() of
            /// max |R(g) A R(g)^T - A|: zero, for a matrix invariant under
            /// the subgroup, exactly when it is invariant under the group
            double generator_asymmetry(const Eigen::MatrixXd& A) const;

            /// whether asymmetry(A) <= tol * max(1, max |A|)
            bool is_invariant(const Eigen::MatrixXd& A, double tol = 1e-10) const;

            /// whether the atoms that the elements relate have the same
            /// shells in another basis set of the system on all of its
            /// atoms, too, such as an auxiliary one
            bool same_shells_on_images(const BasisSet& basis_set) const;

            const AOGroupAction* subgroup() const { return m_subgroup.get(); }

            /// with a subgroup: one element of each of its left cosets g H,
            /// the identity first
            const std::vector<std::size_t>& coset_representatives() const
            {
                return m_coset_representatives;
            }

            /// with a subgroup: elements outside it that generate the group
            /// together with it
            const std::vector<std::size_t>& generators() const
            {
                return m_generators;
            }

        private:
            std::string m_name;
            std::vector<std::size_t> m_elements;
            std::vector<std::size_t> m_product;
            std::vector<std::size_t> m_inverse;

            std::size_t m_no_atoms;
            std::size_t m_no_shells;
            std::size_t m_no_aos;
            std::vector<std::size_t> m_atom_image;
            std::vector<std::size_t> m_shell_image;

            // the AOs of each shell
            std::vector<std::size_t> m_first_ao;
            std::vector<std::size_t> m_shell_size;
            // the atomic rotations, per element and kind of atom, and the
            // kind and the first AO in the atom of each shell
            std::vector<std::vector<Eigen::MatrixXd>> m_atomic_rotation;
            std::vector<std::size_t> m_shell_kind;
            std::vector<std::size_t> m_offset_in_atom;

            // for a signed permutation
            std::vector<std::size_t> m_ao_image;
            std::vector<int> m_ao_sign;

            std::shared_ptr<const AOGroupAction> m_subgroup;
            std::vector<std::size_t> m_coset_representatives;
            std::vector<std::size_t> m_generators;

            double max_difference(std::size_t g, const Eigen::MatrixXd& A) const;
        };
    }
}

#endif
