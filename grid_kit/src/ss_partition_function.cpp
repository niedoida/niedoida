/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "grid_kit/partition_function.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <numeric>

#include "io_kit/logger.hpp"
#include "misc_kit/misc_utils.hpp"

namespace {

    const static double a = 0.64;

    inline double z(const double mu)
    {
        const double mu_ = mu / a;
        const double mu_2 = mu_ * mu_;
        return mu_ * (35.0 - mu_2 * (35.0 - mu_2 * (21.0 - 5.0 * mu_2))) / 16.0;
    }

    // dz/dmu
    inline double dz(const double mu)
    {
        const double mu_ = mu / a;
        const double t = 1.0 - mu_ * mu_;
        return 35.0 / (16.0 * a) * t * t * t;
    }

    // The cell function w_k(r) = prod_i s(mu_ki) has the factors
    // s(mu_ki) = 1 for mu_ki <= -a and s(mu_ki) = 0 for mu_ki >= a,
    // mu_ki = (r_k - r_i) / R_ki, r_k = |r - R_k|.  Since
    // r_i >= R_ki - r_k, mu_ki <= 2 r_k / R_ki - 1, so the factors of the
    // neighbours i with R_ki >= 2 r_k / (1 - a) are all 1, and as the
    // neighbours of k are sorted by R_ki, the product can stop at the
    // first of them.  For the same reason, mu_kA >= 1 - 2 r_A / R_kA, so
    // w_k(r) = 0 for every atom k with R_kA >= 2 r_A / (1 - a), and the
    // normalization over the neighbours of A can stop at the first of
    // them.  Both cut-offs leave the weights as they are.
    inline bool beyond_cutoff(double r_k, double inv_R_ki)
    {
        return r_k * inv_R_ki <= 0.5 * (1 - a);
    }

    inline double diff_norm(const double* NIEDOIDA_RESTRICT const p,
                            const double* NIEDOIDA_RESTRICT const q)
    {
        const double dx = p[0] - q[0];
        const double dy = p[1] - q[1];
        const double dz = p[2] - q[2];

        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }
}

namespace niedoida {
    namespace grid {
        SSPartitionFunction::SSPartitionFunction(
            std::shared_ptr<const core::System> system) :
            _n(system->atoms.size()),
            _coords(new double[3 * _n]),
            _inv_distances(new double[_n * _n]),
            _neighbours(_n * _n)
        {
            double* const coords = _coords.get();

            for (std::size_t i = 0; i < _n; ++i)
                std::memcpy(coords + 3 * i,
                            system->atoms[i]->coords.data(),
                            3 * sizeof(double));

            Eigen::MatrixXd distances = Eigen::MatrixXd::Zero(_n, _n);

            double* const inv_distances = _inv_distances.get();

            for (std::size_t i = 0; i < _n; ++i) {
                for (std::size_t j = 0; j < i; ++j) {
                    const double d = diff_norm(coords + 3 * i, coords + 3 * j);
                    distances(i, j) = d;
                    distances(j, i) = d;
                    inv_distances[i * _n + j] = 1 / d;
                    inv_distances[j * _n + i] = 1 / d;
                }
            }

            // the atoms by their distance from atom i, i itself last
            for (std::size_t i = 0; i < _n; ++i) {
                Eigen::VectorXd v = distances.col(i);
                v(i) = std::numeric_limits<double>::max();

                std::uint32_t* const pivot = _neighbours.data() + i * _n;
                std::iota(pivot, pivot + _n, std::uint32_t(0));
                std::stable_sort(
                    pivot, pivot + _n, misc::indirect_less<Eigen::VectorXd>(v));
            }
        }

        inline double SSPartitionFunction::w(const std::size_t k,
                                             const double* rg,
                                             const std::size_t atom,
                                             const double rag) const
        {
            const double rkg = diff_norm(rg, _coords.get() + 3 * k);

            const std::uint32_t* const pivot = _neighbours.data() + k * _n;

            if (k != atom)
                if ((rkg - rag) * _inv_distances[k * _n + atom] >= a)
                    return 0;

            if (rkg * _inv_distances[k * _n + pivot[0]] < 0.5 * (1 - a))
                return 1;

            double result = 1;
            for (std::size_t j = 0; j + 1 < _n; ++j) {

                const std::size_t i = pivot[j];

                if (beyond_cutoff(rkg, _inv_distances[k * _n + i]))
                    break;

                const double rig = diff_norm(rg, _coords.get() + 3 * i);

                const double mu = (rkg - rig) * _inv_distances[k * _n + i];

                if (mu >= a)
                    return 0;

                if (mu > -a)
                    result *= 0.5 * (1 - z(mu));
            }

            return result;
        }

        void SSPartitionFunction::operator()(std::size_t atom,
                                             std::size_t n,
                                             const double* coords,
                                             double* weights) const
        {
            for (std::size_t p = 0; p < n; ++p) {

                const double ratom =
                    diff_norm(coords, _coords.get() + 3 * atom);

                const std::uint32_t* const pivot =
                    _neighbours.data() + atom * _n;

                if (_n != 1 && ratom * _inv_distances[atom * _n + pivot[0]] >=
                                   0.5 * (1 - a)) {

                    const double wa = w(atom, coords, atom, ratom);

                    if (wa > std::numeric_limits<double>::epsilon()) {

                        double norm = wa;
                        for (std::size_t i = 0; i + 1 < _n; ++i) {
                            const std::size_t k = pivot[i];
                            if (beyond_cutoff(ratom,
                                              _inv_distances[atom * _n + k]))
                                break;
                            norm += w(k, coords, atom, ratom);
                        }

                        *weights *= wa / norm;

                    } else {

                        *weights = 0;
                    }
                }

                coords += 3;
                weights += 1;
            }
        }

        double SSPartitionFunction::w(const std::size_t k,
                                      const double* rg,
                                      const std::size_t atom,
                                      const double rag,
                                      double& rkg,
                                      std::vector<Factor>& factors) const
        {
            rkg = diff_norm(rg, _coords.get() + 3 * k);

            const std::uint32_t* const pivot = _neighbours.data() + k * _n;

            if (k != atom)
                if ((rkg - rag) * _inv_distances[k * _n + atom] >= a)
                    return 0;

            if (rkg * _inv_distances[k * _n + pivot[0]] < 0.5 * (1 - a))
                return 1;

            double result = 1;
            for (std::size_t j = 0; j + 1 < _n; ++j) {

                const std::size_t i = pivot[j];

                if (beyond_cutoff(rkg, _inv_distances[k * _n + i]))
                    break;

                const double rig = diff_norm(rg, _coords.get() + 3 * i);

                const double mu = (rkg - rig) * _inv_distances[k * _n + i];

                if (mu >= a)
                    return 0;

                if (mu > -a) {
                    const double s = 0.5 * (1 - z(mu));
                    result *= s;
                    // s == 0 makes the cell function 0, and then the factors
                    // are not used
                    factors.push_back(
                        {i, mu, rig, s != 0 ? -0.5 * dz(mu) / s : 0});
                }
            }

            return result;
        }

        // The weight of point p of atom A is w_p = w0_p P_A(r_p), where w0_p
        // is the weight of the atomic quadrature, r_p = R_A + const the
        // position of the point, and P_A = w_A / Z, Z = sum_k w_k, the
        // Becke partition function with the cell functions
        //
        //   w_k(r) = prod_{i != k} s(mu_ki),
        //   mu_ki = (|r - R_k| - |r - R_i|) / |R_k - R_i|
        //
        // of Stratmann, Scuseria and Frisch, Chem. Phys. Lett. 257, 213
        // (1996).  For b != A, at fixed r,
        //
        //   dw_p/dR_b = w_p (d ln w_A/dR_b - d ln Z/dR_b),
        //
        // and, since the weights do not change if the molecule is
        // translated as a whole,
        //
        //   dw_p/dR_A = -sum_{b != A} dw_p/dR_b
        //
        // (Johnson, Gill and Pople, J. Chem. Phys. 98, 5612 (1993)).  The
        // logarithmic derivatives are sums over the factors s(mu_ki) of the
        // cell functions with |mu_ki| < a, the only ones that depend on the
        // geometry:
        //
        //   dw_k/dR_b = w_k sum_i s'(mu_ki)/s(mu_ki) dmu_ki/dR_b,
        //   dmu_ki/dR_k = -(u_k + mu_ki e_ki) / R_ki,
        //   dmu_ki/dR_i = (u_i + mu_ki e_ki) / R_ki,
        //
        // where u_k = (r - R_k)/|r - R_k| and e_ki = (R_k - R_i)/R_ki.
        void
        SSPartitionFunction::add_gradient(std::size_t atom,
                                          std::size_t n,
                                          const double* coords,
                                          const double* weights,
                                          const double* f,
                                          Eigen::Ref<Eigen::MatrixXd> g) const
        {
            if (_n == 1)
                return;

            const double* const R = _coords.get();

            const std::uint32_t* const pivot = _neighbours.data() + atom * _n;

            // the cell functions of the atoms whose cell functions are
            // not 0 at the point, with their factors that depend on the
            // geometry, factors[first_factor[c], first_factor[c + 1])
            std::vector<std::size_t> cells;
            std::vector<double> cell_w;
            std::vector<double> cell_r;
            std::vector<std::size_t> first_factor;
            std::vector<Factor> factors;

            for (std::size_t p = 0; p < n; ++p, coords += 3) {
                const double fw = f[p] * weights[p];

                if (fw == 0)
                    continue;

                const double ratom = diff_norm(coords, R + 3 * atom);

                // P_A = 1 in a neighbourhood of the point
                if (ratom * _inv_distances[atom * _n + pivot[0]] <
                    0.5 * (1 - a))
                    continue;

                cells.clear();
                cell_w.clear();
                cell_r.clear();
                first_factor.clear();
                factors.clear();

                double norm = 0;
                for (std::size_t j = 0; j < _n; ++j) {
                    // the atom itself first, as in operator()
                    const std::size_t k = j == 0 ? atom : pivot[j - 1];
                    if (j != 0 &&
                        beyond_cutoff(ratom, _inv_distances[atom * _n + k]))
                        break;
                    const std::size_t no_factors = factors.size();
                    double rk;
                    const double wk = w(k, coords, atom, ratom, rk, factors);
                    if (wk == 0) {
                        factors.resize(no_factors);
                        continue;
                    }
                    cells.push_back(k);
                    cell_w.push_back(wk);
                    cell_r.push_back(rk);
                    first_factor.push_back(no_factors);
                    norm += wk;
                }
                first_factor.push_back(factors.size());

                // operator() leaves only points with w_A > 0, so cells[0]
                // is atom
                if (cells.empty() || cells[0] != atom)
                    continue;

                for (std::size_t c = 0; c < cells.size(); ++c) {
                    const std::size_t k = cells[c];
                    const double* const Rk = R + 3 * k;
                    const double rk = cell_r[c];

                    // d ln w_A - d ln Z = sum over the factors of
                    // (delta_kA - w_k / Z) s'/s dmu
                    const double cell_coef =
                        (k == atom ? 1.0 : 0.0) - cell_w[c] / norm;

                    for (std::size_t q = first_factor[c];
                         q < first_factor[c + 1];
                         ++q) {
                        const Factor& factor = factors[q];
                        const std::size_t i = factor.i;
                        const double* const Ri = R + 3 * i;
                        const double inv_Rki = _inv_distances[k * _n + i];
                        const double coef =
                            fw * cell_coef * factor.ds_over_s * inv_Rki;

                        if (coef == 0)
                            continue;

                        for (int x = 0; x < 3; ++x) {
                            const double uk =
                                rk > 0 ? (coords[x] - Rk[x]) / rk : 0;
                            const double ui =
                                factor.r_i > 0
                                    ? (coords[x] - Ri[x]) / factor.r_i
                                    : 0;
                            const double eki = (Rk[x] - Ri[x]) * inv_Rki;

                            // at fixed point; the derivative with respect
                            // to atom follows from the translational
                            // invariance
                            const double dk = -coef * (uk + factor.mu * eki);
                            const double di = coef * (ui + factor.mu * eki);

                            if (k != atom) {
                                g(x, k) += dk;
                                g(x, atom) -= dk;
                            }

                            if (i != atom) {
                                g(x, i) += di;
                                g(x, atom) -= di;
                            }
                        }
                    }
                }
            }
        }
    }
}
