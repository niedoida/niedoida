/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "td_kit/transition_densities.hpp"

#include "core_kit/symmetry_data.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <map>

namespace la = niedoida::la;

namespace {
    using namespace niedoida;

    // The elements of a density out of its irrep are not larger than this,
    // relative to the largest one.
    constexpr double irrep_tolerance = 1e-10;

    // The work for a block in multiplications. Those of the matrix products
    // count 1, and those done element by element elementwise_cost. With this
    // ratio the estimates follow the times measured on a processor with SSE
    // (Xeon X3460) within a fifth, for 100 to 260 functions, 20 to 100
    // occupied orbitals and 1 to 8 irreps; with AVX-512 the matrix products
    // gain more, which changes the choice only where the times are close.
    constexpr double elementwise_cost = 4;

    // The orbitals of the densities taken at a time, at the points of a
    // block, are at most about so many numbers, to stay in the cache.
    constexpr Eigen::Index max_chunk_size = 32 * 1024;
    constexpr Eigen::Index max_no_chunk_densities = 16;

    typedef Eigen::Map<Eigen::MatrixXd> MatrixMap;
    typedef Eigen::Map<const Eigen::MatrixXd> ConstMatrixMap;

    MatrixMap matrix(std::vector<double>& buffer, Eigen::Index r, Eigen::Index c)
    {
        if (buffer.size() < std::size_t(r * c))
            buffer.resize(std::size_t(r * c));
        return MatrixMap(buffer.data(), r, c);
    }

    // The transpose of the n x m matrix a, stored row by row
    void transpose(Eigen::Index n,
                   Eigen::Index m,
                   const double* NIEDOIDA_RESTRICT a,
                   double* NIEDOIDA_RESTRICT b,
                   Eigen::Index column_stride)
    {
        // a cache line of the result at a time
        constexpr Eigen::Index N = 8;
        Eigen::Index i = 0;
        for (; i + N <= n; i += N)
            for (Eigen::Index j = 0; j < m; ++j)
                for (Eigen::Index k = 0; k < N; ++k)
                    b[j * column_stride + i + k] = a[(i + k) * m + j];
        for (; i < n; ++i)
            for (Eigen::Index j = 0; j < m; ++j)
                b[j * column_stride + i] = a[i * m + j];
    }

    // y = sum_k c[k] x[k] or, with add, y += sum_k c[k] x[k], K vectors of n
    // elements
    template <int K>
    void combine(Eigen::Index n,
                 const double* c,
                 const double* const* x,
                 bool add,
                 double* NIEDOIDA_RESTRICT y)
    {
        std::array<double, K> d;
        std::array<const double*, K> v;
        std::copy_n(c, K, d.begin());
        std::copy_n(x, K, v.begin());
        const auto sum = [&](Eigen::Index p) {
            double r = 0;
            for (int k = 0; k < K; ++k)
                r += d[k] * v[k][p];
            return r;
        };
        if (add)
            for (Eigen::Index p = 0; p < n; ++p)
                y[p] += sum(p);
        else
            for (Eigen::Index p = 0; p < n; ++p)
                y[p] = sum(p);
    }

    // The loops over the n points of a block. Of f and a the values and the
    // three derivatives follow each other, n numbers each.

    // rho += f a
    void add_product(Eigen::Index n,
                     const double* NIEDOIDA_RESTRICT f,
                     const double* NIEDOIDA_RESTRICT a,
                     double* NIEDOIDA_RESTRICT rho)
    {
        for (Eigen::Index p = 0; p < n; ++p)
            rho[p] += f[p] * a[p];
    }

    // g += a grad f
    void add_first_gradient(Eigen::Index n,
                            const double* NIEDOIDA_RESTRICT f,
                            const double* NIEDOIDA_RESTRICT a,
                            double* NIEDOIDA_RESTRICT g)
    {
        for (Eigen::Index p = 0; p < n; ++p) {
            g[p] += f[p + n] * a[p];
            g[p + n] += f[p + 2 * n] * a[p];
            g[p + 2 * n] += f[p + 3 * n] * a[p];
        }
    }

    // rho += f a, g += grad (f a)
    void add_product_and_gradient(Eigen::Index n,
                                  const double* NIEDOIDA_RESTRICT f,
                                  const double* NIEDOIDA_RESTRICT a,
                                  double* NIEDOIDA_RESTRICT rho,
                                  double* NIEDOIDA_RESTRICT g)
    {
        for (Eigen::Index p = 0; p < n; ++p) {
            rho[p] += f[p] * a[p];
            g[p] += f[p + n] * a[p] + f[p] * a[p + n];
            g[p + n] += f[p + 2 * n] * a[p] + f[p] * a[p + 2 * n];
            g[p + 2 * n] += f[p + 3 * n] * a[p] + f[p] * a[p + 3 * n];
        }
    }

    // tau += grad f . grad a
    void add_gradient_product(Eigen::Index n,
                              const double* NIEDOIDA_RESTRICT f,
                              const double* NIEDOIDA_RESTRICT a,
                              double* NIEDOIDA_RESTRICT tau)
    {
        for (Eigen::Index p = 0; p < n; ++p)
            tau[p] += f[p + n] * a[p + n] + f[p + 2 * n] * a[p + 2 * n] +
                      f[p + 3 * n] * a[p + 3 * n];
    }

    // b = v f
    void multiply(Eigen::Index n,
                  const double* NIEDOIDA_RESTRICT f,
                  const double* NIEDOIDA_RESTRICT v,
                  double* NIEDOIDA_RESTRICT b)
    {
        for (Eigen::Index p = 0; p < n; ++p)
            b[p] = v[p] * f[p];
    }

    // b = u . grad f
    void multiply_gradient(Eigen::Index n,
                           const double* NIEDOIDA_RESTRICT f,
                           const double* NIEDOIDA_RESTRICT u,
                           double* NIEDOIDA_RESTRICT b)
    {
        for (Eigen::Index p = 0; p < n; ++p)
            b[p] = u[p] * f[p + n] + u[p + n] * f[p + 2 * n] +
                   u[p + 2 * n] * f[p + 3 * n];
    }

    // b = v f + u . grad f
    void multiply_both(Eigen::Index n,
                       const double* NIEDOIDA_RESTRICT f,
                       const double* NIEDOIDA_RESTRICT v,
                       const double* NIEDOIDA_RESTRICT u,
                       double* NIEDOIDA_RESTRICT b)
    {
        for (Eigen::Index p = 0; p < n; ++p)
            b[p] = v[p] * f[p] + u[p] * f[p + n] + u[p + n] * f[p + 2 * n] +
                   u[p + 2 * n] * f[p + 3 * n];
    }

    // the three components of b = u f
    void multiply_vector(Eigen::Index n,
                         const double* NIEDOIDA_RESTRICT f,
                         const double* NIEDOIDA_RESTRICT u,
                         double* NIEDOIDA_RESTRICT b)
    {
        for (Eigen::Index p = 0; p < n; ++p) {
            b[p] = u[p] * f[p];
            b[p + n] = u[p + n] * f[p];
            b[p + 2 * n] = u[p + 2 * n] * f[p];
        }
    }

    // those of b += 1/2 t grad f
    void add_half_gradient(Eigen::Index n,
                           const double* NIEDOIDA_RESTRICT f,
                           const double* NIEDOIDA_RESTRICT t,
                           double* NIEDOIDA_RESTRICT b)
    {
        for (Eigen::Index p = 0; p < n; ++p) {
            b[p] += 0.5 * t[p] * f[p + n];
            b[p + n] += 0.5 * t[p] * f[p + 2 * n];
            b[p + 2 * n] += 0.5 * t[p] * f[p + 3 * n];
        }
    }
}

namespace niedoida {
    namespace td {
        TransitionDensities::TransitionDensities(
            const core::SymmetryData* symmetry,
            const std::vector<OrbitalSpaces>& orbitals,
            const std::vector<la::Tensor3>& X) :
            m_no_densities(std::size_t(X.front().dimension(2))),
            m_no_spins(orbitals.size()),
            m_spaces(orbitals),
            m_X(X)
        {
            assert(X.size() == orbitals.size());

            const Eigen::Index nd = Eigen::Index(m_no_densities);

            // The irreps of the orbitals of each spin and those of the
            // densities; without them there is a single irrep.
            std::vector<std::vector<std::size_t>> occ(m_no_spins);
            std::vector<std::vector<std::size_t>> virt(m_no_spins);
            std::vector<std::size_t> irreps(m_no_densities, 0);

            const auto find_irreps = [&]() {
                if (!symmetry)
                    return false;

                for (std::size_t s = 0; s < m_no_spins; ++s) {
                    occ[s] = symmetry->orbital_irreps(orbitals[s].occ);
                    virt[s] = symmetry->orbital_irreps(orbitals[s].virt);
                    if (Eigen::Index(occ[s].size()) != orbitals[s].occ.cols() ||
                        Eigen::Index(virt[s].size()) != orbitals[s].virt.cols())
                        return false;
                }

                for (Eigen::Index n = 0; n < nd; ++n) {
                    // the largest element of each irrep
                    std::vector<double> max(symmetry->no_irreps(), 0);
                    for (std::size_t s = 0; s < m_no_spins; ++s)
                        for (Eigen::Index a = 0; a < X[s].dimension(1); ++a)
                            for (Eigen::Index i = 0; i < X[s].dimension(0); ++i) {
                                double& m = max[symmetry->irrep_product(
                                    occ[s][std::size_t(i)],
                                    virt[s][std::size_t(a)])];
                                m = std::max(m, std::abs(X[s](i, a, n)));
                            }
                    const auto largest = std::max_element(max.begin(), max.end());
                    const double tolerance = irrep_tolerance * *largest;
                    if (std::count_if(max.begin(), max.end(), [&](double m) {
                            return m > tolerance;
                        }) > 1)
                        return false;
                    irreps[std::size_t(n)] = std::size_t(largest - max.begin());
                }

                return true;
            };

            if (find_irreps()) {
                for (std::size_t g = 0; g < symmetry->no_irreps(); ++g)
                    m_so_basis.push_back(&symmetry->so_basis(g));
            } else {
                for (std::size_t s = 0; s < m_no_spins; ++s) {
                    occ[s].assign(std::size_t(orbitals[s].occ.cols()), 0);
                    virt[s].assign(std::size_t(orbitals[s].virt.cols()), 0);
                }
                std::fill(irreps.begin(), irreps.end(), 0);
            }

            const std::size_t no_irreps = std::max<std::size_t>(m_so_basis.size(), 1);

            for (std::size_t s = 0; s < m_no_spins; ++s) {
                std::vector<Orbitals> o(no_irreps);
                for (std::size_t i = 0; i < occ[s].size(); ++i)
                    o[occ[s][i]].occ.push_back(Eigen::Index(i));
                for (std::size_t a = 0; a < virt[s].size(); ++a)
                    o[virt[s][a]].virt.push_back(Eigen::Index(a));

                for (std::size_t g = 0; g < no_irreps; ++g) {
                    const Eigen::MatrixXd C_occ =
                        orbitals[s].occ(Eigen::all, o[g].occ);
                    const Eigen::MatrixXd C_virt =
                        orbitals[s].virt(Eigen::all, o[g].virt);
                    // the SOs are orthonormal vectors
                    if (uses_symmetry()) {
                        o[g].C_occ = m_so_basis[g]->transpose() * C_occ;
                        o[g].C_virt = m_so_basis[g]->transpose() * C_virt;
                    } else {
                        o[g].C_occ = C_occ;
                        o[g].C_virt = C_virt;
                    }
                }

                m_orbitals.push_back(std::move(o));
            }

            std::map<std::size_t, std::vector<Eigen::Index>> densities;
            for (Eigen::Index n = 0; n < nd; ++n)
                densities[irreps[std::size_t(n)]].push_back(n);

            for (const auto& [irrep, d] : densities) {
                Group group;
                group.densities = d;

                for (std::size_t s = 0; s < m_no_spins; ++s)
                    for (std::size_t g = 0; g < no_irreps; ++g) {
                        const std::size_t v =
                            uses_symmetry() ? symmetry->irrep_product(g, irrep) : 0;
                        const Orbitals& o = m_orbitals[s][g];
                        const Orbitals& w = m_orbitals[s][v];
                        if (o.occ.empty() || w.virt.empty())
                            continue;

                        Block b{s, g, v, Eigen::Index(o.occ.size()), {}};
                        b.Y.resize(w.C_virt.rows(),
                                   b.no_occ * Eigen::Index(d.size()));
                        for (std::size_t k = 0; k < d.size(); ++k) {
                            const Eigen::MatrixXd x =
                                la::slice(m_X[s], d[k])(o.occ, w.virt);
                            b.Y.middleCols(Eigen::Index(k) * b.no_occ, b.no_occ) =
                                w.C_virt * x.transpose();
                        }
                        group.blocks.push_back(std::move(b));
                    }

                m_groups.push_back(std::move(group));
            }
        }

        la::Tensor3 TransitionDensities::matrices(std::size_t s) const
        {
            const OrbitalSpaces& o = m_spaces[s];
            const Eigen::Index n = o.occ.rows();
            la::Tensor3 dP(n, n, Eigen::Index(m_no_densities));
            for (Eigen::Index k = 0; k < dP.dimension(2); ++k) {
                const Eigen::MatrixXd p =
                    o.occ * la::slice(m_X[s], k) * o.virt.transpose();
                la::slice(dP, k) = p + p.transpose();
            }
            return dP;
        }

        TransitionDensities::Potentials TransitionDensities::zero_potentials() const
        {
            Potentials v(m_groups.size());
            for (std::size_t g = 0; g < m_groups.size(); ++g)
                for (const Block& b : m_groups[g].blocks)
                    v[g].push_back(
                        Eigen::MatrixXd::Zero(b.Y.rows(), b.Y.cols()));
            return v;
        }

        void TransitionDensities::add_potentials(const Potentials& potentials,
                                                 std::size_t s,
                                                 la::Tensor3& result) const
        {
            for (std::size_t g = 0; g < m_groups.size(); ++g) {
                const Group& group = m_groups[g];
                for (std::size_t i = 0; i < group.blocks.size(); ++i) {
                    const Block& b = group.blocks[i];
                    if (b.spin != s)
                        continue;
                    const Orbitals& o = m_orbitals[s][b.occ_irrep];
                    const Orbitals& w = m_orbitals[s][b.virt_irrep];
                    for (std::size_t k = 0; k < group.densities.size(); ++k)
                        la::slice(result, group.densities[k])(o.occ, w.virt) +=
                            potentials[g][i]
                                .middleCols(Eigen::Index(k) * b.no_occ, b.no_occ)
                                .transpose() *
                            w.C_virt;
                }
            }
        }

        void TransitionDensities::add_matrices(const la::Tensor3& matrices,
                                               std::size_t s,
                                               la::Tensor3& result) const
        {
            for (const Group& group : m_groups)
                for (const Eigen::Index k : group.densities) {
                    // the elements in all the irreps
                    const Eigen::MatrixXd V =
                        m_spaces[s].occ.transpose() *
                        la::symmatl(la::slice(matrices, k)) *
                        m_spaces[s].virt;
                    for (const Block& b : group.blocks)
                        if (b.spin == s)
                            for (const Eigen::Index a :
                                 m_orbitals[s][b.virt_irrep].virt)
                                for (const Eigen::Index i :
                                     m_orbitals[s][b.occ_irrep].occ)
                                    result(i, a, k) += V(i, a);
                }
        }

        TransitionDensityIntegrator::TransitionDensityIntegrator(
            const TransitionDensities& densities, unsigned order) :
            m_densities(densities),
            m_gga(order > 0),
            m_mgga(order > 1),
            m_no_components(order > 0 ? 4 : 1),
            m_potentials(densities.zero_potentials()),
            m_functions(densities.m_orbitals.front().size()),
            m_terms(m_functions.size()),
            m_first_term(m_functions.size()),
            m_used(m_functions.size(), 0),
            m_function_values(m_functions.size()),
            m_occ_values(densities.m_no_spins,
                         std::vector<Eigen::MatrixXd>(m_functions.size())),
            m_without_gradients(densities.m_groups.size()),
            m_position(std::size_t(densities.m_spaces.front().occ.rows()), -1)
        {
            for (const TransitionDensities::Group& g : densities.m_groups)
                for (const Block& b : g.blocks)
                    m_used[b.occ_irrep] = m_used[b.virt_irrep] = 1;
        }

        Eigen::Map<const Eigen::MatrixXd>
        TransitionDensityIntegrator::functions(std::size_t irrep) const
        {
            return {m_function_values[irrep],
                    m_no_components * m_no_points,
                    Eigen::Index(m_functions[irrep].size())};
        }

        bool TransitionDensityIntegrator::set_block(
            const grid::GridIntegralImplementation::BlockAOData& data)
        {
            const Eigen::Index nf =
                la::idx(data.no_contractions / data.no_points);
            const Eigen::Index nc = m_no_components;

            for (Eigen::Index f = 0; f < nf; ++f)
                m_position[data.indices[std::size_t(f)]] = f;

            // the SOs that have an AO in the block
            double no_terms = 0;
            for (std::size_t g = 0; g < m_functions.size(); ++g) {
                std::vector<Eigen::Index>& functions = m_functions[g];
                functions.clear();
                if (!m_used[g])
                    continue;

                if (!m_densities.uses_symmetry()) {
                    for (Eigen::Index f = 0; f < nf; ++f)
                        functions.push_back(
                            Eigen::Index(data.indices[std::size_t(f)]));
                    continue;
                }

                const Eigen::SparseMatrix<double>& so_basis =
                    *m_densities.m_so_basis[g];
                std::vector<Term>& terms = m_terms[g];
                std::vector<std::size_t>& first_term = m_first_term[g];
                terms.clear();
                first_term.assign(1, 0);
                for (Eigen::Index so = 0; so < so_basis.cols(); ++so) {
                    for (Eigen::SparseMatrix<double>::InnerIterator i(so_basis,
                                                                      so);
                         i;
                         ++i) {
                        const Eigen::Index f =
                            m_position[std::size_t(i.row())];
                        if (f >= 0)
                            terms.push_back({f, i.value()});
                    }
                    if (terms.size() > first_term.back()) {
                        functions.push_back(so);
                        first_term.push_back(terms.size());
                    }
                }
                no_terms += double(terms.size());
            }

            for (Eigen::Index f = 0; f < nf; ++f)
                m_position[data.indices[std::size_t(f)]] = -1;

            // The multiplications per point, see elementwise_cost: those of
            // the matrix products and of the products of the orbitals with
            // each other and with the potential, there and back.
            double cost =
                elementwise_cost * double(nc) * (double(nf) + no_terms);
            for (const std::vector<TransitionDensities::Orbitals>& s :
                 m_densities.m_orbitals)
                for (std::size_t g = 0; g < m_functions.size(); ++g)
                    cost += double(nc) * double(m_functions[g].size()) *
                            double(s[g].occ.size());

            for (std::size_t g = 0; g < m_densities.m_groups.size(); ++g) {
                const TransitionDensities::Group& group = m_densities.m_groups[g];
                double products = 0, no_occ = 0, no_functions = 0;
                for (const Block& b : group.blocks) {
                    const double n = double(m_functions[b.virt_irrep].size());
                    products += double(b.no_occ) * n;
                    no_occ += double(b.no_occ);
                    no_functions += n;
                }
                const double with_gradients =
                    2 * double(nc) * products +
                    elementwise_cost * (m_mgga ? 20 : m_gga ? 14 : 2) * no_occ;
                const double without_gradients =
                    4 * products +
                    elementwise_cost * (8 * no_occ + 6 * no_functions);
                m_without_gradients[g] =
                    m_gga && !m_mgga && without_gradients < with_gradients;
                cost += double(group.densities.size()) *
                        (m_without_gradients[g] ? without_gradients
                                                : with_gradients);
            }

            const double n = double(nf);
            const double cost_of_matrices =
                double(m_densities.m_no_densities * m_densities.m_no_spins) *
                ((m_mgga ? 8 : 2) * n * n +
                 elementwise_cost * double(2 * nc) * n);

            return cost <= cost_of_matrices;
        }

        void TransitionDensityIntegrator::set_points(
            const grid::GridIntegralImplementation::BlockAOData& data,
            Eigen::Index first,
            Eigen::Index n)
        {
            const Eigen::Index nf =
                la::idx(data.no_contractions / data.no_points);
            const Eigen::Index nc = m_no_components;

            m_no_points = n;

            // from a row per point to a column per function
            MatrixMap ao = matrix(m_ao_buffer, nc * n, nf);
            const double* const values[] = {data.values.get(),
                                            data.derivs_x.get(),
                                            data.derivs_y.get(),
                                            data.derivs_z.get()};
            for (Eigen::Index c = 0; c < nc; ++c)
                transpose(n,
                          nf,
                          values[c] + first * nf,
                          ao.data() + c * n,
                          ao.rows());

            if (!m_densities.uses_symmetry()) {
                m_function_values[0] = ao.data();
            } else {
                Eigen::Index no_functions = 0;
                for (const std::vector<Eigen::Index>& f : m_functions)
                    no_functions += Eigen::Index(f.size());
                MatrixMap so = matrix(m_so_buffer, nc * n, no_functions);

                Eigen::Index k = 0;
                for (std::size_t g = 0; g < m_functions.size(); ++g) {
                    m_function_values[g] = so.data() + k * so.rows();
                    for (std::size_t f = 0; f < m_functions[g].size(); ++f, ++k) {
                        double* const y = so.col(k).data();
                        const std::size_t begin = m_first_term[g][f];
                        const std::size_t end = m_first_term[g][f + 1];

                        // one or a few terms, those of the images of an AO
                        for (std::size_t t = begin; t < end;) {
                            const std::size_t no_terms =
                                end - t >= 4 ? 4 : end - t >= 2 ? 2 : 1;
                            double c[4];
                            const double* x[4];
                            for (std::size_t i = 0; i < no_terms; ++i) {
                                const Term& term = m_terms[g][t + i];
                                c[i] = term.coefficient;
                                x[i] = ao.col(term.function).data();
                            }

                            const bool add = t > begin;
                            if (no_terms == 4)
                                combine<4>(so.rows(), c, x, add, y);
                            else if (no_terms == 2)
                                combine<2>(so.rows(), c, x, add, y);
                            else
                                combine<1>(so.rows(), c, x, add, y);
                            t += no_terms;
                        }
                    }
                }
            }

            for (std::size_t s = 0; s < m_occ_values.size(); ++s)
                for (std::size_t g = 0; g < m_functions.size(); ++g) {
                    const TransitionDensities::Orbitals& o =
                        m_densities.m_orbitals[s][g];
                    if (m_used[g] && !o.occ.empty())
                        m_occ_values[s][g] =
                            functions(g) * o.C_occ(m_functions[g], Eigen::all);
                }
        }

        Eigen::Index TransitionDensityIntegrator::chunk_size(std::size_t g) const
        {
            Eigen::Index max = 1;
            for (const Block& b : m_densities.m_groups[g].blocks)
                max = std::max(
                    max,
                    m_without_gradients[g]
                        ? b.no_occ +
                              Eigen::Index(m_functions[b.virt_irrep].size())
                        : m_no_components * b.no_occ);

            return std::clamp<Eigen::Index>(
                max_chunk_size / (m_no_points * max), 1, max_no_chunk_densities);
        }

        void TransitionDensityIntegrator::densities(std::size_t g,
                                                    Eigen::Index first,
                                                    Eigen::Index n,
                                                    std::vector<PointDensity>& d)
        {
            const Eigen::Index np = m_no_points;
            const std::size_t no_spins = m_densities.m_no_spins;

            d.resize(std::size_t(n) * no_spins);
            for (PointDensity& x : d) {
                x.rho.setZero(np);
                x.grad.setZero(np, 3);
                x.tau.setZero(np);
            }

            for (const Block& b : m_densities.m_groups[g].blocks) {
                const std::vector<Eigen::Index>& functions =
                    m_functions[b.virt_irrep];
                const Eigen::Index nf = Eigen::Index(functions.size());
                const Eigen::Index no = b.no_occ;
                if (nf == 0)
                    continue;

                const auto chi = this->functions(b.virt_irrep);
                const Eigen::MatrixXd& phi = m_occ_values[b.spin][b.occ_irrep];

                MatrixMap Y = matrix(m_buffers[0], nf, no * n);
                Y = b.Y.middleCols(first * no, no * n)(functions, Eigen::all);

                if (!m_without_gradients[g]) {
                    // A_i and its gradient
                    MatrixMap A = matrix(m_buffers[1], chi.rows(), no * n);
                    A.noalias() = chi * Y;

                    for (Eigen::Index k = 0; k < n; ++k) {
                        PointDensity& x = d[std::size_t(k) * no_spins + b.spin];
                        for (Eigen::Index i = 0; i < no; ++i) {
                            const double* const f = phi.col(i).data();
                            const double* const a = A.col(k * no + i).data();
                            if (m_gga)
                                add_product_and_gradient(
                                    np, f, a, x.rho.data(), x.grad.data());
                            else
                                add_product(np, f, a, x.rho.data());
                            if (m_mgga)
                                add_gradient_product(np, f, a, x.tau.data());
                        }
                    }
                    continue;
                }

                // grad rho = 2 sum_i A_i grad phi_i + 2 sum_m W_m grad chi_m,
                // W_m = sum_i phi_i Y_mi
                MatrixMap A = matrix(m_buffers[1], np, no * n);
                A.noalias() = chi.topRows(np) * Y;

                for (Eigen::Index k = 0; k < n; ++k) {
                    PointDensity& x = d[std::size_t(k) * no_spins + b.spin];
                    for (Eigen::Index i = 0; i < no; ++i) {
                        const double* const f = phi.col(i).data();
                        const double* const a = A.col(k * no + i).data();
                        add_product(np, f, a, x.rho.data());
                        add_first_gradient(np, f, a, x.grad.data());
                    }
                }

                MatrixMap Yt = matrix(m_buffers[1], no, nf * n);
                for (Eigen::Index k = 0; k < n; ++k)
                    Yt.middleCols(k * nf, nf) =
                        Y.middleCols(k * no, no).transpose();
                MatrixMap W = matrix(m_buffers[2], np, nf * n);
                W.noalias() = phi.topRows(np) * Yt;

                for (Eigen::Index k = 0; k < n; ++k) {
                    PointDensity& x = d[std::size_t(k) * no_spins + b.spin];
                    for (Eigen::Index m = 0; m < nf; ++m)
                        add_first_gradient(np,
                                           chi.col(m).data(),
                                           W.col(k * nf + m).data(),
                                           x.grad.data());
                }
            }

            for (PointDensity& x : d) {
                x.rho *= 2;
                x.grad *= 2;
            }
        }

        void TransitionDensityIntegrator::add_potentials(
            std::size_t g,
            Eigen::Index first,
            Eigen::Index n,
            const std::vector<PointPotential>& p)
        {
            const Eigen::Index np = m_no_points;
            const std::size_t no_spins = m_densities.m_no_spins;
            const std::vector<Block>& blocks = m_densities.m_groups[g].blocks;

            for (std::size_t i_block = 0; i_block < blocks.size(); ++i_block) {
                const Block& b = blocks[i_block];
                const std::vector<Eigen::Index>& functions =
                    m_functions[b.virt_irrep];
                const Eigen::Index nf = Eigen::Index(functions.size());
                const Eigen::Index no = b.no_occ;
                if (nf == 0)
                    continue;

                const auto chi = this->functions(b.virt_irrep);
                const Eigen::MatrixXd& phi = m_occ_values[b.spin][b.occ_irrep];

                // V_mi = int chi_m (v phi_i + u . grad phi_i)
                //        + grad chi_m . (u phi_i + 1/2 t grad phi_i)
                MatrixMap V = matrix(m_buffers[0], nf, no * n);

                if (!m_without_gradients[g]) {
                    MatrixMap B = matrix(m_buffers[1], chi.rows(), no * n);

                    for (Eigen::Index k = 0; k < n; ++k) {
                        const PointPotential& x =
                            p[std::size_t(k) * no_spins + b.spin];
                        for (Eigen::Index i = 0; i < no; ++i) {
                            const double* const f = phi.col(i).data();
                            double* const o = B.col(k * no + i).data();
                            if (!m_gga) {
                                multiply(np, f, x.v.data(), o);
                                continue;
                            }
                            multiply_both(np, f, x.v.data(), x.u.data(), o);
                            multiply_vector(np, f, x.u.data(), o + np);
                            if (m_mgga)
                                add_half_gradient(np, f, x.t.data(), o + np);
                        }
                    }

                    V.noalias() = chi.transpose() * B;
                } else {
                    // the second term as int phi_i (u . grad chi_m)
                    MatrixMap B = matrix(m_buffers[1], np, no * n);
                    MatrixMap W = matrix(m_buffers[2], np, nf * n);

                    for (Eigen::Index k = 0; k < n; ++k) {
                        const PointPotential& x =
                            p[std::size_t(k) * no_spins + b.spin];
                        for (Eigen::Index i = 0; i < no; ++i)
                            multiply_both(np,
                                          phi.col(i).data(),
                                          x.v.data(),
                                          x.u.data(),
                                          B.col(k * no + i).data());
                        for (Eigen::Index m = 0; m < nf; ++m)
                            multiply_gradient(np,
                                              chi.col(m).data(),
                                              x.u.data(),
                                              W.col(k * nf + m).data());
                    }

                    V.noalias() = chi.topRows(np).transpose() * B;

                    MatrixMap Vt = matrix(m_buffers[1], no, nf * n);
                    Vt.noalias() = phi.topRows(np).transpose() * W;
                    for (Eigen::Index k = 0; k < n; ++k)
                        V.middleCols(k * no, no) +=
                            Vt.middleCols(k * nf, nf).transpose();
                }

                m_potentials[g][i_block]
                    .middleCols(first * no, no * n)(functions, Eigen::all) += V;
            }
        }
    }
}
