========
niedoida
========

.. image:: https://readthedocs.org/projects/niedoida/badge/?version=latest
    :target: https://niedoida.readthedocs.io/en/latest/?badge=latest


Niedoida is a general-purpose quantum-chemical and microelectrostatic package.
See http://www.niedoida.org for details.

License
-------

Copyright © 2005-2026 Jagiellonian University

Niedoida is subject to the terms of the Mozilla Public License, v. 2.0. If a
copy of the MPL was not distributed with this file, you can obtain one at
http://mozilla.org/MPL/2.0/.

The tables of the Lebedev-Laikov grids with more than 974 points are those of
getLebedevSphere, copyright © 2010 Robert Parrish, which has a BSD license;
see COPYING.getLebedevSphere.

Citation
--------

When you publish results that were obtained using niedoida, you are required to
include references to the program

  niedoida 26.12.0, http://www.niedoida.org

and the following publication:

  Grzegorz Mazur, Marcin Makowski, *Development and Optimization of
  Computational Chemistry Algorithms*, Computing and Informatics,
  28 (2009) 115.

.. installation-start

Binary packages
---------------

Each release on GitHub (https://github.com/niedoida/niedoida/releases) comes
with packages for Linux (x86-64), macOS (Apple silicon) and Windows (x86-64),
in two variants: ``niedoida``, with the built-in integrals and
exchange-correlation functionals, and ``niedoida-libint-libxc``, which uses
libint and libxc instead (see below). MPI is not included in the packages.

* Ubuntu 26.04 or newer: ``sudo apt install ./niedoida_<version>-1_amd64.deb``
  installs niedoida in ``/usr``, together with Open MPI.
* Other Linux distributions: unpack the ``.tar.gz`` archive anywhere. The
  binary was built on Ubuntu 26.04 and needs a distribution at least as recent
  (its C and C++ libraries), Open MPI (``libmpi.so.40``) and the GNU Fortran
  runtime (``libgfortran.so.5``). On older systems, build niedoida from the
  sources.
* macOS 15 or newer on Apple silicon: unpack the ``.tar.gz`` archive anywhere,
  and install Open MPI and GCC, which provides the Fortran runtime:
  ``brew install open-mpi gcc``.
* Windows (x86-64): unpack the ``.zip`` archive anywhere, and install the
  Microsoft MPI runtime (``msmpisetup.exe`` from https://aka.ms/msmpi).

The program is ``bin/niedoida``; the user manual is in
``share/niedoida/documentation``, and the regression tests, which
``share/niedoida/tests/niedoida/run_tests.py`` runs, in
``share/niedoida/tests``.

Installation from sources
-------------------------

Third-party libraries are managed with `Conan 2 <https://conan.io>`_. Conan
provides Boost (including Boost.MPI), Eigen (whose dense kernels call OpenBLAS
through BLAS and LAPACKE), HDF5, yaml-cpp,
`DL-FIND <https://chemshell.org/dl-find/>`_ (through
`libdlfind <https://github.com/digital-chemistry-laboratory/libdlfind>`_, the
geometry optimizer) and yacas. MPI is taken from the system: Conan's Boost
builds Boost.MPI against the MPI it finds on the machine.

Prerequisites
~~~~~~~~~~~~~

* a C++23 compiler: GCC 13+, Clang 17+, Apple Clang 15+ or Visual Studio 2022 (17.6+)
* CMake 3.23 or newer
* Conan 2 (``pip install conan``), then ``conan profile detect``
* an MPI implementation whose compiler wrapper (``mpicxx``) is on ``PATH``
  while the dependencies are built
* a Fortran compiler (gfortran) for building DL-FIND, and its runtime library
  for running niedoida
* Sphinx with its bibtex extension (optional, for the user manual):
  ``pip install -r docs/user/requirements.txt``

Examples:

.. code-block:: bash

   # Debian/Ubuntu
   sudo apt install build-essential cmake gfortran libopenmpi-dev openmpi-bin pkg-config
   # macOS (Homebrew)
   brew install cmake gcc open-mpi pkg-config

On Windows install MS-MPI (runtime and SDK) and a Fortran compiler (Intel
Fortran, or gfortran from MinGW-w64), which Visual Studio lacks.

Building
~~~~~~~~

From the niedoida source directory:

.. code-block:: bash

   # once: yacas and libdlfind are not on ConanCenter, so their recipes live in
   # this repository
   conan create conan/recipes/yacas --version 1.8.0 --build=missing -s compiler.cppstd=23
   conan create conan/recipes/libdlfind --version 0.0.3 --build=missing -s compiler.cppstd=23

   # fetch or build the dependencies and generate the CMake toolchain
   conan install . --build=missing -s build_type=Release -s compiler.cppstd=23

   cmake --preset conan-release [-DNIEDOIDA_ENABLE_USER_DOCS=On] [-DCMAKE_INSTALL_PREFIX=<installation path>]
   cmake --build --preset conan-release --parallel

On Windows first run ``conan export conan/recipes/openblas --version 0.3.34``:
Windows uses OpenBLAS 0.3.34 with upstream fixes made since, for faults that
show with MSVC and LLVM on Windows: among them wrong complex routines in its
LAPACK (OpenBLAS's C translation there), and wrong results and crashes of its
matrix multiplication on CPUs with AVX-512.  ConanCenter has none of this.
With the Visual Studio generator the preset names are ``conan-default`` for
configuring and ``conan-release`` for building.

Alternatively, ``conan build . --build=missing -s compiler.cppstd=23`` runs all of the steps above
except the ``conan create`` ones.

Testing
~~~~~~~

The regression tests in ``tests/niedoida`` run the freshly built binary on
small inputs and compare the results with reference values. They need Python 3
and a cclib that can read niedoida output:

.. code-block:: bash

   pip install git+https://github.com/grzegorzmazur/cclib.git@niedoida

When CMake finds both, it registers the tests with CTest:

.. code-block:: bash

   ctest --preset conan-release --output-on-failure          # everything registered
   ctest --preset conan-release -L smoke                     # only the smoke tests

By default only the smoke tests are registered (a few minutes). Configure
with ``-DNIEDOIDA_REGRESSION_SUITE=all`` to register the full set as well
(hours): the ``test-*`` cases carry the label ``full`` and the older numbered
``testNN`` cases the label ``legacy``; cases named after a group also carry
``basis`` or ``methods``. Each case may run for ``NIEDOIDA_REGRESSION_TIMEOUT``
seconds (default 3600). The regression tests run one at a time, since niedoida
already uses every core, so ``ctest -j`` only parallelises the unit tests.
``-DNIEDOIDA_ENABLE_REGRESSION_TESTS=OFF`` leaves them out altogether.

The tests run in ``<build directory>/tests/niedoida``, where the inputs, the
output files and a ``niedoida.cfg`` pointing at the source tree's basis sets
are kept. ``tests/niedoida/run_tests.py`` still runs them by hand against any
binary, e.g. an installed one.

Integral engine
~~~~~~~~~~~~~~~

By default niedoida computes integrals with its built-in OS1 engine. Configured
with ``NIEDOIDA_USE_LIBINT=ON`` it uses `libint <https://github.com/evaleev/libint>`_
(2.7 or newer) instead for the one-electron integrals, the four-centre
electron repulsion integrals and the two- and three-centre integrals of density
fitting. Poisson-basis and multipole integrals and all integral derivatives
still come from the built-in engine; both engines use the same conventions, so
the results combine freely. The log file records which engine a run used.

With Conan, libint is built from its release tarball by the recipe in this
repository (this takes a while, but happens once):

.. code-block:: bash

   conan create conan/recipes/libint --version 2.12.0 --build=missing -s compiler.cppstd=23
   conan install . --build=missing -s build_type=Release -s compiler.cppstd=23 -o with_libint=True

A libint installed otherwise (``libint2-dev`` on Debian/Ubuntu, conda, a
custom build on ``CMAKE_PREFIX_PATH``) works too: pass
``-DNIEDOIDA_USE_LIBINT=ON`` to CMake. libint has to provide ERIs and 2- and
3-centre ERIs (its default configuration does) with the standard ordering of
solid harmonics, up to the highest angular momentum of the basis sets used.

libint is licensed under the LGPL-3.0, which allows linking it with niedoida.

The built-in engine is tuned for the small, low angular momentum shells of
typical basis sets (SP shells, generally contracted MOLCAS basis sets) and
remains the faster choice there; libint's strengths are high angular momenta
and its broader feature set.

The test ``gto_kit_libint_test`` (built with ``NIEDOIDA_USE_LIBINT=ON``)
compares the two engines.

XC functionals
~~~~~~~~~~~~~~

By default niedoida evaluates exchange-correlation functionals with its own
code, generated with yacas: LDA, GGA and meta-GGA functionals and the hybrids,
range-separated hybrids and double hybrids made of them, listed under
``theory`` in the user manual. ``docs/dev/xc-functionals.md`` tells how to add
one. Configured with ``NIEDOIDA_USE_LIBXC=ON`` it uses
`libxc <https://libxc.gitlab.io>`_ (5.1 or newer) instead; the functionals
offered in the input are the same, each built from the libxc functional that
matches the built-in one (VWN5 for ``vwn``, VWN5_RPA for the VWN of B3LYP,
PW for PW92, and so on). The log file records which implementation a run
used.

With Conan, libxc is built by the recipe in this repository:

.. code-block:: bash

   conan create conan/recipes/libxc --version 7.2.1 --build=missing
   conan install . --build=missing -s build_type=Release -s compiler.cppstd=23 -o with_libxc=True

A libxc installed otherwise (``libxc-dev`` on Debian/Ubuntu, conda, a custom
build on ``CMAKE_PREFIX_PATH``) works too: pass ``-DNIEDOIDA_USE_LIBXC=ON``
to CMake. TDDFT gradients need third derivatives of the functionals, which
libxc only has when built with them (``-DMAXORDER=3`` or more for libxc 7,
``-DDISABLE_KXC=OFF`` for older versions; the recipe in this repository builds
them), and the Debian and Ubuntu packages do not have them. No libxc has those
of the exchange of HSE06. Everything else needs at most second
derivatives.

libxc is licensed under the MPL-2.0, like niedoida.

With libxc 7.2.1 the two implementations agree in the energy densities to
about 1e-12 relative for most functionals and to 1e-9 for all of them, and in
the first and second derivatives to about 1e-10 where both spin densities
exceed 1e-3 and to about 1e-8 below that. The exception is mPW91 exchange, in
all functionals with mPW in the name: libxc writes its exponential term as
exp(-100 s^2), and the built-in functional uses Adamo and Barone's exp(-1.6455
x^2), which is exp(-99.997 s^2). For reduced gradients s below about 0.4 the
two therefore differ by up to 1.5e-8 in the energy density, 6e-6 in the first
derivatives and 1e-3 in the second. SCF energies of the LDA and GGA
functionals and their hybrids in the test suite agree between the two to the
1e-8 hartree the log prints, and B3LYP TDA excitation energies agree to 0.01
cm-1. BLYP and B3LYP energies are within about 2.5 microhartree of Gaussian
09's.

The test ``xc_kit_libxc_test`` (built with ``NIEDOIDA_USE_LIBXC=ON``) checks
the libxc-backed functionals.

To install the newly built binaries execute

.. code-block:: bash

   cmake --install build/Release

.. installation-end

Contributors
------------

* Grzegorz Mazur
* Marcin Makowski
* Witold Piskorz
* Łukasz Ćwiklik
* Mariusz Sterzel
* Mariusz Radoń
* Barbara Jagoda-Ćwiklik
* Waldemar Kulig
* Daniel Błażewicz
* Jakub Sumera
* Krzysztof Kowalczyk
* Mateusz Brela
* Roman Łazarski
* Piotr Kuźniarowicz
* Ewa Czajkowska
* Mateusz Snamina
* Michał Glanowski
* Anna Styrcz
* Alina Mreńca-Kolasińska
* Krzysztof Kolasiński
