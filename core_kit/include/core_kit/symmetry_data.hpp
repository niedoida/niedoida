/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_SYMMETRY_DATA_HPP
#define NIEDOIDA_CORE_KIT_SYMMETRY_DATA_HPP

#include <Eigen/Dense>
#include <Eigen/SparseCore>

#include <initializer_list>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <boost/mpi/communicator.hpp>

#include "core_kit/ao_group_action.hpp"

namespace niedoida {
    namespace core {

        class BasisSet;
        class System;

        /// The diagonal elements h of the point group acting on the functions
        /// of a basis set, R(h) e_mu = sign[h][mu] e_image[h][mu], and the
        /// SOs of each irrep (see SymmetryData), the columns of so_basis
        struct BasisSetSymmetry {
            std::vector<std::vector<std::size_t>> image;
            std::vector<std::vector<int>> sign;
            std::vector<Eigen::SparseMatrix<double>> so_basis;
        };

        /**
         * @ingroup core_kit
         *
         * @brief The point-group symmetry the SCF uses.
         *
         * H is the subgroup of the point group of the molecule whose
         * elements are diagonal matrices in the standard frame: D2h or one
         * of its subgroups. Each element reverses some of x, y and z, so it
         * takes every real solid harmonic to plus or minus the same
         * harmonic on the image atom: R(h) acts on the AOs as a signed
         * permutation, R(h) e_mu = ao_sign(h, mu) e_ao_image(h, mu).
         *
         * Every element is its own inverse, and the irreps of H are
         * one-dimensional; each is named by the lowest product of x, y and
         * z that transforms like it ("1", "x", "y", "xy", ...).
         *
         * The symmetry orbitals (SOs) of an irrep are the normalized
         * projections of the AOs onto it. Each SO combines one AO with its
         * images, with coefficients +-1/sqrt(m) for its m distinct images,
         * and the SOs of all the irreps together form an orthogonal
         * matrix.
         *
         * With the level full, the data also hold the point group G of
         * the molecule acting on the AOs (full_group()), when G is larger
         * than H. The SCF keeps the blocks of H; the J and K builders,
         * V_xc and the initial guess average over G when the densities
         * allow it.
         */
        class SymmetryData {
        public:
            enum class Level { abelian, full };

            /**
             * The data of H for the system. nullptr, with the reason in
             * why_not, when there is nothing to use or symmetry must not
             * be used:
             * - the molecule is treated as C1 (use_input_coords);
             * - external charges or a uniform electric field are present,
             *   which the symmetry of the molecule does not take into
             *   account;
             * - atoms related by symmetry carry different basis sets;
             * - H has the identity only (C1, C3, ...).
             */
            static std::shared_ptr<const SymmetryData>
            abelian(const System& system, std::string* why_not = nullptr);

            /**
             * The data of H, and with the level full also those of G,
             * for the system; nullptr as for abelian(). Without G
             * (full_group() is nullptr) when G is H, and when atoms that
             * G relates carry different basis sets (the reason in
             * why_no_full_group()).
             */
            static std::shared_ptr<const SymmetryData>
            create(const System& system, Level level, std::string* why_not = nullptr);

            // the name of H: C1, Cs, Ci, C2, C2v, C2h, D2 or D2h
            const std::string& group_name() const { return m_group_name; }
            // the name of the point group H was taken from
            const std::string& full_group_name() const { return m_full_group_name; }

            // |H|
            std::size_t order() const { return m_signs.size(); }
            // the diagonal of the element h
            const Eigen::Vector3i& signs(std::size_t h) const { return m_signs[h]; }
            // the index of h in the elements of the point group
            std::size_t element(std::size_t h) const { return m_elements[h]; }

            std::size_t no_atoms() const { return m_atom_image.front().size(); }
            std::size_t no_aos() const { return m_aos.image.front().size(); }

            std::size_t atom_image(std::size_t h, std::size_t a) const
            {
                return m_atom_image[h][a];
            }
            std::size_t ao_image(std::size_t h, std::size_t mu) const
            {
                return m_aos.image[h][mu];
            }
            int ao_sign(std::size_t h, std::size_t mu) const
            {
                return m_aos.sign[h][mu];
            }

            // R(h) A R(h)^T for a square matrix in the AO basis
            Eigen::MatrixXd apply(std::size_t h, const Eigen::MatrixXd& A) const;
            // the average of R(h) A R(h)^T over H
            Eigen::MatrixXd symmetrize(const Eigen::MatrixXd& A) const;
            // max over h of max |R(h) A R(h)^T - A|
            double asymmetry(const Eigen::MatrixXd& A) const;
            // whether asymmetry(A) <= tol * max(1, max |A|)
            bool is_invariant(const Eigen::MatrixXd& A, double tol = 1e-10) const;

            std::size_t no_irreps() const { return m_irrep_labels.size(); }
            int character(std::size_t irrep, std::size_t h) const
            {
                return m_characters(irrep, h);
            }
            const std::string& irrep_label(std::size_t irrep) const
            {
                return m_irrep_labels[irrep];
            }
            /// the irrep of the products of functions of the irreps a and
            /// b; 0 is the totally symmetric one
            std::size_t irrep_product(std::size_t a, std::size_t b) const
            {
                return m_irrep_products(a, b);
            }

            /// the part of A that belongs to the irrep: the average of
            /// character(irrep, h) R(h) A R(h)^T over H, symmetrize(A) for
            /// the irrep 0
            Eigen::MatrixXd project(std::size_t irrep, const Eigen::MatrixXd& A) const;

            /// The irrep that all of the matrices belong to, R(h) A R(h)^T =
            /// character(irrep, h) A, to tol relative to the largest element
            /// of them all; none if they have parts in several. Null
            /// pointers and empty matrices are skipped, and zero belongs to
            /// every irrep (0 if there is nothing else).
            std::optional<std::size_t>
            common_irrep(std::initializer_list<const Eigen::MatrixXd*> matrices,
                         double tol = 1e-10) const;

            /// the irreps of orbitals, the columns of C; nothing if one of
            /// them has parts in several irreps
            std::vector<std::size_t> orbital_irreps(const Eigen::MatrixXd& C,
                                                    double tol = 1e-8) const;

            // the SOs of the irrep, as the columns of an AO x SO matrix
            const Eigen::SparseMatrix<double>& so_basis(std::size_t irrep) const
            {
                return m_aos.so_basis[irrep];
            }

            /// The same for another basis set of the system on all of its
            /// atoms, such as an auxiliary one; nothing if atoms related by
            /// symmetry carry different shells in it
            std::optional<BasisSetSymmetry>
            basis_set_symmetry(const System& system, const BasisSet& basis_set) const;

            /// H acting on the AOs
            const AOGroupAction& subgroup() const { return *m_subgroup; }

            /// G acting on the AOs, with H as its subgroup; nullptr without
            /// the level full, or when G is H
            const AOGroupAction* full_group() const { return m_full_group.get(); }

            /// why there is no full_group() with the level full, if G is
            /// larger than H; empty otherwise
            const std::string& why_no_full_group() const { return m_why_no_full_group; }

        private:
            SymmetryData() = default;

            std::string m_group_name;
            std::string m_full_group_name;
            std::vector<std::size_t> m_elements;
            std::vector<Eigen::Vector3i> m_signs;
            std::vector<std::vector<std::size_t>> m_atom_image;
            Eigen::MatrixXi m_characters;
            Eigen::Matrix<std::size_t, Eigen::Dynamic, Eigen::Dynamic> m_irrep_products;
            std::vector<std::string> m_irrep_labels;
            BasisSetSymmetry m_aos;
            std::shared_ptr<const AOGroupAction> m_subgroup;
            std::shared_ptr<const AOGroupAction> m_full_group;
            std::string m_why_no_full_group;
        };

        /**
         * The group a J or K matrix (or V_xc) of some densities may be
         * averaged over: G (full) when they are symmetric and invariant
         * under it, else H (subgroup) when they are invariant under H,
         * else none. Invariant means to tol relative to the largest
         * element, on every process. Null pointers and empty matrices
         * among the densities are skipped; none without symmetry.
         */
        enum class Reduction { none, subgroup, full };

        Reduction choose_reduction(const SymmetryData* symmetry,
                                   std::initializer_list<const Eigen::MatrixXd*> densities,
                                   const boost::mpi::communicator& comm,
                                   double tol = 1e-10);

        /**
         * Removes from the densities of an SCF, those of both spins, the
         * asymmetry that comes from rounding: replaces them by their averages
         * over G if they are invariant under it to tol, else over H if they
         * are under H, and returns the group. tol is relative, as in
         * choose_reduction.
         *
         * The orbitals of a degenerate level come from different blocks of
         * H, so the density has the symmetry of G only to the errors of the
         * diagonalizations. These are the rounding errors divided by the
         * smallest eigenvalues of the overlap matrix, and with diffuse
         * functions or in a large molecule they exceed the 1e-10 of
         * choose_reduction. One build with H then makes them worse, because
         * the integrals it neglects are not the same for quartets related by
         * G only: the asymmetry goes up to 1e-6 or 1e-5, and the SCF does
         * not come back to G. A density that does break the symmetry, one
         * with a partly filled degenerate level, is off by more than 1e-3.
         */
        Reduction restore_symmetry(const SymmetryData* symmetry,
                                   std::initializer_list<Eigen::MatrixXd*> densities,
                                   const boost::mpi::communicator& comm,
                                   double tol = 1e-5);

        /// The irreps found on this process (SymmetryData::common_irrep), if
        /// none is missing on any process of comm and they are the same on
        /// all of them; nothing otherwise
        std::vector<std::size_t>
        agreed_irreps(const std::vector<std::optional<std::size_t>>& irreps,
                      const boost::mpi::communicator& comm);

        /// the action of the group of the reduction: nullptr for none
        const AOGroupAction* reduction_group(const SymmetryData* symmetry, Reduction r);

        /**
         * Replaces the exchange-correlation matrices V[0] and V[1] (alpha,
         * beta) by their averages over G or H, the group choose_reduction
         * gives for both spin densities on this process; does nothing
         * without symmetry or when they are not invariant under H.
         *
         * The integration grid is not invariant under G, so neither is
         * V_xc, by about the grid error. Its average is the gradient of
         * E_xc with respect to the invariant densities, which keeps an SCF
         * in the symmetry blocks variational.
         */
        void symmetrize_xc(const SymmetryData* symmetry,
                           const Eigen::MatrixXd& P_alpha,
                           const Eigen::MatrixXd& P_beta,
                           Eigen::MatrixXd V[2]);
    }
}

#endif
