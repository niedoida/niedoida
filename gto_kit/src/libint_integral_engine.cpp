/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_kit/libint_integral_engine.hpp"

#include <algorithm>
#include <array>
#include <limits>
#include <utility>
#include <vector>

#include "libint_basis.hpp"

namespace niedoida {
    namespace gto {
        namespace {
            using libint::Basis;
            using libint::ShellBlock;

            using PointCharges =
                std::vector<std::pair<double, std::array<double, 3>>>;

            constexpr int max_l_1e = std::min({LIBINT2_MAX_AM_overlap,
                                               LIBINT2_MAX_AM_kinetic,
                                               LIBINT2_MAX_AM_elecpot});

            // libint's precision parameter drives an estimate-based
            // screening of primitives that is far looser than the number
            // suggests: with precision 1e-13 individual ERIs were off by up
            // to 3e-9 (cysteine, 6-31++G**), shifting the SCF energy by
            // 2e-6 Eh, while the OS1 engine's results do not change with
            // the threshold.  The factor below keeps libint's errors under
            // the integration threshold; at the default threshold (1e-12)
            // it means full double precision, which costs a few percent.
            double engine_precision(double threshold)
            {
                return std::max(threshold * 1e-5,
                                std::numeric_limits<double>::epsilon());
            }

            Eigen::MatrixXd one_body_matrix(libint2::Engine& engine,
                                            const Basis& basis)
            {
                Eigen::MatrixXd m(basis.nbf, basis.nbf);
                const auto& results = engine.results();
                auto compute = [&](const libint2::Shell& s1,
                                   const libint2::Shell& s2) {
                    engine.compute(s1, s2);
                    return results[0];
                };

                std::vector<double> buf;
                for (std::size_t b1 = 0; b1 < basis.blocks.size(); ++b1) {
                    const ShellBlock& B1 = basis.blocks[b1];
                    for (std::size_t b2 = 0; b2 <= b1; ++b2) {
                        const ShellBlock& B2 = basis.blocks[b2];
                        buf.resize(B1.size * B2.size);
                        libint::block_integrals(B1, B2, compute, buf.data());
                        for (unsigned i = 0; i < B1.size; ++i)
                            for (unsigned j = 0; j < B2.size; ++j) {
                                const double v = buf[i * B2.size + j];
                                m(B1.bf_offset + i, B2.bf_offset + j) = v;
                                m(B2.bf_offset + j, B1.bf_offset + i) = v;
                            }
                    }
                }

                return m;
            }

            Eigen::MatrixXd potential_matrix(const Basis& basis,
                                             const PointCharges& charges)
            {
                if (charges.empty())
                    return Eigen::MatrixXd::Zero(basis.nbf, basis.nbf);

                libint2::Engine engine(
                    libint2::Operator::nuclear, basis.max_nprim, basis.max_l);
                // libint's "nuclear" operator is -sum_C q_C / |r - R_C|,
                // the sign convention of OS1 as well
                engine.set_params(charges);
                return one_body_matrix(engine, basis);
            }

            PointCharges nuclear_charges(const core::System& s)
            {
                PointCharges q;
                q.reserve(s.atoms.size());
                for (const core::Atom* atom : s.atoms)
                    q.push_back(
                        {static_cast<double>(
                             atom->isotope->element->atomic_number),
                         {atom->coords[0], atom->coords[1], atom->coords[2]}});
                return q;
            }

            PointCharges external_charges(const core::System& s)
            {
                PointCharges q;
                q.reserve(s.ext_chrgs.size());
                for (const core::Charge* c : s.ext_chrgs)
                    q.push_back({c->charge_value,
                                 {c->coords[0], c->coords[1], c->coords[2]}});
                return q;
            }

            Basis one_body_basis(const core::System& s)
            {
                libint::ensure_initialized();
                return libint::make_basis(s.basis_set, max_l_1e);
            }
        }

        //--------------------------------------------------------------------
        // one-electron integrals

        LibintOneElectronIntegralEngine::LibintOneElectronIntegralEngine(
            const core::System& s)
        {
            const Basis basis = one_body_basis(s);

            {
                libint2::Engine engine(
                    libint2::Operator::overlap, basis.max_nprim, basis.max_l);
                m_overlap_matrix = one_body_matrix(engine, basis);
            }
            {
                libint2::Engine engine(
                    libint2::Operator::kinetic, basis.max_nprim, basis.max_l);
                m_kinetic_matrix = one_body_matrix(engine, basis);
            }

            m_external_potential_matrix_from_nucl =
                potential_matrix(basis, nuclear_charges(s));
            m_external_potential_matrix_from_ext_chrgs =
                potential_matrix(basis, external_charges(s));
        }

        Eigen::MatrixXd
        LibintOneElectronIntegralEngine::nuclear_potential_matrix(
            const core::System& s)
        {
            return potential_matrix(one_body_basis(s), nuclear_charges(s));
        }

        Eigen::MatrixXd
        LibintOneElectronIntegralEngine::ext_chrgs_potential_matrix(
            const core::System& s)
        {
            return potential_matrix(one_body_basis(s), external_charges(s));
        }

        //--------------------------------------------------------------------
        // four-centre ERIs

        struct LibintTwoElectronIntegralEngine::Impl {
            Impl(const core::BasisSet& bs,
                 double threshold,
                 const core::TwoElectronOperator& op) :
                basis((libint::ensure_initialized(),
                       libint::make_basis(bs, LIBINT2_MAX_AM_eri))),
                factor(op.factor()),
                engine(make_engine(basis, op, engine_precision(threshold))),
                // no primitive screening
                diagonal_engine(make_engine(basis, op, 0.0))
            {
            }

            static libint2::Engine
            make_engine(const Basis& basis,
                        const core::TwoElectronOperator& op,
                        double precision)
            {
                libint2::Engine engine(op.range_separated()
                                           ? libint2::Operator::erfx_coulomb
                                           : libint2::Operator::coulomb,
                                       basis.max_nprim,
                                       basis.max_l,
                                       0,
                                       precision);
                // (lambda erf(omega r) + sigma erfc(omega r)) / r
                if (op.range_separated())
                    engine.set_params(std::array<double, 3>{
                        op.omega, op.coulomb + op.erf, op.coulomb});
                return engine;
            }

            void calc(core::Request& r)
            {
                // (ab|ab) bounds every (ab|cd) through the Schwarz
                // inequality, and the Fock build skips shell quartets by
                // its square root (core::SchwartzEstimator), which turns an
                // error of 1e-16 into 1e-8.  Even at full precision libint's
                // primitive screening is off by that much for distant
                // pairs: the estimates were off by up to 1.2e-7 for
                // cysteine, quartets that matter were skipped, and SCF
                // energies came out too low (cysteine HF/6-31G by 1.9e-7
                // Eh, bithiophene B3LYP/6-31G** by 1.7e-6 Eh).  These few
                // integrals, one block per shell pair, are therefore
                // computed without screening any primitives.
                const bool diagonal =
                    r.shells[0] == r.shells[2] && r.shells[1] == r.shells[3];
                libint2::Engine& e = diagonal ? diagonal_engine : engine;
                const auto& results = e.results();
                libint::block_integrals(
                    basis.blocks[r.shells[0]],
                    basis.blocks[r.shells[1]],
                    basis.blocks[r.shells[2]],
                    basis.blocks[r.shells[3]],
                    [&](const libint2::Shell& s1,
                        const libint2::Shell& s2,
                        const libint2::Shell& s3,
                        const libint2::Shell& s4) {
                        e.compute(s1, s2, s3, s4);
                        return results[0];
                    },
                    r.results);
                if (factor != 1) {
                    std::size_t size = 1;
                    for (const auto shell : r.shells)
                        size *= basis.blocks[shell].size;
                    for (std::size_t i = 0; i < size; ++i)
                        r.results[i] *= factor;
                }
                r.done = true;
            }

            const Basis basis;
            const double factor;
            libint2::Engine engine;
            libint2::Engine diagonal_engine;
        };

        LibintTwoElectronIntegralEngine::LibintTwoElectronIntegralEngine(
            const core::BasisSet& bs,
            double threshold,
            const core::TwoElectronOperator& op) :
            m_impl(std::make_unique<Impl>(bs, threshold, op))
        {
        }

        LibintTwoElectronIntegralEngine::~LibintTwoElectronIntegralEngine() =
            default;

        std::size_t
        LibintTwoElectronIntegralEngine::preferred_no_requests() const
        {
            return 100;
        }

        void LibintTwoElectronIntegralEngine::calc(
            std::vector<core::Request>& requests) const
        {
            // libint2::Engine keeps scratch space and is not reentrant;
            // like the OS1 engines, one engine object serves one thread.
            for (core::Request& r : requests)
                if (!r.done)
                    m_impl->calc(r);
        }

        //--------------------------------------------------------------------
        // two- and three-centre ERIs for density fitting

        struct LibintQuasiTwoElectronIntegralEngine::Impl {
            Impl(const core::BasisSet& bs,
                 const core::BasisSet& aux_bs,
                 double threshold) :
                basis((libint::ensure_initialized(),
                       libint::make_basis(bs,
                                          std::min(LIBINT2_MAX_AM_3eri,
                                                   LIBINT2_MAX_AM_2eri)))),
                aux_basis(libint::make_basis(
                    aux_bs,
                    std::min(LIBINT2_MAX_AM_3eri, LIBINT2_MAX_AM_2eri))),
                eri3(libint2::Operator::coulomb,
                     std::max(basis.max_nprim, aux_basis.max_nprim),
                     std::max(basis.max_l, aux_basis.max_l),
                     0,
                     engine_precision(threshold)),
                eri2(libint2::Operator::coulomb,
                     std::max(basis.max_nprim, aux_basis.max_nprim),
                     std::max(basis.max_l, aux_basis.max_l),
                     0,
                     engine_precision(threshold))
            {
                eri3.set(libint2::BraKet::xs_xx);
                eri2.set(libint2::BraKet::xs_xs);
            }

            void calc_2c(const Basis& b, core::PairRequest& r)
            {
                const auto& results = eri2.results();
                libint::block_integrals(
                    b.blocks[r.shells[0]],
                    b.blocks[r.shells[1]],
                    [&](const libint2::Shell& s1, const libint2::Shell& s2) {
                        eri2.compute(s1, s2);
                        return results[0];
                    },
                    r.results);
                r.done = true;
            }

            void calc_3c(core::ACDRequest& r)
            {
                const auto& results = eri3.results();
                libint::block_integrals(
                    aux_basis.blocks[r.shells[0]],
                    basis.blocks[r.shells[1]],
                    basis.blocks[r.shells[2]],
                    [&](const libint2::Shell& s1,
                        const libint2::Shell& s2,
                        const libint2::Shell& s3) {
                        eri3.compute(s1, s2, s3);
                        return results[0];
                    },
                    r.results);
                r.done = true;
            }

            const Basis basis;
            const Basis aux_basis;
            libint2::Engine eri3;
            libint2::Engine eri2;
        };

        LibintQuasiTwoElectronIntegralEngine::
            LibintQuasiTwoElectronIntegralEngine(const core::BasisSet& bs,
                                                 const core::BasisSet& aux_bs,
                                                 double threshold) :
            m_impl(std::make_unique<Impl>(bs, aux_bs, threshold))
        {
        }

        LibintQuasiTwoElectronIntegralEngine::
            ~LibintQuasiTwoElectronIntegralEngine() = default;

        std::size_t
        LibintQuasiTwoElectronIntegralEngine::preferred_no_pair_requests() const
        {
            return 1000;
        }

        std::size_t
        LibintQuasiTwoElectronIntegralEngine::preferred_no_ACD_requests() const
        {
            return 200;
        }

        void LibintQuasiTwoElectronIntegralEngine::calc_AC(
            std::vector<core::PairRequest>& requests) const
        {
            for (core::PairRequest& r : requests)
                if (!r.done)
                    m_impl->calc_2c(m_impl->aux_basis, r);
        }

        void LibintQuasiTwoElectronIntegralEngine::calc_pair(
            std::vector<core::PairRequest>& requests) const
        {
            for (core::PairRequest& r : requests)
                if (!r.done)
                    m_impl->calc_2c(m_impl->basis, r);
        }

        void LibintQuasiTwoElectronIntegralEngine::calc_ACD(
            std::vector<core::ACDRequest>& requests) const
        {
            for (core::ACDRequest& r : requests)
                if (!r.done)
                    m_impl->calc_3c(r);
        }
    }
}
