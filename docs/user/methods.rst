.. highlight:: yaml

Choosing a method
=================

This chapter helps to choose the functional and the basis set, and tells what can
be combined with what. The advice is a starting point: before a series of
calculations look for a comparison with experiment or with accurate calculations
for molecules like yours.

Where to start
--------------

Always set :yml:item:`theory` and :yml:item:`basis_set`. The defaults,
Hartree-Fock in *sto-3g*, are good only for a quick test.

.. list-table::
   :header-rows: 1
   :widths: 34 66
   :width: 100%

   * - To calculate
     - Start with
   * - Geometry of a molecule
     - *pbe0* with *def2-svp*
   * - Reaction energies
     - *wb97x-v*, or *pw6b95* and :yml:item:`dispersion` *d3*, with *def2-tzvp*, at
       geometries calculated as above
   * - Weakly bound complexes
     - *wb97x-v*, or *revpbe* and :yml:item:`dispersion` *d3*, with *def2-tzvpd*
   * - Better energies of small molecules
     - Hartree-Fock and :yml:section:`coupled_cluster` *ccsd(t)* with *cc-pvtz*
   * - Excitation energies, valence states
     - *pbe0* with *def2-svp*
   * - Excitation energies, Rydberg and charge-transfer states
     - *cam-b3lyp* or *wb97x* with *def2-svpd* or *def2-tzvpd*
   * - Dipole moment
     - *pbe0* with *def2-tzvp*
   * - Polarizability
     - *pbe0* with *def2-tzvpd*

Functionals
-----------

A large comparison of density functionals :cite:`goerigk2017`, for reaction
energies, barrier heights and non-covalent interactions of main-group molecules,
came to these conclusions:

* Double hybrids are the most reliable and should be used whenever possible. Of
  those recommended, niedoida has B2GP-PLYP (*b2gp-plyp*).
* The best hybrids are ωB97X-V, M05-2X and ωB97X-D3, and the best of the
  conventional global hybrids is PW6B95. In niedoida these are *wb97x-v*,
  *m05-2x*, *wb97x-d3* and *pw6b95*.
* Of the meta-GGA functionals SCAN (*scan*) is recommended; the other ones studied
  are worse than the GGA functionals revPBE, B97 and OLYP (*revpbe*, *b97-d* and
  *olyp*).
* Functionals need a correction for the dispersion interaction. All those above
  were used with D3, except ωB97X-V, which has VV10.
* Many popular functionals, such as B3LYP, are not among those recommended.

The study used D3 with the Becke-Johnson damping for many of the functionals;
niedoida has only the zero damping, so its results are not exactly those of the
study.

Niedoida does not turn the dispersion correction on by itself, not even for
*b97-d* and *wb97x-d3*, which were made for it. The functionals which have
parameters of D3 are marked [d3] in the list of :yml:item:`theory`. Those with the
non-local correlation VV10 (*b97m-v*, *wb97x-v*, *wb97m-v*) need no correction.

A double hybrid does an MP2 calculation after the SCF, and its energy is
``total_mp2_energy``, not ``total_energy``. It converges with the size of the
basis set as slowly as MP2 does, so use at least a triple-zeta basis set.

SCAN and the functionals of the M05, M06 and M08 families may need a finer grid
than the default one, see :yml:item:`grid.max_no_radial_points` and
:yml:item:`grid.accuracy`; r\ :sup:`2`\ SCAN and TPSS do not.

Basis sets
----------

:ref:`basis-sets` lists the names and the elements. As a rule:

* A double-zeta basis set with polarization functions (*def2-svp*, *6-31g\**,
  *cc-pvdz*) is enough for geometries and for a first look at excited states.
* Energy differences need a triple-zeta one: *def2-tzvp* for DFT, *cc-pvtz* for
  MP2 and coupled clusters. With wave-function methods the results converge
  slowly, and it is worth to compare *cc-pvdz*, *cc-pvtz* and *cc-pvqz*.
* Anions, polarizabilities, Rydberg states and weakly bound complexes need
  diffuse functions: the basis sets with a *d* at the end in the def2 family, with
  *aug-* in the cc family and with *+* in Pople's.
* Compare only energies calculated in the same basis set.

Geometry optimization needs a basis set without f functions, for example
*def2-svp*; :ref:`basis-sets` lists the others.

All the electrons are treated explicitly and without relativistic effects, so for
elements heavier than krypton the results are qualitative at best.

.. _methods-excited-states:

Excited states
--------------

* Local and semi-local functionals (LDA, GGA) and global hybrids with little exact
  exchange put charge-transfer and Rydberg states too low, sometimes by more than
  1 eV, and among the valence states there may be spurious ones. If the orbitals
  in the composition of a state lie on different parts of the molecule, check it
  with a range-separated hybrid such as *cam-b3lyp*.
* *rpa* is the complete TDDFT, and it gives better oscillator strengths. *tda* is
  simpler and more robust: *rpa* puts some triplets too low, and stops with an
  error when the reference is unstable, e.g. in a stretched bond. For triplets
  *tda* is a good choice.
* A state with a large part of a double excitation, like the 2 :sup:`1`\ A\
  :sub:`g` state of polyenes, is missing from the ordinary TDDFT;
  :yml:item:`dress_method` *linear* adds such configurations, chosen with
  :yml:item:`dress_double`.
* Double hybrids give excitation energies without their MP2-like part, so they are
  not those of the published method.
* Ask for a few states more than you need: the order of the states can change with
  the functional and with the geometry.

Open shells
-----------

A molecule with unpaired electrons needs :yml:item:`multiplicity` and
:yml:item:`scf.method` *uhf*, also with a functional. *rohf* gives only the SCF
energy and the properties. With :yml:item:`output_verbosity` *verbose* the log
gives ``S^2``: compare it with *S*\ (*S* + 1), e.g. 0.75 for a doublet and 2 for a
triplet. If it is larger by more than about 10%, the state is mixed with those of
higher multiplicity, and energies from MP2 are unreliable.

MP2 and coupled clusters
------------------------

* The lowest orbitals are correlated too, unless *no_frozen* is given in the
  section :yml:section:`moller_plesset` or :yml:section:`coupled_cluster`. The
  *cc-pvdz* family is made for calculations with a frozen core: freeze 1 orbital
  for every atom Li--Ne and 5 for every Na--Ar.
* MP2 is much faster with density fitting (:yml:item:`posthf_aux_basis_set`).
  *cc-pvdz-ri* is made for *cc-pvdz*.
* The log of CCSD gives the T1 diagnostic. If it is above about 0.02, a single
  determinant is a poor reference and even CCSD(T) may be wrong.

What works with what
--------------------

What depends on the theory:

.. list-table::
   :header-rows: 1
   :widths: 25 15 15 15 15 15
   :width: 100%

   * - Calculation
     - HF
     - LDA, GGA, global hybrids
     - Range-separated hybrids
     - Meta-GGA and their hybrids
     - With VV10
   * - Energy
     - yes
     - yes
     - yes
     - yes
     - yes
   * - Geometry, ground state
     - yes
     - yes
     - yes
     - yes
     - yes
   * - Excitation energies
     - yes
     - yes
     - yes
     - yes
     - yes [1]_
   * - Geometry, excited state
     - yes
     - singlets
     - singlets
     - no
     - no
   * - Polarizability
     - yes
     - yes
     - :yml:item:`only_sos`
     - :yml:item:`only_sos`
     - :yml:item:`only_sos`
   * - Dispersion *d3*
     - yes
     - if marked [d3]
     - if marked [d3]
     - if marked [d3]
     - no
   * - Density fitting in the SCF
     - yes
     - yes
     - yes
     - yes
     - yes
   * - CCSD, CCSD(T)
     - yes
     - no
     - no
     - no
     - no

.. [1] Without the kernel of VV10, see :yml:item:`theory`.

Double hybrids are like global hybrids, but the forces of a geometry optimization
and the excitation energies are those without the MP2 part. The forces do not
include the *d3* correction either.

What depends on the reference:

.. list-table::
   :header-rows: 1
   :widths: 40 20 20 20
   :width: 100%

   * - Calculation
     - *rhf*
     - *uhf*
     - *rohf*
   * - Energy, density fitting
     - yes
     - yes
     - yes
   * - Polarizability
     - yes
     - yes
     - :yml:item:`only_sos`
   * - Geometry, ground state
     - yes
     - yes
     - no
   * - Excitation energies
     - singlets and triplets
     - states of mixed spin
     - no
   * - Geometry, excited state
     - yes
     - no
     - no
   * - MP2
     - yes
     - yes
     - no [2]_
   * - MP2 with density fitting
     - yes
     - no [2]_
     - no
   * - CCSD, CCSD(T)
     - yes
     - no
     - no

.. [2] Not rejected: with *rohf* the energy is wrong, and with *uhf* and density
   fitting the program crashes.

Moreover:

* Geometry optimization of an excited state does not work with
  :yml:item:`aux_basis_set`, frozen or deleted orbitals and dressing.
* Coupled clusters do not work with :yml:item:`aux_basis_set`, and only in
  single-point calculations.
* MP2 on the orbitals of a functional other than a double hybrid is not rejected,
  but its energy has no use.
* :yml:item:`external_charges` and :yml:item:`external_electric_field` are ignored
  in geometry optimizations.

Time and memory
---------------

These are the times of single-point calculations for benzene in *cc-pvdz*, on one
core of a 2.3 GHz server processor. They show the proportions, not what to expect
on another computer:

.. list-table::
   :header-rows: 1
   :widths: 70 30
   :width: 100%

   * - Calculation
     - Time in seconds
   * - Hartree-Fock
     - 0.4
   * - MP2 with density fitting
     - 0.5
   * - MP2
     - 1.2
   * - PBE, PBE0
     - 9--10
   * - ωB97X-V, M06-2X
     - 23
   * - PBE0 and 3 excited singlets (TDA)
     - 29
   * - CCSD, frozen core
     - 2.3
   * - CCSD(T), frozen core
     - 3.1
   * - CCSD, frozen core, without symmetry
     - 21
   * - CCSD(T), frozen core, without symmetry
     - 44

What to do when a calculation takes too long:

* Give the molecule its symmetry. An exactly or almost symmetric geometry is
  recognized and used, see :yml:item:`tol_dist`. Coupled clusters gain the most, as
  the table shows.
* Use all the cores: niedoida does by default. On more than one node start one
  process per node, see :doc:`running`.
* Raise :yml:item:`integration_params.cache_size`, if the log gives an ``integral
  cache hit ratio`` well below 1 and there is free memory. With 4096 MB instead of
  the default 256 MB PBE0 takes 84 s instead of 124 s for decane in *def2-svp*.
  With functionals raise :yml:item:`grid.cache_size` too.
* With a functional without exact exchange use density fitting,
  :yml:item:`aux_basis_set` *df-weigend*. It speeds up the Coulomb part, which
  matters in large molecules: for decane in *def2-svp* PBE takes 61 s with it
  instead of 162 s, but benzene is hardly faster. Hybrids gain nothing, since their
  exact exchange is not fitted.
* Optimize the geometry in a small basis set, and calculate the energy in a larger
  one, as in the :doc:`tutorial`.
