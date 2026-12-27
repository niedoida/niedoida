/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_POSTHF_KIT_ORBITALS_HPP
#define NIEDOIDA_POSTHF_KIT_ORBITALS_HPP

// The molecular and symmetry orbitals by irrep of the abelian group the SCF
// uses.

#include <cstddef>
#include <string>
#include <vector>

#include <Eigen/Dense>
#include <Eigen/SparseCore>
#include <boost/mpi/communicator.hpp>

#include "core_kit/symmetry_data.hpp"
#include "core_kit/system.hpp"

namespace niedoida {
    namespace posthf {

        /// The orbitals an index of a tensor runs over, by irrep: all
        /// orbitals of a kind, or for each irrep some consecutive ones
        /// of them.  (Or pairs of orbitals, by the product of their
        /// irreps.)
        class Range {
        public:
            /// N orbitals without symmetry
            Range(std::size_t n = 0) : Range(std::vector<std::size_t>(1, n)) {}
            /// SIZES[g] orbitals of irrep g, from number FIRST[g] on
            /// (from 0 if FIRST is empty) of all those of the irrep
            explicit Range(std::vector<std::size_t> sizes,
                           std::vector<std::size_t> first = {});

            std::size_t no_irreps() const { return m_sizes.size(); }
            std::size_t size(std::size_t g) const { return m_sizes[g]; }
            std::size_t first(std::size_t g) const { return m_first[g]; }
            std::size_t end(std::size_t g) const
            {
                return m_first[g] + m_sizes[g];
            }
            /// the number of orbitals of the irreps before g
            std::size_t offset(std::size_t g) const { return m_offsets[g]; }
            /// the number of orbitals
            std::size_t total() const { return m_offsets.back(); }

            bool operator==(const Range& r) const
            {
                return m_sizes == r.m_sizes && m_first == r.m_first;
            }
            bool operator!=(const Range& r) const { return !(*this == r); }

        private:
            std::vector<std::size_t> m_sizes, m_first, m_offsets;
        };

        /// The active molecular orbitals by irrep, those of an irrep in
        /// the order they were given in.
        struct Orbitals {
            Range occupied, virtuals;
            /// the orbital energies, that of orbital i of irrep g at
            /// occupied.offset(g) + i or virtuals.offset(g) + i
            Eigen::VectorXd e_occupied, e_virtual;

            /// that of the system the orbitals were made for, or null if
            /// symmetry is not used; there is one irrep then
            const core::SymmetryData* symmetry = nullptr;
            /// the irreps of SYMMETRY
            std::vector<std::size_t> irreps;
            /// for each irrep, its occupied and then its virtual
            /// orbitals (columns) in the symmetry orbitals of
            /// SYMMETRY, or in the AOs without symmetry
            std::vector<Eigen::MatrixXd> C;

            std::size_t no_irreps() const { return C.size(); }
        };

        /// Throws std::runtime_error, with METHOD in the message, if the
        /// frozen orbitals are not among the NO_OCC occupied ones or the
        /// deleted ones not among the others of the NO_MO.
        void check_active_orbitals(const std::string& method,
                                   std::size_t no_mo,
                                   std::size_t no_occ,
                                   std::size_t no_frozen,
                                   std::size_t no_deleted);

        /// The active ones of the orbitals with energies E and coefficients C,
        /// of which the first NO_OCC are occupied: all but the first
        /// NO_FROZEN and the last NO_DELETED.  Symmetry is used if the SCF
        /// used it (see core::System::scf_symmetry) and every active orbital
        /// belongs to an irrep of its abelian group, unless USE_SYMMETRY is
        /// false.  All processes of COMM have to call this, and get the
        /// orbitals of the first one: the SCF may leave them with different
        /// signs or, if degenerate, different combinations.
        Orbitals make_orbitals(const boost::mpi::communicator& comm,
                               const core::System& system,
                               const Eigen::VectorXd& e,
                               const Eigen::MatrixXd& C,
                               std::size_t no_occ,
                               std::size_t no_frozen,
                               std::size_t no_deleted,
                               bool use_symmetry = true);

        /// Logs how many ORBITALS each irrep has, in a section of that name;
        /// nothing without symmetry.
        void log_irreps(const Orbitals& orbitals, const std::string& section);

        /// The symmetry orbitals (SOs) of the functions of a basis set, by
        /// irrep: orthonormal combinations of a function and its images, so
        /// that every function is part of at most one SO of an irrep.
        /// Without symmetry the functions themselves.
        class SymmetryOrbitals {
        public:
            /// of N functions without symmetry
            explicit SymmetryOrbitals(std::size_t n);
            /// SO_BASIS[x] has the SOs of irrep x of the symmetry data in its
            /// columns; the irreps are those of IRREPS, in this order
            SymmetryOrbitals(
                const std::vector<Eigen::SparseMatrix<double>>& so_basis,
                const std::vector<std::size_t>& irreps);
            /// of the N AOs, those the coefficients of ORBITALS refer to
            SymmetryOrbitals(const Orbitals& orbitals, std::size_t n);

            /// the SO that a function is a part of, and its coefficient
            struct Part {
                std::size_t irrep, so;
                double c;
            };
            const std::vector<Part>& parts(std::size_t p) const
            {
                return m_parts[p];
            }

            std::size_t no_functions() const { return m_parts.size(); }
            std::size_t no_irreps() const { return m_offsets.size() - 1; }
            std::size_t offset(std::size_t g) const { return m_offsets[g]; }
            std::size_t size(std::size_t g) const
            {
                return m_offsets[g + 1] - m_offsets[g];
            }

            /// Y = X U, U the matrix of all SOs
            void transform(const Eigen::Ref<const Eigen::MatrixXd>& X,
                           Eigen::MatrixXd& Y) const;

        private:
            void add_irrep(const Eigen::SparseMatrix<double>& U);

            std::vector<std::vector<Part>> m_parts; // of each function
            std::vector<std::size_t> m_offsets;
        };

        /// The coefficients of the occupied ones of ORBITALS (columns, irrep
        /// by irrep) in the AOs that SOS are the SOs of.
        Eigen::MatrixXd occupied_in_aos(const Orbitals& orbitals,
                                        const SymmetryOrbitals& sos);
    }
}

#endif
