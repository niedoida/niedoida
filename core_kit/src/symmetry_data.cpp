/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/symmetry_data.hpp"

#include "core_kit/ao_symmetry.hpp"
#include "core_kit/basis_set_info.hpp"
#include "core_kit/system.hpp"
#include "io_kit/log.hpp"

#include <boost/mpi/collectives.hpp>
#include <boost/mpi/operations.hpp>

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace niedoida {
    namespace core {
        namespace {
            // the diagonal of g, if g is diagonal with entries +-1
            bool diagonal_signs(const Eigen::MatrixXd& g, Eigen::Vector3i& s)
            {
                const double tol = 1e-8;
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        if (i != j && std::abs(g(i, j)) > tol)
                            return false;
                for (int i = 0; i < 3; ++i) {
                    if (std::abs(std::abs(g(i, i)) - 1) > tol)
                        return false;
                    s(i) = g(i, i) > 0 ? 1 : -1;
                }
                return true;
            }

            // the name of a group of diagonal matrices with these diagonals
            std::string diagonal_group_name(const std::vector<Eigen::Vector3i>& signs)
            {
                unsigned no_reflections = 0, no_rotations = 0, no_inversions = 0;
                for (const Eigen::Vector3i& s : signs) {
                    const int no_minus = (s.array() < 0).count();
                    if (no_minus == 1)
                        no_reflections += 1;
                    else if (no_minus == 2)
                        no_rotations += 1;
                    else if (no_minus == 3)
                        no_inversions += 1;
                }
                switch (signs.size()) {
                case 1:
                    return "C1";
                case 2:
                    return no_inversions ? "Ci" : no_reflections ? "Cs" : "C2";
                case 4:
                    return no_inversions ? "C2h" : no_rotations == 3 ? "D2" : "C2v";
                case 8:
                    return "D2h";
                default:
                    throw std::logic_error("diagonal_group_name: not a group");
                }
            }
        }

        std::optional<BasisSetSymmetry>
        SymmetryData::basis_set_symmetry(const System& system, const BasisSet& basis_set) const
        {
            const std::vector<Eigen::MatrixXd>& elements =
                system.symmetry_info->finite_symmetry_group().elements();
            const std::vector<AtomicBasisSet*>& abs = basis_set.atomic_basis_sets();
            const std::size_t order = this->order();
            const std::size_t no_atoms = this->no_atoms();
            for (std::size_t h = 0; h < order; ++h)
                for (std::size_t a = 0; a < no_atoms; ++a)
                    if (!same_shells(*abs[a], *abs[m_atom_image[h][a]]))
                        return std::nullopt;

            // the images and signs
            BasisSetSymmetry s;
            const BasisSetInfo bsi(basis_set);
            const std::size_t no_aos = bsi.m_no_contractions;
            s.image.assign(order, std::vector<std::size_t>(no_aos));
            s.sign.assign(order, std::vector<int>(no_aos));
            for (std::size_t h = 0; h < order; ++h) {
                const Eigen::MatrixXd& g = elements[m_elements[h]];
                for (std::size_t a = 0; a < no_atoms; ++a) {
                    const Eigen::MatrixXd D = atomic_ao_rotation(*abs[a], g);
                    const std::size_t first_a = bsi.m_first_contraction_in_atom[a];
                    const std::size_t first_b =
                        bsi.m_first_contraction_in_atom[m_atom_image[h][a]];
                    for (Eigen::Index i = 0; i < D.rows(); ++i) {
                        if ((D.col(i).cwiseAbs().sum() - std::abs(D(i, i))) > 1e-8 ||
                            std::abs(std::abs(D(i, i)) - 1) > 1e-8)
                            throw std::logic_error(
                                "SymmetryData: a diagonal element does not act "
                                "on the AOs as a signed permutation");
                        s.image[h][first_a + i] = first_b + i;
                        s.sign[h][first_a + i] = D(i, i) > 0 ? 1 : -1;
                    }
                }
            }

            // the SOs: the AOs of the first atom of each orbit of atoms,
            // projected onto each irrep
            std::vector<std::vector<Eigen::Triplet<double>>> entries(order);
            std::vector<std::size_t> no_sos(order, 0);
            std::vector<bool> done(no_atoms, false);
            std::vector<double> c(no_aos, 0.0);
            for (std::size_t a = 0; a < no_atoms; ++a) {
                if (done[a])
                    continue;
                for (std::size_t h = 0; h < order; ++h)
                    done[m_atom_image[h][a]] = true;
                const std::size_t first_a = bsi.m_first_contraction_in_atom[a];
                for (std::size_t i = 0; i < bsi.m_no_contractions_in_atom[a]; ++i) {
                    const std::size_t mu = first_a + i;
                    for (std::size_t g = 0; g < order; ++g) {
                        for (std::size_t h = 0; h < order; ++h)
                            c[s.image[h][mu]] += m_characters(g, h) * s.sign[h][mu];
                        double norm2 = 0;
                        for (std::size_t h = 0; h < order; ++h) {
                            const std::size_t nu = s.image[h][mu];
                            norm2 += c[nu] * c[nu];
                            // count each image once
                            const double x = c[nu];
                            c[nu] = 0;
                            if (x != 0)
                                entries[g].emplace_back(nu, no_sos[g], x);
                        }
                        if (norm2 == 0)
                            continue;
                        const double scale = 1 / std::sqrt(norm2);
                        for (auto it = entries[g].rbegin();
                             it != entries[g].rend() && it->col() == Eigen::Index(no_sos[g]);
                             ++it)
                            *it = Eigen::Triplet<double>(it->row(), it->col(),
                                                         it->value() * scale);
                        no_sos[g] += 1;
                    }
                }
            }

            std::size_t total = 0;
            for (std::size_t g = 0; g < order; ++g) {
                Eigen::SparseMatrix<double> U(no_aos, no_sos[g]);
                U.setFromTriplets(entries[g].begin(), entries[g].end());
                U.makeCompressed();
                s.so_basis.push_back(std::move(U));
                total += no_sos[g];
            }
            if (total != no_aos)
                throw std::logic_error("SymmetryData: the SOs do not span the AOs");
            return s;
        }

        std::shared_ptr<const SymmetryData>
        SymmetryData::abelian(const System& system, std::string* why_not)
        {
            return create(system, Level::abelian, why_not);
        }

        std::shared_ptr<const SymmetryData>
        SymmetryData::create(const System& system, Level level, std::string* why_not)
        {
            const auto refuse = [why_not](const std::string& why) {
                if (why_not)
                    *why_not = why;
                return std::shared_ptr<const SymmetryData>();
            };

            if (!system.symmetry_info)
                return refuse("no symmetry information");
            if (dynamic_cast<const symmetry::NoneSymmetryInfo*>(
                    system.symmetry_info.get()))
                return refuse("the molecule is kept in the input frame");
            if (!system.ext_chrgs.empty())
                return refuse("external charges are present");
            if (system.uniform_electric_field.size() != 0 &&
                system.uniform_electric_field.cwiseAbs().maxCoeff() != 0)
                return refuse("a uniform electric field is present");

            const symmetry::FiniteSymmetryGroup& fsg =
                system.symmetry_info->finite_symmetry_group();
            const std::vector<Eigen::MatrixXd>& elements = fsg.elements();
            const std::vector<std::vector<unsigned>>& perm_rep =
                system.symmetry_info->perm_rep();
            const std::size_t no_atoms = system.atoms.size();

            std::shared_ptr<SymmetryData> d(new SymmetryData);
            d->m_full_group_name = system.symmetry_info->symmetry_group().name();

            // the diagonal elements, the identity first
            for (std::size_t e = 0; e < elements.size(); ++e) {
                Eigen::Vector3i s;
                if (!diagonal_signs(elements[e], s))
                    continue;
                if (s == Eigen::Vector3i::Ones()) {
                    d->m_elements.insert(d->m_elements.begin(), e);
                    d->m_signs.insert(d->m_signs.begin(), s);
                } else {
                    d->m_elements.push_back(e);
                    d->m_signs.push_back(s);
                }
            }
            if (d->m_signs.empty() || d->m_signs.front() != Eigen::Vector3i::Ones())
                throw std::logic_error("SymmetryData: no identity in the point group");
            if (d->m_signs.size() == 1)
                return refuse("no element of " + d->m_full_group_name +
                              " besides E is diagonal in the standard frame");
            d->m_group_name = diagonal_group_name(d->m_signs);

            if (perm_rep.size() != elements.size())
                throw std::logic_error("SymmetryData: the permutation "
                                       "representation does not match the group");

            const std::size_t order = d->m_signs.size();
            const std::vector<AtomicBasisSet*>& abs =
                system.basis_set.atomic_basis_sets();

            d->m_atom_image.assign(order, std::vector<std::size_t>(no_atoms));
            for (std::size_t h = 0; h < order; ++h)
                for (std::size_t a = 0; a < no_atoms; ++a) {
                    const std::size_t b = perm_rep[d->m_elements[h]][a];
                    d->m_atom_image[h][a] = b;
                    if (!same_shells(*abs[a], *abs[b]))
                        return refuse("atoms " + std::to_string(a + 1) + " and " +
                                      std::to_string(b + 1) +
                                      " are related by symmetry but have "
                                      "different basis sets");
                }

            // the irreps: the distinct parities of x^a y^b z^c on H
            static const char* const labels[] = {"1", "x", "y", "z", "xy", "xz", "yz", "xyz"};
            static const int powers[][3] = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1},
                                            {1, 1, 0}, {1, 0, 1}, {0, 1, 1}, {1, 1, 1}};
            std::vector<Eigen::VectorXi> characters;
            for (unsigned f = 0; f < 8; ++f) {
                Eigen::VectorXi chi(order);
                for (std::size_t h = 0; h < order; ++h) {
                    int c = 1;
                    for (int i = 0; i < 3; ++i)
                        if (powers[f][i])
                            c *= d->m_signs[h](i);
                    chi(h) = c;
                }
                if (std::find(characters.begin(), characters.end(), chi) ==
                    characters.end()) {
                    characters.push_back(chi);
                    d->m_irrep_labels.push_back(labels[f]);
                }
            }
            if (characters.size() != order)
                throw std::logic_error("SymmetryData: wrong number of irreps");
            d->m_characters.resize(order, order);
            for (std::size_t g = 0; g < order; ++g)
                d->m_characters.row(g) = characters[g].transpose();
            d->m_irrep_products.resize(order, order);
            for (std::size_t a = 0; a < order; ++a)
                for (std::size_t b = 0; b < order; ++b) {
                    const Eigen::VectorXi chi = characters[a].cwiseProduct(characters[b]);
                    d->m_irrep_products(a, b) =
                        std::find(characters.begin(), characters.end(), chi) -
                        characters.begin();
                }

            d->m_aos = *d->basis_set_symmetry(system, system.basis_set);

            d->m_subgroup =
                std::make_shared<AOGroupAction>(system, d->m_elements, d->m_group_name);

            if (level != Level::full || elements.size() == order)
                return d;

            // G, if the atoms it relates have the same shells
            for (std::size_t e = 0; e < elements.size(); ++e)
                for (std::size_t a = 0; a < no_atoms; ++a) {
                    const std::size_t b = perm_rep[e][a];
                    if (!same_shells(*abs[a], *abs[b])) {
                        d->m_why_no_full_group =
                            "atoms " + std::to_string(a + 1) + " and " +
                            std::to_string(b + 1) + " are related by " +
                            fsg.name() + " but have different basis sets";
                        return d;
                    }
                }
            std::vector<std::size_t> all(elements.size());
            for (std::size_t e = 0; e < all.size(); ++e)
                all[e] = e;
            d->m_full_group = std::make_shared<AOGroupAction>(
                system, all, fsg.name(), d->m_subgroup);

            return d;
        }

        Eigen::MatrixXd SymmetryData::apply(std::size_t h, const Eigen::MatrixXd& A) const
        {
            assert(std::size_t(A.rows()) == no_aos());
            assert(std::size_t(A.cols()) == no_aos());
            const std::vector<std::size_t>& img = m_aos.image[h];
            const std::vector<int>& s = m_aos.sign[h];
            const std::size_t n = no_aos();
            Eigen::MatrixXd B(n, n);
            for (std::size_t nu = 0; nu < n; ++nu)
                for (std::size_t mu = 0; mu < n; ++mu)
                    B(img[mu], img[nu]) = s[mu] * s[nu] * A(mu, nu);
            return B;
        }

        Eigen::MatrixXd SymmetryData::symmetrize(const Eigen::MatrixXd& A) const
        {
            Eigen::MatrixXd B = A;
            for (std::size_t h = 1; h < order(); ++h)
                B += apply(h, A);
            return B / double(order());
        }

        double SymmetryData::asymmetry(const Eigen::MatrixXd& A) const
        {
            assert(std::size_t(A.rows()) == no_aos());
            assert(std::size_t(A.cols()) == no_aos());
            const std::size_t n = no_aos();
            double max = 0;
            for (std::size_t h = 1; h < order(); ++h) {
                const std::vector<std::size_t>& img = m_aos.image[h];
                const std::vector<int>& s = m_aos.sign[h];
                for (std::size_t nu = 0; nu < n; ++nu)
                    for (std::size_t mu = 0; mu < n; ++mu)
                        max = std::max(max, std::abs(s[mu] * s[nu] * A(mu, nu) -
                                                     A(img[mu], img[nu])));
            }
            return max;
        }

        bool SymmetryData::is_invariant(const Eigen::MatrixXd& A, double tol) const
        {
            const double scale = A.size() ? std::max(1.0, A.cwiseAbs().maxCoeff()) : 1.0;
            return asymmetry(A) <= tol * scale;
        }

        Eigen::MatrixXd SymmetryData::project(std::size_t irrep,
                                              const Eigen::MatrixXd& A) const
        {
            assert(std::size_t(A.rows()) == no_aos());
            assert(std::size_t(A.cols()) == no_aos());
            const std::size_t n = no_aos();
            Eigen::MatrixXd B = A;
            for (std::size_t h = 1; h < order(); ++h) {
                const std::vector<std::size_t>& img = m_aos.image[h];
                const std::vector<int>& s = m_aos.sign[h];
                for (std::size_t nu = 0; nu < n; ++nu) {
                    // h is its own inverse
                    const double* a = A.col(img[nu]).data();
                    double* b = B.col(nu).data();
                    const int chi_nu = m_characters(irrep, h) * s[nu];
                    for (std::size_t mu = 0; mu < n; ++mu)
                        b[mu] += chi_nu * s[mu] * a[img[mu]];
                }
            }
            return B / double(order());
        }

        std::optional<std::size_t> SymmetryData::common_irrep(
            std::initializer_list<const Eigen::MatrixXd*> matrices, double tol) const
        {
            const auto skipped = [](const Eigen::MatrixXd* A) {
                return !A || A->size() == 0;
            };

            // the characters are read off the largest element
            const Eigen::MatrixXd* largest = nullptr;
            double max = 0;
            Eigen::Index row = 0, col = 0;
            for (const Eigen::MatrixXd* A : matrices) {
                if (skipped(A))
                    continue;
                Eigen::Index i, j;
                const double m = A->cwiseAbs().maxCoeff(&i, &j);
                if (m > max) {
                    largest = A;
                    max = m;
                    row = i;
                    col = j;
                }
            }
            if (!largest)
                return 0;

            Eigen::RowVectorXi chi = Eigen::RowVectorXi::Ones(order());
            for (std::size_t h = 1; h < order(); ++h) {
                const double image =
                    m_aos.sign[h][row] * m_aos.sign[h][col] *
                    (*largest)(m_aos.image[h][row], m_aos.image[h][col]);
                chi(h) = (image > 0) == ((*largest)(row, col) > 0) ? 1 : -1;
            }
            std::size_t irrep = 0;
            while (irrep < no_irreps() && m_characters.row(irrep) != chi)
                ++irrep;
            if (irrep == no_irreps())
                return std::nullopt;

            const std::size_t n = no_aos();
            for (const Eigen::MatrixXd* A : matrices) {
                if (skipped(A))
                    continue;
                assert(std::size_t(A->rows()) == n && std::size_t(A->cols()) == n);
                for (std::size_t h = 1; h < order(); ++h) {
                    const std::vector<std::size_t>& img = m_aos.image[h];
                    const std::vector<int>& s = m_aos.sign[h];
                    for (std::size_t nu = 0; nu < n; ++nu) {
                        const int chi_nu = chi(h) * s[nu];
                        for (std::size_t mu = 0; mu < n; ++mu)
                            if (std::abs(chi_nu * s[mu] * (*A)(img[mu], img[nu]) -
                                         (*A)(mu, nu)) > tol * max)
                                return std::nullopt;
                    }
                }
            }
            return irrep;
        }

        std::vector<std::size_t> SymmetryData::orbital_irreps(const Eigen::MatrixXd& C,
                                                              double tol) const
        {
            assert(std::size_t(C.rows()) == no_aos());
            std::vector<std::size_t> irreps;
            irreps.reserve(C.cols());
            for (Eigen::Index i = 0; i < C.cols(); ++i) {
                Eigen::Index row;
                const double max = C.col(i).cwiseAbs().maxCoeff(&row);
                Eigen::RowVectorXi chi = Eigen::RowVectorXi::Ones(order());
                for (std::size_t h = 1; h < order(); ++h) {
                    const std::vector<std::size_t>& img = m_aos.image[h];
                    const std::vector<int>& s = m_aos.sign[h];
                    chi(h) = (s[row] * C(img[row], i) > 0) == (C(row, i) > 0) ? 1 : -1;
                    for (std::size_t mu = 0; mu < no_aos(); ++mu)
                        if (std::abs(chi(h) * s[mu] * C(img[mu], i) - C(mu, i)) >
                            tol * max)
                            return {};
                }
                std::size_t irrep = 0;
                while (irrep < no_irreps() && m_characters.row(irrep) != chi)
                    ++irrep;
                if (irrep == no_irreps())
                    return {};
                irreps.push_back(irrep);
            }
            return irreps;
        }

        std::vector<std::size_t>
        agreed_irreps(const std::vector<std::optional<std::size_t>>& irreps,
                      const boost::mpi::communicator& comm)
        {
            const int n = int(irreps.size());
            if (n == 0)
                return {};
            // -1 where there is none; the largest of the irreps and of their
            // negatives are those of every process if they agree
            std::vector<int> local(2 * n), max(2 * n);
            for (int i = 0; i < n; ++i) {
                local[i] = irreps[i] ? int(*irreps[i]) : -1;
                local[n + i] = -local[i];
            }
            boost::mpi::all_reduce(comm, local.data(), 2 * n, max.data(),
                                   boost::mpi::maximum<int>());
            std::vector<std::size_t> agreed(irreps.size());
            for (int i = 0; i < n; ++i) {
                if (max[i] < 0 || max[n + i] != -max[i])
                    return {};
                agreed[i] = std::size_t(max[i]);
            }
            return agreed;
        }

        namespace {
            // the largest asymmetries of the densities, relative to their
            // largest elements: [0] under H and transposition, [1] under
            // the generators of G beyond H (0 without G)
            std::array<double, 2>
            asymmetries(const SymmetryData& symmetry,
                        const std::vector<const Eigen::MatrixXd*>& densities)
            {
                std::array<double, 2> max{0, 0};
                std::vector<const Eigen::MatrixXd*> seen;
                for (const Eigen::MatrixXd* P : densities) {
                    if (!P || P->size() == 0)
                        continue;
                    // the beta matrices of a closed shell are the alpha ones
                    if (std::any_of(seen.begin(), seen.end(),
                                    [P](const Eigen::MatrixXd* Q) {
                                        return Q->rows() == P->rows() &&
                                               Q->cols() == P->cols() && *Q == *P;
                                    }))
                        continue;
                    seen.push_back(P);
                    const double scale = std::max(1.0, P->cwiseAbs().maxCoeff());
                    max[0] = std::max({max[0],
                                       symmetry.subgroup().asymmetry(*P) / scale,
                                       (*P - P->transpose()).cwiseAbs().maxCoeff() / scale});
                    if (symmetry.full_group())
                        max[1] = std::max(max[1],
                                          symmetry.full_group()->generator_asymmetry(*P) /
                                              scale);
                }
                return max;
            }

            // the largest over the processes, whose matrices may differ in the
            // last bits, so that all of them make the same choice
            std::array<double, 2>
            asymmetries(const SymmetryData& symmetry,
                        const std::vector<const Eigen::MatrixXd*>& densities,
                        const boost::mpi::communicator& comm)
            {
                const std::array<double, 2> local = asymmetries(symmetry, densities);
                std::array<double, 2> max;
                boost::mpi::all_reduce(comm, local.data(), 2, max.data(),
                                       boost::mpi::maximum<double>());
                return max;
            }

            Reduction reduction(const SymmetryData& symmetry,
                                const std::array<double, 2>& max,
                                double tol)
            {
                if (max[0] > tol)
                    return Reduction::none;
                if (symmetry.full_group() && max[1] <= tol)
                    return Reduction::full;
                return Reduction::subgroup;
            }
        }

        Reduction choose_reduction(const SymmetryData* symmetry,
                                   std::initializer_list<const Eigen::MatrixXd*> densities,
                                   const boost::mpi::communicator& comm,
                                   double tol)
        {
            if (!symmetry)
                return Reduction::none;
            return reduction(*symmetry, asymmetries(*symmetry, densities, comm), tol);
        }

        Reduction restore_symmetry(const SymmetryData* symmetry,
                                   std::initializer_list<Eigen::MatrixXd*> densities,
                                   const boost::mpi::communicator& comm,
                                   double tol)
        {
            if (!symmetry)
                return Reduction::none;
            const std::array<double, 2> max =
                asymmetries(*symmetry, {densities.begin(), densities.end()}, comm);
            io::Log::instance().write(io::Logger::VERBOSE,
                                      "asymmetry of the density",
                                      std::max(max[0], max[1]),
                                      "%.1e");
            const Reduction r = reduction(*symmetry, max, tol);
            if (const AOGroupAction* group = reduction_group(symmetry, r))
                for (Eigen::MatrixXd* P : densities) {
                    const Eigen::MatrixXd S = group->symmetrize(*P);
                    *P = 0.5 * (S + S.transpose());
                }
            return r;
        }

        const AOGroupAction* reduction_group(const SymmetryData* symmetry, Reduction r)
        {
            switch (r) {
            case Reduction::full:
                return symmetry->full_group();
            case Reduction::subgroup:
                return &symmetry->subgroup();
            default:
                return nullptr;
            }
        }

        void symmetrize_xc(const SymmetryData* symmetry,
                           const Eigen::MatrixXd& P_alpha,
                           const Eigen::MatrixXd& P_beta,
                           Eigen::MatrixXd V[2])
        {
            if (!symmetry)
                return;
            const AOGroupAction* group = reduction_group(
                symmetry,
                reduction(*symmetry, asymmetries(*symmetry, {&P_alpha, &P_beta}), 1e-10));
            if (!group)
                return;
            const bool closed_shell = V[1] == V[0];
            V[0] = group->symmetrize(V[0]);
            V[1] = closed_shell ? V[0] : group->symmetrize(V[1]);
        }
    }
}
