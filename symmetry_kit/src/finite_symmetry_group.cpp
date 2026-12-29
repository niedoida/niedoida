/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "symmetry_kit/symmetry_group.hpp"

#include "symmetry_kit/decomposition.hpp"
#include "symmetry_kit/symmetry_operation_info.hpp"


#include <algorithm>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <cassert>
#include <list>
#include <set>
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace {

    class matrix_approx_eq {
        Eigen::MatrixXd m_x;
        double m_eps;

    public:
        matrix_approx_eq(const Eigen::MatrixXd& x, double eps) : m_x(x), m_eps(eps) {}

        bool operator()(const Eigen::MatrixXd& x) const
        {
            assert(m_x.rows() == x.rows() && m_x.cols() == x.cols());
            return x.size() == 0 || (x - m_x).cwiseAbs().maxCoeff() <= m_eps;
        }
    };

    typedef std::vector<Eigen::MatrixXd> Elements;

    Elements generate(const Elements& generators)
    {
        const double eps = 1e-2;

        Elements elements;
        // Add identity as first element
        elements.push_back(Eigen::MatrixXd::Identity(3, 3));
        // For starters use the generators as elements. Do not assume
        // the generators are all distinct - it's easy to build
        // generator set containing duplicate elements.
        for (Elements::const_iterator i = generators.begin();
             i != generators.end();
             ++i)
            if (find_if(elements.begin(),
                        elements.end(),
                        matrix_approx_eq(*i, eps)) == elements.end())
                elements.push_back(*i);

        // Generate the whole rest of elements
        Elements new_elements;
        // int t=0;
        do {
            new_elements.clear();

            for (Elements::const_iterator i = elements.begin();
                 i != elements.end();
                 ++i) {
                for (Elements::const_iterator j = elements.begin();
                     j != elements.end();
                     ++j) {
                    const Eigen::MatrixXd e = (*i) * (*j);

                    if (find_if(elements.begin(),
                                elements.end(),
                                matrix_approx_eq(e, eps)) == elements.end() &&
                        find_if(new_elements.begin(),
                                new_elements.end(),
                                matrix_approx_eq(e, eps)) ==
                            new_elements.end()) {
                        new_elements.push_back(e);
                    }
                }
            }

            std::copy(new_elements.begin(),
                      new_elements.end(),
                      std::back_inserter(elements));

        } while (!new_elements.empty());

        return elements;
    }

    Eigen::Matrix<std::size_t, Eigen::Dynamic, Eigen::Dynamic> cayley_table(const Elements& elements)
    {
        const unsigned size = elements.size();

        Eigen::Matrix<std::size_t, Eigen::Dynamic, Eigen::Dynamic> ct(size, size);

        for (unsigned row = 0; row < size; ++row)
            for (unsigned col = 0; col < size; ++col) {
                const Elements::const_iterator i = std::find_if(
                    elements.begin(),
                    elements.end(),
                    matrix_approx_eq(elements[row] * elements[col], 1e-2));
                if (i == elements.end())
                    throw std::logic_error("symmetry element not found");
                ct(row, col) = i - elements.begin();
            }

        return ct;
    }

    Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> elements_order(const Eigen::Matrix<std::size_t, Eigen::Dynamic, Eigen::Dynamic>& cayley_table)
    {
        const unsigned size = cayley_table.cols();

        Eigen::Matrix<std::size_t, Eigen::Dynamic, 1> orders(size);

        for (unsigned i = 0; i < size; ++i) {
            unsigned order = 1;
            unsigned j = cayley_table(i, i);
            while (i != j) {
                j = cayley_table(j, i);
                order++;
                if (order > size) {
                    order = 0;
                    break;
                }
            }
            orders(i) = order;
        }

        return orders;
    }

    std::vector<std::vector<unsigned>>
    determine_conj_classes(const Eigen::Matrix<std::size_t, Eigen::Dynamic, Eigen::Dynamic>& cayley_table)
    {
        std::vector<std::vector<unsigned>> conj_classes;

        const unsigned group_order = cayley_table.rows();
        std::vector<unsigned> Inv(group_order);

        for (unsigned i = 0; i < group_order; i++)
            for (unsigned j = 0; j < group_order; j++)
                if (cayley_table(i, j) == 0) {
                    Inv[i] = j;
                    break;
                }

        std::list<unsigned> elements;
        for (unsigned i = 0; i < group_order; i++)
            elements.push_back(i);
        while (!elements.empty()) {
            std::vector<unsigned> cc;
            unsigned representant = *(elements.begin());
            for (std::list<unsigned>::iterator it = elements.begin();
                 it != elements.end();) {
                bool conjugate = false;
                for (unsigned j = 0; j < group_order; j++) {
                    if (cayley_table(cayley_table(j, *it), Inv[j]) ==
                        representant) {
                        conjugate = true;
                        break;
                    }
                }
                if (conjugate) {
                    cc.push_back(*it);
                    it = elements.erase(it);
                } else
                    it++;
            }
            conj_classes.push_back(cc);
        }
        return conj_classes;
    }

    void sort_and_clean_char_table(Eigen::MatrixXcd& char_table)
    {
        const double eps = 1e-10;
        for (Eigen::Index k = 0; k < char_table.cols(); ++k) {
            for (std::complex<double>& c : char_table.col(k)) {
                const double real = c.real();
                const double imag = c.imag();
                if (std::abs(real) < eps && std::abs(imag) < eps)
                    c = std::complex<double>(0., 0.);
                else if (std::abs(real) < eps)
                    c = std::complex<double>(0., imag);
                else if (std::abs(imag) < eps)
                    c = std::complex<double>(real, 0.);
            }
        }

        const unsigned size = char_table.cols();
        for (unsigned i = 0; i < size; i++) {
            double max = char_table(0, i).real();
            unsigned max_ind = i;
            for (unsigned j = i; j < size; j++) {
                const double next = char_table(0, j).real();
                if (next > max) {
                    max = next;
                    max_ind = j;
                }
            }
            char_table.col(i).swap(char_table.col(max_ind));
        }
    }
    // funkcja ta buduje macierze (M_R)_{ST} o elementach c_{RST}

    la::Tensor3 build_ms(const Eigen::Matrix<std::size_t, Eigen::Dynamic, Eigen::Dynamic>& cayley_table,
                        const std::vector<std::vector<unsigned>>& conj_classes)
    {
        const unsigned no_cc = conj_classes.size();
        std::vector<unsigned> cc_sizes;
        for (const std::vector<unsigned>& ConjClas : conj_classes)
            cc_sizes.push_back(ConjClas.size());

        la::Tensor3 Ms = la::zeros(no_cc, no_cc, no_cc);

        for (unsigned R = 0; R < no_cc; R++)
            for (unsigned S = 0; S < no_cc; S++)
                for (unsigned r : conj_classes[R])
                    for (unsigned s : conj_classes[S])
                        for (unsigned T = 0; T < no_cc; T++) {
                            for (unsigned t : conj_classes[T])
                                if (cayley_table(r, s) == t)
                                    Ms(S, T, R) += 1;
                        }

        for (unsigned R = 0; R < no_cc; R++)
            for (unsigned S = 0; S < no_cc; S++)
                for (unsigned T = 0; T < no_cc; T++)
                    Ms(S, T, R) /=
                        std::sqrt(cc_sizes[S]) * std::sqrt(cc_sizes[T]);

        return Ms;
    }

    Eigen::MatrixXcd
    build_char_table(const Eigen::Matrix<std::size_t, Eigen::Dynamic, Eigen::Dynamic>& cayley_table,
                     const std::vector<std::vector<unsigned>>& conj_classes)
    {
        // Argumenty funkcji:
        //
        // Eigen::MatrixXd& cayley_table to tabela mnozenia w grupie;
        // Konwencje:
        // lewy indeks(indeks wiersza)  odpowiada elementowi stojącemu po
        // lewej  stronie znaku dzialania grupowego. prawy indeks(indeks
        // kolumny) odpowiada elementowi stojącemu po prawej stronie znaku
        // dzialania grupowego. Elementem grupy odpowiadającym indeksowi
        // równemu zero jest element neutralny.
        //
        // std::vector<std::vector<unsigned> >& conj_classes
        // to wektor trzymajacy klasy sprzezonosci
        // klasa sprzezonosci jest tu wektorem indeksow elementow grupy z
        // tejze klasy

        // pomocnicza wielkosci: rzad grupy, liosc klas sprzezonosci oraz
        // ilosci elelentow w kolejnych klasach sprzezonosci
        const unsigned group_order = cayley_table.rows();
        std::vector<unsigned> cc_sizes;
        for (const std::vector<unsigned>& cc : conj_classes)
            cc_sizes.push_back(cc.size());

        // budujemy macierze M wystepujace w algorytmie Burnsidea i
        // (wspolnie) je diagonalizujemy
        const la::Tensor3 Ms = build_ms(cayley_table, conj_classes);

        const la::CxTensor3 cxMs = Ms.cast<std::complex<double>>();

        // Analizyjemy wspolne wektory wlasne i wyciagamy z nich informacje o
        // charakterach (jeden wektro wlasny - jeden wiersz w tab charakterow)
        const niedoida::symmetry::Decomposition dec =
            niedoida::symmetry::common_eig_gen(cxMs);

        // analizyjemy wspolne wektory wlasne i wyciagamy z nich informacje
        // o charakterach (jeden wektor wlasny - jeden wiersz w tab
        // charakterow)
        Eigen::MatrixXcd Chis;
        const Eigen::MatrixXcd basis = dec.get_basis();
        for (Eigen::Index k = 0; k < basis.cols(); ++k) {
                Eigen::VectorXcd Chi = basis.col(k);
                // najpierw z wektora bazowego robimy wektor, ktory bedzie
                // proporcjonalny do wiersza w tab charakterow
                for (unsigned i = 0; i < cc_sizes.size(); ++i)
                    Chi(i) /= std::sqrt(cc_sizes[i]);
                // normowanie z norma jak dla charakterow
                double norm = 0;
                for (unsigned i = 0; i < cc_sizes.size(); ++i)
                    norm += (cc_sizes[i]) * real(conj(Chi(i)) * Chi(i));
                Chi /= std::sqrt(norm / group_order);
                const std::complex<double> z = Chi(0) / std::abs(Chi(0));
                Chi /= z;
                Chis = la::join_rows(Chis, Chi);
        }

        sort_and_clean_char_table(Chis);

        return Chis.adjoint();
    }

    Eigen::MatrixXd build_real_character_table(const Eigen::MatrixXcd ct)
    {
        Eigen::MatrixXd rct;

        // simply pass real characters, collect pairs of conjugate complex
        // characters
        for (std::size_t i = 0; i < ct.rows(); ++i) {
            if (ct.row(i).imag().norm() < 1e-10)
                rct = la::join_cols(rct, ct.row(i).real());
            else
                for (std::size_t j = 0; j < i; ++j)
                    if ((ct.row(i).imag() + ct.row(j).imag()).norm() < 1e-10) {
                        rct = la::join_cols(rct, 2 * ct.row(j).real());
                        break;
                    }
        }

        return rct;
    }

    Eigen::MatrixXd sort_character_table(const Eigen::MatrixXd& character_table,
                                   unsigned ecc,
                                   unsigned pacc,
                                   std::optional<unsigned> c4cc,
                                   std::optional<unsigned> icc,
                                   std::optional<unsigned> c2hcc,
                                   std::optional<unsigned> shcc,
                                   std::optional<unsigned> svcc)
    {
        std::vector<Eigen::RowVectorXd> t(character_table.rows());
        for (size_t i = 0; i < character_table.rows(); ++i)
            t[i] = character_table.row(i);

        std::sort(t.begin(),
                  t.end(),
                  [&ecc, &pacc, &c4cc, &icc, &shcc, &c2hcc, &svcc](
                      const Eigen::RowVectorXd& a, const Eigen::RowVectorXd& b) -> bool {
                      std::vector<unsigned> used_indices;
                      Eigen::Matrix<long long, 1, Eigen::Dynamic> x(a.cols());
                      Eigen::Matrix<long long, 1, Eigen::Dynamic> y(b.cols());

                      for (unsigned i = 0; i < x.cols(); ++i) {
                          x(i) = std::round(1000 * a(i));
                          y(i) = std::round(1000 * b(i));
                      }

                      if (icc) {
                          if (x(*icc) > 0 && y(*icc) < 0) {
                              used_indices.push_back(*icc);
                              return true;
                          }
                          if (x(*icc) < 0 && y(*icc) > 0) {
                              used_indices.push_back(*icc);
                              return false;
                          }

                          if (std::abs(x(*icc)) <
                              std::abs(y(*icc))) { // increasing ord
                              used_indices.push_back(*icc);
                              return true;
                          }
                          if (std::abs(x(*icc)) > std::abs(y(*icc))) {
                              used_indices.push_back(*icc);
                              return false;
                          }
                      }
                      if (x(ecc) < y(ecc)) {
                          used_indices.push_back(ecc);
                          return true;
                      }
                      if (x(ecc) > y(ecc)) {
                          used_indices.push_back(ecc);
                          return false;
                      }
                      if (x(pacc) > y(pacc)) {
                          used_indices.push_back(pacc);
                          return true;
                      }
                      if (x(pacc) < y(pacc)) {
                          used_indices.push_back(pacc);
                          return false;
                      }
                      if (c4cc && x(*c4cc) != y(*c4cc))
                          return x(*c4cc) > y(*c4cc);
                      if (shcc) {
                          if (x(*shcc) > y(*shcc)) {
                              used_indices.push_back(*shcc);
                              return true;
                          }
                          if (x(*shcc) < y(*shcc)) {
                              used_indices.push_back(*shcc);
                              return false;
                          }
                      }
                      if (c2hcc) {
                          if (x(*c2hcc) > y(*c2hcc)) {
                              used_indices.push_back(*c2hcc);
                              return true;
                          }
                          if (x(*c2hcc) < y(*c2hcc)) {
                              used_indices.push_back(*c2hcc);
                              return false;
                          }
                      }
                      if (svcc) {
                          if (x(*svcc) > y(*svcc)) {
                              used_indices.push_back(*svcc);
                              return true;
                          }
                          if (x(*svcc) < y(*svcc)) {
                              used_indices.push_back(*svcc);
                              return false;
                          }
                      }

                      std::vector<unsigned> all_indices;
                      std::vector<unsigned> diff;

                      for (unsigned i = 0; i < a.cols(); ++i)
                          all_indices.push_back(i);

                      std::set_difference(all_indices.begin(),
                                          all_indices.end(),
                                          used_indices.begin(),
                                          used_indices.end(),
                                          std::inserter(diff, diff.begin()));

                      Eigen::Matrix<long long, 1, Eigen::Dynamic> x_sliced(diff.size());
                      Eigen::Matrix<long long, 1, Eigen::Dynamic> y_sliced(diff.size());

                      for (unsigned i = 0; i < diff.size(); ++i) {
                          x_sliced(i) = x(diff[i]);
                          y_sliced(i) = y(diff[i]);
                      }
                      return std::lexicographical_compare(x_sliced.begin(),
                                                          x_sliced.end(),
                                                          y_sliced.begin(),
                                                          y_sliced.end());
                  });

        Eigen::MatrixXd A = Eigen::MatrixXd::Zero(character_table.rows(), character_table.cols());
        for (unsigned i = 0; i < t.size(); ++i)
            A.row(i) = t[i];
        return A;
    }

    std::vector<std::string>
    number_labels(const std::vector<std::string>& labels)
    {
        const std::map<std::string, unsigned> counter_template = {{"", 0},
                                                                  {"'", 0},
                                                                  {"\"", 0},
                                                                  {"g", 0},
                                                                  {"u", 0},
                                                                  {"g'", 0},
                                                                  {"g\"", 0},
                                                                  {"u'", 0},
                                                                  {"u\"", 0}};
        std::map<char, std::map<std::string, unsigned>> all_counters = {
            {'A', counter_template},
            {'B', counter_template},
            {'E', counter_template},
            {'T', counter_template},
            {'G', counter_template},
            {'H', counter_template}};

        for (const std::string& label : labels) {
            std::map<std::string, unsigned>& counters =
                all_counters[label.front()];
            counters[label.substr(1)] += 1;
        }

        std::map<char, std::map<std::string, unsigned>> old_counters =
            all_counters;

        all_counters = {{'A', counter_template},
                        {'B', counter_template},
                        {'E', counter_template},
                        {'T', counter_template},
                        {'G', counter_template},
                        {'H', counter_template}};

        std::vector<std::string> numbered_labels = labels;

        for (std::string& label : numbered_labels) {
            if (old_counters[label.front()][label.substr(1)] > 1) {
                std::map<std::string, unsigned>& counters =
                    all_counters[label.front()];
                label.insert(1, std::to_string(++counters[label.substr(1)]));
            }
        }

        return numbered_labels;
    }
}

namespace niedoida {
    namespace symmetry {
        FiniteSymmetryGroup::FiniteSymmetryGroup(
            const std::vector<Eigen::MatrixXd>& generators) :
            _elements(generate(generators)),
            _cayley_table(cayley_table(_elements)),
            _abelian(
                (_cayley_table.array() == _cayley_table.transpose().array()).all()),
            _conjugacy_classes(determine_conj_classes(_cayley_table)),
            _element_order(elements_order(_cayley_table)),
            _character_table(
                build_char_table(_cayley_table, _conjugacy_classes)),
            _real_character_table(build_real_character_table(_character_table))
        {
            unsigned eidx; // identity (always first, but just in case)
            std::optional<unsigned> iidx;   // inversion
            std::optional<unsigned> c2hidx; // c_2h, preferably along x
            std::optional<unsigned> c2xidx; // c_2 along x
            std::optional<unsigned> c2yidx; // c_2 along y
            std::optional<unsigned> shidx;  // sigma_h
            std::optional<unsigned> svidx;  // sigma_v, preferably sigma_xz
            std::optional<unsigned> sdidx;  // sigma_d

            // Variables used to determine principal axis
            std::optional<unsigned> piaidx;
            unsigned piafold = 0; // principal improper axis fold
            std::optional<unsigned> ppaidx;
            unsigned ppafold = 0; // principal proper axis fold

            std::optional<unsigned> cubic_c3idx;
            std::optional<unsigned> cubic_c5idx;
            std::optional<unsigned> c4idx; // C_4, or S_4 if there is none

            for (unsigned i = 0; i < _elements.size(); ++i) {
                const SymmetryOperationInfo e(_elements[i]);
                if (e.fold().numerator() > 1)
                    continue;

                const Eigen::Vector3d x{{1, 0, 0}};
                const Eigen::Vector3d y{{0, 1, 0}};
                const Eigen::Vector3d z{{0, 0, 1}};

                if (e.label().front() == 'C' && e.fold().denominator() == 1)
                    eidx = i;
                else if (e.label() == "i")
                    iidx = i;
                else if (e.label().front() == 'C' &&
                         e.fold().denominator() == 2 &&
                         std::abs(e.direction().cwiseProduct(z).sum()) < 1e-3) {
                    // The predefined groups have their C2' axes along x
                    // (Dn) and their sigma_v planes through x (Cnv), and B1
                    // is symmetric under these (Mulliken, Cotton).
                    const bool along_x =
                        la::norm2(la::cross(e.direction(), x)) < 1e-3;
                    if (!c2hidx || along_x)
                        c2hidx = i;
                    if (along_x)
                        c2xidx = i;
                    if (la::norm2(la::cross(e.direction(), y)) < 1e-3)
                        c2yidx = i;
                }
                else if (e.label().front() == 'S' &&
                         e.fold().denominator() == 1 &&
                         la::norm2(la::cross(e.direction(), z)) < 1e-3)
                    shidx = i;
                else if (e.label().front() == 'S' &&
                         e.fold().denominator() == 1 &&
                         (la::norm2(la::cross(e.direction(), x)) < 1e-3 ||
                          la::norm2(la::cross(e.direction(), y)) < 1e-3)) {
                    // sigma_xz, the plane normal to y, if there is one
                    if (!svidx ||
                        la::norm2(la::cross(e.direction(), y)) < 1e-3)
                        svidx = i;
                }
                else if (e.label().front() == 'S' &&
                         e.fold().denominator() == 1 &&
                         std::abs(e.direction().cwiseProduct(z).sum()) < 1e-3)
                    sdidx = i;

                if (e.label().front() == 'S' &&
                    std::abs(e.direction().cwiseProduct(z).sum() - 1) < 1e-3 &&
                    e.fold().denominator() > piafold) {
                    piaidx = i;
                    piafold = e.fold().denominator();
                }

                if (e.label().front() == 'C' &&
                    std::abs(e.direction().cwiseProduct(z).sum() - 1) < 1e-3 &&
                    e.fold().denominator() > ppafold) {
                    ppaidx = i;
                    ppafold = e.fold().denominator();
                }

                if (e.label().front() == 'C' &&
                    e.fold().denominator() == 3 &&
                    std::abs(e.direction().cwiseProduct(z).sum()) < 0.6)
                    cubic_c3idx = i;

                if (e.label().front() == 'C' &&
                    e.fold().denominator() == 5 &&
                    std::abs(e.direction().cwiseProduct(z).sum()) < 0.6)
                    cubic_c5idx = i;

                if (e.fold().denominator() == 4 && (!c4idx || e.is_proper()))
                    c4idx = i;
            }

            unsigned paidx;
            if (cubic_c5idx)
                paidx = *cubic_c5idx;
            else if (cubic_c3idx)
                paidx = *cubic_c3idx;
            else
                // If an axial group contains: inversion, improper axis of fold
                // 2n and proper axis of fold n, the proper axis is the
                // principal one. If group does not contain inversion but
                // contains improper axis of fold 2n and proper axis of fold n,
                // improper axis is principal
                paidx =
                    (!iidx && piaidx && piafold == 2 * ppafold) ? *piaidx : *ppaidx;

            unsigned ecc;
            std::optional<unsigned> icc;
            std::optional<unsigned> c2hcc;
            std::optional<unsigned> shcc;
            std::optional<unsigned> svcc;
            // In O, Oh and Td the characters under the principal axis, C3,
            // do not tell A1 from A2 or T1 from T2: A1 and T1 are those
            // with the positive character under C4 (O, Oh) or S4 (Td).
            std::optional<unsigned> c4cc;
            unsigned pacc;

            for (unsigned i = 0; i < _conjugacy_classes.size(); ++i) {

                const std::vector<unsigned>& cc = _conjugacy_classes[i];

                std::vector<unsigned>::const_iterator it =
                    std::find(cc.begin(), cc.end(), eidx);
                if (it != cc.end())
                    ecc = i;

                it = std::find(cc.begin(), cc.end(), paidx);
                if (it != cc.end())
                    pacc = i;

                if (cubic_c3idx && !cubic_c5idx && c4idx) {
                    it = std::find(cc.begin(), cc.end(), *c4idx);
                    if (it != cc.end())
                        c4cc = i;
                }
                if (iidx) {
                    it = std::find(cc.begin(), cc.end(), *iidx);
                    if (it != cc.end())
                        icc = i;
                }
                if (c2hidx) {
                    it = std::find(cc.begin(), cc.end(), *c2hidx);
                    if (it != cc.end())
                        c2hcc = i;
                }
                if (shidx) {
                    it = std::find(cc.begin(), cc.end(), *shidx);
                    if (it != cc.end())
                        shcc = i;
                }
                if (svidx) {
                    it = std::find(cc.begin(), cc.end(), *svidx);
                    if (it != cc.end())
                        svcc = i;
                }
            }

            _real_character_table = sort_character_table(
                _real_character_table, ecc, pacc, c4cc, icc, shcc, c2hcc, svcc);

            for (unsigned i = 0; i < _real_character_table.rows(); ++i) {
                switch (static_cast<int>(
                    std::round(_real_character_table(i, ecc)))) {
                case 5:
                    _real_character_labels.push_back("H");
                    break;
                case 4:
                    _real_character_labels.push_back("G");
                    break;
                case 3:
                    _real_character_labels.push_back("T");
                    break;
                case 2:
                    _real_character_labels.push_back("E");
                    break;
                case 1:
                    if (_real_character_table(i, pacc) > 0)
                        _real_character_labels.push_back("A");
                    else
                        _real_character_labels.push_back("B");
                    break;
                }

                if (icc) {
                    if (_real_character_table(i, *icc) > 0)
                        _real_character_labels.back().append("g");
                    else
                        _real_character_labels.back().append("u");
                } else if (shcc) {
                    if (_real_character_table(i, *shcc) > 0)
                        _real_character_labels.back().append("'");
                    else if (_real_character_table(i, *shcc) < 0)
                        _real_character_labels.back().append("\"");
                }
            }

            std::set<std::string> tattered_labels;
            for (std::string label : _real_character_labels) {
                std::string::size_type p = label.find("'");
                if (p == std::string::npos)
                    p = label.find("\"");
                if (p != std::string::npos) {
                    label.erase(p, 1);
                    tattered_labels.insert(label);
                }
            }

            if (tattered_labels.size() == _real_character_labels.size())
                for (std::string& label : _real_character_labels) {
                    std::string::size_type p = label.find("'");
                    if (p == std::string::npos)
                        p = label.find("\"");
                    if (p != std::string::npos)
                        label.erase(p, 1);
                }

            // D2 and D2h have no principal axis: their B1, B2 and B3 are
            // symmetric under the C2 along z, y and x, respectively.
            const bool d2 = ppaidx && ppafold == 2 && c2xidx && c2yidx &&
                            piafold < 4 && !cubic_c3idx && !cubic_c5idx;

            if (d2) {
                auto class_of = [this](unsigned idx) {
                    for (unsigned i = 0; i < _conjugacy_classes.size(); ++i)
                        if (std::find(_conjugacy_classes[i].begin(),
                                      _conjugacy_classes[i].end(),
                                      idx) != _conjugacy_classes[i].end())
                            return i;
                    throw std::logic_error("element in no conjugacy class");
                };

                const unsigned czcc = class_of(*ppaidx);
                const unsigned cycc = class_of(*c2yidx);
                const unsigned cxcc = class_of(*c2xidx);

                const Eigen::MatrixXd& t = _real_character_table;
                std::vector<std::string> labels(t.rows());
                for (unsigned i = 0; i < t.rows(); ++i) {
                    if (t(i, czcc) > 0 && t(i, cycc) > 0 && t(i, cxcc) > 0)
                        labels[i] = "A";
                    else if (t(i, czcc) > 0)
                        labels[i] = "B1";
                    else if (t(i, cycc) > 0)
                        labels[i] = "B2";
                    else
                        labels[i] = "B3";
                    if (icc)
                        labels[i] += t(i, *icc) > 0 ? "g" : "u";
                }

                // A, B1, B2, B3, the gerade ones first
                std::vector<unsigned> order(t.rows());
                std::iota(order.begin(), order.end(), 0);
                std::stable_sort(
                    order.begin(),
                    order.end(),
                    [&labels](unsigned a, unsigned b) {
                        return std::make_pair(labels[a].back() == 'u',
                                              labels[a]) <
                               std::make_pair(labels[b].back() == 'u',
                                              labels[b]);
                    });

                Eigen::MatrixXd sorted(t.rows(), t.cols());
                _real_character_labels.clear();
                for (unsigned i = 0; i < order.size(); ++i) {
                    sorted.row(i) = t.row(order[i]);
                    _real_character_labels.push_back(labels[order[i]]);
                }
                _real_character_table = sorted;
            } else
                _real_character_labels =
                    number_labels(_real_character_labels);
        }

        unsigned FiniteSymmetryGroup::rank() const { return _elements.size(); }

        const std::vector<Eigen::MatrixXd>& FiniteSymmetryGroup::elements() const
        {
            return _elements;
        }

        const Eigen::Matrix<std::size_t, Eigen::Dynamic, 1>& FiniteSymmetryGroup::element_order() const
        {
            return _element_order;
        }

        bool FiniteSymmetryGroup::is_abelian() const { return _abelian; }

        bool FiniteSymmetryGroup::contains(const Eigen::Matrix3d& g, double tol) const
        {
            return std::any_of(_elements.begin(), _elements.end(), [&](const Eigen::MatrixXd& e) {
                return (e - g).cwiseAbs().maxCoeff() <= tol;
            });
        }

        const std::vector<std::vector<unsigned>>&
        FiniteSymmetryGroup::conjugacy_classes() const
        {
            return _conjugacy_classes;
        }

        const Eigen::Matrix<std::size_t, Eigen::Dynamic, Eigen::Dynamic>& FiniteSymmetryGroup::multiplication_table() const
        {
            return _cayley_table;
        }

        const Eigen::MatrixXcd& FiniteSymmetryGroup::character_table() const
        {
            return _character_table;
        }

        const Eigen::MatrixXd& FiniteSymmetryGroup::real_character_table() const
        {
            return _real_character_table;
        }

        const std::vector<std::string>&
        FiniteSymmetryGroup::real_character_labels() const
        {
            return _real_character_labels;
        }

        std::vector<Eigen::MatrixXd>
        FiniteSymmetryGroup::_merge(const std::vector<Eigen::MatrixXd>& v1,
                                    const std::vector<Eigen::MatrixXd>& v2)
        {
            std::vector<Eigen::MatrixXd> v(v1);
            std::copy(v2.begin(), v2.end(), std::back_inserter(v));
            return v;
        }
    }
}
