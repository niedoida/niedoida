.. highlight:: yaml

Troubleshooting
===============

First look at the last lines of the log (see :doc:`running`):

* ``termination: normal`` - the calculation finished. If the results look wrong,
  see :ref:`wrong-results`.
* ``termination: abnormal`` - it failed. The line ``reason:`` below it says why. If it
  only says ``wrong input``, the explanation is in a line ``error:`` higher up. Find
  the message on this page.
* Neither of them - it is still running, or it was killed or crashed, see
  :ref:`killed`.

Errors in the input
-------------------

The input is checked before the calculation starts. ``$ROOT`` in the messages is the
whole input, and the arrows lead to the keyword inside its sections.

.. list-table::
   :header-rows: 1
   :widths: 48 52
   :width: 100%

   * - Message
     - Cause and what to do
   * - ``Stray field $ROOT->basisset found``
     - There is no such keyword, or it does not belong to this section. Check the
       spelling, lower case included, and the indentation:
       ``$ROOT->max_no_iterations`` means that it stands outside the section
       :yml:section:`scf`.
   * - ``Error while reading $ROOT->scf->method node``, ``yaml-bad-conversion
       error``
     - The keyword is right, its value is not: a word that is not on the list, one
       in the wrong case, a decimal comma, or an unknown functional.
   * - ``Error while reading $ROOT->atoms->0 node``
     - The first atom is wrong (they are counted from 0): a coordinate is missing or
       is not a number.
   * - ``Error while getting size of the required sequence $ROOT->atoms``
     - There are no atoms, or they are not a list: each line needs a dash and a
       space at the beginning.
   * - ``yaml-cpp: error at line 4, column 9``
     - The file is not correct YAML. Look at that line and the one above it for a
       missing space after a colon or a dash, a tab, uneven indentation, or a text
       with a colon that needs quotation marks.
   * - ``unknown basis set``
     - The name is not in :ref:`basis-sets`; it has to be in lower case.
   * - ``unknown element symbol``, ``Element not found``
     - The basis set, or the auxiliary one, does not cover an element of the
       molecule, or the symbol of an atom is wrong.
   * - ``can't open basis set file``
     - ``niedoida.cfg`` points to a file which does not exist, see
       :ref:`own-basis-sets`.
   * - ``wrong multiplicity/charge``, ``wrong charge``
     - The number of electrons does not fit the multiplicity: an even number needs
       an odd :yml:item:`multiplicity`, an odd number an even one. Check
       :yml:item:`charge` too.
   * - ``can't use rhf for open shell``
     - Set :yml:item:`scf.method` to *uhf*.
   * - ``inconsistent thresholds``
     - :yml:item:`integration_params.threshold` has to be smaller than
       :yml:item:`scf.energy_threshold` and
       :yml:item:`scf.density_threshold`.

Symmetry
--------

``the symmetry operations do not permute the atoms; try a different tol_dist``
   Most likely two atoms are in the same place. If not, change
   :yml:item:`tol_dist`.

``the requested symmetry group D2h is not a subgroup of C2v``
   The molecule does not have the symmetry given in :yml:item:`symmetry_group`. If
   it should have it, the coordinates are not accurate enough: correct them or
   increase :yml:item:`tol_dist`.

The molecule has a lower symmetry than expected
   The group which was found is in the section ``symmetry`` of the log
   (``finite_group``). Increase
   :yml:item:`tol_dist`, for example to *0.05*: the coordinates are then made
   exactly symmetric.

.. _scf-convergence:

The SCF does not converge
-------------------------

The message is ``SCF did not converge in 50 iterations``. First check the geometry,
the unit of length, the charge and the multiplicity: a wrong one of them is the
most common cause. Then look at ``E`` and ``dPMax`` in the iterations.

If they decrease steadily, only too slowly, increase
:yml:item:`scf.max_no_iterations`.

If ``E`` no longer changes, but ``dPMax`` stays between about 1e-6 and 1e-5, as may
happen in basis sets with diffuse functions, the two-electron integrals which are
left out are the reason. Leave out fewer of them::

   integration_params:
     threshold: 1e-14

With this setting and :yml:item:`scf.density_threshold` of *1e-8*, HF/aug-cc-pVDZ for
adamantane converges in 22 iterations; with the default, *1e-12*, 100 are not enough.
A still smaller value, *1e-16*, does not help more.

If ``E`` and ``dPMax`` jump up and down, the reason is usually a small gap between the
occupied and the virtual orbitals, as in molecules of transition metals: the orbitals
which are filled change from one iteration to the next. After 12 such iterations niedoida
holds the occupied orbitals, see :yml:item:`scf.occupations`, and writes ``occupations:
held by a level shift`` in the log. If instead the energy stays above a value it has
already had, also when no orbitals change places, it goes on with another method, see
:yml:item:`scf.convergence_accelerator`, and writes ``convergence accelerator: ADIIS``.
Try, in this order:

1. More iterations, since those after either of the two may be too few::

      scf:
        max_no_iterations: 200

2. A level shift, :yml:item:`scf.shift_1` of *0.2*, and then *0.5*, also with more
   iterations.
3. :yml:item:`scf.symmetry` *none*, or the other
   :yml:item:`scf.initial_guess`.
4. A hybrid functional, like *pbe0*, if the calculation was one with a functional
   without exact exchange, which makes the gap small. This is another method, so
   use it for all the molecules which you compare.

Three examples, PBE/3-21G calculations in which the filled orbitals change, show that
the other settings may help one molecule and not another. The numbers are those of the
iterations until convergence, and a dash means that 200 were not enough. They depend on
rounding errors, the large ones the most, so expect somewhat different ones:

.. list-table::
   :header-rows: 1
   :widths: 40 20 20 20
   :width: 100%

   * - Setting
     - FeCO
     - Cr\ :sub:`2`
     - NiCl\ :sub:`2`, triplet
   * - *max_no_iterations: 200* only
     - 29
     - 66
     - 46
   * - *shift_1: 0.2*
     - 193
     - --
     - 29
   * - *shift_1: 0.5*
     - 124
     - 50
     - 40
   * - *symmetry: none*
     - 27
     - --
     - 35
   * - *initial_guess: core_hamiltonian*
     - --
     - --
     - 44
   * - *theory: pbe0* instead of *pbe*
     - 12
     - 12
     - 12

A converged SCF is not always the ground state. In NiCl\ :sub:`2` the energy without
symmetry is lower by 0.012 hartree than with it, and in FeCO the energy with either
level shift is higher by 0.106 hartree than without one. For open shells and for
transition metals compare a few calculations: with and without symmetry, from both
initial guesses, and with other multiplicities.

:yml:item:`scf.occupations` *fermi* makes all three converge in 12 to 31 iterations, but
to a wrong energy, see :yml:item:`smear`.

Geometry optimization
---------------------

``geometry optimization did not converge in 100 steps``
   The log has the ``last coordinates``, in bohr. If the energy was still falling,
   start again from them, without *length: angstrom*, or increase
   :yml:item:`max_no_steps`. If it was not, try the other :yml:item:`coords`, or a
   larger :yml:item:`gradient_tolerance` if you have made it smaller. An
   optimization of an excited state can also fail because two states cross.

The optimization of a weakly bound complex ends after one or a few steps
   Its forces are smaller than the default :yml:item:`gradient_tolerance`. Set it
   to *1e-5*.

``gradient_tolerance has to be larger than 0``
   Give a positive :yml:item:`gradient_tolerance`, such as *1e-5*.

``geometry optimization for systems with orbitals f or higher not yet implemented``
   Use a basis set without f functions, such as *def2-svp*; :ref:`basis-sets` lists
   them.

``geometry optimization needs an rhf or uhf reference, not rohf``
   Set :yml:item:`scf.method` to *uhf*.

``geometry optimization is not available with external_charges or external_electric_field``
   Neither the energies of the steps nor the forces would have them. Optimize the
   molecule alone, and use them in a single-point calculation.

``the electron density has a lower symmetry than the molecule`` (a warning)
   The state is degenerate, and the forces will distort the molecule. This is right
   for a Jahn-Teller system. To keep the symmetry give :yml:item:`symmetry_group`.

The result is planar or linear, or has another symmetry you do not expect
   An optimization keeps the symmetry of the starting geometry. Start from a
   distorted one, as in step 4 of the :doc:`tutorial`. A distortion smaller than
   :yml:item:`tol_dist` is removed before the calculation.

MP2 does not change the geometry
   It does not enter the forces, see :yml:section:`geometry_optimization`.

Excited states
--------------

``excited states did not converge: 3 of 5 singlet states converged``
   Increase :yml:item:`td.no_iterations`, or :yml:item:`td.no_roots`. The converged
   states are in the log.

``too many excited states requested``
   A small molecule in a small basis set does not have so many single excitations.
   Decrease :yml:item:`td.no_states`.

``A + B is not positive definite, the closed-shell reference is unstable``
   The restricted solution is not the lowest one: there is a triplet or an
   unrestricted singlet below it, as in a stretched bond or in a biradical. Use
   *type* *tda*, which has no such problem, but do not trust closed-shell results for
   this molecule.

``excited states need an rhf or uhf reference, not rohf``
   Set :yml:item:`scf.method` to *uhf*.

``the state of interest (...) did not converge``
   In an optimization of an excited state: increase :yml:item:`td.no_iterations` and
   ask for more states with :yml:item:`td.no_states`.

``the energy of the dressed state depends on the choice of the degenerate orbitals ...``
   In an optimization with doubly excited configurations: use
   :yml:item:`dress_method` *linear*, and give in :yml:item:`dress_double` all the
   configurations that differ only by the choice of these orbitals, e.g.
   *[[7, 9], [8, 9], [7, 9, 8, 9]]* if 7 and 8 are degenerate.

``the excited state is below the reference ...`` (a warning)
   The excitation energy is negative. Either the state lies below the closed-shell
   determinant, e.g. in a bond which breaks, or the SCF of the optimization has
   followed a solution that is not the ground state any more: compare its energy with
   that of a single-point calculation at the last geometry. In both cases the
   geometry is not to be trusted.

``the dressed state is not among the calculated states``
   Increase :yml:item:`td.no_states`.

``orbital ... of a double excitation differs much from that at the last geometry`` (a warning)
   Two orbitals mix or cross, and the configuration may no longer be the one you
   chose. Look at the orbitals at the last geometry, and start again from it with
   other :yml:item:`dress_double`.

The states are not those of a publication or of another program
   Check that *rpa* is not compared with *tda*, that the basis set has diffuse
   functions if the states need them, and that both programs use the same functional:
   *b3lyp* is that of Gaussian, *b3lyp5* that of some other programs. Compare the
   orbitals in the composition of the states, and not their numbers.

MP2 and coupled clusters
------------------------

``mp2 and double hybrids of open shells need a uhf reference, not rohf``
   Set :yml:item:`scf.method` to *uhf*.

``mp2 and double hybrids with density fitting (posthf_aux_basis_set) need a closed-shell rhf reference``
   For an open shell use *uhf* and leave out :yml:item:`posthf_aux_basis_set`. The
   MP2 calculation will take longer.

``laplace-transformed mp2 is not available, use another type of moller_plesset``
   Leave out :yml:item:`moller_plesset.type`: the default one is the fastest.

``coupled cluster needs a ... reference``, ``coupled cluster is available only for single-point calculations``
   It works only for the closed-shell Hartree-Fock reference (*theory* *hf*,
   *scf* *method* *rhf*), without :yml:item:`aux_basis_set`.

``coupled cluster: no occupied orbitals left to correlate``
   :yml:item:`coupled_cluster.no_frozen` is too large. It is the number of orbitals,
   not of electrons.

``CCSD did not converge in 100 iterations``
   Check that the SCF gave the ground state. Otherwise the molecule has a strong
   multi-reference character, for which CCSD is not suitable.

``MP2 needs a memory_pool of at least ... MB``, ``Not enough memory to make integral transformation``
   Increase :yml:item:`moller_plesset.memory_pool`.

``no parameters of the d3 dispersion correction for this theory``
   D3 is available only for the functionals marked [d3] in the list of
   :yml:item:`theory`. Those with VV10 do not need it.

Memory
------

``memory ran out: std::bad_alloc``, ``cannot start thread ... of ..., too little memory or too many processes``
   The program asked for more memory than it may have, usually because the queue
   system or ``ulimit -v`` limits it. Without such a limit the system kills the
   program instead, see :ref:`killed`, which also says how to use less memory.

``memory ran out: no address space for the buffers of OpenBLAS, 128 MB for each of the ... threads``
   ``ulimit -v`` limits the address space, not the memory in use, and the
   linear algebra library takes 128 MB of it for each thread, most of which is never
   used. Set no such limit, or a higher one, or use fewer threads.

``process ...: ...``
   With MPI, the process with this number failed, for the reason that follows,
   and the others were stopped.

.. _killed:

No termination line
-------------------

The program did not have a chance to write why it stopped.

* The limit of CPU time was reached. The default one of 7 days is counted over all the
  threads, so with 16 of them it is 10.5 hours. Increase :yml:item:`limits.cpu_time`.
* The system ran out of memory, or the queue system killed the job, which its own
  messages should say. Decrease the number of processes on a node, not of threads,
  :yml:item:`integration_params.cache_size` and
  :yml:item:`moller_plesset.memory_pool`. For coupled clusters use a smaller basis
  set, see :yml:section:`coupled_cluster` for the memory they need.
* With MPI, one of the other processes was killed or crashed; look at the messages on
  the terminal.

.. _wrong-results:

The results look wrong
----------------------

Check in this order:

1. The unit of length. Without the section :yml:section:`units` the coordinates are in
   bohr. If they are in angstrom, the atoms are almost two times too close, and
   the energy is far too high, but the calculation ends normally.
2. The geometry which niedoida used, the charge, the multiplicity and the method, at the
   beginning of the log.
3. Keywords given twice: the first one counts, without a warning.
4. The basis set. The default is *sto-3g*.
5. ``total_mp2_energy`` instead of ``total_energy`` for a double hybrid.
6. The sign of the external electric field, see :yml:item:`external_electric_field`.
7. The keyword is accepted but has no effect. The :doc:`list of keywords <keywords>`
   marks such ones with *Accepted and ignored*.
8. The combination is not supported but not rejected either: *eh* with another basis set
   than *eht*.

Differences of 1e-6 to 1e-5 hartree from another program with the same functional
come mostly from the grids. If they matter, use finer ones in both programs; in
niedoida increase :yml:item:`grid.max_no_radial_points` and decrease
:yml:item:`grid.accuracy`. Density fitting changes the total energy more, that of benzene
by 2e-4 hartree, but most of it cancels in the differences of energies.

Reporting a problem
-------------------

:doc:`changes` lists the known issues. If yours is not there, report it at
https://github.com/niedoida/niedoida/issues, with the smallest input which shows it,
the log, the version (it is at the beginning of the log), the operating system and
the way niedoida was installed.
