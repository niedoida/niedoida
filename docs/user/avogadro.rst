.. _avogadro:

Avogadro
========

`Avogadro 2 <https://avogadro.cc>`_ is a program for drawing molecules and
looking at them. A plugin, which comes with the source code of niedoida, makes
it

* prepare the input of niedoida for the molecule on the screen,
* open the logs of niedoida.

niedoida itself is run as always (see :doc:`running`), on this computer or on
another one: the plugin does not start it.

Installing the plugin
---------------------

The plugin needs Avogadro 2.1 or newer and either Python 3.11 or newer or `pixi
<https://pixi.sh>`_. In Avogadro

#. choose *Extensions > Manage Plugins...*,
#. press *Install from Directory...*,
#. select the directory ``tools/avogadro-niedoida`` of the source code of
   niedoida.

Avogadro uses the plugin from that directory, and needs to write to it, so do
not remove it.

Preparing an input
------------------

Draw a molecule, or open a file with one. *Extensions > Optimize Geometry* gives
a drawn one a reasonable geometry to begin with. Then choose *Input >
niedoida...*. The window has the most important options, and shows the input
that they give:

* the calculation: a single point, or the optimization of the geometry of the
  ground state or of an excited one,
* the theory and the basis set, a selection of those that niedoida has (see
  :doc:`methods` and :doc:`basis`),
* the charge and the multiplicity,
* the dispersion correction D3, the frozen core in MP2 and coupled clusters, and
  the file with the orbitals,
* in the tab *Excited States*, the method for the excited states, their
  multiplicity and number, and the state whose geometry is optimized.

Below the input are warnings when niedoida cannot do what is asked, for instance
when the basis set does not have an element of the molecule, or when the
gradient that an optimization needs does not exist for the functional. The input
can be edited before it is saved with *Save Input...*; everything in
:doc:`keywords` can be added there.

Looking at the results
----------------------

*File > Open...* opens the log of niedoida. Avogadro has then

* the geometry, that of the last step if it was optimized. *Analyze > Plot
  Conformer Data...* shows the energies of the steps, and moves between them;
* the energy, the energies of the HOMO and the LUMO, the point group and the
  dipole moment, in *Analyze > Properties > Molecular...*. The entry
  *termination* is there only if the calculation did not end normally, and tells
  why;
* the Mulliken and Löwdin charges, in *Analyze > Properties > Atom
  Properties...*;
* the spectrum of the excited states, in *Analyze > Plot Spectra...*.

*Input > niedoida...* then starts from the optimized geometry, with the basis set
of the log.

The orbitals are in the file ``<input_file>.molden``, which niedoida writes with
:yml:item:`output.molden`; the option *Write Orbitals* of the plugin, on by
default, asks for it. Avogadro opens it without the plugin. *Analyze > Molecular
Orbitals...* lists the orbitals with their energies and draws them, and *Analyze
> Create Surfaces...* draws the electron density. After an optimization that
converged they are those of the optimized geometry.
