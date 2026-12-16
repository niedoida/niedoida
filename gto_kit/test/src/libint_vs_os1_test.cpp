/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks that the libint engines reproduce the built-in OS1 engines:
// same values, same function ordering, same normalization.  Covers SP
// shells (Pople), d and f functions (def2-TZVP), g functions (def2-QZVP),
// general contractions (MOLCAS cc-pVDZ), external point charges and
// density fitting integrals.  The g cases guard the hand-written
// cartesian-to-spherical transformations of the OS1 engine, whose l = 4
// rows for m = -1 and m = 3 used to be wrong, and the numerical stability
// of its two-centre electron repulsion integrals.

#define BOOST_TEST_MODULE libint_vs_os1
#include <boost/test/included/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "compat_kit/g94_basis_set_builder.hpp"
#include "compat_kit/molcas_basis_set_builder.hpp"
#include "core_kit/charge.hpp"
#include "core_kit/periodic_table.hpp"
#include "core_kit/system.hpp"
#include "gto_kit/libint_integral_engine.hpp"
#include "gto_kit/libint_integral_engine_factory.hpp"
#include "gto_kit/os1_efield.hpp"
#include "gto_kit/os1_integral_engine.hpp"

namespace {
    using namespace niedoida;

    const double threshold = 1e-12;
    const double tolerance = 1e-10;

    struct AtomSpec {
        const char* symbol;
        double x, y, z;
    };

    std::unique_ptr<core::BasisSetBuilder> builder(const std::string& file)
    {
        std::ifstream is(std::string(NIEDOIDA_BASIS_SETS_DIR) + "/" + file);
        BOOST_REQUIRE_MESSAGE(is, "cannot open basis set " + file);
        if (file.starts_with("molcas-"))
            return std::make_unique<compat::MolcasBasisSetBuilder>(is);
        return std::make_unique<compat::G94BasisSetBuilder>(is);
    }

    void
    build(core::BasisSet& bs, const core::System& s, core::BasisSetBuilder& b)
    {
        for (core::Atom* atom : s.atoms)
            b.build_atomic_basis_set(bs.add_atomic_basis_set(*atom));
    }

    std::shared_ptr<core::System>
    make_system(const std::vector<AtomSpec>& atoms,
                const std::string& basis,
                const std::string& aux_basis = "")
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

        build(s->basis_set, *s, *builder(basis));
        if (!aux_basis.empty()) {
            s->aux_basis_set = std::make_unique<core::BasisSet>();
            build(*s->aux_basis_set, *s, *builder(aux_basis));
        }
        return s;
    }

    // deliberately low-symmetry geometries (bohr)
    const std::vector<AtomSpec> water = {{"O", 0.10, -0.05, 0.12},
                                         {"H", 1.52, 0.31, -0.98},
                                         {"H", -1.33, 0.44, -1.17}};

    const std::vector<AtomSpec> hydrogen_fluoride = {{"F", 0.0, 0.1, -0.2},
                                                     {"H", 0.4, -0.3, 1.5}};

    std::vector<unsigned> shell_sizes(const core::BasisSet& bs)
    {
        std::vector<unsigned> sizes;
        for (const core::AtomicBasisSet* abs : bs.atomic_basis_sets())
            for (const core::Shell* sh : abs->valence_shells())
                sizes.push_back(sh->real_size());
        return sizes;
    }

    double max_abs_diff(const double* a, const double* b, std::size_t n)
    {
        double d = 0;
        for (std::size_t i = 0; i < n; ++i)
            d = std::max(d, std::abs(a[i] - b[i]));
        return d;
    }

    void compare_matrices(const char* what,
                          const Eigen::MatrixXd& os1,
                          const Eigen::MatrixXd& li)
    {
        BOOST_REQUIRE_EQUAL(os1.rows(), li.rows());
        BOOST_REQUIRE_EQUAL(os1.cols(), li.cols());
        const double d = (os1 - li).cwiseAbs().maxCoeff();
        BOOST_TEST_MESSAGE(what << ": max |OS1 - libint| = " << d);
        BOOST_CHECK_MESSAGE(d < tolerance,
                            what << ": max |OS1 - libint| = " << d);
    }

    void compare_one_electron(const core::System& s)
    {
        const gto::OS1OneElectronIntegralEngine os1(s);
        const gto::LibintOneElectronIntegralEngine li(s);

        compare_matrices("overlap", os1.overlap_matrix(), li.overlap_matrix());
        compare_matrices("kinetic", os1.kinetic_matrix(), li.kinetic_matrix());
        compare_matrices("nuclear potential",
                         os1.external_potential_matrix_from_nucl(),
                         li.external_potential_matrix_from_nucl());
        compare_matrices("external charges potential",
                         os1.external_potential_matrix_from_ext_chrgs(),
                         li.external_potential_matrix_from_ext_chrgs());
    }

    void compare_two_electron(const core::System& s)
    {
        const gto::OS1TwoElectronIntegralEngine os1(s.basis_set, threshold);
        const gto::LibintTwoElectronIntegralEngine li(s.basis_set, threshold);

        const std::vector<unsigned> n = shell_sizes(s.basis_set);
        const unsigned ns = n.size();

        double d_max = 0;
        std::size_t no_quartets = 0;
        // all orderings of the indices for a subset of quartets (checks
        // the layout of the result blocks), canonical ones for the rest
        for (unsigned i = 0; i < ns; ++i)
            for (unsigned j = 0; j < ns; ++j)
                for (unsigned k = 0; k < ns; ++k)
                    for (unsigned l = 0; l < ns; ++l) {
                        const bool canonical =
                            i >= j && k >= l && i * ns + j >= k * ns + l;
                        if (!canonical && (i + j + k + l) % 7 != 0)
                            continue;

                        const std::size_t size = n[i] * n[j] * n[k] * n[l];
                        std::vector<double> a(size, -1), b(size, -2);
                        std::vector<core::Request> ra = {
                            {{i, j, k, l}, false, a.data()}};
                        std::vector<core::Request> rb = {
                            {{i, j, k, l}, false, b.data()}};
                        os1.calc(ra);
                        li.calc(rb);
                        BOOST_REQUIRE(ra[0].done && rb[0].done);
                        d_max = std::max(
                            d_max, max_abs_diff(a.data(), b.data(), size));
                        ++no_quartets;
                    }

        BOOST_TEST_MESSAGE("ERI: " << no_quartets
                                   << " shell quartets, max |OS1 - libint| = "
                                   << d_max);
        BOOST_CHECK_MESSAGE(d_max < tolerance,
                            "ERI: max |OS1 - libint| = " << d_max);
    }

    void compare_density_fitting(const core::System& s)
    {
        const gto::OS1QuasiTwoElectronIntegralEngine os1(
            s.basis_set, *s.aux_basis_set, threshold);
        const gto::LibintQuasiTwoElectronIntegralEngine li(
            s.basis_set, *s.aux_basis_set, threshold);

        const std::vector<unsigned> n = shell_sizes(s.basis_set);
        const std::vector<unsigned> m = shell_sizes(*s.aux_basis_set);

        // (A|C), auxiliary basis set
        double d_ac = 0;
        for (unsigned a = 0; a < m.size(); ++a)
            for (unsigned c = 0; c < m.size(); ++c) {
                const std::size_t size = m[a] * m[c];
                std::vector<double> x(size, -1), y(size, -2);
                std::vector<core::PairRequest> rx = {{{a, c}, false, x.data()}};
                std::vector<core::PairRequest> ry = {{{a, c}, false, y.data()}};
                os1.calc_AC(rx);
                li.calc_AC(ry);
                d_ac = std::max(d_ac, max_abs_diff(x.data(), y.data(), size));
            }
        BOOST_TEST_MESSAGE("(A|C): max |OS1 - libint| = " << d_ac);
        BOOST_CHECK_MESSAGE(d_ac < tolerance,
                            "(A|C): max |OS1 - libint| = " << d_ac);

        // (A|C), regular basis set
        double d_pair = 0;
        for (unsigned a = 0; a < n.size(); ++a)
            for (unsigned c = 0; c < n.size(); ++c) {
                const std::size_t size = n[a] * n[c];
                std::vector<double> x(size, -1), y(size, -2);
                std::vector<core::PairRequest> rx = {{{a, c}, false, x.data()}};
                std::vector<core::PairRequest> ry = {{{a, c}, false, y.data()}};
                os1.calc_pair(rx);
                li.calc_pair(ry);
                d_pair =
                    std::max(d_pair, max_abs_diff(x.data(), y.data(), size));
            }
        BOOST_TEST_MESSAGE("pair (A|C): max |OS1 - libint| = " << d_pair);
        BOOST_CHECK_MESSAGE(d_pair < tolerance,
                            "pair (A|C): max |OS1 - libint| = " << d_pair);

        // (A|CD)
        double d_acd = 0;
        for (unsigned a = 0; a < m.size(); ++a)
            for (unsigned c = 0; c < n.size(); ++c)
                for (unsigned d = 0; d < n.size(); ++d) {
                    const std::size_t size = m[a] * n[c] * n[d];
                    std::vector<double> x(size, -1), y(size, -2);
                    std::vector<core::ACDRequest> rx = {
                        {{a, c, d}, false, x.data()}};
                    std::vector<core::ACDRequest> ry = {
                        {{a, c, d}, false, y.data()}};
                    os1.calc_ACD(rx);
                    li.calc_ACD(ry);
                    d_acd =
                        std::max(d_acd, max_abs_diff(x.data(), y.data(), size));
                }
        BOOST_TEST_MESSAGE("(A|CD): max |OS1 - libint| = " << d_acd);
        BOOST_CHECK_MESSAGE(d_acd < tolerance,
                            "(A|CD): max |OS1 - libint| = " << d_acd);
    }
}

BOOST_AUTO_TEST_CASE(water_6_31g_star_sp_shells_and_point_charges)
{
    auto s = make_system(water, "g94-6-31g-star.base");
    s->ext_chrgs.push_back(
        new core::Charge(Eigen::Vector3d(3.0, -2.0, 1.0), 0.417));
    s->ext_chrgs.push_back(
        new core::Charge(Eigen::Vector3d(-2.5, 3.1, 2.2), -0.834));
    compare_one_electron(*s);
    compare_two_electron(*s);
}

BOOST_AUTO_TEST_CASE(hydrogen_fluoride_def2_tzvp_up_to_f)
{
    auto s = make_system(hydrogen_fluoride, "g94-def2-tzvp.base");
    compare_one_electron(*s);
    compare_two_electron(*s);
}

BOOST_AUTO_TEST_CASE(g_functions_orthonormal)
{
    // F in def2-QZVP: the last shell is a single g primitive; on one
    // centre it must be orthonormal and orthogonal to all lower l
    auto s = make_system({{"F", 0.1, -0.2, 0.3}}, "g94-def2-qzvp.base");
    const core::Shell* g =
        s->basis_set.atomic_basis_sets()[0]->valence_shells().back();
    BOOST_REQUIRE_EQUAL(g->l_max(), 4u);
    BOOST_REQUIRE_EQUAL(g->primitive_exps().size(), 1);

    const std::pair<const char*, Eigen::MatrixXd> overlaps[] = {
        {"OS1", gto::OS1OneElectronIntegralEngine(*s).overlap_matrix()},
        {"libint", gto::LibintOneElectronIntegralEngine(*s).overlap_matrix()}};
    for (const auto& [engine, S] : overlaps) {
        const Eigen::Index n = S.rows();
        const Eigen::Index first_g = n - 9;

        const double d_unit =
            (S.bottomRightCorner(9, 9) - Eigen::MatrixXd::Identity(9, 9))
                .cwiseAbs()
                .maxCoeff();
        const double d_orth =
            S.block(first_g, 0, 9, first_g).cwiseAbs().maxCoeff();
        BOOST_TEST_MESSAGE(engine << " g block: max |S - 1| = " << d_unit
                                  << ", max |S(g, l < 4)| = " << d_orth);
        BOOST_CHECK_MESSAGE(d_unit < tolerance,
                            engine << ": max |S - 1| = " << d_unit);
        BOOST_CHECK_MESSAGE(d_orth < tolerance,
                            engine << ": max |S(g, l < 4)| = " << d_orth);
    }
}

BOOST_AUTO_TEST_CASE(hydrogen_fluoride_def2_qzvp_g_functions)
{
    // The OS1 electron transfer relation used to move the angular momentum
    // from the bra pair to the ket pair whatever their exponents.  It
    // cancels digits when the bra pair is the tighter one, worst for a
    // high-l shell next to a tight contracted shell on the other centre:
    // H f with the F 5-primitive p shell gave |OS1 - libint| = 1.4e-7 on an
    // integral of 0.1 here.
    auto s = make_system(hydrogen_fluoride, "g94-def2-qzvp.base");
    compare_one_electron(*s);
    compare_two_electron(*s);
}

BOOST_AUTO_TEST_CASE(fluorine_molecule_def2_qzvp_g_functions)
{
    // F g with the F 8-primitive s shell (exponents up to 1.3e5) on the
    // other centre: the electron transfer relation used to be off by up to
    // 9e-6, and a Boys function accurate to only 1e-8 relative beyond x = 50
    // added to that for g quartets
    auto s = make_system({{"F", 0.0, 0.1, -0.2}, {"F", 0.4, -0.3, 2.4}},
                         "g94-def2-qzvp.base");
    compare_two_electron(*s);
}

BOOST_AUTO_TEST_CASE(fluorine_atom_def2_qzvp_g_functions)
{
    auto s = make_system({{"F", 0.1, -0.2, 0.3}}, "g94-def2-qzvp.base");
    compare_one_electron(*s);
    compare_two_electron(*s);
}

BOOST_AUTO_TEST_CASE(water_molcas_cc_pvdz_general_contractions)
{
    auto s = make_system(water, "molcas-cc-pVDZ.base");
    compare_one_electron(*s);
    compare_two_electron(*s);
}

BOOST_AUTO_TEST_CASE(water_density_fitting_cc_pvdz_ri)
{
    auto s = make_system(water, "g94-cc-pvdz.base", "g94-cc-pvdz-ri.base");
    compare_density_fitting(*s);
}

BOOST_AUTO_TEST_CASE(fluorine_molecule_density_fitting_tight_auxiliary)
{
    // tight DGauss A2 auxiliary s functions (exponents up to 690) with
    // def2-QZVP g pairs: the electron transfer relation of (A|CD) loses
    // digits moving angular momentum from a tighter auxiliary shell, as
    // in hydrogen_fluoride_def2_qzvp_g_functions
    auto s = make_system({{"F", 0.0, 0.1, -0.2}, {"F", 0.4, -0.3, 2.4}},
                         "g94-def2-qzvp.base",
                         "g94-df-dgauss-a2.base");
    compare_density_fitting(*s);
}

BOOST_AUTO_TEST_CASE(fluorine_molecule_density_fitting_g_auxiliary)
{
    // auxiliary functions up to g (Weigend) with def2-QZVP g pairs
    auto s = make_system({{"F", 0.0, 0.1, -0.2}, {"F", 0.4, -0.3, 2.4}},
                         "g94-def2-qzvp.base",
                         "g94-df-weigend.base");
    compare_density_fitting(*s);
}

BOOST_AUTO_TEST_CASE(efield_potentials)
{
    auto s = make_system(water, "g94-6-31g-star.base");
    s->ext_chrgs.push_back(
        new core::Charge(Eigen::Vector3d(3.0, -2.0, 1.0), 0.417));

    compare_matrices("nuclear potential (efield)",
                     gto::OS1NucPotential(s).potential_matrix(),
                     gto::LibintNucPotential(s).potential_matrix());
    compare_matrices("external charges potential (efield)",
                     gto::OS1ExtChrgsPotential(s).potential_matrix(),
                     gto::LibintExtChrgsPotential(s).potential_matrix());
}
