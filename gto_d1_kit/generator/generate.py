#!/usr/bin/env python3
"""Regenerate the sources of gto_d1_kit from the templates.

usage: generate.py [-j N] [--yacas YACAS] [--out DIR] [--from DIR] [TEMPLATE...]

Runs yacas -pc --patchload on each template (all of templates/ by default,
or the ones named, e.g. d_overlap or d_ee_ddps_D) and splits its output into
one file per function in ../src (see split.py).  The largest classes take up
to a few hours each with yacas 1.8, so run them where that is acceptable, or
generate the raw files elsewhere and pass their directory with --from.

  -j N          run N templates at a time (default: 1)
  --yacas Y     the yacas executable (default: yacas)
  --out DIR     also keep the raw output of yacas, as DIR/NAME.ey.cpp
  --from DIR    do not run yacas, split DIR/NAME.ey.cpp instead
"""
import argparse
import concurrent.futures
import os
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(os.path.dirname(HERE), 'src')


def yacas_rootdir(yacas):
    """the generator's scripts first, then yacas's own"""
    own = subprocess.run([yacas, '-d'], capture_output=True, text=True,
                         check=True).stdout.strip()
    return os.pathsep.join([os.path.join(HERE, 'scripts') + os.sep, own])


def run_yacas(yacas, rootdir, name, out):
    template = os.path.join(HERE, 'templates', name + '.ey')
    start = time.monotonic()
    with open(out, 'w') as f:
        subprocess.run([yacas, '--rootdir', rootdir, '-pc', '--patchload', template],
                       stdout=f, check=True, cwd=os.path.join(HERE, 'templates'))
    return time.monotonic() - start


def main():
    p = argparse.ArgumentParser(usage=__doc__)
    p.add_argument('-j', type=int, default=1)
    p.add_argument('--yacas', default='yacas')
    p.add_argument('--out')
    p.add_argument('--from', dest='from_dir')
    p.add_argument('templates', nargs='*')
    args = p.parse_args()

    names = [t.removesuffix('.ey') for t in args.templates] or sorted(
        f.removesuffix('.ey') for f in os.listdir(os.path.join(HERE, 'templates'))
        if f.endswith('.ey'))

    with tempfile.TemporaryDirectory() as tmp:
        if args.from_dir:
            raw = args.from_dir
        else:
            raw = args.out or tmp
            os.makedirs(raw, exist_ok=True)
            rootdir = yacas_rootdir(args.yacas)
            with concurrent.futures.ThreadPoolExecutor(args.j) as pool:
                jobs = {pool.submit(run_yacas, args.yacas, rootdir, n,
                                    os.path.join(raw, n + '.ey.cpp')): n for n in names}
                for job in concurrent.futures.as_completed(jobs):
                    print(f'{jobs[job]}: {job.result():.0f} s', file=sys.stderr)

        written = set()
        for n in names:
            out = subprocess.run([sys.executable, os.path.join(HERE, 'split.py'),
                                  os.path.join(raw, n + '.ey.cpp'), SRC, n],
                                 check=True, capture_output=True, text=True).stdout
            written.update(os.path.basename(f) for f in out.split())

    # the files are listed one by one in ../CMakeLists.txt
    with open(os.path.join(os.path.dirname(HERE), 'CMakeLists.txt')) as f:
        listed = {w.removeprefix('src/') for w in f.read().split() if w.endswith('.ey.cpp')}
    stale = {f for f in os.listdir(SRC) if any(
        f.startswith(n) and f.removeprefix(n).removesuffix('.ey.cpp').isdigit()
        for n in names)} - written
    for f in sorted(written - listed):
        print(f'warning: src/{f} is not in CMakeLists.txt', file=sys.stderr)
    for f in sorted(stale):
        print(f'warning: src/{f} was not generated, remove it', file=sys.stderr)


if __name__ == '__main__':
    main()
