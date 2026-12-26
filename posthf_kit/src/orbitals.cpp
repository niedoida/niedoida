/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "orbitals.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <utility>

#include <boost/mpi/collectives.hpp>

#include "io_kit/log.hpp"
#include "parallel.hpp"

namespace niedoida {
    namespace posthf {

        Range::Range(std::vector<std::size_t> sizes,
                     std::vector<std::size_t> first) :
            m_sizes(std::move(sizes)),
            m_first(std::move(first)),
            m_offsets(m_sizes.size() + 1, 0)
        {
            const std::size_t n = m_sizes.size();
            if (n == 0 || (n & (n - 1)) != 0)
                throw std::logic_error(
                    "Range: the number of irreps is not a power of 2");
            if (m_first.empty())
                m_first.assign(n, 0);
            if (m_first.size() != n)
                throw std::logic_error(
                    "Range: sizes and first orbitals do not match");
            std::partial_sum(
                m_sizes.begin(), m_sizes.end(), m_offsets.begin() + 1);
        }

        void check_active_orbitals(const std::string& method,
                                   std::size_t no_mo,
                                   std::size_t no_occ,
                                   std::size_t no_frozen,
                                   std::size_t no_deleted)
        {
            if (no_frozen > no_occ)
                throw std::runtime_error(
                    method + ": more frozen orbitals than occupied ones");
            if (no_occ + no_deleted > no_mo)
                throw std::runtime_error(
                    method + ": more deleted orbitals than virtual ones");
        }

        Orbitals make_orbitals(const boost::mpi::communicator& comm,
                               const core::System& system,
                               const Eigen::VectorXd& all_e,
                               const Eigen::MatrixXd& all_C,
                               std::size_t no_all_occ,
                               std::size_t no_frozen,
                               std::size_t no_deleted,
                               bool use_symmetry)
        {
            const std::size_t no_occ = no_all_occ - no_frozen;
            const std::size_t m = all_C.cols() - no_frozen - no_deleted;
            Eigen::VectorXd e = all_e.segment(no_frozen, m);
            Eigen::MatrixXd C = all_C.middleCols(no_frozen, m);
            boost::mpi::broadcast(comm, e.data(), int(e.size()), 0);
            boost::mpi::broadcast(comm, C.data(), int(C.size()), 0);
            Orbitals orbitals;

            // the irreps of the orbitals for the symmetry data, and the
            // number g here of each irrep, such that that of a product
            // is g ^ h: each irrep that is not a product of the previous
            // ones gets a bit of its own
            const core::SymmetryData* symmetry =
                use_symmetry ? system.scf_symmetry.get() : nullptr;
            std::vector<std::size_t> mo_irreps(m, 0);
            std::size_t no_irreps = 1;
            if (symmetry) {
                std::vector<std::size_t> x = symmetry->orbital_irreps(C);
                if (x.size() != m)
                    symmetry = nullptr;
                else
                    mo_irreps = std::move(x);
            }
            use_symmetry = symmetry;
            boost::mpi::broadcast(comm, use_symmetry, 0);
            if (use_symmetry) {
                require_in_all(comm,
                               symmetry,
                               "the processes have different symmetry data");
                boost::mpi::broadcast(comm, mo_irreps.data(), int(m), 0);
                no_irreps = symmetry->no_irreps();
                orbitals.symmetry = symmetry;
                orbitals.irreps.assign(1, 0);
                for (std::size_t x = 1; x < no_irreps; ++x)
                    if (std::find(orbitals.irreps.begin(),
                                  orbitals.irreps.end(),
                                  x) == orbitals.irreps.end()) {
                        const std::size_t n = orbitals.irreps.size();
                        for (std::size_t g = 0; g < n; ++g)
                            orbitals.irreps.push_back(
                                symmetry->irrep_product(orbitals.irreps[g], x));
                    }
                for (std::size_t& x : mo_irreps)
                    x = std::find(
                            orbitals.irreps.begin(), orbitals.irreps.end(), x) -
                        orbitals.irreps.begin();
            } else {
                std::fill(mo_irreps.begin(), mo_irreps.end(), 0);
                orbitals.irreps.assign(1, 0);
            }

            std::vector<std::size_t> occ(no_irreps, 0), virt(no_irreps, 0);
            std::vector<std::size_t> order; // the MOs by irrep
            for (std::size_t g = 0; g < no_irreps; ++g) {
                const std::size_t first = order.size();
                for (std::size_t t = 0; t < m; ++t)
                    if (mo_irreps[t] == g) {
                        order.push_back(t);
                        ++(t < no_occ ? occ : virt)[g];
                    }
                Eigen::MatrixXd C_g(C.rows(), order.size() - first);
                for (std::size_t t = first; t < order.size(); ++t)
                    C_g.col(t - first) = C.col(order[t]);
                if (use_symmetry)
                    C_g = (symmetry->so_basis(orbitals.irreps[g]).transpose() *
                           C_g)
                              .eval();
                orbitals.C.push_back(std::move(C_g));
            }
            orbitals.occupied = Range(std::move(occ));
            orbitals.virtuals = Range(std::move(virt));

            orbitals.e_occupied.resize(no_occ);
            orbitals.e_virtual.resize(m - no_occ);
            std::size_t i = 0, a = 0;
            for (const std::size_t t : order)
                if (t < no_occ)
                    orbitals.e_occupied(i++) = e(t);
                else
                    orbitals.e_virtual(a++) = e(t);
            return orbitals;
        }

        void log_irreps(const Orbitals& orbitals, const std::string& name)
        {
            if (!orbitals.symmetry)
                return;
            io::Logger& log = io::Log::instance();
            io::Log::Section section(name);
            for (std::size_t g = 0; g < orbitals.no_irreps(); ++g) {
                log.write(io::Logger::NORMAL,
                          "irrep",
                          orbitals.symmetry->irrep_label(orbitals.irreps[g]));
                log.write(io::Logger::NORMAL,
                          "no_occupied",
                          orbitals.occupied.size(g));
                log.write(io::Logger::NORMAL,
                          "no_virtual",
                          orbitals.virtuals.size(g));
            }
        }

        SymmetryOrbitals::SymmetryOrbitals(std::size_t n) :
            m_parts(n), m_offsets({0, n})
        {
            for (std::size_t p = 0; p < n; ++p)
                m_parts[p].push_back({0, p, 1});
        }

        SymmetryOrbitals::SymmetryOrbitals(
            const std::vector<Eigen::SparseMatrix<double>>& so_basis,
            const std::vector<std::size_t>& irreps) :
            m_parts(so_basis.front().rows()), m_offsets(1, 0)
        {
            for (const std::size_t x : irreps)
                add_irrep(so_basis[x]);
        }

        SymmetryOrbitals::SymmetryOrbitals(const Orbitals& orbitals,
                                           std::size_t n) :
            SymmetryOrbitals(orbitals.symmetry ? 0 : n)
        {
            if (!orbitals.symmetry)
                return;
            m_parts.resize(n);
            m_offsets.assign(1, 0);
            for (const std::size_t x : orbitals.irreps)
                add_irrep(orbitals.symmetry->so_basis(x));
        }

        void SymmetryOrbitals::add_irrep(const Eigen::SparseMatrix<double>& U)
        {
            const std::size_t g = no_irreps();
            for (Eigen::Index s = 0; s < U.outerSize(); ++s)
                for (Eigen::SparseMatrix<double>::InnerIterator it(U, s); it;
                     ++it)
                    m_parts[it.row()].push_back(
                        {g, std::size_t(s), it.value()});
            m_offsets.push_back(m_offsets.back() + U.cols());
        }

        void
        SymmetryOrbitals::transform(const Eigen::Ref<const Eigen::MatrixXd>& X,
                                    Eigen::MatrixXd& Y) const
        {
            Y.setZero(X.rows(), m_offsets.back());
            for (std::size_t p = 0; p < m_parts.size(); ++p)
                for (const Part& x : m_parts[p])
                    Y.col(m_offsets[x.irrep] + x.so) += x.c * X.col(p);
        }

        Eigen::MatrixXd occupied_in_aos(const Orbitals& orbitals,
                                        const SymmetryOrbitals& sos)
        {
            const Range& occ = orbitals.occupied;
            Eigen::MatrixXd C =
                Eigen::MatrixXd::Zero(sos.no_functions(), occ.total());
            for (std::size_t p = 0; p < sos.no_functions(); ++p)
                for (const SymmetryOrbitals::Part& x : sos.parts(p))
                    C.row(p).segment(occ.offset(x.irrep), occ.size(x.irrep)) =
                        x.c *
                        orbitals.C[x.irrep].row(x.so).head(occ.size(x.irrep));
            return C;
        }
    }
}
