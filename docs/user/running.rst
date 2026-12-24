.. running

Running the program
===================

To perform calculations, run

  .. code-block:: bash

    niedoida [--no-cores=<number_of_threads>] <input_file>.inp

If not specified, the number of threads defaults to number of accessible CPU
cores. The results of the calculations are written to the ``<input_file>.log``.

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
basis sets under the same paths. Only the first one writes the log.
Use nodes with processors of the same kind for excited states: the solver can
hang or fail when the processes round differently.
In a coupled-cluster calculation each process gets an equal share of the work,
so a slower node makes the others wait.

The processes share out the Coulomb, exchange and exchange-correlation
integrals of the self-consistent field, of the excited states and of the
analytic gradients, and the whole of the coupled-cluster calculation, including
its largest arrays of integrals (see :yml:section:`coupled_cluster`). The
remaining work, such as the diagonalization of matrices, is repeated by all of
them.
