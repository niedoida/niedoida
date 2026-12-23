/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Writes the stages of eri_hessian (src/eri_hessian_stages.hpp) for chosen
// types of quartets as straight-line code.  The stages are run once with a
// number type that records every operation on a value that is not a constant
// as a statement  const double C<n> = ...;  and folds only constants (both
// operands known, x * 0, x * 1, x * -1, x + 0).  So the code does exactly the
// operations of the template version, in the same order, without the loops
// and the index tables.
//
// It pays off for the small quartets only.  Measured at -O3 (K = 1 and 3
// primitives): the quartets with up to ~6000 statements in all three stages
// are 1.05-1.5x faster than the templates; from ~11000 statements on the
// straight-line code is slower (0.75-0.9x), and its compilation takes from
// tens of seconds to minutes.  The present choice is the quartets with up
// to ~6000 statements:
//
//   0000 0001 0010 0100 1000 0002 0020 0200 2000 0011 1100 0101 0110 1001 1010
//
// Build and run from the directory gto_d2_kit:
//
//   g++ -O2 -std=c++20 -DNIEDOIDA_RESTRICT=__restrict -Iinclude -Isrc \
//       tools/eri_hessian_generator.cpp -o eri_hessian_generator
//   rm src/eri_hessian_unrolled_*.cpp
//   ./eri_hessian_generator src 0000 0001 ...
//   clang-format -i src/eri_hessian_unrolled.hpp
//
// Each quartet is given by the angular momenta of A, B, C, D (0 = s, 1 = p,
// 2 = d).  It writes src/eri_hessian_unrolled_<quartet>.cpp for each, and
// src/eri_hessian_unrolled.hpp and eri_hessian_unrolled.cmake (the list of
// sources) for all of them: give all the quartets each time.

#include <array>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "eri_hessian_stages.hpp"

namespace {
    std::vector<std::string> statements;

    /// A value: a constant, or the name of a variable.
    struct Sym {
        std::string name; // empty for a constant
        double value = 0;

        Sym() = default;
        Sym(double v) : value(v) {}
        Sym(int v) : value(v) {}

        static Sym var(const std::string& n)
        {
            Sym s;
            s.name = n;
            return s;
        }

        bool is_const() const { return name.empty(); }
    };

    std::string literal(double v)
    {
        char buffer[64];
        if (v == std::floor(v) && std::fabs(v) < 1e15)
            std::snprintf(buffer, sizeof buffer, "%.1f", v);
        else
            std::snprintf(buffer, sizeof buffer, "%.17g", v);
        return buffer;
    }

    std::string text(const Sym& s)
    {
        return s.is_const() ? literal(s.value) : s.name;
    }

    Sym emit(const std::string& rhs)
    {
        const std::string n = "C" + std::to_string(statements.size());
        statements.push_back("    const double " + n + " = " + rhs + ";");
        return Sym::var(n);
    }

    Sym operator-(const Sym& x)
    {
        return x.is_const() ? Sym(-x.value) : emit("-" + x.name);
    }

    Sym operator+(const Sym& x, const Sym& y)
    {
        if (x.is_const() && y.is_const())
            return Sym(x.value + y.value);
        if (x.is_const() && x.value == 0)
            return y;
        if (y.is_const() && y.value == 0)
            return x;
        if (y.is_const() && y.value < 0)
            return emit(x.name + " - " + literal(-y.value));
        if (x.is_const() && x.value < 0)
            return emit(y.name + " - " + literal(-x.value));
        return emit(text(x) + " + " + text(y));
    }

    Sym operator-(const Sym& x, const Sym& y)
    {
        if (x.is_const() && y.is_const())
            return Sym(x.value - y.value);
        if (y.is_const() && y.value == 0)
            return x;
        if (x.is_const() && x.value == 0)
            return -y;
        if (y.is_const() && y.value < 0)
            return emit(x.name + " + " + literal(-y.value));
        return emit(text(x) + " - " + text(y));
    }

    Sym operator*(const Sym& x, const Sym& y)
    {
        if (x.is_const() && y.is_const())
            return Sym(x.value * y.value);
        if ((x.is_const() && x.value == 0) || (y.is_const() && y.value == 0))
            return Sym(0.0);
        if (x.is_const() && x.value == 1)
            return y;
        if (y.is_const() && y.value == 1)
            return x;
        if (x.is_const() && x.value == -1)
            return -y;
        if (y.is_const() && y.value == -1)
            return -x;
        if (y.is_const())
            return emit(literal(y.value) + " * " + x.name);
        return emit(text(x) + " * " + text(y));
    }

    Sym& operator+=(Sym& x, const Sym& y)
    {
        return x = x + y;
    }
    Sym& operator-=(Sym& x, const Sym& y)
    {
        return x = x - y;
    }

    std::vector<Sym> variables(const std::string& name, int n)
    {
        std::vector<Sym> v;
        for (int i = 0; i < n; ++i)
            v.push_back(Sym::var(name + "[" + std::to_string(i) + "]"));
        return v;
    }

    /// The recorded statements as the body of a function, then the new
    /// values of the array out (accumulated: read at the start and written
    /// at the end).
    void write_function(std::ostream& file,
                        const std::string& head,
                        const std::string& name,
                        const std::vector<Sym>& out)
    {
        file << head << "\n{\n";
        for (const auto& s : statements)
            file << s << "\n";
        for (std::size_t i = 0; i < out.size(); ++i) {
            const std::string self = name + "[" + std::to_string(i) + "]";
            if (out[i].is_const() || out[i].name != self)
                file << "    " << self << " = " << text(out[i]) << ";\n";
        }
        file << "}\n";
        statements.clear();
    }

    const char* const ket_signature = "ket(const double* f, double alpha, "
                                      "const double* r, double g, "
                                      "const double* e2, double* X)";
    const char* const bra_signature =
        "bra(double g, const double* e1, const double* X, double* I)";
    const char* const assemble_signature =
        "assemble(const double* I, double* h)";

    const char* const license =
        "/* This Source Code Form is subject to the terms of the Mozilla "
        "Public\n"
        " * License, v. 2.0. If a copy of the MPL was not distributed with "
        "this\n"
        " * file, You can obtain one at http://mozilla.org/MPL/2.0/. */\n\n";

    std::string shell_names(const std::string& quartet)
    {
        std::string s = "(";
        for (int i = 0; i < 4; ++i) {
            s += "spd"[quartet[i] - '0'];
            if (i == 1)
                s += "|";
        }
        return s + ")";
    }

    std::string template_arguments(const std::string& quartet)
    {
        return std::string("<") + quartet[0] + ", " + quartet[1] + ", " +
               quartet[2] + ", " + quartet[3] + ">";
    }

    template <int la, int lb, int lc, int ld>
    void write_quartet(std::ostream& file, const std::string& quartet)
    {
        namespace stages = niedoida::gto_d2::eri_hessian_stages;
        using L = stages::Layout<la, lb, lc, ld>;
        const std::string scope = "Stages" + template_arguments(quartet) + "::";

        file << license
             << "// Generated by gto_d2_kit/tools/eri_hessian_generator.cpp: "
                "the stages of\n// eri_hessian (eri_hessian_stages.hpp) for "
             << shell_names(quartet) << " as straight-line code.\n\n"
             << "#include \"eri_hessian_unrolled.hpp\"\n\n"
             << "namespace niedoida::gto_d2::eri_hessian_unrolled {\n";
        {
            auto f = variables("f", L::order + 1);
            auto r = variables("r", 3);
            auto e2 = variables("e2", L::stride2);
            auto X = variables("X", L::no_x);
            stages::ket<Sym, la, lb, lc, ld>(f.data(),
                                             Sym::var("alpha"),
                                             r.data(),
                                             Sym::var("g"),
                                             e2.data(),
                                             X.data());
            file << "\n";
            write_function(file, "void " + scope + ket_signature, "X", X);
        }
        {
            auto e1 = variables("e1", L::stride1);
            auto X = variables("X", L::no_x);
            auto I = variables("I", L::no_i);
            stages::bra<Sym, la, lb, lc, ld>(
                Sym::var("g"), e1.data(), X.data(), I.data());
            file << "\n";
            write_function(file, "void " + scope + bra_signature, "I", I);
        }
        {
            auto I = variables("I", L::no_i);
            auto h = variables("h", 90 * L::size);
            stages::assemble<Sym, la, lb, lc, ld>(I.data(), h.data());
            file << "\n";
            write_function(file, "void " + scope + assemble_signature, "h", h);
        }
        file << "}\n";
    }

    using Writer = void (*)(std::ostream&, const std::string&);
    constexpr int no_l = niedoida::gto_d2::eri_hessian_stages::max_l + 1;

    template <int... i>
    constexpr std::array<Writer, sizeof...(i)>
    make_writers(std::integer_sequence<int, i...>)
    {
        return {write_quartet<i / (no_l * no_l * no_l),
                              i / (no_l * no_l) % no_l,
                              i / no_l % no_l,
                              i % no_l>...};
    }

    constexpr auto writers = make_writers(
        std::make_integer_sequence<int, no_l * no_l * no_l * no_l>());

    void write_header(const std::string& path,
                      const std::set<std::string>& quartets)
    {
        std::ofstream file(path);
        file << license
             << "// Generated by gto_d2_kit/tools/eri_hessian_generator.cpp: "
                "the types of quartets\n// whose stages of eri_hessian are "
                "written out as straight-line code\n// "
                "(eri_hessian_unrolled_*.cpp).  The others use the templates "
                "of\n// eri_hessian_stages.hpp.\n\n"
             << "#ifndef GTO_D2_KIT_ERI_HESSIAN_UNROLLED_HPP\n"
             << "#define GTO_D2_KIT_ERI_HESSIAN_UNROLLED_HPP\n\n"
             << "namespace niedoida::gto_d2::eri_hessian_unrolled {\n"
             << "    template <int la, int lb, int lc, int ld>\n"
             << "    struct Stages {\n"
             << "        static constexpr bool available = false;\n"
             << "    };\n";
        for (const auto& q : quartets)
            file << "\n    // " << shell_names(q) << "\n"
                 << "    template <>\n"
                 << "    struct Stages" << template_arguments(q) << " {\n"
                 << "        static constexpr bool available = true;\n"
                 << "        static void " << ket_signature << ";\n"
                 << "        static void " << bra_signature << ";\n"
                 << "        static void " << assemble_signature << ";\n"
                 << "    };\n";
        file << "}\n\n#endif\n";
    }
}

int main(int argc, char** argv)
{
    if (argc < 2) {
        std::cerr << "usage: eri_hessian_generator SRC_DIR QUARTET...\n";
        return 1;
    }
    const std::string dir = argv[1];
    std::set<std::string> quartets;
    for (int i = 2; i < argc; ++i) {
        const std::string q = argv[i];
        bool valid = q.size() == 4;
        for (char c : q)
            valid = valid && c >= '0' && c < '0' + no_l;
        if (!valid) {
            std::cerr << "not a quartet: " << q << "\n";
            return 1;
        }
        quartets.insert(q);
    }

    for (const auto& q : quartets) {
        const int index =
            (((q[0] - '0') * no_l + q[1] - '0') * no_l + q[2] - '0') * no_l +
            q[3] - '0';
        std::ofstream file(dir + "/eri_hessian_unrolled_" + q + ".cpp");
        writers[index](file, q);
        std::cout << shell_names(q) << " written\n";
    }
    write_header(dir + "/eri_hessian_unrolled.hpp", quartets);

    std::ofstream cmake(dir + "/../eri_hessian_unrolled.cmake");
    cmake << "# Generated by tools/eri_hessian_generator.cpp.\n"
          << "set (ERI_HESSIAN_UNROLLED_SRCS";
    for (const auto& q : quartets)
        cmake << "\n    src/eri_hessian_unrolled_" << q << ".cpp";
    cmake << ")\n";
}
