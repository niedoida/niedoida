#!/usr/bin/env python3
"""Split the output of one template into the sources of gto_d1_kit.

usage: split.py GENERATED.ey.cpp OUTDIR [NAME]

yacas -pc --patchload TEMPLATE.ey writes every function of a class into one
file.  The kit keeps one function per file, so that the large ones compile in
parallel: the n-th function (counting from 0) of NAME.ey goes into
OUTDIR/NAMEn.ey.cpp, formatted with the repository's .clang-format.  NAME
defaults to the name of GENERATED without .ey.cpp.  Prints the names of the
files written.
"""
import os
import re
import subprocess
import sys

HEADER = '''\
/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

'''

DEFINITION = re.compile(r'^\s*void\s+(\w+)\s*\(')


def functions(text):
    """Return the definitions of functions in text, in order, as source.

    The templates put the generated functions in an anonymous namespace and
    declare them in a macro, for the IDE; both are dropped here, the
    functions are declared in gto_d1_kit/gto_d1.hpp.
    """
    out = []
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        if DEFINITION.match(lines[i]) and not lines[i].rstrip().endswith('\\'):
            body = []
            depth = 0
            started = False
            while i < len(lines):
                line = lines[i]
                body.append(line)
                depth += line.count('{') - line.count('}')
                started = started or '{' in line
                if not started and line.rstrip().endswith(';'):
                    body = None  # a declaration
                    break
                if started and depth == 0:
                    break
                i += 1
            if body:
                out.append('\n'.join(body) + '\n')
        i += 1
    return out


def clang_format(code, style_dir):
    return subprocess.run(
        ['clang-format', '--assume-filename=' + os.path.join(style_dir, 'x.cpp')],
        input=code, capture_output=True, text=True, check=True).stdout


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    generated, outdir = sys.argv[1:3]
    name = sys.argv[3] if len(sys.argv) == 4 else \
        os.path.basename(generated).removesuffix('.cpp').removesuffix('.ey')
    style_dir = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

    with open(generated) as f:
        funcs = functions(f.read())
    if not funcs:
        sys.exit(f'{generated}: no functions')
    for n, code in enumerate(funcs):
        path = os.path.join(outdir, f'{name}{n}.ey.cpp')
        with open(path, 'w') as f:
            f.write(clang_format(HEADER + code, style_dir))
        print(path)


if __name__ == '__main__':
    main()
