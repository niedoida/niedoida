.. input

.. highlight:: yaml

Input
=====

Niedoida's input is a text file in the `YAML <https://yaml.org>`_ format. The
input of a single-point Hartree-Fock calculation for the water molecule in the
6-31g basis set looks like this::

   # Results from CCCBDB (https://cccbdb.nist.gov)
   #       Energy = -75.985359 hartrees
   #       Nuclear repulsion energy = 9.252764 hartrees

   title: water molecule

   run_type: single_point
   theory: hf
   basis_set: 6-31g

   units:
     length: angstrom
     energy: hartree

   atoms:
     - O  0.0000  0.0000  0.1068
     - H  0.0000  0.7852 -0.4273
     - H  0.0000 -0.7852 -0.4273

Only :yml:item:`atoms` is required; everything else has a default value, given
in the :doc:`list of keywords <keywords>`. Mind that the default unit of length
is bohr, not angstrom.

Comments
--------

A comment starts with the ``#`` sign, at the beginning of a line or after a
space, and extends to the end of the line.

Keywords
--------

Keywords control the calculations performed by niedoida. By setting them to
specific values you decide what and how is calculated when the program is run.
A keyword has a single value, a list of values, or is a section, i.e. a
collection of other keywords. All the definitions have the form ``keyword:
value``, where the colon has to be followed by a space or the end of the line.
The order of the definitions is not significant.

Upper and lower case letters are different in the keywords and in most of their
values. An unknown keyword, e.g. a misspelled one, stops the program with an
error message. If a keyword is given twice, the first value is used, without a
warning.

Single values
^^^^^^^^^^^^^

A single value is a number, with a decimal point and not a comma, a word, a free
text, or a logical value, *true* or *false*.

Examples::

   title: water molecule
   run_type: single_point
   basis_set: 6-31g
   multiplicity: 1
   tol_dist: 1e-3
   symmetry_group: C2v

A text which contains a colon followed by a space, or ``#`` after a space, has to
be put in quotation marks::

   title: "water: the C2v minimum"

.. _input-sections:

Sections
^^^^^^^^

A section is a collection of keywords. Its name is followed by a colon, and
its members are written below, indented with the same number of spaces. Tab
characters are not allowed in the indentation. Sections can be nested.

Examples::

   units:
     length: angstrom
     energy: hartree

   scf:
     method: uhf

   properties:
     population_analyses:
       mulliken: false
       bader: true
     bond_order_analyses:
       mayer: false

.. _input-lists:

Lists
^^^^^

The elements of a list are written one per line, each after a dash and a space,
or in one line, in square brackets and separated by commas.

Examples::

   external_charges:
     - 2.4  6.0 -1.8  0.8
     - 1.0 -2.0  1.4  0.6

   external_electric_field: [0.004, 0.0, 0.0]

.. _atoms:

Atom definitions
----------------

Atoms are defined with one keyword, :yml:item:`atoms`, whose value is a list with
one entry per atom: its label (the element symbol) followed by its Cartesian
coordinates, in the length unit of the input (see :yml:item:`units.length`),
separated by spaces.

Examples::

   atoms: [h 0 0 0]

   atoms:
     - O  0.0000  0.0000  0.1068
     - H  0.0000  0.7852 -0.4273
     - H  0.0000 -0.7852 -0.4273

The calculation is carried out for the molecule moved to a standard position and
orientation, and its coordinates are made exactly symmetric if they are close to
that; :yml:item:`tol_dist` says how close, and :yml:item:`use_input_coords`
turns all this off.

.. _input-examples:

More examples
-------------

The :doc:`tutorial` explains step by step how such inputs are made and what
their results mean.

1. Unrestricted B3LYP/cc-pVTZ single-point calculation for triplet methylene::

    run_type: single_point
    theory: b3lyp
    basis_set: cc-pvtz

    scf:
      method: uhf

    units:
      length: angstrom

    multiplicity: 3

    atoms:
      - C     0.000000     0.000000    -0.020583
      - H    -0.828840     0.707900     0.010292
      - H     0.828840     0.707900     0.010292

2. MP2/cc-pVDZ single-point calculation for benzene with density fitting and
   frozen 1s orbitals of the carbon atoms; the coordinates are in bohr, the
   default unit::

    run_type: single_point
    theory: hf
    basis_set: cc-pvdz
    posthf_aux_basis_set: cc-pvdz-ri

    moller_plesset:
      order: 2
      no_frozen: 6

    units:
      length: bohr

    atoms:
      - C     0.0000000000     2.6229244336     0.0000000000
      - C     0.0000000000    -2.6229244336     0.0000000000
      - C     2.2715093956     1.3114565033     0.0000000000
      - C     2.2715093956    -1.3114565033     0.0000000000
      - C    -2.2715093956     1.3114565033     0.0000000000
      - C    -2.2715093956    -1.3114565033     0.0000000000
      - H     0.0000000000     4.6669106833     0.0000000000
      - H     0.0000000000    -4.6669106833     0.0000000000
      - H     4.0416815230     2.3334040232     0.0000000000
      - H     4.0416815230    -2.3334040232     0.0000000000
      - H    -4.0416815230     2.3334040232     0.0000000000
      - H    -4.0416815230    -2.3334040232     0.0000000000

3. Geometry optimization of the water molecule at the HF/cc-pVDZ level::

    run_type: geometry_optimization
    theory: hf
    basis_set: cc-pvdz

    units:
      length: angstrom

    atoms:
      - O     0.0000     0.0000     0.1141
      - H     0.0000     0.7803    -0.4563
      - H     0.0000    -0.7803    -0.4563

4. Energies of the five lowest excited singlets of formaldehyde from TDDFT, with
   the PBE0 functional::

    run_type: single_point
    theory: pbe0
    basis_set: def2-svp

    td:
      type: rpa
      multiplicity: 1
      no_states: 5

    units:
      length: angstrom

    atoms:
      - C     0.0000     0.0000    -0.5296
      - O     0.0000     0.0000     0.6741
      - H     0.0000     0.9378    -1.1131
      - H     0.0000    -0.9378    -1.1131

5. The same molecule with a dispersion correction, density fitting of the Coulomb
   matrix, the dipole moment and the polarizability::

    run_type: single_point
    theory: pbe
    dispersion: d3
    basis_set: def2-svp
    aux_basis_set: df-weigend

    properties:
      electric:
        dipole_in_inp_frame: true
        polarizability: true

    units:
      length: angstrom

    atoms:
      - C     0.0000     0.0000    -0.5296
      - O     0.0000     0.0000     0.6741
      - H     0.0000     0.9378    -1.1131
      - H     0.0000    -0.9378    -1.1131
