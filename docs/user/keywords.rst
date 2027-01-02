.. keywords

.. highlight:: yaml

List of keywords
================

Every entry below gives a keyword and the kind of value it takes:

* *name* - one of the words listed in the entry, or a free text,
* *value* - a number,
* *logical_value* - *true* or *false*,
* *list* - one element in a line, after a dash (see :ref:`Lists <input-lists>`),
* names in square brackets - as many numbers in square brackets.

The keywords of a section are written indented under its name, see
:ref:`Sections <input-sections>`. Every input needs :yml:item:`atoms`; the other
keywords are optional, and have their default values when they are left out.
Keywords and the names used as values are case-sensitive, except where noted. A
keyword that niedoida does not know, or one placed in a wrong section, stops the
program with an error which names it (*Stray field*).

Keywords marked *accepted and ignored* have no effect, mostly because the
feature is not available. They come last in their sections.

General
^^^^^^^

.. yml:item:: title:name

   Sets the title of the job to *name*.

.. yml:item:: run_type:name

   Specifies the type of calculation to be done. Possible *name* values are:

   * *single_point* (default) - single point calculations for a given geometry
   * *geometry_optimization* - geometry optimization, followed by a
     single-point calculation at the optimized geometry; see
     :yml:section:`geometry_optimization`

.. yml:section:: units:

   This section controls the units of the input and of the log. Everything it
   does not mention is in atomic units.

   .. yml:item:: energy:name

      Specifies the unit of the SCF energies in the log: ``total_energy`` and
      the energies and thresholds listed during the iterations. Possible *name*
      values are:

      * *hartree* (default)
      * *eV*

      The other energies do not depend on it. Those of the orbitals and of the
      MP2, coupled-cluster, dispersion and geometry optimization parts are
      always in hartree, and excitation energies are printed in hartree and in
      eV. The thresholds in the input are always in hartree.

   .. yml:item:: length:name

      Specifies the unit of length in the input: of the coordinates of the
      :yml:item:`atoms` and of the :yml:item:`external_charges`, and of
      :yml:item:`tol_dist`. Possible *name* values are:

      * *angstrom*
      * *bohr* (default)

      The coordinates in the log are in bohr whatever the unit of the input.

   .. yml:item:: storage:name

      Specifies the unit of the amounts of memory given in the input: of
      :yml:item:`integration_params.cache_size` and :yml:item:`aux_cache_size`
      for the integrals, :yml:item:`grid.cache_size` for the grid and
      :yml:item:`memory_pool` for MP2. Possible *name* values are:

      * *byte*
      * *kilobyte*
      * *megabyte* (default)
      * *gigabyte*

.. yml:section:: limits:

   This section specifies system resources available during computations.

   .. yml:item:: cpu_time:value

      Maximum CPU time in seconds. Default is *604800* (7 days). It is the
      time used by all the threads together, so a run with 16 threads that are
      busy all the time reaches the default limit after about 10.5 hours. The
      operating system then stops the program, without a message in the log. On
      Windows there is no limit and the keyword is ignored.

Molecule
^^^^^^^^

.. yml:item:: atoms:list

   Specifies the list of atoms and their coordinates; this is the only keyword
   that every input needs. Each element of the list has the form ``symbol x y
   z``: the element symbol (case-insensitive) followed by the Cartesian
   coordinates in the length unit set in the :yml:section:`units` section,
   which is bohr by default. The symbol may be preceded by the mass number of
   an isotope, e.g. ``2 H 0.0 0.0 0.0``; the results do not depend on it at
   present. For more information see :ref:`Atom definitions <atoms>`.

.. yml:item:: charge:value

   Total charge of the system, in units of the elementary charge. Default is *0*.

.. yml:item:: multiplicity:value

   The spin multiplicity of the system, *2S + 1*. Default is *1*. Any other one
   needs a *uhf* or *rohf* wave function, see :yml:item:`scf.method`.

.. yml:item:: external_electric_field:[x_value, y_value, z_value]

   The vector of a uniform external electric field in atomic units (1 au =
   5.142e11 V/m), in the frame in which the atoms are given, e.g.
   ``external_electric_field: [0.004, 0.0, 0.0]``. Default is
   ``[0.0, 0.0, 0.0]``. Mind the sign: a dipole moment **μ** has the energy +\ **μ**\ ·\ **F** in the field **F** given here, and
   the electrons are pulled along **F**. In the usual convention, with the
   energy −\ **μ**\ ·\ **F**, the same field has the opposite sign.

.. yml:item:: external_charges:list

   Specifies a list of external point charges. Each element of the list has
   the form ``x y z q``: the Cartesian coordinates of the charge, in the length
   unit set in the :yml:section:`units` section, followed by its value in units
   of the elementary charge. For example::

      external_charges:
        - 2.4  6.0 -1.8  0.8
        - 1.0 -2.0  1.4  0.6

   The potential of the charges enters the one-electron Hamiltonian, and their
   interaction energy with the nuclei, with the external electric field and
   with one another is included in the total energy. The charges are not taken
   into account when the symmetry of the molecule is detected (see
   :yml:item:`tol_dist`). A geometry optimization with them or with an external
   electric field is rejected.

.. yml:item:: tol_dist:value

   Tolerance used when the point group symmetry of the molecule is detected:
   atomic positions that differ by no more than *value* are treated as the same.
   *value* is given in the length unit set in the :yml:section:`units` section.
   The molecule is then moved to the standard frame (see
   :yml:section:`electric`) and its coordinates are symmetrized. A molecule is
   linear if none of its atoms is further than *value* from its axis; it is then
   made exactly linear. Default is *5e-3*.

.. yml:item:: symmetry_group:name

   The point group to use instead of the symmetry group of the molecule; it
   must be a subgroup of the latter, e.g. ``symmetry_group: Cs`` for water,
   whose group is C2v. The symmetry of the molecule is detected first (see
   :yml:item:`tol_dist`), and a group that is not one of its subgroups stops
   the calculation with an error. The group of the molecule itself changes
   nothing, except for the geometry optimization of a degenerate state,
   which it keeps from distorting the molecule.

   Otherwise the molecule is moved to the standard orientation of the
   requested group, which is in general not that of the group of the
   molecule: water lowered to Cs lies in the xy plane, the plane of Cs,
   instead of yz. Where the group of the molecule contains several copies of
   the requested group that are not equivalent, e.g. the C2v subgroups of
   D2h, with their C2 axis along x, y or z, the copy that leaves the most
   atoms in place is used: for benzene in C2v, the one whose C2 axis passes
   through atoms and of which the plane of the ring is a mirror plane. Atoms
   given in a standard orientation of the requested group stay in it,
   centred, so the input can pick a copy. The coordinates are symmetrized
   with the requested group only: a distortion within
   :yml:item:`tol_dist` that it allows is kept. Geometry optimizations keep
   the requested group in every step.

   *name* is a Schoenflies symbol, in any case: C1, Cs, Ci, C\ *n*,
   C\ *n*\ v, C\ *n*\ h, D\ *n*, D\ *n*\ h, D\ *n*\ d (*n* from 2 to
   8), S4, S6, S8, S10, T, Th, Td, O, Oh, I or Ih, and ``C*v``, ``D*h`` or
   ``Kh`` for linear molecules and atoms. With :yml:item:`use_input_coords`,
   only C1 can be given.

.. yml:item:: use_input_coords:logical_value

   If *true*, the calculation is carried out in the frame in which the atoms are
   given: the molecule is neither moved to the standard frame nor symmetrized,
   and is treated as having no symmetry (C1). Use it when the orbitals or the
   matrices written to files have to refer to the coordinates of the input, or
   when small distortions of a symmetric geometry matter. Default is *false*.

Method and basis set
^^^^^^^^^^^^^^^^^^^^

.. yml:item:: theory:name

   Sets the theory or exchange-correlation functional to be used. Case and
   everything but letters and digits are ignored in the name of a functional:
   ``m06-2x``, ``M06-2X`` and ``m062x`` are the same. The name does not turn on
   a dispersion correction; see :yml:item:`dispersion` for those of the
   functionals marked [d3]. Possible *name* values are:

   Wave function and semi-empirical methods

   * *hf* [d3] (default) - Hartree-Fock method
   * *eh* - extended Hückel method. It needs :yml:item:`basis_set` *eht* (with
     others it gives meaningless energies, without a warning) and only gives the
     orbital energies and coefficients, in the ``eht`` section of the log: no
     total energy, properties or excited states

   Local density approximation

   * *slater* [d3] - Slater exchange functional :cite:`slater1951`
   * *svwn* - combination of Slater exchange functional :cite:`slater1951` with the VWN (Vosko, Wilk, and Nusair) correlation functional :cite:`vosko1980:accurate_spin_dependent`

   Generalized gradient approximation (GGA)

   * *becke* - Becke’s 1988 exchange functional :cite:`becke1988:density-functional_exchange-energy_approximation`
   * *slyp* - combination of Slater exchange functional :cite:`slater1951` with the correlation functional of Lee, Yang, and Parr :cite:`lee1988`
   * *blyp* [d3] - combination of Becke’s 1988 exchange functional :cite:`becke1988:density-functional_exchange-energy_approximation` with the correlation functional of Lee, Yang, and Parr (LYP) :cite:`lee1988`
   * *bp86* [d3] - Becke's 1988 exchange functional with Perdew's 1986 correlation functional :cite:`perdew1986`
   * *olyp* [d3] - the OPTX exchange functional of Handy and Cohen :cite:`handy2001` with LYP correlation
   * *pw91* - Perdew and Wang’s 1991 exchange-correlation functional :cite:`perdew1991,perdew1992`
   * *mpw91* [d3] - modified Perdew and Wang’s exchange functional :cite:`adamo1998` with the PW91 correlation functional :cite:`perdew1991,perdew1992`
   * *mpw91lyp* [d3] - modified Perdew and Wang’s exchange functional :cite:`adamo1998` with the correlation functional of Lee, Yang, and Parr (LYP) :cite:`lee1988`
   * *pbe* [d3] - The 1996 functional of Perdew, Burke and Ernzerhof :cite:`perdew1996`
   * *revpbe* [d3] - PBE with the exchange of Zhang and Yang :cite:`zhang1998`
   * *rpbe* [d3] - PBE with the exchange of Hammer, Hansen and Nørskov :cite:`hammer1999`
   * *mpbe* - PBE with the exchange of Adamo and Barone :cite:`adamo2002`
   * *pbesol* [d3] - PBE for solids :cite:`perdew2008`
   * *b97-d* [d3] - Grimme's 2006 reparametrization of B97, without its dispersion term :cite:`grimme2006:b97-d`
   * *hcth93*, *hcth120* [d3], *hcth147*, *hcth407* [d3] - the functionals of Hamprecht, Cohen, Tozer and Handy :cite:`hamprecht1998,boese2000,boese2001`

   Meta-GGA, which also depend on the kinetic energy density

   * *tpss* [d3] - Tao, Perdew, Staroverov and Scuseria :cite:`tao2003`
   * *revtpss* [d3] - revised TPSS :cite:`perdew2009`
   * *scan* [d3] - SCAN; it needs a finer grid than other functionals, see :yml:item:`max_no_radial_points` in the grid section :cite:`sun2015`
   * *r2scan* - r\ :sup:`2`\ SCAN, SCAN made numerically stable :cite:`furness2020`
   * *m06-l* [d3] - Zhao and Truhlar :cite:`zhao2006:m06-l`
   * *revm06-l* - revised M06-L :cite:`wang2017`
   * *mn15-l* [d3] - Yu, He and Truhlar :cite:`yu2016:mn15-l`
   * *b97m-v* - B97M-V, with the non-local correlation VV10 :cite:`mardirossian2015`

   Hybrids, which contain the given fraction of the Hartree-Fock (exact) exchange

   * *hfvwn* - 100%, combination of the HF exchange with Vosko, Wilk and Nusair correlation functional (VWN) :cite:`vosko1980:accurate_spin_dependent`
   * *b3lyp* [d3] - 20%, Becke's three-parameter hybrid functional: Becke’s 1988 exchange, LYP correlation and, for the local correlation, the VWN functional fitted to the RPA energies (LDA_C_VWN_RPA in libxc), as in Gaussian :cite:`becke1993:density-functional_thermochemistry,stephens1994`
   * *b3lyp5* [d3] - 20%, B3LYP with the VWN5 functional for the local correlation :cite:`becke1993:density-functional_thermochemistry,stephens1994,vosko1980:accurate_spin_dependent`
   * *mb3lyp* - 15%, B3LYP as modified by Tognetti, Cortona and Adamo :cite:`tognetti2007`
   * *b3pw91* [d3] - 20%, Becke's three-parameter hybrid functional :cite:`becke1993:density-functional_thermochemistry`: Becke’s 1988 exchange, Perdew and Wang’s 1991 functional for the non-local correlation :cite:`perdew1991` and their 1992 one for the local correlation :cite:`perdew1992`
   * *b1lyp* - 25%, 0.75 Becke 1988 exchange and LYP correlation :cite:`adamo1997`
   * *bhandhlyp* [d3] - 50%, half of Becke's 1988 exchange and LYP correlation :cite:`becke1993:half-and-half`
   * *x3lyp* [d3] - 21.8%, Xu and Goddard :cite:`xu2004`
   * *o3lyp* [d3] - 11.61%, B3LYP with OPTX exchange :cite:`cohen2001`
   * *mpw1pw91* [d3] - 25%, mPW91 :cite:`adamo1998`
   * *mpw1k* - 42.8%, mPW91 for barrier heights :cite:`lynch2000`
   * *pbe0* [d3] - 25%, the 1996 functional of Perdew, Burke and Ernzerhof, as made into a hybrid by Adamo and Barone :cite:`adamo1999`
   * *pbe38* [d3], *revpbe0* [d3] - 37.5% and 25%, PBE0 with more exact exchange and with the exchange of revPBE
   * *b97* - 19.43%, Becke's 1997 functional :cite:`becke1997`
   * *b97-1* [d3], *b97-2* [d3], *b97-3* - 21%, 21% and 26.93%, its reparametrizations :cite:`hamprecht1998,wilson2001,keal2005`

   Range-separated hybrids, whose fraction of the exact exchange changes from the
   first of the given values for electrons close to each other to the second for
   distant ones, as erf(ωr) does

   * *cam-b3lyp* [d3] - 19% and 65%, ω = 0.33, B3LYP for charge-transfer and Rydberg excitations :cite:`yanai2004`
   * *lc-blyp* - 0% and 100%, ω = 0.33, BLYP with the long-range correction :cite:`iikura2001,tawada2004`
   * *hse06* [d3] - 25% and 0%, ω = 0.11, PBE0 with the exact exchange screened :cite:`heyd2003,krukau2006`; with the exchange hole and the scaling of the reduced gradient of :cite:`ernzerhof1998,henderson2009`, as in other programs
   * *wb97*, *wb97x* - ωB97, 0% and 100%, ω = 0.4, and ωB97X, 15.77% and 100%, ω = 0.3 :cite:`chai2008`
   * *wb97x-d3* [d3] - ωB97X-D3, 19.57% and 100%, ω = 0.25, fitted together with the D3 correction, which has to be turned on with :yml:item:`dispersion` :cite:`lin2013`
   * *wb97x-v* - ωB97X-V, 16.7% and 100%, ω = 0.3, with the non-local correlation VV10 :cite:`mardirossian2014`
   * *wb97m-v* - ωB97M-V, 15% and 100%, ω = 0.3, a meta-GGA with the non-local correlation VV10 :cite:`mardirossian2016`

   Hybrid meta-GGA

   * *tpssh* [d3], *tpss0* [d3] - TPSS with 10% :cite:`staroverov2003` and 25% :cite:`grimme2005` exact exchange
   * *revtpssh* [d3] - revised TPSS with 10% :cite:`csonka2010`
   * *scan0* - SCAN with 25% :cite:`hui2016`
   * *r2scanh*, *r2scan0*, *r2scan50* - r\ :sup:`2`\ SCAN with 10%, 25% and 50% :cite:`bursch2022`
   * *b1b95* [d3] - 28%, Becke 1988 exchange and Becke 1995 correlation :cite:`becke1996`
   * *bb1k* - 42%, B1B95 for barrier heights :cite:`zhao2004:bb1k`
   * *mpw1b95* [d3], *mpwb1k* [d3] - 31% and 44%, mPW91 exchange and Becke 1995 correlation :cite:`zhao2004:mpw1b95`
   * *pw6b95* [d3] - 28% :cite:`zhao2005:pw6b95`
   * *bmk* [d3] - 42%, Boese and Martin :cite:`boese2004`
   * *m05* [d3], *m05-2x* [d3] - 28% and 56% :cite:`zhao2005:m05,zhao2006:m05-2x`
   * *m06* [d3], *m06-2x* [d3] - 27% and 54% :cite:`zhao2008:m06`
   * *m06-hf* [d3] - 100% :cite:`zhao2006:m06-hf`
   * *revm06* - 40.41% :cite:`wang2018`
   * *m08-hx* [d3] - 52.23% :cite:`zhao2008:m08`
   * *mn15* - 44% :cite:`yu2016:mn15`

   Double hybrids, which also contain the given fractions of the exact exchange
   and of the MP2 correlation. Choosing one of them turns the MP2 calculation on;
   the log gives the energy as ``total_mp2_energy``, while ``total_energy`` is
   that of the SCF, without the MP2 part

   * *b2plyp* [d3] - 53% and 27%, combination of Becke's :cite:`becke1988:density-functional_exchange-energy_approximation` and HF exchange with the correlation functional of Lee, Yang, and Parr (LYP) :cite:`lee1988` and a perturbative second order part (MP2) :cite:`grimme2006`
   * *mpw2plyp* [d3] - 55% and 25%, combination of modified Perdew and Wang's exchange :cite:`adamo1998`, HF exchange, correlation of Lee, Yang, and Parr :cite:`lee1988` and a perturbative second order part (MP2) :cite:`schwabe2006`
   * *b2gp-plyp* [d3] - 65% and 36% :cite:`karton2008`
   * *pbe0-dh* [d3] - 50% and 12.5% :cite:`bremond2011`
   * *pbe-qidh* - 69.3% and 33.3% :cite:`bremond2014`
   * *r2scan0-dh*, *r2scan-cidh*, *r2scan-qidh* - r\ :sup:`2`\ SCAN double hybrids with 50%, 55.0% and 69.3% exact exchange and 12.5%, 16.7% and 33.3% MP2 correlation :cite:`wittmann2023`

   The non-local correlation VV10 :cite:`vydrov2010` of *b97m-v*, *wb97x-v* and
   *wb97m-v*, with *b* = 6 and *C* = 0.01, describes the dispersion interaction
   from the density itself, so these need no :yml:item:`dispersion` correction,
   and have none. It is a double integral over a grid of its own, see
   :yml:item:`vv10_max_no_radial_points` in the grid section. The energy, the
   potential and the gradient of the ground state include it, and the log gives
   it as ``vv10_energy`` in the section ``vv10``. The TDA and RPA equations leave
   its kernel out, as PySCF does by default: VV10 enters the excitation energies
   through the orbitals and their energies only, and the log says so. In water
   and formaldehyde the kernel would raise the lowest singlets by 1e-3 to
   5e-3 eV; triplets of a closed-shell molecule do not depend on it.

   Geometry optimization of excited states is available neither with meta-GGA
   functionals nor with VV10, and the coupled-perturbed polarizability is
   available neither with these nor with range-separated hybrids; the
   sum-over-states one is, see :yml:item:`only_sos`.

   With an auxiliary basis set (:yml:item:`aux_basis_set`) the Coulomb part is
   fitted, and the exact exchange of all hybrids is computed exactly.

.. yml:item:: dispersion:name

   Specifies whether to use additional dispersion correction. Possible *name*
   values are:

   * *none* (default) - no additional dispersion correction
   * *d3* - Grimme's D3 dispersion correction with zero damping
     :cite:`grimme2010,goerigk2017`. It needs parameters fitted for the
     functional, which those marked [d3] in the list of :yml:item:`theory`
     have; with others the calculation stops with an error. ``total_energy``
     includes the correction, as does ``total_mp2_energy`` of a double hybrid;
     ``dispersion_energy`` in the log is the correction itself, in hartree. In a
     geometry optimization it is in the energies of the steps and in the forces.

.. yml:item:: basis_set:name

   Specifies the basis set to be used in the calculations. Default is
   *sto-3g*. The chapter :ref:`Basis sets <basis-sets>` lists the available ones
   with the elements they cover, and tells how to add others, in the Gaussian
   (g94) or the MOLCAS format. The names are written in lower case; an unknown
   one stops the calculation.

.. yml:item:: aux_basis_set:name

   Specifies the auxiliary basis set of density fitting in the SCF. If it is not
   specified, no density fitting is performed.

   Only the Coulomb matrix is fitted. The exact exchange of Hartree-Fock and of
   hybrid functionals still comes from the four-centre integrals, so only the
   functionals without it become faster, and only for larger molecules, see
   :doc:`methods`. *df-weigend*, *df-ahlrichs*,
   *df-demon*, *df-dgauss-a1* and *df-dgauss-a2* are meant for fitting the Coulomb
   matrix.

   The geometry optimization of the ground state uses the gradient of the fitted
   energy. What follows the SCF, i.e. excitation energies, MP2 (see
   :yml:item:`posthf_aux_basis_set`) and polarizabilities, takes its orbitals but
   uses exact integrals. Neither geometry optimization of excited states nor
   :yml:section:`coupled_cluster` is available with it.

.. yml:item:: posthf_aux_basis_set:name

   Specifies the auxiliary basis set of density fitting in the MP2 calculation,
   e.g. *cc-pvdz-ri* for *cc-pvdz*. If it is not specified, no density fitting
   is performed. MP2 with density fitting needs a closed-shell *rhf* reference;
   a *uhf* one is rejected.

.. yml:item:: poisson_basis_set:name

   Accepted and ignored: the basis set is read and printed in the log, but
   no calculation uses it.

SCF
^^^

.. yml:section:: scf:

   This section controls the self-consistent field calculations, Hartree-Fock as
   well as DFT ones.

   .. yml:item:: method:name

      The type of the wave function; with a functional, the same names select
      the Kohn-Sham counterparts (RKS, ROKS, UKS). Possible *name* values are:

      * *rhf* (default) - restricted Hartree-Fock
      * *rohf* - restricted open-shell Hartree-Fock (Longuet-Higgins and Pople
        approximation :cite:`longuet-higgins1955:electronic_spectra_aromatic`)
      * *uhf* - unrestricted Hartree-Fock

   .. yml:item:: initial_guess:name

      Specifies the initial guess of the density and of the orbitals:

      * *core_hamiltonian* - the orbitals of the one-electron Hamiltonian,
        without the interaction of the electrons
      * *fragments* (default) - the density of the promolecule, i.e. of the
        separate atoms

   .. yml:item:: max_no_iterations:value

      Specifies the maximum number of SCF iterations. Default is *50*.
      If the SCF has not converged after them, niedoida does not go on to the
      results and ends with *termination: abnormal* and exit code 1. See
      :ref:`scf-convergence` for what to do then.

   .. yml:item:: energy_threshold:value

      The SCF is converged when the energy changes by less than *value*, in
      hartree, between two iterations and the density meets
      :yml:item:`density_threshold`. Default is *1e-6*.

   .. yml:item:: density_threshold:value

      The SCF is converged when no element of the density matrix changes by more
      than *value* between two iterations, the Frobenius norm of the change
      divided by the square of the number of basis functions is below a
      hundredth of *value*, and the energy meets :yml:item:`energy_threshold`.
      Default is *1e-6*.

      Both thresholds have to be larger than
      :yml:item:`integration_params.threshold`.

   .. yml:item:: convergence_accelerator:name

      Specifies whether to use convergence acceleration during the SCF:

      * *none* - no convergence acceleration
      * *diis* (default) - Pulay’s direct inversion in the iterative subspace
        :cite:`pulay1982`

      DIIS looks for any stationary point of the energy, also a saddle point. In
      molecules of transition metals with *hf* it may go from one to another
      for ever, far above the ground state. So after 25 iterations with an
      energy more than 1 millihartree above the lowest one so far, *diis* goes
      back to the density of the lowest energy, and goes on with ADIIS
      :cite:`hu2010`, which makes the energy small, until the SCF is close to
      convergence; the log says ``convergence accelerator: ADIIS``. This takes
      about 50 iterations altogether, so set :yml:item:`max_no_iterations` to
      *100* or more. The result need not be the state of the lowest energy: for
      CuCl\ :sub:`2` with HF/def2-SVP it is 8 millihartree above it. ADIIS is
      not used with *rohf*, a :yml:item:`degeneracy_threshold`, nor
      :yml:item:`occupations` other than *aufbau*.

   .. yml:item:: shift_1:value

      Level shift: a positive *value*, in hartree, added to the energies of some
      of the orbitals during the iterations. It can make an oscillating SCF
      converge, though more slowly. The converged energy does not include it, but
      may be that of another state, see :ref:`scf-convergence`. In
      RHF calculations it raises the virtual orbitals over the occupied ones, in
      UHF calculations it does so for spin α, and in ROHF calculations it raises
      the singly occupied orbitals over the doubly occupied ones. The orbital
      energies after the SCF do not contain the shift. By default there is no
      shift.

   .. yml:item:: shift_2:value

      The second level shift, by default equal to :yml:item:`shift_1`. In UHF
      calculations it raises the virtual orbitals over the occupied ones for
      spin β, and in ROHF calculations the virtual orbitals over the doubly
      occupied ones; in the latter it is ignored without :yml:item:`shift_1`.

   .. yml:item:: occupations:name

      Specifies the way to determine the orbital occupations during the SCF.
      Possible *name* values are:

      * *aufbau* (default) - the orbitals with the lowest energies are filled
        (but see below)
      * *fermi* - the occupations follow the Fermi-Dirac distribution, see
        :yml:item:`smear`
      * *maximum_overlap* - the orbitals that overlap most with the occupied
        orbitals of the initial guess are filled
        :cite:`besley2009:maximum_overlap_method`

      With a functional the energy of an orbital rises when it is filled. If
      the electrons fill only a part of a degenerate or nearly degenerate
      level, an empty orbital may then be lower than a filled one whichever
      are filled, and with *aufbau* the SCF swaps them for ever. An example is
      linear CuCl\ :sub:`2` with PBE, with a hole in the
      :math:`\pi_\mathrm{g}^*` level. So after 12 iterations in which orbitals
      were swapped, the orbitals occupied at that point are held to the end of
      the SCF, by a level shift that is not included in the orbital energies;
      the log says ``occupations: held by a level shift``. The occupied
      orbitals are then listed first, although an empty one may have a lower
      energy. The result is a stationary point of the energy, but not
      necessarily the lowest one: compare it with that of another
      :yml:item:`initial_guess` when in doubt. Fractional occupations
      (:yml:item:`degeneracy_threshold`, *fermi*) avoid the swaps in another
      way and give another density, which keeps the symmetry of the molecule,
      and another energy (0.3 millihartree lower for CuCl\ :sub:`2`).

      *fermi*, and *aufbau* with a :yml:item:`degeneracy_threshold`, take the
      occupations from the orbital energies. With a level shift
      (:yml:item:`shift_1`) these are the energies without the shift, as are
      those in the output, so the shift does not change the occupations and the
      energy of a converged state. It then only damps the mixing of the
      orbitals: it does not keep an orbital occupied when another one gets below
      it.

      *maximum_overlap* compares the orbitals of every iteration with those of
      the initial guess, i.e. of the first diagonalization of the SCF, the
      lowest of them occupied. The SCF then does not jump from one
      configuration to another, but it converges to that of the initial guess
      even if its energy is far above that of the ground state. This happens
      easily with the :yml:item:`initial_guess` *core_hamiltonian*, which
      orders the orbitals of many molecules (N2, for instance) in another way
      than the SCF does. An occupied orbital may then be higher in energy than
      an empty one; the log gives the occupied orbitals first and then the
      empty ones. Such a state may not converge with a level shift
      (:yml:item:`shift_1`).

      The SCF of such a state may also need hundreds of iterations, if it
      converges at all; with the default :yml:item:`max_no_iterations` it then
      ends with an error. With more iterations the result can depend on the
      rounding errors, which differ from run to run: **the same input may
      converge in one run and not in the next one, or to a state with another
      energy.** For instance, in 68 runs of up to 400 iterations from
      *core_hamiltonian* (HF/6-31G) the SCF of H\ :sub:`2`\ CO converged in 28,
      and that of triplet HCN (ROHF) in 19, in one of them to a state 4.1
      hartree below that of the other 18. So do not rely on a single run if it
      took many more than 50 iterations: repeat it and compare the energies.

      Geometry optimizations are rejected with *maximum_overlap*: the SCF of
      every step would compare with orbitals of its own, so the configuration
      could change from one step to the next.

   .. yml:item:: degeneracy_threshold:value

      Used only when :yml:item:`occupations` is set to *aufbau*. The electrons
      are distributed equally between all the orbitals whose energies differ from
      that of the HOMO by less than *value*, in hartree. If it is not set, all
      the occupations are whole numbers.

   .. yml:item:: smear:value

      Used only when :yml:item:`occupations` is set to *fermi*. The electrons
      are distributed according to the Fermi-Dirac statistics with *kT* equal to
      *value*, in hartree. The Fermi level is
      :math:`(E_\mathrm{HOMO} + E_\mathrm{LUMO})/2`, separately for each spin;
      it is not adjusted to the number of electrons, so the occupations add up
      to that number only approximately when *value* is comparable with the gap,
      and the energy is then that of a system with another charge. It makes the
      SCF of molecules with a small gap converge, but to a wrong energy: with
      *0.01* those of Cr\ :sub:`2`, NiCl\ :sub:`2` and FeCO (PBE/3-21G) are 0.01
      to 0.4 hartree too high. Default is *0.001*.

   .. yml:item:: symmetry:name

      Whether the SCF uses the point-group symmetry of the molecule. Possible
      *name* values are:

      * *none* - no symmetry
      * *abelian* - the symmetry of the largest subgroup of the point group
        whose operations reverse coordinate axes of the standard frame
        (D2h or one of its subgroups: C2v for water and for BF3, D2h for
        benzene, Cs for ammonia). The Fock matrix is diagonalized in
        symmetry blocks, one per irreducible representation of the subgroup,
        and every orbital belongs to one of them. The Coulomb and exchange
        matrices are built from the shell quartets that are distinct under
        the subgroup, up to as many times fewer as it has operations (half
        as many for a planar molecule): 3.5 times faster for benzene.
        *simple* is accepted for the same.
      * *full* (default) - the same symmetry blocks, but the Coulomb and
        exchange matrices, the exchange-correlation potential and the initial
        guess use the whole point group (D6h for benzene, C3v for ammonia,
        Ih for C60) whenever the densities are invariant under it, and the
        subgroup otherwise; each build says which group it used
        (``symmetry:`` in the log). A closed-shell molecule, or an open
        shell without a partly filled degenerate level, keeps the whole
        group in every iteration. In O2+, whose pi* level holds one
        electron, the densities have only the symmetry of the subgroup. Such
        a level aside, the SCF finds only solutions with the symmetry of the
        whole group; use *abelian* for one with that of the subgroup. For
        a molecule whose point group is abelian, *full* is the same as
        *abelian*.

      With a functional and *abelian* or *full* the exchange-correlation
      energy, potential and gradient are computed only at the grid points
      that are distinct under the operations of the group that permute or
      reverse the axes of the standard frame (all of those of the subgroup, and
      the whole group for methane or SF6). The results are the same as from
      the whole grid. The log gives the number of these operations as
      ``no_symmetry_operations``, that of the distinct points as
      ``no_unique_points`` and the size of the whole grid as ``no_points``.
      The grid of the non-local correlation VV10 is treated in the same way; the
      section ``vv10`` of the log gives its ``number of points`` with a density
      and the ``number of unique points`` among them.

      The two-electron part of the gradient in a geometry optimization is also
      calculated from the distinct shell quartets: with *full* those of the whole
      group, or of the operations that leave the excited state unchanged if it is
      degenerate. The group and the ``number of shell quartets`` are in the section
      ``two-electron gradient`` of the log.

      With *abelian* or *full* the excited states (:yml:section:`td`) and the
      coupled-perturbed equations of the polarizabilities are solved for each
      irreducible representation of the subgroup separately, with the shell
      quartets and the grid points that are distinct under it, and MP2 and
      coupled-cluster calculations leave out the integrals and amplitudes that
      are zero by symmetry. The orbitals keep the symmetry of the subgroup, so a
      solution of lower symmetry, such as a symmetry-broken UHF state, cannot be
      reached; use *none* for it. When an orbital level of the point group is partly
      filled, the orbitals occupied are the components of the level that
      come first in the blocks. Symmetry is not used, and a note in the
      log says why, when the molecule is kept in the input frame
      (:yml:item:`use_input_coords`), when external charges or a uniform
      electric field are present, or when the subgroup has no operation
      besides the identity (C3, for instance).

      Without symmetry the density of an atom or a linear molecule with a
      partly filled degenerate level, such as the OH radical, can turn about
      the axis without a change of the energy. niedoida leaves it at the angle at
      which the first iterations put it. With a functional the energies of
      different angles differ by the error of the integration grid: for CuCl2 by
      1e-7 hartree or less with most functionals and by up to 1e-5 with SCAN.

   .. yml:item:: incremental:logical_value

      If *true*, the two-electron part of the Fock matrix is built
      incrementally, from the change of the density matrix since the previous
      iteration, whenever that change is small. A full build is done
      periodically, and convergence is always confirmed with a full build.
      An incremental build leaves out the terms below the integral
      threshold, and near convergence these add up to errors of the energy
      of about 1e-9 to 1e-8 hartree, so once the largest change of the
      density matrix is below ten times :yml:item:`density_threshold` all the
      remaining builds are full. Default is *true*.

   .. yml:item:: threshold_linear_independence:value

      Threshold for the elimination of (quasi)linear dependence from the basis
      set: the combinations of the basis functions that belong to eigenvalues of
      the overlap matrix below *value* are left out. Default is *0*. Set
      it, e.g. to *1e-6*, for large molecules in basis sets with diffuse
      functions. Geometry optimizations ignore it.

   .. yml:item:: initial_guess_filename:name

      Accepted and ignored: the initial guess cannot be read from a file.

Integrals
^^^^^^^^^

.. yml:section:: integration_params:

   Parameters of the integrals over the basis functions. For those of the
   numerical integration in DFT see :yml:section:`grid`.

   .. yml:item:: threshold:value

      Threshold for the two-electron integrals: contributions estimated to be
      smaller than *value* are left out. It has to be smaller than
      :yml:item:`scf.energy_threshold` and :yml:item:`scf.density_threshold`;
      otherwise niedoida stops with an error. Default is *1e-12*.

      In basis sets with diffuse functions, which are nearly linearly
      dependent, the terms left out can keep the density matrix from
      converging, above all to a small :yml:item:`scf.density_threshold`. Set
      *1e-14* then, see :ref:`scf-convergence`.

   .. yml:item:: cache_size:value

      Memory for two-electron integrals, in the unit set with
      :yml:item:`units.storage` (megabytes by default). The integrals are kept
      as they are computed, as long as they fit, and used again in the later SCF
      iterations, by the default MP2 method and by the excited states; the log
      gives the fraction found in the memory (``integral cache hit ratio``).
      Default is *256*, in the same units. In megabytes this holds the integrals
      of benzene with cc-pVDZ; a larger molecule gains from more.

      This is a limit: a small molecule takes less. Every MPI process has a
      cache of this size for its share of the integrals, and the
      range-separated hybrids have another one, for the integrals of their
      exact exchange. The memory of a geometry is freed before the next one
      of a geometry optimization.

   .. yml:item:: aux_cache_size:value

      The same for the three-centre integrals of density fitting, which have
      a cache of their own. Default is *256*.

   .. yml:item:: engine:name

      Accepted and ignored: the integrals are computed in the same way with
      both. Possible *name* values are *naive* and *os1* (default).

   .. yml:item:: storage:name

      Accepted and ignored: the integrals are never stored on a disk, and
      *cache_size* and *aux_cache_size* say how many are kept in memory. Possible
      *name* values are *none* (default), *local*, *shared* and *in_core*.

DFT grid
^^^^^^^^

.. yml:section:: grid:

   Specifies the grid for the numerical integration in DFT.

   .. yml:item:: type:name

      Type of the grid. Possible *name* values are:

      * *simple* - simple grid (radial shells with equal number of angular points)
      * *pruned* - simple grid with fewer angular points near the nuclei: 26 (50
        with meta-GGA functionals) in the core, and a quarter and a half of
        :yml:item:`max_no_angular_points` farther out
      * *angular_s_adaptive* - adaptive angular grid designed to reproduce the
        overlap matrix
      * *angular_rho0_adaptive* (default) - adaptive angular grid designed to
        reproduce the density of the promolecule, and with GGA and meta-GGA
        functionals also its exchange-correlation energy
      * *angular_vxc0_adaptive* - adaptive angular grid designed to reproduce
        the exchange-correlation potential of the promolecule

      The *pruned*, *angular_rho0_adaptive* and *angular_vxc0_adaptive* grids
      use at most 26 angular points, or 50 with meta-GGA functionals, in the
      core, within 0.2 bohr of a nucleus (0.1 bohr for the d and f elements),
      where the density is nearly spherical. Around the core of the d and f
      elements, up to 3 bohr, they use at least 194 and 302 points, unless
      :yml:item:`max_no_angular_points` is lower: the promolecule is made of
      spherical atoms and does not show the partly filled d and f shells. A
      single atom gets the *pruned* grid instead of one adapted to its
      promolecule. All types leave out the radial shells that no basis function
      reaches.

   .. yml:item:: angular:name

      Specifies the angular quadrature. Possible *name* values are:

      * *gauss_legendre* - Gauss-Legendre quadrature
      * *lebedev_laikov* (default) - Lebedev-Laikov quadrature :cite:`lebedev1999`

   .. yml:item:: radial_mapping:name

      The mapping that places the radial shells of the atomic grids: it takes
      the points of a Gauss-Chebyshev quadrature on a finite interval to radii
      between zero and infinity. Every *type* of grid uses it. Possible
      *name* values are:

      * *logm* (default) - :math:`r = \alpha \, \mathrm{artanh}^m x`, or
        :math:`r = \alpha (-\ln x)^m` for He, Li and Be, with :math:`\alpha`
        and :math:`m` optimized for every element up to Ne; the heavier ones
        use those of Ne. H and He get 0.8, and F and the heavier elements 1.1,
        of the number of shells given by :yml:item:`max_no_radial_points`.
      * *koester* - the radial grid of Krack and Köster :cite:`krack1998`:
        :math:`r = \log_2 \frac{2}{1 - x}` on the points :math:`x` of the
        transformed Gauss-Chebyshev quadrature of the second kind, the same for
        every element. The shells end closer to the nucleus than those of *logm*
        (at 25 bohr with 75 shells), so very diffuse densities need more of
        them.
      * *treutler* - the mapping M4 of Treutler and Ahlrichs
        :cite:`treutler1995`: :math:`r = \frac{\xi}{\ln 2} (1 + x)^{0.6} \ln
        \frac{2}{1 - x}` on the points :math:`x` of the Gauss-Chebyshev
        quadrature of the second kind, with :math:`\xi` optimized for every
        element: up to Kr by the authors, for the heavier ones the values used
        by PySCF and Psi4.

      With *koester* and *treutler* the elements of the third, fourth, fifth
      and sixth row get 1.1, 1.25, 1.4 and 1.5 of the number of shells given
      by :yml:item:`max_no_radial_points`, and the lighter ones, H and He
      included, just that number.

      Any other *name* stops the calculation with an error. The energy
      converges to the same value with all of them as
      :yml:item:`max_no_radial_points` grows. With equal numbers of shells
      *treutler* is the most accurate and *logm* the least. But many shells of
      *logm* are close to the nucleus or out of the range of the basis
      functions, where the default *type* of grid has few points or none, so
      with equal numbers of points *logm* and *treutler* are about equally
      accurate, and the default :yml:item:`max_no_radial_points` of each
      mapping is chosen to give about as many points. The log gives the
      mapping as ``radial grid generator`` (``gc-logm``, ``gc-koester`` or
      ``gc-treutler``).

   .. yml:item:: max_no_radial_points:value

      Maximum number of radial shells on grid, which the elements get times a
      factor, see :yml:item:`radial_mapping`. Default is *110* with
      the *logm* mapping, *85* with *koester* and *70* with *treutler*. The
      log gives the one used.

      For 17 molecules with elements from H to I (B3LYP, def2-SVP and 3-21G)
      the default grid gives energies within 1.9e-6 hartree of the limit on
      average and 6.4e-6 at most, and components of the gradient within 2.4e-5
      hartree/bohr on average and 9e-5 at most (HBr); with *75*, the default
      up to release 26.12.0, the errors are 5 to 8 times larger. With B3LYP
      the number of radial shells still is the largest error of the default
      grid; with other functionals see also :yml:item:`accuracy`.

      Some meta-GGA functionals need more shells. For water with 6-31G* the
      energy with the default *110* is 1.6e-4 hartree off with SCAN, 5e-6 with
      r2SCAN, and less than 1e-6 with M06-2X and TPSSh; with *150* or more the
      error of SCAN is at most 2e-5. The energy with HSE06, which jumps where
      the reduced gradient of the density is 1, has an error of about 6e-6
      hartree with *110* and of 1e-6 with *300*.

   .. yml:item:: max_no_angular_points:value

      Maximum number of angular points on a shell, rounded up to the next
      angular grid there is; the log reports it as ``largest angular grid``.
      The Lebedev-Laikov grids have 14, 26, 38, 50, 86, 110, 146, 170, 194,
      302, 350, 434, 590, 770, 974, 1202, 1454, 1730, 2030, 2354, 2702,
      3074, 3470, 3890, 4334, 4802, 5294 or 5810 points, and the
      Gauss-Legendre ones 2 *n*\ :sup:`2` points for *n* from 5 to 119. A
      *value* above the largest of them (5810 and 28322) is an error.

      The *simple* grid has this many points on every shell, the adaptive grids
      at most this many, and the *pruned* grid takes 1/16, 1/4 and 1/2 of
      *value*, rounded up in the same way, closer to the nuclei, but at most 26
      points, or 50 with meta-GGA functionals, in the core and enough around d
      and f elements (see :yml:item:`type`). By default the largest angular grid
      has 974 points with *lebedev_laikov* and 1568 with *gauss_legendre*, and
      the *pruned* grid takes the smaller ones as fractions of 1500 points.

      Points with negligible weights and negligible values of the basis
      functions are left out. The cut-offs follow the number of points of each
      atom, so that what they leave out does not grow with the grid: in
      B3LYP/def2-SVP with the *simple* grid and 400 radial points, the energy
      of HCl is within 5e-9 hartree of that without cut-offs from 974 to 5810
      angular points, and its TDDFT excitation energies are within 1e-9
      hartree.

   .. yml:item:: accuracy:value

      Minimal accuracy requested during grid adaptation. Default is
      *1e-7*. The adaptive grids give each radial shell the smallest angular
      grid on which the integral of the partitioned promolecular density (or
      overlap, or exchange-correlation energy; the default *type* with a GGA
      or meta-GGA functional looks at the density and the energy) over the
      shell agrees within *value* with those on the next smaller and the next
      larger angular grid. The angular grids chosen at the first geometry of a
      run are kept at its later geometries (geometry optimizations,
      gradients), so that the energy changes smoothly with the geometry and
      the analytic gradient is its derivative.

      With *1e-7* the angular grids cost less than 1e-6 hartree with most
      functionals (B3LYP, PBE, TPSSh, r2SCAN, ωB97X-V), 3e-6 with B97M-V, and
      up to 2e-5 with ωB97X-D3, SCAN and those of the M05 and M06 families,
      for 14 small molecules with elements from H to Br and def2-SVP. For
      hexane they cost 4e-6 to 7e-6 hartree with M06, M06-2X and B97M-V, and
      2e-5 with ωB97X-D3. *1e-8* leaves 3e-6 or less, with 1.3 times as many
      points. There are two exceptions: M08-HX, with errors of 4e-5 and 1e-5
      hartree, and the open 3d shell of NiCl2, which the promolecule does not
      show and which costs up to 1e-5 hartree (M06-2X) whatever the *value*. A
      few excitation energies need *1e-8* too: those of the two lowest states
      of triplet methylene are up to 5e-4 eV off with *1e-7* and B3LYP, PBE or
      BLYP, and 5e-3 eV with TPSSh and M06-2X, of which *1e-8* leaves 6e-4 eV.

   .. yml:item:: weights_gradient:logical_value

      If *true*, the DFT energy gradient (used in geometry optimizations),
      including the exchange-correlation terms of excited-state gradients,
      includes the response of the grid to the movement of the atoms: the
      points of every atomic grid move together with their atom, and the
      weights of the points, which depend on the positions of all atoms,
      change. The gradient is then the exact derivative of the energy
      computed on the grid, and the forces on the atoms sum to zero. If
      *false*, the grid is kept fixed in space, as in earlier versions, and
      the gradient is only approximately the derivative of the energy.
      Default is *true*.

   .. yml:item:: cache_size:value

      Memory for the values of the basis functions on the grid, in the unit set
      with :yml:item:`units.storage` (megabytes by default). The values computed
      in the first SCF cycle are kept while they fit, and the later cycles reuse
      them; the log gives the fraction reused (``ao_cache_hit_ratio``). Default
      is *64*, which holds a small part of them for a molecule of a few dozen
      atoms. All the values of C10H22 with B3LYP/def2-SVP take about 1.7 GB, and
      with them the grid integration of the SCF takes 26% less time and the
      whole calculation 14% less; for benzene it is 0.5 GB, 23% and 16%. These
      are figures for the whole grid: with symmetry (:yml:item:`scf.symmetry`)
      only the values at the distinct points are needed, an eighth for benzene
      and a quarter for C10H22. The grid of VV10 has a cache of its own, of the
      same size, and so have the coupled-perturbed equations of the
      polarizabilities.

   .. yml:item:: vv10_max_no_radial_points:value

      Maximum number of radial shells on the second grid, that of the non-local
      correlation VV10 of the functionals *b97m-v*, *wb97x-v* and *wb97m-v*.
      Default is *50*. With it and 194 angular points the energies of water,
      HCl, benzene and the dimers of water and of methane (def2-SVP) are within
      2e-6 hartree of those with 99 shells of 590 points. For better energies
      increase both numbers: with 50 shells of 302 points that of benzene is
      5e-6 hartree off. The time of VV10 grows with the square of the number of
      points: the SCF calculation of C10H22 with def2-SVP takes twice as long
      with ωB97X-V as with ωB97X, both without symmetry. With it
      (:yml:item:`scf.symmetry`) the time of VV10 falls by about the number of
      the operations used.

   .. yml:item:: vv10_max_no_angular_points:value

      Maximum number of angular points on a shell of the grid of VV10, as
      :yml:item:`max_no_angular_points`. Default is *194*. The rest of
      the parameters of this grid is that of the main one, but with the default
      *type* it is adapted to the density alone, whatever the functional.

Møller-Plesset
^^^^^^^^^^^^^^

.. yml:section:: moller_plesset:

   This section requests a second-order Møller-Plesset (MP2) calculation after
   the SCF and sets its parameters. With density fitting
   (:yml:item:`posthf_aux_basis_set`) MP2 is much faster. The log gives the
   correlation energy and ``total_mp2_energy``, the sum of it and of the SCF
   energy, in hartree.

   The reference is a closed-shell *rhf* or a *uhf* one. An open-shell *rohf*
   reference is rejected, also with a double hybrid.

   If the SCF uses symmetry (:yml:item:`scf.symmetry`), so do MP2 with density
   fitting, the default *sec_imp* and MP2 with a *uhf* reference: the
   transformed integrals that are zero by symmetry are neither stored nor
   computed, and the others are made from the integrals that are distinct under
   the abelian subgroup. The ``mp2`` section of the log has the subgroup
   (``symmetry``) and the numbers of correlated orbitals of each of its
   irreducible representations. With density fitting the auxiliary basis set has
   to be the same for all the atoms related by symmetry; otherwise symmetry is
   not used.

   With :yml:item:`scf.symmetry` *full* and orbitals that have the symmetry of
   the whole point group, one orbital of each degenerate occupied level is
   enough for the pairs of this level with those of the same or a lower
   degeneracy. The log has the number of all pairs of correlated orbitals
   (``no_pairs``) and that of the pairs computed (``no_distinct_pairs``). They
   are the same if there are no degenerate levels, if some of the orbitals of a
   level are frozen or deleted, and with :yml:item:`degeneracy_corrected`.

   .. yml:item:: order:value

      The order of the perturbation theory: *0* (default) - no perturbation
      theory, or *2* - MP2. A double hybrid does its MP2 calculation without it.

   .. yml:item:: no_frozen:value

      Number of the lowest occupied orbitals left out of the correlation
      treatment (frozen core). With a *uhf* reference it is the number of the α
      ones. Default is *0*.

   .. yml:item:: no_deleted:value

      Number of the highest virtual orbitals left out of the correlation
      treatment. With a *uhf* reference it is the number of the α ones. Default
      is *0*.

   .. yml:item:: no_frozen_beta:value

      Number of the lowest occupied β orbitals left out with a *uhf* reference;
      :yml:item:`no_frozen` does not set it. Default is *0*.

   .. yml:item:: no_deleted_beta:value

      Number of the highest virtual β orbitals left out with a *uhf* reference;
      :yml:item:`no_deleted` does not set it. Default is *0*.

   .. yml:item:: degeneracy_corrected:logical_value

      If *true*, the energy expression of DCPT2 (degeneracy-corrected
      second-order perturbation theory) :cite:`assfeld1995` is used instead of
      the standard MP2 one. Default is *false*. Ignored with a
      *uhf* reference.

      Unlike that of MP2, this energy depends on the choice of the orbitals
      within a degenerate level, by up to about 1e-4 hartree in small
      molecules. The choice may change with, for instance, the
      :yml:item:`scf.symmetry`.

   .. yml:item:: type:name

      Sets the implementation of MP2 without density fitting for an *rhf*
      reference. They give the same energy, and there is seldom a reason to
      change the default. Possible *name* values are:

      * *conventional* - reference, but very slow implementation
      * *imp* - older implementation, which runs on one core
      * *minmem* - the same with less memory
      * *sec_imp* (default) - the fastest one, and the only one that uses
        symmetry, all the cores, and all the MPI processes if it makes several
        passes

      Ignored with density fitting (:yml:item:`posthf_aux_basis_set`) and
      with a *uhf* reference, which have one implementation each.

      Laplace-transformed MP2 is not available. Its types *laplace_mo*,
      *laplace_ao*, *laplace_ao_ls* and *laplace_cholesky_df* are rejected,
      except where the type is ignored: there they give the usual MP2 energy.

   .. yml:item:: memory_pool:value

      Maximum amount of memory for the transformed integrals of MP2 without
      density fitting, in the unit set with :yml:item:`units.storage` (megabytes
      by default). Default is *256*. If they do not fit, *sec_imp* and MP2 with a
      *uhf* reference make several passes (``no_passes`` in the log), each of
      which computes the integrals anew. If the smallest possible pass, one pair
      of occupied orbitals, does not fit, the calculation stops and the message
      gives the memory needed.

   .. yml:item:: eps:value

      Cutoff for prescreening small contributions. Default is *1e-8*.

   .. yml:item:: energy_only:logical_value

      Accepted and ignored: MP2 always gives only the energy. Default is *true*.

   .. yml:item:: dipole_moment:logical_value

      Accepted and ignored: the MP2 dipole moment is not calculated.
      Default is *false*.

   .. yml:item:: quadrature_type:name

      Accepted and ignored: meant for Laplace-transformed MP2, which is not
      available. Possible *name* values are *fitted_simple*,
      *fitted_normalized*, *em_static* (default), *em_simple* and
      *em_normalized*.

   .. yml:item:: no_points:value

      Accepted and ignored: the number of quadrature points in
      Laplace-transformed MP2, which is not available. Default is
      *10*.

Coupled cluster
^^^^^^^^^^^^^^^

.. yml:section:: coupled_cluster:

   This section requests a coupled-cluster calculation after the SCF:
   closed-shell CCSD, optionally with the perturbative triples correction
   (CCSD(T)). The reference must be a canonical closed-shell Hartree-Fock
   determinant (:yml:item:`theory` *hf*, :yml:item:`scf.method` *rhf*,
   :yml:item:`multiplicity` *1*, without :yml:item:`aux_basis_set`), and only
   single-point runs are supported.

   The two-electron integrals over the correlated orbitals are kept in
   memory. Those with four virtual indices take the most, about 0.4 GB for
   100 correlated virtual orbitals and growing as the fourth power of their
   number, together with the half-transformed integrals they are made from.
   The work is spread over the threads of a process (*-n*) and over the MPI
   processes, which also share out these integrals and, except in the
   triples correction, those with three virtual indices. Each process has a
   copy of everything smaller, so one process on each node, with all the
   cores of the node, takes the least memory. ``integral_memory_mb`` in the
   log is what each process needs at the peak of the transformation of the
   integrals. The triples correction then needs, in each process, 8 *v*\
   :sup:`3` (*o* + *t*) bytes for *o* correlated occupied and *v* virtual
   orbitals and *t* threads, in place of the integrals with four virtual
   indices.

   If the SCF uses symmetry (:yml:item:`scf.symmetry`), so does the
   coupled-cluster calculation: the integrals and amplitudes that are zero by
   symmetry are neither stored nor computed. With the *n* irreducible
   representations of the abelian subgroup, up to 8 for D2h, everything above
   takes about *n* times less memory, and the time falls by up to
   *n*\ :sup:`2` times in large molecules. The log has the subgroup
   (``symmetry``) and the numbers of correlated orbitals of each
   representation.

   With :yml:item:`scf.symmetry` *full* and orbitals that have the symmetry of
   the whole point group, the triples correction is computed for one orbital of
   the most degenerate level of each triple of occupied orbitals only. The log
   has the number of all triples (``no_triples``) and that of the triples
   computed (``no_distinct_triples``). They are the same if there are no
   degenerate levels, or if some of the orbitals of a level are frozen or
   deleted.

   The log's ``coupled cluster`` section gives the MP2 correlation energy
   of the first-order amplitudes (``mp2_energy_correction``, with the same
   frozen and deleted orbitals), the CCSD iterations, ``ccsd converged``,
   ``ccsd_energy_correction`` and ``total_ccsd_energy``, the T1 diagnostic
   and the largest amplitudes, and for CCSD(T)
   ``triples_energy_correction`` and ``total_ccsd(t)_energy``. The AO
   integrals are screened with :yml:item:`integration_params.threshold`.

   .. yml:item:: method:name

      The coupled-cluster method. Possible *name* values are:

      * *none* (default) - no coupled-cluster calculation
      * *ccsd* - coupled cluster with single and double excitations
      * *ccsd(t)* - CCSD with the perturbative triples correction of
        Raghavachari et al. :cite:`raghavachari1989`

   .. yml:item:: no_frozen:value

      Number of lowest occupied orbitals left out of the correlation
      treatment (frozen core). Default is *0*.

   .. yml:item:: no_deleted:value

      Number of highest virtual orbitals left out of the correlation
      treatment. Default is *0*.

   .. yml:item:: max_no_iterations:value

      Maximum number of CCSD iterations. Default is *100*. If the
      equations do not converge, no CCSD or CCSD(T) energy is reported, and
      niedoida ends with *termination: abnormal* and exit code 1.

   .. yml:item:: energy_threshold:value

      The CCSD equations count as converged when the correlation energy
      changes by less than *value* between iterations and the amplitudes by
      less than :yml:item:`amplitude_threshold`. Default is *1e-8*.

   .. yml:item:: amplitude_threshold:value

      Convergence threshold for the norm of the change of the singles and
      doubles amplitudes in one iteration. Default is *1e-7*.

   .. yml:item:: diis_size:value

      Number of amplitude vectors kept for the DIIS extrapolation. Default is
      *8*; *0* or *1* switches DIIS off.

Excited states
^^^^^^^^^^^^^^

.. yml:section:: td:

   This section controls the calculation of excited states with the
   time-dependent Hartree-Fock and density functional methods. The log gives
   the excitation energies, the oscillator strengths and the largest
   coefficients of the excitations, and counts the states from 1. Nothing is
   calculated without :yml:item:`td.type`.

   Excited states need an *rhf* reference with multiplicity *1* or a *uhf*
   reference (UHF or UKS) of any multiplicity; *rohf* is not supported. With a
   *uhf* reference the states are not spin-adapted: one set of states of mixed
   spin is computed (a closed-shell *uhf* reference gives its singlets and the
   :math:`M_S = 0` components of its triplets together),
   :yml:item:`multiplicity` is ignored, the log gives
   :math:`\langle S^2 \rangle` of every state and lists the α and β amplitudes
   separately, and dressing is not available.

   The second derivatives of GGA and meta-GGA functionals vary sharply
   where the density is low. With diffuse basis functions the excitation
   energies of molecules with a very diffuse density therefore depend on
   the grid more than the total energy does: those of LiH and NaH by up
   to 0.03 eV with most functionals, 0.07 eV with SCAN and 0.16 eV with
   M06-L, and those of water (B3LYP) by less than 1e-4 eV.

   .. yml:item:: type:name

      Type of the time-dependent calculations. Without it no excited states are
      calculated; there is no default. Possible *name* values are:

      * *tda* - Tamm-Dancoff approximation (in HF calculations results in CIS
        method)
      * *rpa* - random phase approximation, i.e. full linear response
        (Casida's equations): TDDFT, or time-dependent Hartree-Fock (TDHF)
        in HF calculations. Dressing with iterations
        (:yml:item:`max_no_dressing_iterations`) needs *tda*, that of
        :yml:item:`dress_method` *linear* works with both. If the
        reference is unstable (A + B or A - B not positive definite) the RPA
        has no real excitation energies and the calculation stops with an
        error.

   .. yml:item:: multiplicity:value

      The states to calculate, for a closed-shell *rhf* reference. Unlike in
      :yml:item:`the multiplicity of the ground state <multiplicity>`, *value* is
      a code:

      * *1* - singlets
      * *2* - triplets
      * *3* (default) - singlets and triplets

      Ignored with a *uhf* reference.

   .. yml:item:: no_states:value

      Requested number of states, of each multiplicity if both singlets and
      triplets are calculated. It cannot exceed the number of single excitations,
      i.e. the product of the numbers of the occupied and the virtual orbitals
      taken into account. Default is *3*.

   .. yml:item:: state_of_interest:value

      Used only in excited-state geometry optimizations, i.e. when
      :yml:item:`run_type` is *geometry_optimization* and *type* in this
      section is set. *value* is the index of the excited state whose
      energy is minimized, counted from *0* (the lowest excited state), so it is
      one less than the number the log gives to the state, and has to be smaller
      than :yml:item:`no_states`.
      Singlet states are used if *multiplicity* in this section includes
      singlets, triplet states otherwise, and the states are computed with
      the *type* of this section: CIS or TDA (*tda*), TDHF or TDDFT
      (*rpa*). At every step of the optimization the state is followed by
      the overlap of its excitation amplitudes with those of the previous
      step. Default is *0*.

      With :yml:item:`dress_method` *linear* the states are those with the
      doubly excited configurations, whose amplitudes enter the overlap too. The
      configurations are followed by the overlap of their orbitals with those
      of the previous step, so the numbers in :yml:item:`dress_double` are
      those of the starting geometry; the log has a warning if an orbital
      changes much in one step. With :yml:item:`max_no_dressing_iterations` the
      optimized state is the dressed one, *value* has no effect, and
      :yml:item:`dress_state` and :yml:item:`dress_delta_energy` choose the state
      and its configuration at the starting geometry only; the states calculated
      at the final geometry are those of :yml:item:`dress_method` *linear* with
      this configuration, and the optimized one is among them.

      The analytic gradient of the excited state comes from the Lagrangian of
      Furche and Ahlrichs :cite:`furche2002:td_gradients`, with the relaxed
      density from a Z-vector equation. It needs an *rhf* reference,
      :yml:item:`no_frozen` and :yml:item:`no_deleted` *0*; with
      DFT, only singlet states can be optimized. The exchange-correlation terms
      are integrated point by point on the grid; the third derivatives of the
      functional they need are central differences of its second derivatives in
      the density and its gradient at each point. Like the ground-state DFT
      gradient, the gradient includes the derivatives of the grid weights,
      unless :yml:item:`weights_gradient` is *false*.

   .. yml:item:: no_frozen:value

      Number of the lowest occupied (core) orbitals from which no excitations are
      taken into account. Default is *0*.

   .. yml:item:: no_deleted:value

      Number of the highest virtual orbitals to which no excitations are taken
      into account. Default is *0*.

   .. yml:item:: no_roots:value

      Number of states the Davidson diagonalization works on, and of the
      configurations it starts from: those with the lowest orbital energy
      differences. The default, used also if a smaller one than
      :yml:item:`no_states` is given, is twice :yml:item:`no_states`.

      If the SCF uses symmetry (:yml:item:`scf.symmetry`), the states of
      each irreducible representation of the abelian subgroup are sought
      separately, from at least two configurations each, so that none of the
      lowest states is missed because its configurations are not among the
      lowest ones. Without symmetry a larger *value* makes that less likely.

   .. yml:item:: no_iterations:value

      Maximum number of Davidson diagonalization iterations. Default is *50*.
      If fewer than :yml:item:`no_states` states have converged after them,
      the log has only those which have, and niedoida ends with
      *termination: abnormal*, the number of the states that converged, and
      exit code 1. If both singlets and triplets are requested, it computes
      both before that. If some of the undressed singlets are missing, there
      is no dressing.

   .. yml:item:: diagonalization_threshold:value

      Davidson diagonalization threshold: a state is converged when the norm
      of its residual vector is below *value*. For *rpa* the residual is
      :math:`\sqrt{(|R_+|^2 + |R_-|^2)/2}` with
      :math:`R_\pm = (A \pm B)(X \pm Y) - \omega (X \mp Y)`, which is the
      TDA residual when *B* vanishes. Default is *1e-4* (hartree).
      The deprecated spelling *dress_davidson_threshold* is still accepted;
      despite its name it sets this threshold, not that of the dressing
      iterations (see :yml:item:`dress_diagonalization_threshold`).

   .. yml:item:: integral_threshold:value

      Threshold for the two-electron integrals in the calculation of the excited
      states, as :yml:item:`integration_params.threshold` in the SCF. Default is
      *1e-10*.

   .. yml:item:: dress_method:name

      How the singlet states are coupled with doubly excited configurations
      :math:`D`, whose energies :math:`E_D` are given by
      :yml:item:`dress_double_energies`:

      * *iterative* (default) - only for CIS and TDA (*type* *tda*); one chosen
        state is made self-consistent with the frequency-dependent term of one
        configuration :math:`j^2 \to b^2`, see
        :yml:item:`max_no_dressing_iterations`. Without iterations, the default,
        there is no dressing.
      * *linear* - each configuration is one more row and column of the matrix
        :math:`A`, that of CIS or TDA,

        .. math:: \begin{pmatrix} A & H \\ H^T & E_D \end{pmatrix},

        where the elements of :math:`H` are the couplings of the configuration
        with all the single excitations. One diagonalization gives all the
        states, each consistent with its own energy, and one state more for
        each configuration, or two if its four orbitals are different. The state
        on which the iterations converge is one of them. The configuration is
        that of two electrons moved from the highest occupied to the lowest
        unoccupied orbital, or those of :yml:item:`dress_double`.

        In full linear response, TDDFT or TDHF (*type* *rpa*), :math:`A` is
        extended in the same way and :math:`B` is not, as in second RPA. This
        keeps the sum of the oscillator strengths. The energies can become
        imaginary if :math:`E_D` is low and the couplings are large; the
        calculation stops then. Those of *type* *tda* are always real, and
        :yml:item:`dress_subtraction` makes those of *rpa* real too.

      With *linear* the keywords :yml:item:`max_no_dressing_iterations`,
      :yml:item:`max_no_davidson_dressing_iterations`,
      :yml:item:`dress_diagonalization_threshold`,
      :yml:item:`dress_delta_energy` and :yml:item:`dress_state` have no effect;
      :yml:item:`no_iterations` and :yml:item:`diagonalization_threshold`
      control the diagonalization. The :yml:item:`no_states` lowest states are
      printed, so a state made mostly of a configuration can replace one made
      of single excitations, or lie above them. The log gives *double excitation
      weights*, the weight of all the configurations in each state, and their
      amplitudes above 0.05 (*double excitation coefficients*). The squares of
      the coefficients of the single excitations (for *rpa*, less those of the
      deexcitation coefficients) add up to the rest. With *rpa* the weight of
      the configurations is reduced in the same way, and can be slightly
      negative. The method for *tda* is due to Taylor and Maitra,
      `arXiv:2611.33377 <https://arxiv.org/abs/2611.33377>`_. For full linear
      response they propose another form, with the configuration in
      :math:`A + B` only.

      If an orbital of a configuration is one of several degenerate ones, the
      configuration does not have the symmetry of the molecule, and the results
      depend on the choice of the orbitals; the log has a warning then. They do
      not if :yml:item:`dress_double` has all the configurations that differ
      only by the choice of the degenerate orbitals, and *orbital* is their
      :yml:item:`dress_double_energies`. A geometry optimization stops if
      the energy depends on this choice, since it has no gradient then.

   .. yml:item:: max_no_dressing_iterations:value

      Maximum number of dressing iterations of :yml:item:`dress_method`
      *iterative*. *0* means that dressing is disabled. Default is *0*.

      Dressing (singlets, *type* *tda*) couples one excited state, see
      :yml:item:`dress_state`, with one doubly excited configuration :math:`D`:
      the term :math:`H_{qD} H_{Dq'} / (\omega - E_D)` is added to the matrix of
      CIS or TDA, where :math:`q` and :math:`q'` run over all single excitations
      and :math:`\omega` is the energy of the state in the previous iteration.
      The iterations stop when no energy changes by more than 1e-4 hartree; near
      a degeneracy of the state and the configuration it can take tens of
      iterations. If *value* iterations are not enough, the log has the states
      of the last one, whose energies are not self-consistent, and niedoida ends
      with *termination: abnormal* and exit code 1. The log tells whether the
      dressing converged (*dressing converged*), which state is dressed
      (*dressed state*) and the *weight of the double excitation* in it. The
      coefficients of the state are normalized to 1 without the configuration,
      its transition dipole moment and oscillator strength take the weight into
      account. The term belongs to the dressed state: it also shifts the other
      states of the same symmetry, but their energies are not self-consistent.

   .. yml:item:: dress_state:value

      Number of the state to dress. Only states having non-negligible admixture
      of doubly excited configuration are counted: those for which the matrix
      element of the Hamiltonian between the state and a configuration within
      :yml:item:`dress_delta_energy` is above 1e-3 hartree. The state is dressed
      with the nearest configuration it interacts with. Default is *1* (dress
      the lowest state interacting with doubly excited configuration).

   .. yml:item:: dress_delta_energy:value

      Energy window to scan for doubly excited configurations suitable for
      dressing. Default is *0.2* (hartree). Only the configurations
      :math:`j^2 \to b^2` are considered; :yml:item:`dress_double_energies`
      chooses their energies.

   .. yml:item:: dress_double_energies:name

      Energy of the doubly excited configuration :math:`i \to a, j \to b` used
      in dressing (:math:`i = j` and :math:`a = b` for :math:`j^2 \to b^2`):

      * *orbital* (default) - from the orbital energies,
        :math:`\varepsilon_a - \varepsilon_i + \varepsilon_b - \varepsilon_j`.
        It depends strongly on the amount of exact exchange in the functional.
      * *excitation* - :math:`\Omega_{ia} + \Omega_{jb}`, where
        :math:`\Omega_{jb}` is the energy, before dressing, of the calculated
        singlet state in which the single excitation :math:`j \to b` has its
        largest weight. If the four orbitals are different, this is not the
        energy of :math:`i \to b, j \to a`, which is the same configuration:
        the choice is that of the order of the orbitals in
        :yml:item:`dress_double`. A
        configuration whose single excitation is not among the calculated states
        (they hold less than half of it) is left out, so :yml:item:`no_states`
        must be large enough to include the states made of the relevant single
        excitations. With hybrid functionals these energies can be higher than
        the orbital ones; if the log lists no *found double excitation* or tells
        *no state to dress*, increase :yml:item:`dress_delta_energy`. With
        :yml:item:`dress_method` *linear* the calculation stops if a single
        excitation of a configuration is not among the calculated states, and
        the log has a warning if its largest weight in one state is below 0.8,
        as the energy is then uncertain.

   .. yml:item:: dress_diagonalization_threshold:value

      Davidson diagonalization threshold during dressing iterations. Default is
      *1e-3* (hartree).

   .. yml:item:: max_no_davidson_dressing_iterations:value

      Maximum number of Davidson diagonalization iterations in one dressing
      iteration. Default is that of :yml:item:`no_iterations`. If fewer than
      :yml:item:`no_states` states have converged in the last dressing
      iteration, niedoida ends as described there.

   .. yml:item:: dress_double:[j, b] or [i, a, j, b] or a list of these

      Only with :yml:item:`dress_method` *linear*: the doubly excited
      configurations. *[j, b]* is :math:`j^2 \to b^2`, two electrons moved from
      the occupied orbital :math:`j` to the virtual orbital :math:`b`, and
      *[i, a, j, b]* is :math:`i \to a, j \to b`; the orbitals are numbered from
      1. For several configurations give a list, for example

      .. code-block:: yaml

         dress_double: [[8, 9], [8, 9, 7, 9]]

      By default there is one, that of two electrons moved from the highest
      occupied to the lowest unoccupied orbital.

      * A state mixes only with configurations of its own symmetry.
        :math:`j^2 \to b^2` of non-degenerate orbitals is totally symmetric, so
        states of other symmetries need :math:`i \to a, j \to b` with
        :math:`i \neq j` or :math:`a \neq b`.
      * If all four orbitals are different, the configuration has two singlets,
        that of two singlet excitations and that of two triplet ones. Both are
        taken into account, with the same energy; the log marks the
        coefficients of the second one with *(T)*.
      * The configurations are not coupled with one another.
      * Choose only those that matter for the states of interest. Every
        configuration lowers the states below it, while nothing lowers the
        ground state, so many of them make the energies of the states with a
        small part of double excitations too low;
        :yml:item:`dress_subtraction` removes most of this error.

   .. yml:item:: dress_subtraction:logical_value

      Only with :yml:item:`dress_method` *linear*: if *true*,
      :math:`\sum_D H_D H_D^T / E_D`, where :math:`H_D` is the column of
      :math:`H` for the configuration :math:`D`, is added to :math:`A`, so that
      the configurations change nothing at zero frequency, where the adiabatic
      kernel should already be right. This is the subtraction method of second
      RPA. Default is *false*.

      * If the reference is stable, the energies of *type* *rpa* are real. That
        does not make them accurate if :math:`E_D` is much too low.
      * All the energies are higher than without the subtraction, or the same:
        the dressing lowers them less.
      * The static polarizability of *type* *rpa* is that without dressing. The
        sum of the oscillator strengths is larger than without dressing if the
        couplings have a component along the transition dipoles of the single
        excitations; in molecules with an inversion centre they have none.

Geometry optimization
^^^^^^^^^^^^^^^^^^^^^

.. yml:section:: geometry_optimization:

   This section specifies parameters controlling the geometry optimization
   process, which :yml:item:`run_type` *geometry_optimization* turns on. The
   energy is minimized with the L-BFGS method of
   `DL-FIND <https://chemshell.org/dl-find/>`_ :cite:`kastner2009:dl-find`,
   with an energy-based trust radius. It ends when the forces, the last step
   and the last change of the energy are small enough, see
   :yml:item:`gradient_tolerance`.

   The analytic gradient needs an RHF or a UHF reference (with DFT, RKS or
   UKS); an ROHF reference, whose energy in the Longuet-Higgins and Pople
   approximation is not stationary in all orbital rotations, is rejected. So
   are :yml:item:`scf.occupations` *maximum_overlap*,
   :yml:item:`external_charges` and :yml:item:`external_electric_field`.
   Basis sets with f or higher functions, such as *cc-pvtz*, stop the
   optimization with an error; :ref:`basis-sets` lists those without them.

   After the optimization niedoida does a single-point calculation at the
   optimized geometry, with the properties, the excited states and the MP2 or
   coupled-cluster energies the input asks for. The coordinates in the log are in
   bohr.

   The forces are those of the SCF energy, or of the energy of the excited state
   chosen with :yml:item:`state_of_interest`, with the :yml:item:`dispersion`
   correction if the input asks for it. The following does not change the
   geometry:

   * The MP2 correlation energy, also that of double hybrids, is left out of
     the forces. It is only added to the energy at the optimized geometry,
     without a warning.
   * :yml:item:`threshold_linear_independence` is ignored in the whole run,
     the final single-point calculation included, without a warning.

   The density of one component of a degenerate excited state, or of an open
   shell with a partly filled degenerate level, has a lower symmetry than the
   molecule. The log then has a warning, and the forces distort the molecule
   (the Jahn-Teller effect). To optimize it without the distortion, give its
   point group as :yml:item:`symmetry_group`: the gradient is then averaged
   over the group.

   .. yml:item:: coords:name

      Coordinates used during the geometry optimization. Possible *name* values
      are:

      * *cartesian* (default) - optimization process performed in Cartesian
        coordinates
      * *delocalized_internal* - optimization process performed in delocalized
        internal coordinates :cite:`baker1996:delocalized_internal_coordinates`.
        For a molecule which is linear or nearly so, with all angles above 150
        degrees, or becomes so during the optimization, they are not enough, and
        niedoida adds the Cartesian coordinates to them. The log then has a
        ``note`` about it

   .. yml:item:: gradient_tolerance:value

      The optimization has converged when the largest component of the gradient
      is below *value*, in hartree/bohr whatever the :yml:section:`units`.
      The other criteria follow from it: the root mean square of the gradient
      has to be below 2/3 *value*, the largest component of the last step below
      4 *value* and its root mean square below 8/3 *value* (in bohr), and the
      last change of the energy below *value*/450 (in hartree). Default is
      *4.5e-4*.

      The default is enough for most molecules, but not for those held together
      only by weak forces, such as the dispersion interaction. Two argon atoms
      (B3LYP-D3, 6-31G*) 4.2 Å apart have forces of 2e-4 hartree/bohr, so the
      optimization ends where it began; with *1e-5* it goes on to the minimum,
      at 3.71 Å.

      A smaller *value* takes more steps: 39 with *1e-5* instead of 14 for the
      water dimer (HF-D3, 6-31G*). The default thresholds of the SCF and the
      default grid are good enough for *1e-5*. With a functional and *1e-6* the
      errors of the grid can keep the optimization from converging; that of
      hydrogen peroxide (B3LYP-D3, 6-31G*) then needs :yml:item:`accuracy` *1e-9*
      and :yml:item:`max_no_radial_points` *200*.

      The symmetry is found again in every step, and a geometry within 1e-3 bohr
      of a more symmetric one is made exactly symmetric. With a *value* below
      the default a step keeps the symmetry of the step before within this
      distance, but gains a higher one only within a distance smaller in
      proportion to *value*, not below 1e-6 bohr.

   .. yml:item:: max_no_steps:value

      Maximum number of energy and gradient evaluations during the
      optimization. Default is *100*. An optimization that has not
      converged after them fails: niedoida writes the last geometry (*last
      coordinates*, in bohr), does no single point there, and ends with
      *termination: abnormal* and exit code 1.

   .. yml:item:: method:name

      Accepted and ignored: the method is always L-BFGS. Possible *name* values
      are *nm* (default) and *lmvm*.

   .. yml:item:: threshold:value

      Accepted and ignored, use :yml:item:`gradient_tolerance`. Default is
      *1e-5*.

Properties
^^^^^^^^^^

.. yml:section:: properties:

   This section specifies which properties of the system should be computed.

   .. yml:section:: population_analyses:

      The population analyses of the electron density to do.

      .. yml:item:: mulliken:logical_value

         Mulliken population analysis
         :cite:`mulliken1955:electronic_population_analysis1,mulliken1955:electronic_population_analysis2,mulliken1955:electronic_population_analysis3,mulliken1955:electronic_population_analysis4`
         (default *true*).

      .. yml:item:: lowdin:logical_value

         Löwdin population analysis :cite:`lowdin1950` (default *true*).

      .. yml:item:: bader:logical_value

         Bader population analysis :cite:`bader1990` (default *false*).

      .. yml:item:: hirshfeld:logical_value

         Accepted and ignored: there is no Hirshfeld population analysis
         (default *false*).

      .. yml:item:: voronoi:logical_value

         Accepted and ignored: there is no Voronoi population analysis
         (default *false*).

   .. yml:section:: bond_order_analyses:

      The bond order analyses to do.

      .. yml:item:: mayer:logical_value

         Mayer bond order analysis
         :cite:`mayer1986:bond_orders_valences,mayer1983:charge_bond_order`
         (default *true*).

      .. yml:item:: gopinathan_jug:logical_value

         Gopinathan-Jug bond order analysis :cite:`Gopinathan1983` (default
         *true*).

      .. yml:item:: nalewajski:logical_value

         Nalewajski-Mrozek bond order analysis
         :cite:`nalewajski1994:modified_valence_indices,nalewajski1996:quantum_chemical_valence,mrozek1998:exploring_bonding_patterns`
         (default *true*).

   .. yml:section:: electric:

      Electric properties. They are computed from the SCF wave function at the
      end of a single-point calculation and printed in atomic units.

      Some properties can be computed in two coordinate frames. The *input
      frame* is the frame of the coordinates given in :yml:item:`atoms`. The
      *standard frame*, in which the calculations are carried out, has its
      origin at the centre of the nuclear charge and its axes in the standard
      orientation found when the symmetry of the molecule is detected (see
      :yml:item:`tol_dist`). With :yml:item:`use_input_coords` the calculation
      is carried out in the input frame, but the properties in the standard
      frame are still those in the frame described here; the section
      ``el-stat-prop`` of the log then starts with ``rotation_to_std_frame``,
      *R*, and ``translation_to_std_frame``, *t* (in bohr), which take a
      position *r* in the input frame to *R* (*r* - *t*).

      After a geometry optimization the properties are those of the optimized
      molecule, and its standard frame is that of the optimized geometry. Without
      :yml:item:`use_input_coords` the log gives the transformation from the
      input frame to it, in the same form, after the optimized coordinates.

      Quadrupole moments are printed both as raw second moments and in
      traceless form.

      .. yml:item:: charge:logical_value

         If *true*, the total charge of the system from the nuclear charges and
         the electron density is calculated. Default is *false*.

      .. yml:item:: dipole_in_std_frame:logical_value

         If *true*, the dipole moment of the system in the standard frame is
         calculated. Default is *false*.

      .. yml:item:: dipole_in_inp_frame:logical_value

         If *true*, the dipole moment of the system in the input frame is
         calculated. Default is *false*.

      .. yml:item:: quadrupole_in_std_frame:logical_value

         If *true*, the quadrupole moment of the system in the standard frame is
         calculated. Default is *false*.

      .. yml:item:: quadrupole_in_inp_frame:logical_value

         If *true*, the quadrupole moment of the system in the input frame is
         calculated. Default is *false*.

      .. yml:item:: atomic_partial_mulliken_charges:logical_value

         If *true*, atomic partial charges from the Mulliken partitioning of the
         electron density are calculated. Default is *false*.

      .. yml:item:: atomic_partial_lowdin_charges:logical_value

         If *true*, atomic partial charges from the Löwdin partitioning of the
         electron density are calculated. Default is *false*.

      .. yml:item:: atomic_partial_mulliken_dipoles_in_std_frame:logical_value

         If *true*, atomic partial dipole moments are calculated, i.e. the
         dipole moments of the atomic parts of the electron density from the
         Mulliken partitioning, each with respect to its own nucleus, with
         components in the standard frame. Default is *false*.

      .. yml:item:: atomic_partial_mulliken_dipoles_in_inp_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_dipoles_in_std_frame`, with
         components in the input frame. Default is *false*.

      .. yml:item:: atomic_partial_lowdin_dipoles_in_std_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_dipoles_in_std_frame`, from the
         Löwdin partitioning. Default is *false*.

      .. yml:item:: atomic_partial_lowdin_dipoles_in_inp_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_dipoles_in_std_frame`, from the
         Löwdin partitioning and with components in the input frame. Default is
         *false*.

      .. yml:item:: atomic_partial_mulliken_quadrupoles_in_std_frame:logical_value

         If *true*, atomic partial quadrupole moments are calculated, i.e. the
         quadrupole moments of the atomic parts of the electron density from the
         Mulliken partitioning, each with respect to its own nucleus, with
         components in the standard frame. Default is *false*.

      .. yml:item:: atomic_partial_mulliken_quadrupoles_in_inp_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_quadrupoles_in_std_frame`, with
         components in the input frame. Default is *false*.

      .. yml:item:: atomic_partial_lowdin_quadrupoles_in_std_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_quadrupoles_in_std_frame`, from
         the Löwdin partitioning. Default is *false*.

      .. yml:item:: atomic_partial_lowdin_quadrupoles_in_inp_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_quadrupoles_in_std_frame`, from
         the Löwdin partitioning and with components in the input frame.
         Default is *false*.

      .. yml:item:: polarizability:logical_value

         If *true*, the static dipole polarizability of the system in the input
         frame is calculated, in two ways: the sum over states (``sos``), i.e.
         over the single excitations with the differences of the orbital
         energies in the denominators, and the coupled-perturbed Hartree-Fock or
         Kohn-Sham method, which includes the response of the electron
         interaction. The second one is not available with meta-GGA
         functionals, range-separated hybrids, functionals with VV10 and
         *rohf* open shells; see :yml:item:`only_sos`. The polarizability with
         a double hybrid leaves out its MP2 part. Default is *false*.

      .. yml:item:: only_sos:logical_value

         If *true*, :yml:item:`polarizability`,
         :yml:item:`atom_atom_10N_mulliken` and :yml:item:`atom_atom_10N_lowdin`
         are calculated only as the sum over states, without the
         coupled-perturbed equations. It takes much less time, and works also
         with meta-GGA functionals, range-separated hybrids, functionals with
         VV10 and *rohf* open shells. Default is *false*.

      .. yml:item:: atom_atom_10N_mulliken:logical_value

         If *true*, the 10\ *N* × 10\ *N* matrix, where *N* is the number of the
         atoms, of the linear response of the atomic charges, dipoles and
         quadrupoles from the Mulliken partitioning to one another's
         perturbations, in the input frame is calculated. Its rows and columns
         are the charges of all the atoms, then the dipoles (*x*, *y*, *z* of
         the first atom, of the second one, ...) and then, in the same way, the
         quadrupoles (*xx*, *xy*, *xz*, *yy*, *yz*, *zz*). As
         :yml:item:`polarizability`, it is calculated both as the sum over
         states and with the coupled-perturbed equations. With
         :yml:item:`pimuel` the matrices are also written to files. Default is
         *false*.

      .. yml:item:: atom_atom_10N_lowdin:logical_value

         As :yml:item:`atom_atom_10N_mulliken`, with the Löwdin partitioning.
         Default is *false*.

      .. yml:item:: mesh_london_homo_lumo_swap:logical_value

         Used only with :yml:item:`mesh_london` in the :yml:section:`output`
         section: if *true*, the highest occupied and the lowest unoccupied
         α orbitals, together with their energies, are swapped before the
         files are written. Default is *false*.

      .. yml:item:: polarizability_DCPHF:logical_value

         Accepted and ignored, like *atom_atom_N_mulliken*,
         *atom_atom_N_lowdin*, *atom_atom_4N_mulliken* and
         *atom_atom_4N_lowdin*. Default is *false*.

      .. yml:item:: hyperpolarizability:logical_value

         Accepted and ignored: the hyperpolarizability is not calculated.
         Default is *false*.

   .. yml:section:: orbital_localization:

      Localization of the orbitals, which is not available yet.

      .. yml:item:: cholesky:logical_value

         Accepted and ignored: the orbitals are not localized. Default is *false*.

   .. yml:section:: spectroscopic:

      Spectroscopic properties, which are not available yet.

      .. yml:item:: ir_frequencies:logical_value

         Accepted and ignored: the vibrational frequencies are not
         calculated. Default is *false*.

   .. yml:item:: max_multipole_moment_order:value

      Accepted and ignored. The dipole and quadrupole moments are
      requested in the :yml:section:`electric` section.

Output
^^^^^^

.. yml:section:: output:

   This section controls how much is written to the log, and the additional files.

   .. yml:item:: output_verbosity:name

      Specifies the amount of information written to the log. Possible
      *name* values, in order of increasing verbosity, are:

      * *terse*
      * *normal* (default)
      * *verbose*
      * *debug*

   .. yml:item:: molden:logical_value

      If *true*, the basis set, the geometry and the molecular orbitals are
      written to ``<input_file>.molden``, in the format of `MOLDEN
      <https://www.theochem.ru.nl/molden/>`_, which many visualization programs
      read, Avogadro among them (see :doc:`avogadro`). Default is *false*.

   The keywords below write matrices and other data to text files, named
   ``<input_file>.<suffix>`` after the input file (see :doc:`running`).
   Unless stated otherwise, the files are in the ``arma_ascii`` format of the
   `Armadillo <https://arma.sourceforge.net/>`_ library: a header line, a line
   with the numbers of rows and columns, and then the matrix row by row.
   Matrices in the basis of atomic orbitals refer to the standard frame (see
   :yml:section:`electric`).

   .. yml:item:: dump_1e_matrices:logical_value

      If *true*, the overlap matrix, the kinetic energy matrix and the matrix of
      the potential of the nuclei, the external charges and the external
      electric field, in the basis of atomic orbitals, are written to
      ``<input_file>.overlap_matrix``, ``<input_file>.kinetic_matrix`` and
      ``<input_file>.external_potential_matrix``. Default is *false*.

   .. yml:item:: dump_external_charges_potential:logical_value

      If *true*, the matrix of the potential of the external charges (see
      :yml:item:`external_charges`) in the basis of atomic orbitals is written
      to ``<input_file>.external_charges_external_potential_matrix``. Default is
      *false*.

   .. yml:item:: dump_uef_potential:logical_value

      If *true*, the matrix of the potential of the uniform external electric
      field (see :yml:item:`external_electric_field`) in the basis of atomic
      orbitals is written to ``<input_file>.uef_external_potential_matrix``.
      Default is *false*.

   .. yml:item:: dump_multipole_matrices:logical_value

      If *true*, the matrices of the dipole (*x*, *y*, *z*) and second moment
      (*xx*, *xy*, *xz*, *yy*, *yz*, *zz*) operators in the basis of atomic
      orbitals are written to ``<input_file>.x``, ``<input_file>.y``, ...,
      ``<input_file>.zz``. Default is *false*.

   .. yml:item:: dump_scf_matrices:logical_value

      If *true*, after the SCF of a single-point calculation the molecular
      orbital coefficients, density matrices, orbital energies, Fock matrices
      and orbital occupations are written, separately for spin α and β, to
      ``<input_file>.alpha.C``, ``<input_file>.alpha.P``,
      ``<input_file>.alpha.E``, ``<input_file>.alpha.F``,
      ``<input_file>.alpha.occ`` and the corresponding ``beta`` files, and the
      numbers of α and β electrons to ``<input_file>.n_electrons``. Default is
      *false*.

   .. yml:item:: pimuel:logical_value

      If *true*, the atomic partial charges, the atomic partial dipole and
      quadrupole moments in the input frame, and the matrices of
      :yml:item:`atom_atom_10N_mulliken` and :yml:item:`atom_atom_10N_lowdin`,
      requested in the :yml:section:`electric` section, are also written to
      ``<input_file>.mulliken.*`` and ``<input_file>.lowdin.*`` files, as plain
      numbers without a header. Default is *false*.

   .. yml:item:: mesh_london:logical_value

      If *true*, after the SCF of a single-point calculation data for external
      programs are written, separately for spin α and β: the occupied-virtual
      blocks of the matrices, in the basis of molecular orbitals, of the dipole
      operator in the input frame and of the operators of the Löwdin atomic
      partial charge, dipole and quadrupole of every atom (files
      ``<input_file>.<operator>.alpha.mo`` and
      ``<input_file>.<operator>.beta.mo``), and the energies of the occupied and
      of the virtual orbitals (``<input_file>.epsilon_occ.alpha``,
      ``<input_file>.epsilon_virt.alpha`` and the corresponding ``beta`` files).
      See also :yml:item:`mesh_london_homo_lumo_swap`. Default is *false*.

   .. yml:item:: binary:logical_value

      Accepted and ignored: no binary output is written. Default is *false*.

Keywords of missing features
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. yml:section:: cdft:

   Accepted and ignored: there is no constrained DFT. The *fragments* section is
   not available either, and an input with it is rejected.
