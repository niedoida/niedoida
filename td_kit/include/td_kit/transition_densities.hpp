/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_TD_KIT_TRANSITION_DENSITIES_HPP
#define NIEDOIDA_TD_KIT_TRANSITION_DENSITIES_HPP

#include "grid_kit/grid_integral_implementation.hpp"
#include "misc_kit/linear_algebra.hpp"

#include <Eigen/Dense>
#include <Eigen/SparseCore>

#include <cstddef>
#include <vector>

namespace niedoida {
    namespace core {
        class SymmetryData;
    }

    namespace td {
        // the coefficients of some occupied and virtual orbitals of a spin
        struct OrbitalSpaces {
            Eigen::MatrixXd occ;
            Eigen::MatrixXd virt;
        };

        // A density at the points of a block, its gradient and its kinetic
        // energy density, zero beyond what the functional needs
        struct PointDensity {
            Eigen::VectorXd rho;
            Eigen::Matrix<double, Eigen::Dynamic, 3> grad;
            Eigen::VectorXd tau;
        };

        // What multiplies phi_u phi_v, grad(phi_u phi_v) and
        // 1/2 grad phi_u . grad phi_v in the matrix element uv of a
        // potential, at the points of a block, times the weights; empty
        // beyond what the functional needs
        struct PointPotential {
            Eigen::VectorXd v;
            Eigen::Matrix<double, Eigen::Dynamic, 3> u;
            Eigen::VectorXd t;
        };

        /**
         * Changes of the density matrices between occupied and virtual
         * orbitals,
         *
         *     dP = C_o X C_v^T + C_v X^T C_o^T,
         *
         * many of them, for one or both spins, prepared for the integration
         * on a grid (TransitionDensityIntegrator).
         *
         * With Y = C_v X^T, phi_i the occupied orbitals and chi_m the basis
         * functions, the density is 2 sum_i phi_i A_i, A_i = sum_m chi_m Y_mi.
         * When each dP belongs to one irrep of the subgroup H of the
         * symmetry of the SCF (core::SymmetryData), chi_m are the SOs: an
         * occupied orbital of the irrep g meets those of the irrep g x (that
         * of dP) only, which divides the work by about the order of H. Only
         * the elements ia of the potentials in the irrep of dP are then
         * computed, and the others are zero. Otherwise chi_m are the AOs, and
         * all of the elements are computed.
         */
        class TransitionDensities {
        public:
            /// orbitals[s] and X[s], n_o x n_v x (number of densities), for
            /// each spin with densities of its own; no symmetry for null
            TransitionDensities(const core::SymmetryData* symmetry,
                                const std::vector<OrbitalSpaces>& orbitals,
                                const std::vector<la::Tensor3>& X);

            /// whether each of the densities belongs to an irrep
            bool uses_symmetry() const { return !m_so_basis.empty(); }

            /// dP of the spin s, n x n x (number of densities)
            la::Tensor3 matrices(std::size_t s) const;

            // the part of the densities of a group from the occupied
            // orbitals of one irrep and one spin
            struct Block {
                std::size_t spin;
                std::size_t occ_irrep;
                std::size_t virt_irrep;
                Eigen::Index no_occ;
                // Y for the SOs of virt_irrep (rows), density by density
                Eigen::MatrixXd Y;
            };

            // the densities of an irrep
            struct Group {
                std::vector<Eigen::Index> densities;
                std::vector<Block> blocks;
            };

            const std::vector<Group>& groups() const { return m_groups; }

            // the half-transformed potentials of the densities, for each
            // block of each group a matrix like Y: the elements between chi_m
            // and phi_i
            typedef std::vector<std::vector<Eigen::MatrixXd>> Potentials;
            Potentials zero_potentials() const;

            /// adds the matrices C_o^T dV C_v to those of the spin s
            void add_potentials(const Potentials& potentials,
                                std::size_t s,
                                la::Tensor3& result) const;

            /// the same from the matrices dV in the AO basis, one for each
            /// density, of which the lower triangles are used; adds to the
            /// elements in the irreps of the densities only
            void add_matrices(const la::Tensor3& matrices,
                              std::size_t s,
                              la::Tensor3& result) const;

        private:
            friend class TransitionDensityIntegrator;

            // the orbitals of one irrep
            struct Orbitals {
                std::vector<Eigen::Index> occ;
                std::vector<Eigen::Index> virt;
                // in the basis of the SOs of the irrep
                Eigen::MatrixXd C_occ;
                Eigen::MatrixXd C_virt;
            };

            std::size_t m_no_densities;
            std::size_t m_no_spins;
            std::vector<OrbitalSpaces> m_spaces;
            std::vector<la::Tensor3> m_X;
            // AO x SO for each irrep; none without symmetry, where all the
            // orbitals are of the irrep 0 and the SOs are the AOs
            std::vector<const Eigen::SparseMatrix<double>*> m_so_basis;
            std::vector<std::vector<Orbitals>> m_orbitals; // [spin][irrep]
            std::vector<Group> m_groups;
        };

        /**
         * Transition densities at the points of the blocks of a grid, and the
         * matrix elements of potentials between their orbitals. One for each
         * thread.
         */
        class TransitionDensityIntegrator {
        public:
            /// @param order 0 for LDA, 1 for GGA, 2 for meta-GGA functionals
            TransitionDensityIntegrator(const TransitionDensities& densities,
                                        unsigned order);

            /// Takes a block. False if the integration with the matrices dP
            /// in the AO basis would be faster: with many occupied orbitals
            /// and few functions in the block.
            bool set_block(
                const grid::GridIntegralImplementation::BlockAOData& data);

            /// How many points to take at a time, so that the functions stay
            /// in the cache. Not a power of 2: columns 4 KB apart would
            /// share the same few lines of it.
            static constexpr Eigen::Index max_no_points = 120;

            /// Takes the points first, ..., first + n - 1 of the block. The
            /// functions below are for these.
            void set_points(
                const grid::GridIntegralImplementation::BlockAOData& data,
                Eigen::Index first,
                Eigen::Index n);

            /// how many densities of the group g to take at a time
            Eigen::Index chunk_size(std::size_t g) const;

            /// the densities first, ..., first + n - 1 of the group g, spin
            /// by spin: that of the spin s of the k-th one is [k n_spins + s]
            void densities(std::size_t g,
                           Eigen::Index first,
                           Eigen::Index n,
                           std::vector<PointDensity>& d);

            /// adds the integrals of the potentials of the same densities
            void add_potentials(std::size_t g,
                                Eigen::Index first,
                                Eigen::Index n,
                                const std::vector<PointPotential>& p);

            const TransitionDensities::Potentials& potentials() const
            {
                return m_potentials;
            }

        private:
            typedef TransitionDensities::Block Block;

            Eigen::Map<const Eigen::MatrixXd> functions(std::size_t irrep) const;

            const TransitionDensities& m_densities;
            const bool m_gga;
            const bool m_mgga;
            const Eigen::Index m_no_components; // values, and gradients

            TransitionDensities::Potentials m_potentials;

            // The SOs of each irrep that are not zero in the block, and with
            // symmetry their terms, those of the k-th SO from first_term[k]
            // to first_term[k + 1]: the coefficients of the functions of the
            // block, which are numbered as in the block.
            struct Term {
                Eigen::Index function;
                double coefficient;
            };
            std::vector<std::vector<Eigen::Index>> m_functions;
            std::vector<std::vector<Term>> m_terms;
            std::vector<std::vector<std::size_t>> m_first_term;
            // the irreps of the orbitals of the densities
            std::vector<char> m_used;

            Eigen::Index m_no_points = 0;
            // the values of these SOs at the points and their gradients, a
            // column each: the values at all the points first, then the
            // derivatives along x, y and z
            std::vector<double*> m_function_values;
            // the same for the occupied orbitals, [spin][irrep]
            std::vector<std::vector<Eigen::MatrixXd>> m_occ_values;
            // whether to compute a group without the gradients of A_i
            std::vector<char> m_without_gradients;

            // scratch
            std::vector<Eigen::Index> m_position;
            std::vector<double> m_ao_buffer;
            std::vector<double> m_so_buffer;
            std::vector<double> m_buffers[3];
        };
    }
}

#endif
