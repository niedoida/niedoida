/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/shell_pair_index_generator.hpp"
#include "core_kit/shell_quartet_index_generator.hpp"
#include "io_kit/io_kit.hpp"
#include "misc_kit/dispatcher.hpp"
#include "misc_kit/quadratures.hpp"
#include "posthf_kit/lt_mp2.hpp"
#include "posthf_kit/lt_mp2_utils.hpp"
#include "scf_kit/scf_kit.hpp"
#include <iterator>

#include <cstring>

#include <utility>
#include <vector>

#include <ext/numeric>

#include <stdexcept>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {

    namespace posthf {

        RHF_LT_AO_MP2::RHF_LT_AO_MP2(
            std::shared_ptr<const niedoida::core::System> system,
            std::unique_ptr<niedoida::core::TwoElectronIntegralEngine>
                two_e_int_eng,
            const Eigen::VectorXd& e,
            const Eigen::MatrixXd& C,
            unsigned long memory_pool,
            unsigned no_frozen,
            unsigned no_deleted,
            const niedoida::misc::Quadrature& quadrature,
            const double eps) :
            LT_AO_MP2_SchwartzPrescreening(
                system, std::move(two_e_int_eng), eps),
            m_memory_pool(memory_pool),
            m_e(e),
            m_indices_buf2(new std::size_t[m_n]),
            m_indices_buf3(new std::size_t[m_n]),
            m_indices_buf4(new std::size_t[m_n])
        {
            generate_A();

            m_e2 = 0;

            const unsigned no_occ =
                system->no_electrons(niedoida::core::SPIN_ALPHA);

            double eps_homo = e(no_occ - 1);
            double eps_lumo = e(no_occ);

            const double ef = (eps_homo + eps_lumo) / 2;
            m_ef.resize(m_e.size());

            for (std::size_t i = 0; i < m_ef.size(); ++i)
                m_ef(i) = m_e(i) - ef;

            const double meps = m_eps;

            niedoida::io::Log::Section section("lt-mp2");
            for (unsigned iii = 0; iii < quadrature.size(); iii++) {
                niedoida::io::Log::Section section("lt-mp2 iteration");

                double t = quadrature[iii].first;
                double w = quadrature[iii].second;

                m_eps = meps / w;

                {
                    niedoida::io::Log::Section section(
                        "creating common matrices");
                    m_X = X_density_matrix(C, no_occ, m_no_frozen, m_ef, t);
                    m_Y = Y_density_matrix(C, no_occ, m_no_deleted, m_ef, t);

                    la::resize(m_max_Y_sh, m_no_shells);

                    for (std::size_t i = 0; i < m_no_shells; ++i) {
                        const unsigned pf = m_first_contraction_in_shell[i];
                        const unsigned ps = m_shell_sizes[i];
                        double max_Y = 0;
                        for (std::size_t j = pf; j < pf + ps; ++j)
                            for (std::size_t k = 0; k < m_n; ++k)
                                if (std::abs(m_Y(j, k)) > max_Y)
                                    max_Y = std::abs(m_Y(j, k));
                        m_max_Y_sh(i) = max_Y;
                    }

                    generate_BCD(m_X, m_Y);

                    niedoida::io::Log::instance().write(
                        niedoida::io::Logger::DEBUG, "t", t);
                    niedoida::io::Log::instance().write(
                        niedoida::io::Logger::DEBUG, "w", w);

                    matrices_max_elements();
                }

                std::vector<std::size_t> il;
                {
                    niedoida::io::Log::Section section("building batchs");

                    il = split(memory_pool, m_n);
                }

                niedoida::io::Log::instance().write(niedoida::io::Logger::DEBUG,
                                                    "total_no_passes",
                                                    int(il.size() - 1));

                double partial_e2_contrib = 0;

                {

                    std::unique_ptr<niedoida::misc::Dispatcher> d =
                        niedoida::misc::dispatcher(
                            m_comm,
                            il.size() - 1,
                            niedoida::misc::STATIC_DISPATCHING_ALGORITHM);

                    while (niedoida::misc::Dispatcher::TaskInfo task_info =
                               d->get_task()) {

                        for (std::size_t p = task_info->first;
                             p < task_info->second;
                             ++p) {

                            niedoida::io::Log::Section section("pass");
                            niedoida::io::Log::instance().write(
                                niedoida::io::Logger::DEBUG, "pass", int(p));

                            const std::size_t ib = il[p];
                            const std::size_t ie = il[p + 1];

                            niedoida::io::Log::instance().write(
                                niedoida::io::Logger::DEBUG, "ib", int(ib));
                            niedoida::io::Log::instance().write(
                                niedoida::io::Logger::DEBUG, "ie", int(ie));

                            {
                                niedoida::io::Log::Section section(
                                    "creating local prescreening matrices");
                                make_local_matrices(ib, ie);
                            }

                            std::unique_ptr<Integrals> d2(new Integrals);

                            {
                                niedoida::io::Log::Section section(
                                    "creating d2");
                                make_d2(ib, ie, *d2);
                            }

                            {
                                niedoida::io::Log::Section section(
                                    "transforming d0 -> d2");
                                trans12(ib, ie, *d2);
                            }

                            {
                                niedoida::io::Log::Section section(
                                    "transforming d2 -> d4 and calculating "
                                    "partial correction");

                                std::vector<bool> j_bool(m_n);
                                for (std::size_t i = 0; i < m_n; ++i)
                                    j_bool[i] = false;

                                for (std::size_t i = ib; i < ie; ++i)
                                    for (std::size_t j = 0; j < m_n; ++j)
                                        if (m_eps <
                                            m_D(i, j) * m_max_D *
                                                (2 * m_A(i, j) * m_max_A +
                                                 m_max_A_row(i) *
                                                     m_max_A_row(j)))
                                            j_bool[j] = true;

                                std::vector<std::size_t> J;
                                for (std::size_t j = 0; j < m_n; ++j)
                                    if (j_bool[j]) {
                                        J.push_back(j);
                                    }

                                const std::size_t microbatch_size = 16;

                                std::size_t no_microbatches =
                                    J.size() / microbatch_size;
                                const std::size_t overhead =
                                    J.size() % microbatch_size;
                                if (overhead)
                                    no_microbatches++;

                                std::size_t first = 0;

                                for (std::size_t i = 0; i < no_microbatches;
                                     ++i) {

                                    std::size_t size;
                                    if (i == no_microbatches - 1 && overhead) {
                                        size = overhead;
                                    } else {
                                        size = microbatch_size;
                                    }

                                    std::unique_ptr<Integrals> partial_d3(
                                        new Integrals);

                                    {
                                        niedoida::io::Log::Section section(
                                            "creating partial d3");
                                        make_partial_d3(ib,
                                                        ie,
                                                        &J[first],
                                                        size,
                                                        *partial_d3);
                                    }

                                    {
                                        niedoida::io::Log::Section section(
                                            "transforming d2 -> partial d3");
                                        trans_partial_3(ib,
                                                        ie,
                                                        &J[first],
                                                        size,
                                                        *d2,
                                                        *partial_d3);
                                    }

                                    std::unique_ptr<Integrals> partial_d4(
                                        new Integrals);

                                    {
                                        niedoida::io::Log::Section section(
                                            "creating partial d4");
                                        make_partial_d4(ib,
                                                        ie,
                                                        &J[first],
                                                        size,
                                                        *partial_d4);
                                    }

                                    {
                                        niedoida::io::Log::Section section(
                                            "transforming partial d3 -> "
                                            "partial d4");
                                        trans_partial_4(ib,
                                                        ie,
                                                        &J[first],
                                                        size,
                                                        *partial_d3,
                                                        *partial_d4);
                                    }

                                    partial_d3.reset(0);

                                    Integrals_sh partial_d_sh;
                                    {
                                        niedoida::io::Log::Section section(
                                            "creating partial d_sh");
                                        make_partial_d_sh(partial_d_sh,
                                                          *partial_d4);
                                    }

                                    {
                                        niedoida::io::Log::Section section(
                                            "calculating partial energy "
                                            "contribution");
                                        partial_e2_contrib -=
                                            energy_partial_contribution(
                                                partial_d_sh, *partial_d4) *
                                            w;
                                    }

                                    first += microbatch_size;
                                } // microbatch
                            }     // d2->d4
                        }         // pass
                    }             // task
                }                 // parallel

                double e2_contrib = 0;

                boost::mpi::all_reduce(m_comm,
                                       &partial_e2_contrib,
                                       1,
                                       &e2_contrib,
                                       std::plus<double>());

                m_e2 += e2_contrib;

                niedoida::io::Log::instance().write(
                    niedoida::io::Logger::DEBUG, "partial MP2 energy", m_e2);

            } // quadrature point
        }

        unsigned long long RHF_LT_AO_MP2::subd2_size(std::size_t ib,
                                                     std::size_t ie)
        {
            unsigned long long s = 0;

            Eigen::MatrixXd AD2 = Eigen::MatrixXd::Zero(ie - ib, m_n);
            for (std::size_t i = ib; i < ie; ++i)
                for (std::size_t j = 0; j < m_n; ++j)
                    AD2(i - ib, j) = 2 * m_A(i, j) * m_D(i, j);

            Eigen::VectorXd maxAD2 = Eigen::VectorXd::Zero(ie - ib);
            for (std::size_t i = ib; i < ie; ++i)
                maxAD2(i - ib) = 2 * m_max_A_row(i) * m_max_D_row(i);

            {
                std::unique_ptr<niedoida::misc::Dispatcher> d =
                    niedoida::misc::dispatcher(m_comm, m_n);

                while (niedoida::misc::Dispatcher::TaskInfo task_info =
                           d->get_task()) {

                    for (std::size_t l = task_info->first;
                         l < task_info->second;
                         ++l) {

                        std::size_t l2size = 0;

                        for (std::size_t k = 0; k <= l; ++k) {
                            const double pr0 =
                                m_max_D * m_A(k, l) *
                                std::max(2 * m_max_A * m_D(k, l) +
                                             m_max_C_col(l) * m_max_B_row(k),
                                         2 * m_max_A * m_D(l, k) +
                                             m_max_C_col(k) * m_max_B_row(l));
                            if (m_eps < pr0)
                                m_indices_buf2[l2size++] = k;
                        }

                        if (!l2size)
                            continue;

                        s += 3 * sizeof(void*&) +
                             l2size * (sizeof(std::size_t) +
                                       sizeof(Integrals::Level3*));

                        for (std::size_t ki = 0; ki < l2size; ++ki) {
                            const std::size_t k = m_indices_buf2[ki];

                            const double Akl = m_A(k, l);
                            const double AklDlk = Akl * m_D(l, k);
                            const double AklDkl = Akl * m_D(k, l);
                            const double maxBkAkl = m_max_B_row(k) * Akl;
                            const double maxBlAkl = m_max_B_row(l) * Akl;
                            const double* maxAD2ip = &maxAD2(0);
                            const double* maxDip = &m_max_D_row(ib);

                            std::size_t l3size = 0;
                            for (std::size_t i = ib; i < ie; ++i) {
                                const double maxAD2i = *maxAD2ip++;
                                const double maxDi = *maxDip++;
                                if (m_eps <
                                    std::max(maxAD2i * AklDkl +
                                                 maxBkAkl * maxDi * m_C(i, l),
                                             maxAD2i * AklDlk +
                                                 maxBlAkl * maxDi * m_C(i, k)))
                                    m_indices_buf3[l3size++] = i;
                            }

                            if (!l3size) {
                                continue;
                            }

                            s += 3 * sizeof(void*) +
                                 l3size * (sizeof(std::size_t) +
                                           sizeof(Integrals::Level4*));

                            for (std::size_t ii = 0; ii < l3size; ++ii) {

                                const std::size_t i = m_indices_buf3[ii];

                                std::size_t l4size = 0;
                                const double Cil = m_C(i, l);
                                const double Cik = m_C(i, k);
                                const double AklCil = Akl * Cil;
                                const double AklCik = Akl * Cik;

                                for (std::size_t j = 0; j < m_n; ++j) {
                                    const double AD2ij = AD2(i - ib, j);
                                    const double Dij = m_D(i, j);
                                    if (m_eps <
                                        std::max(AD2ij * AklDkl +
                                                     Dij * AklCil * m_B(k, j),
                                                 AD2ij * AklDlk +
                                                     Dij * AklCik * m_B(l, j)))
                                        m_indices_buf4[l4size++] = j;
                                }

                                if (l4size)
                                    s += sizeof(std::size_t) +
                                         sizeof(std::size_t*) +
                                         sizeof(double*) +
                                         l4size * (sizeof(std::size_t) +
                                                   sizeof(double));
                            }
                        }
                    }
                }
            }

            double t;

            double ss = s;

            boost::mpi::all_reduce(m_comm, &ss, 1, &t, std::plus<double>());

            return (unsigned long long)t;
        }

        void
        RHF_LT_AO_MP2::trans12(std::size_t ib, std::size_t ie, Integrals& d2)
        {
            unsigned long long counter_shells = 0;
            m_requests.clear();
            double* buf_ptr = m_buf.data();

            Eigen::MatrixXd BC2 = Eigen::MatrixXd::Zero(ie - ib, m_n);
            for (std::size_t i = ib; i < ie; ++i)
                for (std::size_t j = 0; j < m_n; ++j)
                    BC2(i - ib, j) = 2 * m_B(i, j) * m_C(i, j);

            const niedoida::core::ShellPairIndexGenerator a_begin(m_no_shells);
            const niedoida::core::ShellPairIndexGenerator a_end =
                a_begin.make_end();

            for (niedoida::core::ShellPairIndexGenerator a = a_begin;
                 a != a_end;
                 ++a) {
                const std::size_t r = (*a)[0];
                const std::size_t s = (*a)[1];

                if (m_eps >=
                    m_A_sh(r, s) * m_max_A *
                        std::max(2 * m_max_D * m_D_sh(r, s) +
                                     m_max_D_col_local(s) * m_max_D_row(r),
                                 2 * m_max_D * m_D_sh(s, r) +
                                     m_max_D_col_local(r) * m_max_D_row(s)))
                    continue;

                const std::size_t rs = m_shell_sizes[r];
                const std::size_t ss = m_shell_sizes[s];
                const std::size_t rf = m_first_contraction_in_shell[r];
                const std::size_t sf = m_first_contraction_in_shell[s];

                std::vector<Integrals::Level4*> partial_d1(rs * ss * m_n);

                bool rs_significant = false;

                for (std::size_t ll = 0; ll < ss; ++ll)
                    for (std::size_t kk = 0; kk < rs && kk + rf <= ll + sf;
                         ++kk) {
                        const std::size_t l = ll + sf;
                        const std::size_t k = kk + rf;

                        const double AklDkl = m_A(k, l) * m_D(k, l);
                        const double AklDlk = m_A(k, l) * m_D(l, k);

                        for (std::size_t j = 0; j < m_n; ++j) {

                            const double AklDkj = m_A(k, l) * m_D(k, j);
                            const double AklDlj = m_A(k, l) * m_D(l, j);

                            std::size_t l4size = 0;
                            for (std::size_t i = ib; i < ie; ++i) {

                                const double BC2ij = BC2(i - ib, j);
                                const double Bij = m_B(i, j);

                                if (m_eps <
                                    std::max(BC2ij * AklDkl +
                                                 m_C(i, l) * AklDkj * Bij,
                                             BC2ij * AklDlk +
                                                 m_C(i, k) * AklDlj * Bij))
                                    m_indices_buf4[l4size++] = i;
                            }

                            if (l4size) {
                                rs_significant = true;
                                Integrals::Level4* l4 =
                                    new Integrals::Level4(l4size);
                                partial_d1[ll * rs * m_n + kk * m_n + j] = l4;
                                std::memcpy(l4->indices,
                                            m_indices_buf4.get(),
                                            l4size * sizeof(std::size_t));
                            }
                        }
                    }

                if (!rs_significant)
                    continue;

                const niedoida::core::ShellPairIndexGenerator b_begin(
                    m_no_shells);
                const niedoida::core::ShellPairIndexGenerator b_end =
                    b_begin.make_end();

                for (niedoida::core::ShellPairIndexGenerator b = b_begin;
                     b != b_end;
                     ++b) {

                    const std::size_t p = (*b)[0];
                    const std::size_t q = (*b)[1];

                    const double max_XY_sh =
                        std::max(m_X_local_sh(p) * m_max_Y_sh(q),
                                 m_X_local_sh(q) * m_max_Y_sh(p));

                    if (m_eps < max_XY_sh * m_A_sh(p, q) * m_A_sh(r, s)) {

                        const double D_s1 =
                            std::max(2 * m_D_sh_local(p, q) * m_D_sh(r, s) +
                                         m_D_sh_local(p, s) * m_D_sh(r, q),
                                     2 * m_D_sh_local(p, q) * m_D_sh(s, r) +
                                         m_D_sh_local(p, r) * m_D_sh(s, q));

                        const double D_s2 =
                            std::max(2 * m_D_sh_local(q, p) * m_D_sh(r, s) +
                                         m_D_sh_local(q, s) * m_D_sh(r, p),
                                     2 * m_D_sh_local(q, p) * m_D_sh(s, r) +
                                         m_D_sh_local(q, r) * m_D_sh(s, p));

                        const double D_s = std::max(D_s1, D_s2);

                        niedoida::core::ShellQuartetIndex sqi = {
                            {static_cast<unsigned>(p),
                             static_cast<unsigned>(q),
                             static_cast<unsigned>(r),
                             static_cast<unsigned>(s)}};

                        if (m_schwartz.max_integral(sqi) * D_s >= m_eps) {
                            const niedoida::core::Request request = {
                                sqi, false, buf_ptr};
                            m_requests.push_back(request);
                            counter_shells++;

                            buf_ptr +=
                                m_shell_sizes[sqi[0]] * m_shell_sizes[sqi[1]] *
                                m_shell_sizes[sqi[2]] * m_shell_sizes[sqi[3]];
                        }
                    }

                    const std::size_t no_requests = m_requests.size();
                    if (no_requests == m_max_no_requests ||
                        std::next(b) == b_end) {
                        m_2ei->calc(m_requests);

                        for (std::size_t j = 0; j < no_requests; ++j) {

                            const niedoida::core::Request& req = m_requests[j];

                            double* result = req.results;

                            const std::size_t p = req.shells[0];
                            const std::size_t q = req.shells[1];

                            const std::size_t ps = m_shell_sizes[p];
                            const std::size_t qs = m_shell_sizes[q];

                            const std::size_t pf =
                                m_first_contraction_in_shell[p];
                            const std::size_t qf =
                                m_first_contraction_in_shell[q];

                            for (std::size_t l = sf; l < sf + ss; ++l)
                                for (std::size_t k = rf;
                                     k < std::min(l + 1, rf + rs);
                                     ++k)
                                    for (std::size_t j = qf; j < qf + qs; ++j)
                                        for (std::size_t i = pf;
                                             i < std::min(j + 1, pf + ps);
                                             ++i) {
                                            const double g =
                                                *(result +
                                                  ((((i - pf) * qs + (j - qf)) *
                                                        rs +
                                                    (k - rf)) *
                                                   ss) +
                                                  (l - sf));

                                            const double ag = std::abs(g);

                                            if (m_eps < ag * m_X_local(i)) {
                                                Integrals::Level4* l4 =
                                                    partial_d1[(l - sf) * rs *
                                                                   m_n +
                                                               (k - rf) * m_n +
                                                               j];
                                                if (l4) {
                                                    const std::size_t l4size =
                                                        l4->size;
                                                    for (std::size_t gamma_j =
                                                             0;
                                                         gamma_j < l4size;
                                                         ++gamma_j) {
                                                        const std::size_t
                                                            gamma =
                                                                l4->indices
                                                                    [gamma_j];
                                                        l4->values[gamma_j] +=
                                                            g * m_X(i, gamma);
                                                    }
                                                }
                                            }

                                            if (i != j &&
                                                m_eps < ag * m_X_local(j)) {
                                                Integrals::Level4* l4 =
                                                    partial_d1[(l - sf) * rs *
                                                                   m_n +
                                                               (k - rf) * m_n +
                                                               i];
                                                if (l4) {
                                                    const std::size_t l4size =
                                                        l4->size;
                                                    for (std::size_t gamma_j =
                                                             0;
                                                         gamma_j < l4size;
                                                         ++gamma_j) {
                                                        const std::size_t
                                                            gamma =
                                                                l4->indices
                                                                    [gamma_j];
                                                        l4->values[gamma_j] +=
                                                            g * m_X(j, gamma);
                                                    }
                                                }
                                            }
                                        }
                        }

                        m_requests.clear();
                        buf_ptr = m_buf.data();
                    }
                }

                for (std::size_t l = sf; l < sf + ss; ++l) {

                    Integrals::Level2* l2 = d2.roots[l];
                    if (!l2)
                        continue;

                    for (std::size_t k = rf; k < std::min(rs + rf, l + 1);
                         ++k) {

                        const std::size_t l2size = l2->size();

                        std::size_t ki;
                        for (ki = 0; ki < l2size; ++ki) {
                            if ((*l2)[ki].first == k)
                                break;
                        }

                        if (ki == l2size)
                            continue;

                        Integrals::Level3* l3 = (*l2)[ki].second;
                        if (!l3)
                            continue;

                        const std::size_t l3size = l3->size();

                        for (std::size_t j = 0; j < m_n; ++j) {

                            const Integrals::Level4* l4 =
                                partial_d1[(l - sf) * rs * m_n +
                                           (k - rf) * m_n + j];
                            if (!l4)
                                continue;

                            for (std::size_t ii = 0; ii < l4->size; ++ii) {
                                const double g = l4->values[ii];
                                const std::size_t i = l4->indices[ii];

                                std::size_t I;
                                for (I = 0; I < l3size; ++I) {
                                    if ((*l3)[I].first == i)
                                        break;
                                }

                                if (I == l3size)
                                    continue;

                                Integrals::Level4* ll4 = (*l3)[I].second;
                                if (!ll4)
                                    continue;

                                const std::size_t l4size = ll4->size;

                                for (std::size_t gamma_j = 0; gamma_j < l4size;
                                     ++gamma_j) {
                                    const std::size_t gamma =
                                        ll4->indices[gamma_j];
                                    ll4->values[gamma_j] += g * m_Y(j, gamma);
                                }
                            }
                        }
                    }
                }

                for (std::size_t i = 0; i < rs * ss * m_n; ++i)
                    delete partial_d1[i];
            }
        }

        void
        RHF_LT_AO_MP2::make_d2(std::size_t ib, std::size_t ie, Integrals& d2)
        {
#ifdef HAVE_MALLINFO
            struct mallinfo2 minfo0 = mallinfo2();
#endif

            unsigned long long counter_ints = 0;

            Eigen::MatrixXd AD2 = Eigen::MatrixXd::Zero(ie - ib, m_n);
            for (std::size_t i = ib; i < ie; ++i)
                for (std::size_t j = 0; j < m_n; ++j)
                    AD2(i - ib, j) = 2 * m_A(i, j) * m_D(i, j);

            Eigen::VectorXd maxAD2 = Eigen::VectorXd::Zero(ie - ib);
            for (std::size_t i = ib; i < ie; ++i)
                maxAD2(i - ib) = 2 * m_max_A_row(i) * m_max_D_row(i);

            d2.roots.resize(m_n, 0);
            for (std::size_t l = 0; l < m_n; ++l) {

                std::size_t l2size = 0;
                for (std::size_t k = 0; k <= l; ++k) {
                    const double pr0 =
                        m_max_D * m_A(k, l) *
                        std::max(2 * m_max_A * m_D(k, l) +
                                     m_max_C_col(l) * m_max_B_row(k),
                                 2 * m_max_A * m_D(l, k) +
                                     m_max_C_col(k) * m_max_B_row(l));
                    if (m_eps < pr0)
                        m_indices_buf2[l2size++] = k;
                }

                if (!l2size) {
                    d2.roots[l] = 0;
                    continue;
                }

                Integrals::Level2* l2 = new Integrals::Level2(l2size);
                d2.roots[l] = l2;

                for (std::size_t ki = 0; ki < l2size; ++ki) {
                    const std::size_t k = m_indices_buf2[ki];

                    const double Akl = m_A(k, l);
                    const double AklDlk = Akl * m_D(l, k);
                    const double AklDkl = Akl * m_D(k, l);
                    const double maxBkAkl = m_max_B_row(k) * Akl;
                    const double maxBlAkl = m_max_B_row(l) * Akl;
                    const double* maxAD2ip = &maxAD2(0);
                    const double* maxDip = &m_max_D_row(ib);

                    std::size_t l3size = 0;
                    for (std::size_t i = ib; i < ie; ++i) {
                        const double maxAD2i = *maxAD2ip++;
                        const double maxDi = *maxDip++;
                        if (m_eps < std::max(maxAD2i * AklDkl +
                                                 maxBkAkl * maxDi * m_C(i, l),
                                             maxAD2i * AklDlk +
                                                 maxBlAkl * maxDi * m_C(i, k)))
                            m_indices_buf3[l3size++] = i;
                    }

                    if (!l3size) {
                        (*l2)[ki] = std::make_pair(k, (Integrals::Level3*)0);
                        continue;
                    }

                    Integrals::Level3* l3 = new Integrals::Level3(l3size);
                    (*l2)[ki] = std::make_pair(k, l3);

                    for (std::size_t ii = 0; ii < l3size; ++ii) {

                        const std::size_t i = m_indices_buf3[ii];

                        std::size_t l4size = 0;
                        const double Cil = m_C(i, l);
                        const double Cik = m_C(i, k);
                        const double AklCil = Akl * Cil;
                        const double AklCik = Akl * Cik;

                        for (std::size_t j = 0; j < m_n; ++j) {
                            const double AD2ij = AD2(i - ib, j);
                            const double Dij = m_D(i, j);
                            if (m_eps <
                                std::max(
                                    AD2ij * AklDkl + Dij * AklCil * m_B(k, j),
                                    AD2ij * AklDlk + Dij * AklCik * m_B(l, j)))
                                m_indices_buf4[l4size++] = j;
                        }

                        if (l4size) {
                            Integrals::Level4* l4 =
                                new Integrals::Level4(l4size);
                            (*l3)[ii] = std::make_pair(i, l4);
                            std::memcpy(l4->indices,
                                        m_indices_buf4.get(),
                                        l4size * sizeof(std::size_t));
                            counter_ints += l4size;
                        } else {
                            (*l3)[ii] =
                                std::make_pair(i, (Integrals::Level4*)0);
                        }
                    }
                }
            }
#ifdef HAVE_MALLINFO
            struct mallinfo2 minfo1 = mallinfo2();

            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "tree size (MB)",
                (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
        }

        void RHF_LT_AO_MP2::make_partial_d3(std::size_t ib,
                                            std::size_t ie,
                                            std::size_t* J,
                                            std::size_t J_size,
                                            Integrals& d3)
        {
#ifdef HAVE_MALLINFO
            struct mallinfo2 minfo0 = mallinfo2();
#endif

            d3.roots.resize(m_n, 0);
            for (std::size_t i = ib; i < ie; ++i) {

                std::size_t l2size = 0;
                for (std::size_t ji = 0; ji < J_size; ++ji) {
                    const std::size_t j = J[ji];
                    if (m_eps < m_D(i, j) * m_max_B *
                                    (2 * m_A(i, j) * m_max_C +
                                     m_max_C_row(i) * m_max_A_row(j))) {
                        m_indices_buf2[l2size++] = j;
                    }
                }

                if (!l2size) {
                    d3.roots[i] = 0;
                    continue;
                }

                Integrals::Level2* l2 = new Integrals::Level2(l2size);
                d3.roots[i] = l2;

                for (std::size_t ji = 0; ji < l2size; ++ji) {
                    const std::size_t j = m_indices_buf2[ji];

                    std::size_t l3size = 0;
                    for (std::size_t l = 0; l < m_n; ++l) {
                        if (m_eps < m_D(i, j) * m_max_B_col(l) *
                                        (2 * m_A(i, j) * m_max_C_col(l) +
                                         m_C(i, l) * m_max_A_row(j))) {
                            m_indices_buf3[l3size++] = l;
                        }
                    }

                    if (!l3size) {
                        (*l2)[ji] = std::make_pair(j, (Integrals::Level3*)0);
                        continue;
                    }

                    Integrals::Level3* l3 = new Integrals::Level3(l3size);
                    (*l2)[ji] = std::make_pair(j, l3);

                    for (std::size_t li = 0; li < l3size; ++li) {
                        const std::size_t l = m_indices_buf3[li];

                        std::size_t l4size = 0;
                        for (std::size_t k = 0; k < m_n; ++k) {
                            if (m_eps < m_D(i, j) * m_B(k, l) *
                                            (2 * m_A(i, j) * m_C(k, l) +
                                             m_C(i, l) * m_A(k, j))) {
                                m_indices_buf4[l4size++] = k;
                            }
                        }

                        if (!l4size) {
                            (*l3)[li] =
                                std::make_pair(l, (Integrals::Level4*)0);
                            continue;
                        }

                        Integrals::Level4* l4 = new Integrals::Level4(l4size);
                        (*l3)[li] = std::make_pair(l, l4);

                        std::memcpy(l4->indices,
                                    m_indices_buf4.get(),
                                    l4size * sizeof(std::size_t));
                    }
                }
            }

#ifdef HAVE_MALLINFO
            struct mallinfo2 minfo1 = mallinfo2();

            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "tree size (MB)",
                (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
        }

        void RHF_LT_AO_MP2::make_partial_d4(std::size_t ib,
                                            std::size_t ie,
                                            std::size_t* J,
                                            std::size_t J_size,
                                            Integrals& d4)
        {
#ifdef HAVE_MALLINFO
            struct mallinfo2 minfo0 = mallinfo2();
#endif

            d4.roots.resize(m_n, 0);
            for (std::size_t i = ib; i < ie; ++i) {

                std::size_t l2size = 0;
                for (std::size_t ji = 0; ji < J_size; ++ji) {
                    const std::size_t j = J[ji];
                    if (m_eps < m_D(i, j) * m_max_D *
                                    (2 * m_A(i, j) * m_max_A +
                                     m_max_A_row(i) * m_max_A_row(j))) {
                        m_indices_buf2[l2size++] = j;
                    }
                }

                if (!l2size) {
                    d4.roots[i] = 0;
                    continue;
                }

                Integrals::Level2* l2 = new Integrals::Level2(l2size);
                d4.roots[i] = l2;

                for (std::size_t ji = 0; ji < l2size; ++ji) {
                    const std::size_t j = m_indices_buf2[ji];

                    std::size_t l3size = 0;
                    for (std::size_t k = 0; k <= i; ++k) {
                        if (m_eps < m_D(i, j) * m_max_D_row(k) *
                                        (2 * m_A(i, j) * m_max_A_row(k) +
                                         m_max_A_row(i) * m_A(k, j))) {
                            m_indices_buf3[l3size++] = k;
                        }
                    }

                    if (!l3size) {
                        (*l2)[ji] = std::make_pair(j, (Integrals::Level3*)0);
                        continue;
                    }

                    Integrals::Level3* l3 = new Integrals::Level3(l3size);
                    (*l2)[ji] = std::make_pair(j, l3);

                    for (std::size_t ki = 0; ki < l3size; ++ki) {
                        const std::size_t k = m_indices_buf3[ki];

                        std::size_t l4size = 0;
                        const std::size_t l_max = (i == k ? j + 1 : m_n);
                        for (std::size_t l = 0; l < l_max; ++l) {
                            if (m_eps < m_D(i, j) * m_D(k, l) *
                                            (2 * m_A(i, j) * m_A(k, l) +
                                             m_A(i, l) * m_A(k, j))) {
                                m_indices_buf4[l4size++] = l;
                            }
                        }

                        if (!l4size) {
                            (*l3)[ki] =
                                std::make_pair(k, (Integrals::Level4*)0);
                            continue;
                        }

                        Integrals::Level4* l4 = new Integrals::Level4(l4size);
                        (*l3)[ki] = std::make_pair(k, l4);

                        std::memcpy(l4->indices,
                                    m_indices_buf4.get(),
                                    l4size * sizeof(std::size_t));
                    }
                }
            }

#ifdef HAVE_MALLINFO
            struct mallinfo2 minfo1 = mallinfo2();

            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "tree size (MB)",
                (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
        }

        void RHF_LT_AO_MP2::trans_partial_3(std::size_t ib,
                                            std::size_t ie,
                                            std::size_t* J_set,
                                            std::size_t J_size,
                                            Integrals& d2,
                                            Integrals& d3)
        {
            const std::size_t jb = J_set[0];
            const std::size_t je = J_set[J_size - 1] + 1;

            for (std::size_t l = 0; l < d2.roots.size(); ++l) {
                Integrals::Level2* l2 = d2.roots[l];
                if (!l2)
                    continue;

                for (std::size_t ki = 0; ki < l2->size(); ++ki) {
                    Integrals::Level3* l3 = (*l2)[ki].second;
                    if (!l3)
                        continue;
                    const std::size_t k = (*l2)[ki].first;

                    const std::size_t l3size = l3->size();

                    std::size_t I;
                    for (I = 0; I < l3size; ++I)
                        if ((*l3)[I].first >= ib)
                            break;

                    if (I == l3size)
                        continue;

                    if ((*l3)[I].first >= ie)
                        continue;

                    for (std::size_t ii = I;
                         (*l3)[ii].first < ie && ii < l3size;
                         ++ii) {
                        Integrals::Level4* l4 = (*l3)[ii].second;
                        if (!l4)
                            continue;

                        const std::size_t i = (*l3)[ii].first;

                        const std::size_t l4size = l4->size;

                        std::size_t J;
                        for (J = 0; J < l4size; ++J)
                            if (l4->indices[J] >= jb)
                                break;

                        if (J == l4size)
                            continue;

                        if (l4->indices[J] >= je)
                            continue;

                        for (std::size_t jj = J;
                             l4->indices[jj] < je && jj < l4size;
                             ++jj) {
                            const std::size_t j = l4->indices[jj];
                            trans3partial(i, j, k, l, l4->values[jj], d3);
                        }
                    }
                }
            }
        }

        void RHF_LT_AO_MP2::trans_partial_4(std::size_t ib,
                                            std::size_t ie,
                                            std::size_t* J_set,
                                            std::size_t J_size,
                                            Integrals& d3,
                                            Integrals& d4)
        {
            const std::size_t jb = J_set[0];
            const std::size_t je = J_set[J_size - 1] + 1;

            for (std::size_t i = ib; i < ie; ++i) {
                Integrals::Level2* l2 = d3.roots[i];
                if (!l2)
                    continue;

                const std::size_t l2size = l2->size();

                std::size_t J;
                for (J = 0; J < l2size; ++J)
                    if ((*l2)[J].first >= jb)
                        break;

                if (J == l2size)
                    continue;

                if ((*l2)[J].first >= je)
                    continue;

                for (std::size_t jj = J; (*l2)[jj].first < je && jj < l2size;
                     ++jj) {
                    Integrals::Level3* l3 = (*l2)[jj].second;
                    if (!l3)
                        continue;

                    const std::size_t j = (*l2)[jj].first;

                    for (std::size_t li = 0; li < l3->size(); ++li) {
                        Integrals::Level4* l4 = (*l3)[li].second;
                        if (!l4)
                            continue;

                        const std::size_t l = (*l3)[li].first;
                        const std::size_t l4size = l4->size;

                        for (std::size_t ki = 0; ki < l4size; ++ki)
                            trans4partial(
                                i, j, l4->indices[ki], l, l4->values[ki], d4);
                    }
                }
            }
        }

        void RHF_LT_AO_MP2::trans3partial(std::size_t i,
                                          std::size_t j,
                                          std::size_t k,
                                          std::size_t l,
                                          double g,
                                          Integrals& d3)
        {
            Integrals::Level2* l2 = d3.roots[i];
            if (!l2)
                return;

            const std::size_t l2size = l2->size();

            std::size_t ji;
            for (ji = 0; ji < l2size; ++ji) {
                if ((*l2)[ji].first == j)
                    break;
            }

            if (ji == l2size)
                return;

            Integrals::Level3* l3 = (*l2)[ji].second;
            if (!l3)
                return;

            const std::size_t l3size = l3->size();

            std::size_t li;

            for (li = 0; li < l3size; ++li) {
                if ((*l3)[li].first == l)
                    break;
            }

            if (li != l3size) {
                Integrals::Level4* l4 = (*l3)[li].second;
                if (l4) {
                    for (std::size_t gamma_k = 0; gamma_k < l4->size;
                         ++gamma_k) {
                        const std::size_t gamma = l4->indices[gamma_k];
                        l4->values[gamma_k] += g * m_X(k, gamma);
                    }
                }
            }

            if (k != l) {
                for (li = 0; li < l3size; ++li) {
                    if ((*l3)[li].first == k)
                        break;
                }
                if (li != l3size) {
                    Integrals::Level4* l4 = (*l3)[li].second;
                    if (l4) {
                        for (std::size_t gamma_k = 0; gamma_k < l4->size;
                             ++gamma_k) {
                            const std::size_t gamma = l4->indices[gamma_k];
                            l4->values[gamma_k] += g * m_X(l, gamma);
                        }
                    }
                }
            }
        }

        void RHF_LT_AO_MP2::trans4partial(std::size_t i,
                                          std::size_t j,
                                          std::size_t k,
                                          std::size_t l,
                                          double g,
                                          Integrals& d4)
        {
            Integrals::Level2* l2 = d4.roots[i];
            if (!l2)
                return;

            const std::size_t l2size = l2->size();

            std::size_t ji;
            for (ji = 0; ji < l2size; ++ji) {
                if ((*l2)[ji].first == j)
                    break;
            }

            if (ji == l2size)
                return;

            Integrals::Level3* l3 = (*l2)[ji].second;
            if (!l3)
                return;

            const std::size_t l3size = l3->size();

            std::size_t ki;

            for (ki = 0; ki < l3size; ++ki) {
                if ((*l3)[ki].first == k)
                    break;
            }

            if (ki == l3size)
                return;

            Integrals::Level4* l4 = (*l3)[ki].second;

            if (!l4)
                return;
            for (std::size_t gamma_l = 0; gamma_l < l4->size; ++gamma_l) {
                const std::size_t gamma = l4->indices[gamma_l];
                l4->values[gamma_l] += g * m_Y(l, gamma);
            }
        }

        void RHF_LT_AO_MP2::make_partial_d_sh(Integrals_sh& d_sh,
                                              const Integrals& d4)
        {
#ifdef HAVE_MALLINFO
            struct mallinfo2 minfo0 = mallinfo2();
#endif
            d_sh.roots.resize(m_no_shells, 0);
            std::vector<std::size_t> tmp_sh(m_n);

            for (std::size_t i = 0; i < m_no_shells; ++i) {
                const unsigned pf = m_first_contraction_in_shell[i];
                const unsigned ps = m_shell_sizes[i];
                for (std::size_t j = pf; j < pf + ps; ++j)
                    tmp_sh[j] = i;
            }

            for (std::size_t i = 0; i < d4.roots.size(); ++i) {
                Integrals::Level2* l2 = d4.roots[i];
                if (!l2)
                    continue;
                for (std::size_t jj = 0; jj < l2->size(); ++jj) {
                    Integrals::Level3* l3 = (*l2)[jj].second;
                    if (!l3)
                        continue;
                    const std::size_t j = (*l2)[jj].first;
                    for (std::size_t kk = 0; kk < l3->size(); ++kk) {
                        Integrals::Level4* l4 = (*l3)[kk].second;
                        if (!l4)
                            continue;
                        const std::size_t k = (*l3)[kk].first;
                        for (std::size_t ll = 0; ll < l4->size; ++ll) {
                            const std::size_t l = l4->indices[ll];
                            const double g = l4->values[ll];

                            const std::size_t I = tmp_sh[i];
                            const std::size_t J = tmp_sh[j];
                            const std::size_t K = tmp_sh[k];
                            const std::size_t L = tmp_sh[l];
                            const niedoida::core::ShellQuartetIndex sqi = {
                                {static_cast<unsigned>(I),
                                 static_cast<unsigned>(J),
                                 static_cast<unsigned>(K),
                                 static_cast<unsigned>(L)}};
                            const niedoida::core::ShellQuartetIndex sqi_2 = {
                                {static_cast<unsigned>(I),
                                 static_cast<unsigned>(L),
                                 static_cast<unsigned>(K),
                                 static_cast<unsigned>(J)}};

                            std::size_t b;
                            std::size_t c;
                            std::size_t d;

                            Integrals_sh::Level2* ls2;
                            Integrals_sh::Level3* ls3;
                            Integrals_sh::Level4* ls4;

                            if (m_eps / 2 < std::abs(g) * 2 *
                                                m_schwartz.max_integral(sqi)) {

                                if (d_sh.roots[I] == 0) {
                                    ls2 = new Integrals_sh::Level2;
                                    d_sh.roots[I] = ls2;
                                } else
                                    ls2 = d_sh.roots[I];

                                for (b = 0; b < ls2->size(); ++b) {
                                    if ((*ls2)[b].first == J)
                                        break;
                                }
                                if (b == ls2->size()) {
                                    ls3 = new Integrals_sh::Level3;
                                    ls2->push_back(std::make_pair(J, ls3));
                                } else
                                    ls3 = (*ls2)[b].second;

                                for (c = 0; c < ls3->size(); ++c) {
                                    if ((*ls3)[c].first == K)
                                        break;
                                }
                                if (c == ls3->size()) {
                                    ls4 = new Integrals_sh::Level4;
                                    ls3->push_back(std::make_pair(K, ls4));
                                } else
                                    ls4 = (*ls3)[c].second;

                                for (d = 0; d < ls4->size(); ++d)
                                    if ((*ls4)[d] == L)
                                        break;
                                if (d == ls4->size())
                                    ls4->push_back(L);
                            }

                            if (m_eps / 2 <
                                std::abs(g) * m_schwartz.max_integral(sqi_2)) {
                                if (d_sh.roots[I] == 0) {
                                    ls2 = new Integrals_sh::Level2;
                                    d_sh.roots[I] = ls2;
                                } else
                                    ls2 = d_sh.roots[I];

                                for (b = 0; b < ls2->size(); ++b) {
                                    if ((*ls2)[b].first == L)
                                        break;
                                }
                                if (b == ls2->size()) {
                                    ls3 = new Integrals_sh::Level3;
                                    ls2->push_back(std::make_pair(L, ls3));
                                } else
                                    ls3 = (*ls2)[b].second;

                                for (c = 0; c < ls3->size(); ++c) {
                                    if ((*ls3)[c].first == K)
                                        break;
                                }
                                if (c == ls3->size()) {
                                    ls4 = new Integrals_sh::Level4;
                                    ls3->push_back(std::make_pair(K, ls4));
                                } else
                                    ls4 = (*ls3)[c].second;

                                for (d = 0; d < ls4->size(); ++d)
                                    if ((*ls4)[d] == J)
                                        break;
                                if (d == ls4->size())
                                    ls4->push_back(J);
                            }
                        }
                    }
                }
            }
#ifdef HAVE_MALLINFO
            struct mallinfo2 minfo1 = mallinfo2();

            niedoida::io::Log::instance().write(
                niedoida::io::Logger::DEBUG,
                "tree size (MB)",
                (minfo1.uordblks - minfo0.uordblks) / 1048576.0);
#endif
        }

        double RHF_LT_AO_MP2::energy_partial_contribution(Integrals_sh& d_sh,
                                                          const Integrals& d4)
        {

            m_requests.clear();
            double e2 = 0;
            double* buf_ptr = m_buf.data();

            const IJKLShellQuartetIndexIterator i_begin(&d_sh);
            const IJKLShellQuartetIndexIterator i_end = i_begin.make_end();
            for (IJKLShellQuartetIndexIterator i = i_begin; i != i_end; ++i) {
                const niedoida::core::ShellQuartetIndex sqi = *i;
                const niedoida::core::Request request = {sqi, false, buf_ptr};
                m_requests.push_back(request);

                buf_ptr += m_shell_sizes[sqi[0]] * m_shell_sizes[sqi[1]] *
                           m_shell_sizes[sqi[2]] * m_shell_sizes[sqi[3]];

                if (m_requests.size() == m_max_no_requests ||
                    std::next(i) == i_end) {
                    m_2ei->calc(m_requests);

                    for (std::size_t j = 0; j < m_requests.size(); ++j) {
                        const niedoida::core::Request& r = m_requests[j];
                        double* result = r.results;

                        const std::size_t P = r.shells[0];
                        const std::size_t Q = r.shells[1];
                        const std::size_t R = r.shells[2];
                        const std::size_t S = r.shells[3];

                        const unsigned ps = m_shell_sizes[P];
                        const unsigned qs = m_shell_sizes[Q];
                        const unsigned rs = m_shell_sizes[R];
                        const unsigned ss = m_shell_sizes[S];

                        const unsigned pf = m_first_contraction_in_shell[P];
                        const unsigned qf = m_first_contraction_in_shell[Q];
                        const unsigned rf = m_first_contraction_in_shell[R];
                        const unsigned sf = m_first_contraction_in_shell[S];

                        for (std::size_t i = pf; i < pf + ps; ++i) {
                            for (std::size_t j = qf; j < qf + qs; ++j) {
                                for (std::size_t k = rf; k < rf + rs; ++k) {
                                    for (std::size_t l = sf; l < sf + ss; ++l) {
                                        double g = *result++;

                                        if (i != k || j != l)
                                            g *= 2;

                                        Integrals::Level2* l2 = d4.roots[i];
                                        if (!l2)
                                            continue;

                                        if ((i > k || (i == k && j >= l)) &&
                                            m_eps / 2 < 2 * std::abs(g) *
                                                            m_D(i, j) *
                                                            m_D(k, l)) {
                                            std::size_t dji;
                                            for (dji = 0; dji < l2->size();
                                                 ++dji)
                                                if ((*l2)[dji].first == j)
                                                    break;
                                            if (dji != l2->size()) {
                                                std::size_t dki;
                                                Integrals::Level3* l3 =
                                                    (*l2)[dji].second;
                                                if (l3) {
                                                    for (dki = 0;
                                                         dki < l3->size();
                                                         ++dki)
                                                        if ((*l3)[dki].first ==
                                                            k)
                                                            break;
                                                    if (dki != l3->size()) {
                                                        std::size_t dli;
                                                        Integrals::Level4* l4 =
                                                            (*l3)[dki].second;
                                                        if (l4) {
                                                            for (dli = 0;
                                                                 dli < l4->size;
                                                                 ++dli)
                                                                if (l4->indices
                                                                        [dli] ==
                                                                    l)
                                                                    break;
                                                            if (dli != l4->size)
                                                                e2 += 2 * g *
                                                                      l4->values
                                                                          [dli];
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        if ((i > k || (i == k && l >= j)) &&
                                            m_eps / 2 < std::abs(g) *
                                                            m_D(i, l) *
                                                            m_D(k, j)) {
                                            std::size_t dli;
                                            for (dli = 0; dli < l2->size();
                                                 ++dli)
                                                if ((*l2)[dli].first == l)
                                                    break;
                                            if (dli != l2->size()) {
                                                std::size_t dki;
                                                Integrals::Level3* l3 =
                                                    (*l2)[dli].second;
                                                if (l3) {
                                                    for (dki = 0;
                                                         dki < l3->size();
                                                         ++dki)
                                                        if ((*l3)[dki].first ==
                                                            k)
                                                            break;
                                                    if (dki != l3->size()) {
                                                        std::size_t dji;
                                                        Integrals::Level4* l4 =
                                                            (*l3)[dki].second;
                                                        if (l4) {
                                                            for (dji = 0;
                                                                 dji < l4->size;
                                                                 ++dji)
                                                                if (l4->indices
                                                                        [dji] ==
                                                                    j)
                                                                    break;
                                                            if (dji != l4->size)
                                                                e2 += -g *
                                                                      l4->values
                                                                          [dji];
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    m_requests.clear();
                    buf_ptr = m_buf.data();
                }
            }
            return e2;
        }

        void RHF_LT_AO_MP2::make_local_matrices(const std::size_t ib,
                                                const std::size_t ie)
        {

            la::resize(m_X_local, m_n);
            la::resize(m_X_local_sh, m_no_shells);

            for (std::size_t ii = 0; ii < m_n; ++ii) {
                double max = 0;
                for (std::size_t i = ib; i < ie; ++i)
                    if (std::abs(m_X(ii, i)) > max)
                        max = std::abs(m_X(ii, i));
                m_X_local(ii) = max;
            }

            for (std::size_t j = 0; j < m_no_shells; ++j) {
                const unsigned qf = m_first_contraction_in_shell[j];
                const unsigned qs = m_shell_sizes[j];
                double max = 0;
                for (std::size_t l = qf; l < qf + qs; ++l)
                    if (m_X_local(l) > max)
                        max = m_X_local(l);
                m_X_local_sh(j) = max;
            }

            la::resize(m_D_local, m_n, m_n);
            la::resize(m_D_sh_local, m_no_shells, m_no_shells);

            for (std::size_t mi = 0; mi < m_n; ++mi)
                for (std::size_t ni = 0; ni < m_n; ++ni) {
                    double D_mi_ni = 0;
                    for (std::size_t sigma = ib; sigma < ie; ++sigma)
                        D_mi_ni += std::abs(m_X(mi, sigma)) * m_C(sigma, ni);
                    m_D_local(mi, ni) = std::min(m_D1(mi, ni), D_mi_ni);
                }

            for (std::size_t i = 0; i < m_no_shells; ++i) {
                const unsigned pf = m_first_contraction_in_shell[i];
                const unsigned ps = m_shell_sizes[i];
                for (std::size_t j = 0; j < m_no_shells; ++j) {
                    const unsigned qf = m_first_contraction_in_shell[j];
                    const unsigned qs = m_shell_sizes[j];
                    double max_D = m_D_local(pf, qf);
                    for (std::size_t k = pf; k < pf + ps; ++k)
                        for (std::size_t l = qf; l < qf + qs; ++l)
                            if (max_D < m_D_local(k, l))
                                max_D = m_D_local(k, l);
                    m_D_sh_local(i, j) = max_D;
                }
            }

            m_max_C_local = 0;
            m_max_C_col_local = Eigen::VectorXd::Zero(m_n);

            for (std::size_t mi = 0; mi < m_n; ++mi) {
                double max = 0;
                for (std::size_t i = ib; i < ie; ++i)
                    if (max < m_C(i, mi))
                        max = m_C(i, mi);
                m_max_C_col_local(mi) = max;

                if (m_max_C_local < max)
                    m_max_C_local = max;
            }

            m_max_B_local = 0;
            m_max_B_col_local = Eigen::VectorXd::Zero(m_n);

            for (std::size_t mi = 0; mi < m_n; ++mi) {
                double max = 0;
                for (std::size_t i = ib; i < ie; ++i)
                    if (max < m_B(i, mi))
                        max = m_B(i, mi);
                m_max_B_col_local(mi) = max;

                if (m_max_B_local < max)
                    m_max_B_local = max;
            }

            m_max_A_local = 0;
            m_max_A_row_local = Eigen::VectorXd::Zero(m_n);

            for (std::size_t mi = 0; mi < m_n; ++mi) {
                double max = 0;
                for (std::size_t i = ib; i < ie; ++i)
                    if (max < m_A(mi, i))
                        max = m_A(mi, i);
                m_max_A_row_local(mi) = max;

                if (m_max_A_local < max)
                    m_max_A_local = max;
            }

            m_max_D_col_local = Eigen::VectorXd::Zero(m_n);

            for (std::size_t mi = 0; mi < m_n; ++mi) {
                double max = 0;
                for (std::size_t i = ib; i < ie; ++i)
                    if (max < m_D(i, mi))
                        max = m_D(i, mi);
                m_max_D_col_local(mi) = max;
            }
        }
    }
}
