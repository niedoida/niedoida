.. highlight:: yaml

Tutorial
========

This chapter takes one molecule, formaldehyde, from a rough geometry to its
excited states: the geometry is optimized, then the energy and the dipole moment
are calculated in a larger basis set, then the excitation energies, and at the
end the geometry of the lowest excited state. Every step is a separate input
file, and all of them together take a few minutes on one core.

:doc:`running` tells how to start the program and what the log looks like,
:doc:`input` describes the format of the input. The numbers below come from
the version which this manual describes; the last digits can differ on another
computer.

Step 1: the geometry
--------------------

Put this in the file ``ch2o-opt.inp``::

   title: formaldehyde, geometry
   run_type: geometry_optimization
   theory: pbe0
   basis_set: def2-svp

   units:
     length: angstrom

   atoms:
     - C     0.0000     0.0000    -0.5296
     - O     0.0000     0.0000     0.6741
     - H     0.0000     0.9378    -1.1131
     - H     0.0000    -0.9378    -1.1131

The starting geometry can come from a molecular editor, a database or a sketch.
Give the unit of length: without ``length: angstrom`` the coordinates are read as
bohr, and the molecule is almost two times too small. PBE0 with def2-SVP is a
reasonable method for the geometries of organic molecules, see :doc:`methods`.

Run it:

.. code-block:: bash

   niedoida ch2o-opt.inp

It takes about ten seconds, and the results are in ``ch2o-opt.log``. First look at
its end. It has to contain ``termination: normal``; if it does not, go to
:doc:`troubleshooting`.

Then find ``optimized coordinates``:

.. code-block:: none

   optimized coordinates: 4x3, 4
                          x             y             z
            C   -0.00000000    0.00000000   -0.98806977
            O    0.00000000    0.00000000    1.27212808
            H    0.00000000    1.78584796   -2.12430301
            H   -0.00000000   -1.78584796   -2.12430301

These are in bohr (1 bohr = 0.529177 Å). The C--O bond is 1.196 Å long, the C--H
bonds 1.120 Å, and the H--C--H angle is 115.1°.

After the optimization niedoida does a single-point calculation at the final
geometry. Its results follow, and the energy to use is there:

.. code-block:: none

   begin results
   total_energy:  -114.28388180

There are more lines with ``total_energy`` or ``E`` earlier in the log, from the
steps of the optimization, so look for the last one.

Step 2: energy and dipole moment in a larger basis set
------------------------------------------------------

Geometries depend less on the basis set than energies and properties do. So the
geometry is usually optimized in a small basis set, and the rest is calculated for
it in a larger one. Copy the optimized coordinates to a new file,
``ch2o-tz.inp``::

   title: formaldehyde, properties
   theory: pbe0
   basis_set: def2-tzvp

   properties:
     electric:
       dipole_in_inp_frame: true

   atoms:
     - C  0.00000000   0.00000000  -0.98806977
     - O  0.00000000   0.00000000   1.27212808
     - H  0.00000000   1.78584796  -2.12430301
     - H  0.00000000  -1.78584796  -2.12430301

There is no *units* section this time, because the coordinates of the log are in
bohr, the default unit. There is no *run_type* either: *single_point* is the
default.

The total energy is now -114.41853008 hartree. It is lower by 0.13 hartree than
with def2-SVP, which means nothing by itself: only energies calculated with the
same method, basis set and grid can be compared.

The orbital energies are printed after it, with the numbers and the symmetries of
the orbitals:

.. code-block:: none

   alpha_orbital_energies: 74, 5
           1 - a1        2 - a1        3 - a1        4 - a1        5 - b2
     -19.22715833  -10.32421074   -1.09965705   -0.65469543   -0.51390456
           6 - a1        7 - b1        8 - b2        9 - b1       10 - a1
      -0.47505787   -0.42405604   -0.28750061   -0.04615811    0.06374960

Formaldehyde has 16 electrons, so the orbitals 1--8 are occupied. The highest
occupied one, 8 -- b2, is the lone pair of the oxygen atom (*n*), which lies in the
plane of the molecule. The lowest unoccupied one, 9 -- b1, is the antibonding
orbital *π*\* of the C--O bond, and 7 -- b1 is the bonding one, *π*. These numbers
will be needed in the next step.

The dipole moment is in the section ``el-stat-prop``, in atomic units:

.. code-block:: none

   dipole (in inp-frame) [total]: 3, 5
              p_x           p_y           p_z
      -0.00000000    0.00000000   -0.90526549

One atomic unit is 2.5417 D, so the dipole moment is 2.30 D; the experimental one
is 2.33 D. It points from the oxygen atom, which is at positive *z* and has the
negative charge, to the hydrogen atoms.

.. _tutorial-excited-states:

Step 3: excited states
----------------------

Excitation energies are calculated with TDDFT when the input has the section
:yml:section:`td`. Save this as ``ch2o-td.inp``::

   title: formaldehyde, excited states
   theory: pbe0
   basis_set: def2-svpd

   td:
     type: rpa
     no_states: 5

   atoms:
     - C  0.00000000   0.00000000  -0.98806977
     - O  0.00000000   0.00000000   1.27212808
     - H  0.00000000   1.78584796  -2.12430301
     - H  0.00000000  -1.78584796  -2.12430301

*rpa* is the full linear response, and *no_states* the number of states of each
multiplicity. The singlets are in the section ``singlet states`` of the log, and
the triplets in ``triplet states``. After the energies comes the composition of
each state:

.. code-block:: none

   state: 1
   energy (eV):     4.02774951
   symmetry: A2
   coefficients: 2, 5
             8->9         8->18
       0.99832817    0.05207029
   state: 2
   energy (eV):     7.38617837
   symmetry: B2
   coefficients: 2, 5
            8->10         8->12
       0.99699598    0.06065325

The first state is the excitation from the orbital 8 to 9, i.e. *n* → *π*\*. Its
``oscillator_strength``, further in the log, is zero: the transition from the
A1 ground state to an A2 state is forbidden by symmetry. The second state is an
excitation to the orbital 10, a diffuse orbital of the Rydberg type.

Now repeat the calculation with *def2-svp* and with *def2-tzvpd* to see what the
basis set does (energies in eV):

.. list-table::
   :header-rows: 1
   :widths: 46 18 18 18
   :width: 100%

   * - State
     - *def2-svp*
     - *def2-svpd*
     - *def2-tzvpd*
   * - Singlet A2, *n* → *π*\* (8 → 9)
     - 4.07
     - 4.03
     - 4.02
   * - Singlet B2, Rydberg (8 → 10)
     - 8.47
     - 7.39
     - 7.00
   * - Triplet A2, *n* → *π*\* (8 → 9)
     - 3.25
     - 3.24
     - 3.23
   * - Triplet A1, *π* → *π*\* (7 → 9)
     - 5.43
     - 5.46
     - 5.41

The valence states hardly depend on the basis set. The Rydberg state is 1.5 eV too
high in *def2-svp*, which has no diffuse functions, and the names of basis sets
which have them end with *d* in the def2 family. Always look at the orbitals of a
state before you believe its energy.

With ``type: tda``, the Tamm-Dancoff approximation, the *n* → *π*\* states in
*def2-svp* are higher by 0.03 eV (singlet) and 0.08 eV (triplet), but the
*π* → *π*\* triplet by 0.52 eV. :ref:`methods-excited-states` tells when to use
which.

Step 4: geometry of the excited state
-------------------------------------

An excited molecule relaxes to another geometry, from which it emits light. With
:yml:item:`run_type` *geometry_optimization* and a :yml:section:`td` section
niedoida minimizes the energy of an excited state, by default of the lowest one.
In its *n* → *π*\* state formaldehyde is not planar, and this needs some care.
Save this as ``ch2o-s1.inp``::

   title: formaldehyde, the lowest excited singlet
   run_type: geometry_optimization
   theory: pbe0
   basis_set: def2-svp

   td:
     type: tda
     multiplicity: 1

   units:
     length: angstrom

   atoms:
     - C     0.0500     0.0000    -0.5296
     - O     0.0000     0.0000     0.6741
     - H    -0.1500     0.9378    -1.1131
     - H    -0.1500    -0.9378    -1.1131

The atoms are those of step 1, with the carbon and the hydrogen atoms moved out of
the plane. If the start is planar, the result is planar too: the forces have the
symmetry of the molecule, so an optimization never lowers it.

This takes a minute or so. The C--O bond is now 1.285 Å long, since an electron
went from a non-bonding to an antibonding orbital, and the hydrogen atoms are out
of the plane. The log of the final single point has the energy of the ground state
at this geometry, and the excitation energies:

.. code-block:: none

   total_energy:  -114.25938664

   energies: 3, 5
                1             2             3
       0.11447869    0.28596574    0.31372362
   energies (eV): 3, 5
                1             2             3
       3.11512370    7.78152365    8.53685398

The energy of the excited state is the sum of the two, -114.25938664 + 0.11447869
= -114.14490795 hartree. From these numbers one gets

* the energy of the emission, the difference of the two states at the geometry of
  the excited one: 3.12 eV, while the absorption, at the geometry of the ground
  state, needs 4.10 eV with the same method (TDA, def2-SVP),
* the adiabatic excitation energy, the difference of the two minima: -114.14490795 +
  114.28388180 = 0.13897 hartree = 3.78 eV.

If you start from the planar geometry of step 1, you get a planar structure with
the energy -114.14380474 hartree, 0.0011 hartree (2.9 kJ/mol) higher. It is not a
minimum but the barrier between the two equivalent bent ones, and nothing in the
log says so: niedoida does not calculate vibrational frequencies. When a molecule
can lower its symmetry, start also from a distorted geometry and compare the
energies.

What next
---------

* :doc:`methods` helps to choose the functional and the basis set for your
  molecules.
* The :ref:`examples <input-examples>` in :doc:`input` show an open-shell molecule,
  MP2 and density fitting.
* :doc:`keywords` lists all that can be set and calculated.
