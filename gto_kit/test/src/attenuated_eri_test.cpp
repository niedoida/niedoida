/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks the OS1 electron repulsion integrals of the attenuated operators
// erf(omega r) / r and erfc(omega r) / r and of their mixtures with 1 / r
// (core::TwoElectronOperator), of which the exact exchange of
// range-separated hybrid functionals is built: every integral against its
// limits for a small and a large omega, their sums against 1 / r, and
// quantities that do not depend on the order and the signs of the basis
// functions against PySCF.

#define BOOST_TEST_MODULE attenuated_eri
#include <boost/test/included/unit_test.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

#include <Eigen/Dense>

#include "compat_kit/g94_basis_set_builder.hpp"
#include "core_kit/periodic_table.hpp"
#include "core_kit/system.hpp"
#include "core_kit/two_electron_operator.hpp"
#include "gto_kit/os1_integral_engine.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"

namespace {
    using namespace niedoida;
    using core::TwoElectronOperator;

    struct AtomSpec {
        const char* symbol;
        double x, y, z;
    };

    // low-symmetry geometries (bohr)
    const std::vector<AtomSpec> water = {{"O", 0.10, -0.05, 0.12},
                                         {"H", 1.52, 0.31, -0.98},
                                         {"H", -1.33, 0.44, -1.17}};

    const std::vector<AtomSpec> hydrogen_fluoride = {{"F", 0.0, 0.1, -0.2},
                                                     {"H", 0.4, -0.3, 1.5}};

    std::shared_ptr<core::System>
    make_system(const std::vector<AtomSpec>& atoms, const std::string& basis)
    {
        auto s = std::make_shared<core::System>();
        for (const AtomSpec& a : atoms)
            s->atoms.push_back(
                new core::Atom(core::get_isotope_by_symbol(a.symbol),
                               Eigen::Vector3d(a.x, a.y, a.z),
                               a.symbol));
        s->charge = 0;
        s->multiplicity = 1;
        s->uniform_electric_field = Eigen::Vector3d::Zero();

        std::ifstream is(std::string(NIEDOIDA_BASIS_SETS_DIR) + "/" + basis);
        BOOST_REQUIRE_MESSAGE(is, "cannot open basis set " + basis);
        compat::G94BasisSetBuilder builder(is);
        for (core::Atom* atom : s->atoms)
            builder.build_atomic_basis_set(
                s->basis_set.add_atomic_basis_set(*atom));
        return s;
    }

    // all the integrals (ij|kl), including those equal by symmetry, which
    // the engine computes in a different way
    class Integrals {
    public:
        Integrals(std::shared_ptr<const core::System> s,
                  const TwoElectronOperator& op) :
            n(s->basis_set.real_size()),
            values(n * n * n * n)
        {
            const std::unique_ptr<core::TwoElectronIntegralEngine> engine =
                gto::OS1TwoElectronIntegralEngineFactory(1e-14).make(s, op);

            std::vector<unsigned> size, first;
            unsigned no_functions = 0;
            for (const core::AtomicBasisSet* abs :
                 s->basis_set.atomic_basis_sets())
                for (const core::Shell* sh : abs->valence_shells()) {
                    first.push_back(no_functions);
                    size.push_back(sh->real_size());
                    no_functions += size.back();
                }
            BOOST_REQUIRE_EQUAL(no_functions, n);

            const unsigned ns = size.size();
            std::vector<double> buf;
            for (unsigned a = 0; a < ns; ++a)
                for (unsigned b = 0; b < ns; ++b)
                    for (unsigned c = 0; c < ns; ++c)
                        for (unsigned d = 0; d < ns; ++d) {
                            buf.assign(size[a] * size[b] * size[c] * size[d],
                                       0);
                            std::vector<core::Request> r = {
                                {{a, b, c, d}, false, buf.data()}};
                            engine->calc(r);
                            BOOST_REQUIRE(r[0].done);
                            const double* v = buf.data();
                            for (unsigned i = 0; i < size[a]; ++i)
                                for (unsigned j = 0; j < size[b]; ++j)
                                    for (unsigned k = 0; k < size[c]; ++k)
                                        for (unsigned l = 0; l < size[d]; ++l)
                                            at(first[a] + i,
                                               first[b] + j,
                                               first[c] + k,
                                               first[d] + l) = *v++;
                        }
        }

        double& at(std::size_t i, std::size_t j, std::size_t k, std::size_t l)
        {
            return values[((i * n + j) * n + k) * n + l];
        }

        double
        at(std::size_t i, std::size_t j, std::size_t k, std::size_t l) const
        {
            return values[((i * n + j) * n + k) * n + l];
        }

        std::size_t n;
        std::vector<double> values;
    };

    // max |sum_m c_m a_m| over the integrals
    double max_abs_sum(const std::vector<double>& c,
                       const std::vector<const Integrals*>& a)
    {
        double max = 0;
        for (std::size_t q = 0; q < a[0]->values.size(); ++q) {
            double sum = 0;
            for (std::size_t m = 0; m < c.size(); ++m)
                sum += c[m] * a[m]->values[q];
            max = std::max(max, std::abs(sum));
        }
        return max;
    }

    void check_limits(const std::vector<AtomSpec>& atoms,
                      const std::string& basis)
    {
        const auto s = make_system(atoms, basis);
        const Integrals coulomb(s, {});

        // omega -> infinity: erf(omega r) / r -> 1 / r, with an error of
        // the order of p q / (p + q) / omega^2
        const Integrals large(s, TwoElectronOperator::long_range(1e8));
        const double d_large = max_abs_sum({1, -1}, {&large, &coulomb});
        BOOST_TEST_MESSAGE(basis << ", omega = 1e8: " << d_large);
        BOOST_CHECK_SMALL(d_large, 1e-9);

        // omega -> 0: erf(omega r) / r -> 2 omega / sqrt(pi), so that
        // (ij|kl) -> 2 omega / sqrt(pi) S_ij S_kl, with a relative error of
        // the order of omega^2 r^2
        const double omega = 1e-5;
        const Integrals limit(s, TwoElectronOperator::long_range(omega));
        const Eigen::MatrixXd S =
            gto::OS1OneElectronIntegralEngine(*s).overlap_matrix();
        double d_small = 0;
        for (std::size_t i = 0; i < limit.n; ++i)
            for (std::size_t j = 0; j < limit.n; ++j)
                for (std::size_t k = 0; k < limit.n; ++k)
                    for (std::size_t l = 0; l < limit.n; ++l)
                        d_small = std::max(
                            d_small,
                            std::abs(limit.at(i, j, k, l) *
                                         std::sqrt(std::numbers::pi) /
                                         (2 * omega) -
                                     S(i, j) * S(k, l)));
        BOOST_TEST_MESSAGE(basis << ", omega = 1e-5: " << d_small);
        BOOST_CHECK_SMALL(d_small, 1e-8);

        // the operators are linear in their coefficients
        const Integrals lr(s, TwoElectronOperator::long_range(0.33));
        const Integrals sr(s, TwoElectronOperator::short_range(0.33));
        const Integrals mixture(s, {0.19, 0.46, 0.33});
        const Integrals scaled(s, 0.25);
        const double d_sum =
            max_abs_sum({1, 1, -1}, {&lr, &sr, &coulomb});
        const double d_mixture =
            max_abs_sum({1, -0.19, -0.46}, {&mixture, &coulomb, &lr});
        const double d_scaled = max_abs_sum({1, -0.25}, {&scaled, &coulomb});
        BOOST_TEST_MESSAGE(basis << ", omega = 0.33: " << d_sum << ", "
                                 << d_mixture << ", " << d_scaled);
        BOOST_CHECK_SMALL(d_sum, 1e-11);
        BOOST_CHECK_SMALL(d_mixture, 1e-11);
        BOOST_CHECK_SMALL(d_scaled, 1e-11);
    }

    // sum_ij (ii|jj), sum_ij (ij|ij) and sum_ijkl (ij|kl)^2
    using Sums = std::array<double, 3>;

    void check_sums(std::shared_ptr<const core::System> s,
                    const TwoElectronOperator& op,
                    const Sums& reference)
    {
        const Integrals v(s, op);
        Sums sums = {0, 0, 0};
        for (std::size_t i = 0; i < v.n; ++i)
            for (std::size_t j = 0; j < v.n; ++j) {
                sums[0] += v.at(i, i, j, j);
                sums[1] += v.at(i, j, i, j);
            }
        for (const double x : v.values)
            sums[2] += x * x;
        for (int m = 0; m < 3; ++m) {
            BOOST_TEST_MESSAGE("operator (" << op.coulomb << ", " << op.erf
                                            << ", " << op.omega << "), sum "
                                            << m << ": relative error "
                                            << sums[m] / reference[m] - 1);
            BOOST_CHECK_CLOSE(sums[m], reference[m], 1e-9); // per cent
        }
    }
}

BOOST_AUTO_TEST_CASE(limits_sp_d) { check_limits(water, "g94-6-31g-star.base"); }

BOOST_AUTO_TEST_CASE(limits_up_to_f)
{
    check_limits(hydrogen_fluoride, "g94-def2-tzvp.base");
}

// The references are from PySCF 2.15.1: int2e and mol.with_range_coulomb(omega)
// with the same basis sets and, as here, contracted functions that are not
// normalized (pyscf.gto.mole.NORMALIZE_GTO = False).
BOOST_AUTO_TEST_CASE(pyscf_sp_d)
{
    const auto s = make_system(water, "g94-6-31g-star.base");
    check_sums(s,
               {},
               {1.9663642556153e+02, 3.7583263862363e+01, 3.6526575395596e+02});
    check_sums(s,
               TwoElectronOperator::long_range(0.33),
               {1.0085416920335e+02, 1.0215602481823e+01, 8.4883156211880e+01});
    check_sums(s,
               TwoElectronOperator::short_range(0.11),
               {1.5737863991328e+02, 3.3944647959957e+01, 2.5354762316782e+02});
    check_sums(s,
               {0.19, 0.46, 0.33},
               {8.3753838690229e+01, 1.1839997275487e+01, 5.9793566969681e+01});
}

BOOST_AUTO_TEST_CASE(pyscf_up_to_f)
{
    const auto s = make_system(hydrogen_fluoride, "g94-def2-tzvp.base");
    check_sums(s,
               {},
               {7.2913472665210e+02, 8.4137213570277e+01, 1.4142138993888e+03});
    check_sums(s,
               TwoElectronOperator::long_range(0.33),
               {3.3876904281479e+02, 1.7830949534905e+01, 2.6603441561868e+02});
    check_sums(s,
               TwoElectronOperator::short_range(0.11),
               {6.0131849795937e+02, 7.7923363501789e+01, 1.0283890554758e+03});
    check_sums(s,
               {0.19, 0.46, 0.33},
               {2.9436935775870e+02, 2.4188307364409e+01, 2.0800225918215e+02});
}
