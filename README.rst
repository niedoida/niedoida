========
niedoida
========

.. image:: https://readthedocs.org/projects/niedoida/badge/?version=latest
    :target: https://niedoida.readthedocs.io/en/latest/?badge=latest


Niedoida is a general-purpose quantum-chemical and microelectrostatic package.
See http://www.niedoida.org for details.

License
-------

Copyright © 2005-2018 Jagiellonian University

Niedoida is subject to the terms of the Mozilla Public License, v. 2.0. If a
copy of the MPL was not distributed with this file, you can obtain one at
http://mozilla.org/MPL/2.0/.

Citation
--------

When you publish results that were obtained using niedoida, you are required to
include references to the program

  niedoida 18.10, http://www.niedoida.org

and the following publication:

  Grzegorz Mazur, Marcin Makowski, *Development and Optimization of
  Computational Chemistry Algorithms*, Computing and Informatics,
  28 (2009) 115.

Installation from sources
-------------------------

Third-party libraries are managed with `Conan 2 <https://conan.io>`_. Conan
provides Boost (including Boost.MPI), Eigen (whose dense kernels call OpenBLAS
through BLAS and LAPACKE), HDF5, yaml-cpp and yacas. MPI and PETSc are taken from the system: ConanCenter has no PETSc
package, and Conan's Boost builds Boost.MPI against the MPI it finds on the
machine.

Prerequisites
~~~~~~~~~~~~~

* a C++23 compiler: GCC 13+, Clang 17+, Apple Clang 15+ or Visual Studio 2022 (17.6+)
* CMake 3.23 or newer
* Conan 2 (``pip install conan``), then ``conan profile detect``
* an MPI implementation whose compiler wrapper (``mpicxx``) is on ``PATH``
  while the dependencies are built
* PETSc built against that MPI, found through pkg-config or through
  ``PETSC_DIR``/``PETSC_ARCH``
* Sphinx (optional, for the user documentation)

Examples:

.. code-block:: bash

   # Debian/Ubuntu
   sudo apt install build-essential cmake libopenmpi-dev openmpi-bin petsc-dev pkg-config
   # macOS (Homebrew)
   brew install cmake open-mpi petsc pkg-config

On Windows install MS-MPI (runtime and SDK) and point ``PETSC_DIR`` (and
``PETSC_ARCH``) at a PETSc build.

Building
~~~~~~~~

From the niedoida source directory:

.. code-block:: bash

   # once: yacas is not on ConanCenter, so its recipe lives in this repository
   conan create conan/recipes/yacas --version 1.8.0 --build=missing -s compiler.cppstd=23

   # fetch or build the dependencies and generate the CMake toolchain
   conan install . --build=missing -s build_type=Release -s compiler.cppstd=23

   cmake --preset conan-release [-DNIEDOIDA_ENABLE_USER_DOCS=On] [-DCMAKE_INSTALL_PREFIX=<installation path>]
   cmake --build --preset conan-release --parallel

On Windows (Visual Studio generator) the preset names are ``conan-default``
for configuring and ``conan-release`` for building.

Alternatively, ``conan build . --build=missing -s compiler.cppstd=23`` runs all of the steps above
except the yacas one.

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

To install the newly built binaries execute

.. code-block:: bash

   cmake --install build/Release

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
