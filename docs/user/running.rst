.. running

Running the program
===================

To perform calculations, run

.. code-block:: bash

   niedoida [-n <number_of_threads>] <input_file>.inp

The input is described in :doc:`input`. The results are written to
``<input_file>.log`` in the directory of the input file; if there is such a file
already, it is overwritten. Without an input file niedoida reads the input from
the standard input and writes the log to the standard output.

``-n``, or ``--no-cores=<number_of_threads>``, sets the number of threads. By
default niedoida uses as many as there are CPU cores.

If the calculation succeeds, the last lines of the log contain ``termination:
normal`` and the exit code is 0. If it fails, they contain ``termination:
abnormal`` and ``reason:`` with an explanation, and the exit code is 1. A log
without a ``termination`` line belongs to a calculation that still runs, crashed
or was killed. Check this before you use the results.

Reading the log
---------------

The log is a text file made of lines ``key: value`` and of sections, which start
with ``begin <name>`` and end with ``end <name>``. Sections can contain other
sections; after each of them come the time it took and the memory in use.
Logical values are printed as 1 (true) and 0 (false). The line with the name of
a vector or a matrix gives its dimensions and, after a comma, the number of
columns printed side by side; the longer ones are printed in parts.

This is a part of the log of the calculation for water from :doc:`input`,
without the timings and the memory:

.. code-block:: none

   i: 8
   E:   -85.23823638
   dE:    -0.00000000
   dPRMS:     0.00000000
   dPMax:     0.00000009
   scf converged: 1
   begin results
   total_energy:   -75.98535918
   ground state symmetry: A1
   ...
   begin Mulliken analysis
   ...
   Mulliken atomic charges: 3, 5
                1             2             3
      -0.81126196    0.40563098    0.40563098
   Mulliken overlap populations: 3x3, 4
                    1             2             3
      1    8.28336527    0.26394835    0.26394835
      2    0.26394835    0.35833212   -0.02791144
      3    0.26394835   -0.02791144    0.35833212
   end Mulliken analysis

``E`` in the SCF iterations is the electronic energy, without the repulsion of the
nuclei. The most important results are:

.. list-table::
   :header-rows: 1
   :widths: 40 60
   :width: 100%

   * - Result
     - Where it is
   * - Total SCF energy
     - ``total_energy`` in the section ``results``
   * - MP2 and double-hybrid energy
     - ``total_mp2_energy``
   * - CCSD and CCSD(T) energy
     - ``total_ccsd_energy`` and ``total_ccsd(t)_energy``
   * - Excitation energies
     - ``energies`` (in hartree) and ``energies (eV)`` in the sections ``singlet
       states`` and ``triplet states``, or ``excited states`` with a *uhf*
       reference
   * - Optimized geometry
     - ``optimized coordinates``, in bohr, in the standard frame (see
       :yml:section:`electric`) or, with :yml:item:`use_input_coords`, in that
       of the input; ``rotation_to_std_frame`` and ``translation_to_std_frame``
       after them give the transformation from the frame of the input to that
       of these coordinates
   * - Electric properties
     - the section ``el-stat-prop``

:yml:item:`output_verbosity` sets how much is printed.

Running on several nodes
------------------------

With MPI a calculation can use more than one node. Start one process on each
node and give it all the cores of the node, which takes less memory than a
process on each core, since every process keeps its own copy of the matrices.
With Open MPI, on 4 nodes of 8 cores:

.. code-block:: bash

   mpirun -n 4 --map-by ppr:1:node --bind-to none niedoida --no-cores=8 <input_file>.inp

Without ``--bind-to none`` Open MPI may keep all the threads of a process on
one core. The processes have to see the input file, ``niedoida.cfg`` and the
basis sets under the same paths. Only the first one writes the log, unless
another one fails: that one adds the reason and stops them all.
Use nodes with processors of the same kind for excited states: the solver can
hang or fail when the processes round differently.
In a coupled-cluster calculation each process gets an equal share of the work,
so a slower node makes the others wait.

The processes share out the Coulomb, exchange and exchange-correlation
integrals of the self-consistent field, of the excited states and of the
analytic gradients, and the whole of the coupled-cluster calculation, including
its largest arrays of integrals (see :yml:section:`coupled_cluster`). MP2 without
density fitting is shared out only if it makes several passes, see
:yml:item:`moller_plesset.memory_pool`, and MP2 with density fitting is not. The
remaining work, such as the diagonalization of matrices, is repeated by all of
them.
