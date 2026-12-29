.. highlight:: yaml

.. _basis-sets:

Basis sets
==========

The keyword :yml:item:`basis_set` takes the names of the orbital basis sets
below, :yml:item:`aux_basis_set` and :yml:item:`posthf_aux_basis_set` those of
the auxiliary ones. A calculation needs a basis set that covers all the elements
of the molecule. There are no effective core potentials: all the electrons are
treated explicitly, except in the extended Hückel method, which has only the
valence electrons.

Orbital basis sets
------------------

.. list-table::
   :header-rows: 1
   :widths: 45 55
   :width: 100%

   * - Name
     - Elements
   * - *eht*
     - H, Li--F; only for *theory* *eh*
   * - *sto-2g*
     - H--Ca, Sr
   * - *sto-3g* (default)
     - H--I
   * - *sto-6g*
     - H--Kr
   * - *3-21g*
     - H--Cs
   * - *4-31g*
     - H--Ne, P--Cl
   * - *6-31g*, *6-31g\**, *6-31g\*\**
     - H--Zn
   * - *6-31+g\**
     - H--Ca
   * - *6-31++g\*\**
     - H, Li--Ca
   * - *6-311g*, *6-311g\**, *6-311g\*\**
     - H--Ca, Ga--Kr, I
   * - *6-311+g\**
     - H--Ca
   * - *6-311++g\*\**, *6-311++g(2d,2p)*
     - H, Li--Ca
   * - *6-311++g(3df,3pd)*
     - H, Li--Ar
   * - *cc-pvdz*, *cc-pvtz*
     - H--Ar, Ca--Kr
   * - *cc-pvqz*
     - H--Ar, Ca, Ga--Kr
   * - *aug-cc-pvdz*, *aug-cc-pvtz*
     - H--Ar, Sc--Kr
   * - *aug-cc-pvqz*
     - H--Ar, Ga--Kr
   * - *g94-cc-pvdz*
     - H--Ar, Ca, Ga--Kr; *cc-pvdz* in the format of Gaussian
   * - *g94-cc-pvdz-nopt*
     - H--Ar; the same, with the redundant primitive functions left in;
       the energies are equal
   * - *def2-svp*, *def2-svpd*, *def2-tzvp*, *def2-tzvpd*, *def2-tzvpp*,
       *def2-tzvppd*, *def2-qzvp*, *def2-qzvpd*, *def2-qzvpp*, *def2-qzvppd*
     - H--Kr
   * - *dzvp-dft-orbital*
     - H--Xe; optimized for DFT
   * - *fpga*
     - H--Ne

Geometry optimization needs a basis set without f and higher functions on any
atom of the molecule:

* for all their elements *sto-2g*, *sto-3g*, *sto-6g*, *3-21g*, *4-31g*, *6-31g*,
  *6-31+g\**, *6-31++g\*\**, *g94-cc-pvdz*, *g94-cc-pvdz-nopt*, *dzvp-dft-orbital*
  and those of the *6-311g* family, except *6-311++g(3df,3pd)*,
* for all but Sc--Zn *6-31g\**, *6-31g\*\**, *cc-pvdz*, *aug-cc-pvdz*, *def2-svp* and
  *def2-svpd*.

*def2-tzvp* and the larger *def2* triple-zeta sets have f functions on B--Ne,
Al--Ar and Sc--Kr, and *cc-pvtz* on all the elements from Li on.

*cc-pvqz* and *aug-cc-pvqz* have h functions on the elements Sc--Zn, which
niedoida does not support, so they cannot be used for them.

Auxiliary basis sets
--------------------

.. list-table::
   :header-rows: 1
   :widths: 45 55
   :width: 100%

   * - Name
     - Elements
   * - *df-weigend*
     - H--La, Hf--Rn
   * - *df-ahlrichs*, *df-demon*, *df-dgauss-a1*
     - H--Xe
   * - *df-dgauss-a2*
     - H--Ar, Sc--Zn
   * - *cc-pvdz-ri*
     - H--Ar, Ga--Kr

The first four rows of the table are meant for the Coulomb matrix of the SCF
(:yml:item:`aux_basis_set`), and *cc-pvdz-ri* for MP2 with *cc-pvdz*
(:yml:item:`posthf_aux_basis_set`).

*poisson-mp2-dz* and *poisson-mp2-standard-dz* (H, C and O) were made for a
method which is not available, see :yml:item:`poisson_basis_set`.

.. _own-basis-sets:

Adding basis sets
-----------------

The names of the basis sets and the files with them are listed in
``niedoida.cfg``. Niedoida reads three files of this name, if they exist, in this
order:

1. ``share/niedoida/niedoida.cfg`` in the installation directory, which defines the
   basis sets listed above,
2. ``.niedoida/niedoida.cfg`` in the home directory of the user (on Windows in
   the ``AppData\Local`` directory),
3. ``niedoida.cfg`` in the directory of the input file.

A basis set defined in a later file is added to those of the earlier ones, or
replaces the one of the same name. To use a basis set of your own, put its file
next to the input, together with a ``niedoida.cfg`` like this one::

   basis_sets:
     - name: my-basis
       type: g94
       file: my-basis.gbs

and write ``basis_set: my-basis`` in the input. *type* is the format of the file:
*g94* for that of Gaussian, in which the
`Basis Set Exchange <https://www.basissetexchange.org>`_ offers basis sets, or
*molcas* for that of MOLCAS. *file* is a path relative to the directory of
``niedoida.cfg``; ``${DATA_DIR}`` in it stands for ``share/niedoida`` in the
installation directory. The functions can have angular momenta up to g, and
effective core potentials are not supported.
