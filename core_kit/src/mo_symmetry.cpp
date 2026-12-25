/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/mo_symmetry.hpp"
#include "core_kit/ao_symmetry.hpp"
#include "io_kit/io_kit.hpp"

#include <boost/algorithm/string.hpp>
#include <cmath>
#include <map>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {
    Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> irrep_product(const Eigen::MatrixXd& rct,
                             const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
                             const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& ss,
                             std::size_t mo)
    {
        Eigen::VectorXd characters = Eigen::VectorXd::Zero(rct.cols());
        for (unsigned g = 0; g < rct.cols(); ++g)
            for (unsigned irrep = 0; irrep < rct.rows(); ++irrep)
                characters(g) += rct(mo, g) * rct(irrep, g) * ss(irrep);

        const unsigned order = cc_sizes.sum();
        Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> decomposed = Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>::Zero(rct.rows());

        for (unsigned row = 0; row < rct.rows(); ++row) {
            double result = 0;

            for (unsigned g = 0; g < rct.cols(); ++g)
                result += characters(g) * rct(row, g) * cc_sizes(g);
            result /= order;
            decomposed(row) = static_cast<unsigned>(std::round(result));
        }

        return decomposed;
    }
}

namespace niedoida {
    namespace core {
        Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> mo_degeneracy(const core::System& system,
                                 const Eigen::VectorXd& energies,
                                 const double eps)
        {
            const Eigen::Index n = energies.size();
            const Eigen::VectorXd delta = n > 1
                ? Eigen::VectorXd(energies.tail(n - 1) - energies.head(n - 1))
                : Eigen::VectorXd();

            Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> degeneracy = Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>::Ones(1);
            // an occupied orbital may be above the first virtual one, so the
            // energies need not ascend
            for (unsigned i = 0; i < delta.rows(); ++i)
                if (std::abs(delta(i)) < eps)
                    degeneracy(degeneracy.size() - 1) += 1;
                else {
                    degeneracy.conservativeResize(degeneracy.size() + 1);
                    degeneracy(degeneracy.size() - 1) = 1;
                }

            return degeneracy;
        }

        Eigen::MatrixXd symmetrize_mo(const core::System& system,
                                const Eigen::VectorXd& energies,
                                const Eigen::MatrixXd& C,
                                const double eps)
        {
            const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> degeneracy = mo_degeneracy(system, energies, eps);

            const Eigen::MatrixXd SC = *system.basis_set.overlap_matrix * C;
            const la::Tensor3 P = ao_projections(system);
            la::Tensor3 projected_C(P.dimensions());
            for (unsigned nu = 0; nu < P.dimension(2); ++nu)
                la::slice(projected_C, nu) = la::slice(P, nu) * C;

            Eigen::MatrixXd D = Eigen::MatrixXd::Zero(C.rows(), 0);

            for (unsigned i = 0, j = 0; j < degeneracy.rows();
                 i += degeneracy(j++)) {
                const unsigned da = degeneracy(j);
                for (unsigned nu = 0; nu < P.dimension(2); ++nu) {
                    const Eigen::MatrixXd prj =
                        la::slice(projected_C, nu).middleCols(i, da).transpose() *
                        SC.middleCols(i, da);

                    if (la::norm2(prj) < eps)
                        continue;

                    if (la::norm2(prj - Eigen::MatrixXd::Identity(prj.rows(), prj.cols())) < eps) {
                        D = la::join_rows(D, C.middleCols(i, da));
                        continue;
                    }

                    Eigen::VectorXd eval;
                    Eigen::MatrixXd evec;
                    la::eig_sym(eval, evec, prj);

                    std::vector<Eigen::Index> kept;
                    for (Eigen::Index k = 0; k < eval.size(); ++k)
                        if (eval(k) > 0.99)
                            kept.push_back(k);
                    D = la::join_rows(D, C.middleCols(i, da) * evec(Eigen::all, kept));
                }
            }

            if (C.rows() != D.rows() || C.cols() != D.cols()) {
                io::Log::instance().write(
                    io::Logger::TERSE,
                    "warning",
                    "failed to symmetrize molecular orbitals");

                D = C;
            }

            return D;
        }

        Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> mo_symmetry(const core::System& system, const Eigen::MatrixXd& C)
        {
            const la::Tensor3 P = ao_projections(system);

            const Eigen::MatrixXd SC = *system.basis_set.overlap_matrix * C;

            Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> irreps(C.cols());

            la::Tensor3 projected_C(P.dimensions());
            for (unsigned nu = 0; nu < P.dimension(2); ++nu)
                la::slice(projected_C, nu) = la::slice(P, nu) * C;

            for (unsigned i = 0; i < C.cols(); ++i) {
                irreps(i) = std::size_t(-1);
                for (unsigned nu = 0; nu < P.dimension(2); ++nu) {
                    if (std::abs((la::slice(projected_C, nu).col(i)).dot(SC.col(i))) > 0.99) {
                        irreps(i) = nu;
                        break;
                    }
                }
            }

            return irreps;
        }

        std::vector<std::string> mo_symmetry_labels(const core::System& system,
                                                    const Eigen::MatrixXd& C)
        {
            const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> irreps = mo_symmetry(system, C);
            std::vector<std::string> labels(irreps.size(), "?");

            for (unsigned i = 0; i < C.cols(); ++i) {
                if (irreps(i) != std::size_t(-1))
                    labels[i] = system.symmetry_info->finite_symmetry_group()
                                    .real_character_labels()[irreps(i)];
                labels[i] = std::to_string(i + 1) + " - " + labels[i];
            }

            for (std::string& l : labels)
                boost::algorithm::to_lower(l);

            return labels;
        }

        std::size_t state_symmetry(const Eigen::MatrixXd& rct,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
                                   const Eigen::VectorXd& occ,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& degeneracy,
                                   const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& mo_symmetry)
        {
            Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> ss = Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>::Zero(rct.rows());
            ss(0) = 1;

            for (unsigned i = 0, j = 0; j < degeneracy.rows(); i += degeneracy(j++)) {
                const unsigned d = degeneracy(j);
                const unsigned n =
                        static_cast<unsigned>(std::round(occ.segment(i, d).sum()));

                // an excited configuration can leave a level empty below
                // an occupied one, so empty levels are skipped, not ends
                if (n == 0)
                    continue;

                for (unsigned k = 0; k < d; ++k)
                    if (mo_symmetry(i + k) == std::size_t(-1))
                        return -1;

                if (n == 2 * d)
                    continue;

                for (unsigned k = 0; k < d; ++k)
                    if (static_cast<unsigned>(std::round(occ(i + k))) != 2)
                        ss = irrep_product(rct, cc_sizes, ss, mo_symmetry(i + k));
            }

            if (ss.sum() > 1)
                return -1;
            for (Eigen::Index k = 0; k < ss.size(); ++k)
                if (ss(k) != 0)
                    return k;
            return -1;
        }

        std::size_t state_symmetry(
            const Eigen::MatrixXd& rct,
            const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& cc_sizes,
            const std::array<Eigen::VectorXd, 2>& occ,
            const std::array<Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>, 2>& degeneracy,
            const std::array<Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>, 2>& mo_symmetry)
        {
            Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> ss =
                Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>::Zero(rct.rows());
            ss(0) = 1;

            // filled degenerate levels per irrep, both spins together: a
            // filled level of one spin transforms as the antisymmetric
            // power of its irrep, a one-dimensional irrep whose square is
            // totally symmetric, so the levels cancel in pairs
            std::map<std::size_t, unsigned> filled;

            for (int s = 0; s < 2; ++s)
                for (unsigned i = 0, j = 0; j < degeneracy[s].rows();
                     i += degeneracy[s](j++)) {
                    const unsigned d = degeneracy[s](j);
                    const unsigned n = static_cast<unsigned>(
                        std::round(occ[s].segment(i, d).sum()));

                    if (n == 0)
                        continue;

                    for (unsigned k = 0; k < d; ++k)
                        if (mo_symmetry[s](i + k) == std::size_t(-1))
                            return -1;

                    if (d > 1 && n == d) {
                        filled[mo_symmetry[s](i)] += 1;
                        continue;
                    }

                    for (unsigned k = 0; k < d; ++k)
                        if (static_cast<unsigned>(std::round(occ[s](i + k))) == 1)
                            ss = irrep_product(
                                rct, cc_sizes, ss, mo_symmetry[s](i + k));
                }

            for (const auto& [irrep, count] : filled)
                if (count % 2 != 0)
                    return -1;

            if (ss.sum() > 1)
                return -1;
            for (Eigen::Index k = 0; k < ss.size(); ++k)
                if (ss(k) != 0)
                    return k;
            return -1;
        }
    }
}
