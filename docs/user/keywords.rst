.. keywords


List of keywords
================

General
^^^^^^^

.. yml:item:: title:name

   Sets the title of the job to *name*.
..   :arg str text: to jest tekst.


.. yml:item:: theory:name

   Sets the theory or exchange-correlation functional to be used. Case and
   everything but letters and digits are ignored in the name of a functional:
   ``m06-2x``, ``M06-2X`` and ``m062x`` are the same. The name does not turn on
   a dispersion correction; see :yml:item:`dispersion` for those of the
   functionals marked [d3]. Possible theories are:

   Wave function and semi-empirical methods

   * *hf* [d3] (default) - Hartree-Fock method
   * *eh* - extended Hückel method

   Local density approximation

   * *slater* [d3] - Slater exchange functional :cite:`slater1951`
   * *svwn* - combination of Slater exchange functional :cite:`slater1951` with the VWN (Vosko, Wilk, and Nusair) correlation functional :cite:`vosko1980:accurate_spin_dependent`

   Generalized gradient approximation (GGA)

   * *becke* - Becke’s 1988 exchange functional :cite:`becke1988:density-functional_exchange-energy_approximation`
   * *slyp* - combination of Slater exchange functional :cite:`slater1951` with the correlation functional of Lee, Yang, and Parr :cite:`lee1988`
   * *blyp* [d3] - combination of Becke’s 1988 exchange functional :cite:`becke1988:density-functional_exchange-energy_approximation` with the correlation functional of Lee, Yang, and Parr (LYP) :cite:`lee1988`
   * *bp86* [d3] - Becke's 1988 exchange functional with Perdew's 1986 correlation functional :cite:`perdew1986`
   * *olyp* [d3] - the OPTX exchange functional of Handy and Cohen :cite:`handy2001` with LYP correlation
   * *pw91* - Perdew and Wang’s 1991 exchange-correlation fuctional :cite:`perdew1991,perdew1992`
   * *mpw91* [d3] - modified Perdew and Wang’s exchange functional :cite:`adamo1998` with pw91 correlation functional :cite:`perdew1991,perdew1992`
   * *mpw91lyp* [d3] -  modified Perdew and Wang’s exchange functional :cite:`adamo1998` with the correlation functional of Lee, Yang, and Parr (LYP) :cite:`lee1988`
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

   * *hfvwn* - HFVWN method, combination of HF exchange with Vosko, Wilk and Nusair correlation functional (VWN) :cite:`vosko1980:accurate_spin_dependent`
   * *b3lyp* [d3] - Becke 3 parameter hybrid functional, combination of Becke’s 1988 exchange functional, VWN functional for local correlation and LYP functional for non-local correlation :cite:`becke1993:density-functional_thermochemistry,stephens1994`
   * *b3lyp5* [d3] - B3LYP functional with the VWN5 functional for local correlation :cite:`becke1993:density-functional_thermochemistry,stephens1994,vosko1980:accurate_spin_dependent`
   * *mb3lyp* - B3LYP functional, as modified by Tognetti :cite:`tognetti2007`
   * *b3pw91* [d3] - Becke 3 parameter hybrid functional with Perdew and Wang’s 1991 functional for non-local correlation (combination of Becke’s 1988 exchange functional, VWN functional for local correlation and Perdew and Wang’s 1991 functional for non-local correlation)
   * *b1lyp* - 25%, 0.75 Becke 1988 exchange and LYP correlation :cite:`adamo1997`
   * *bhandhlyp* [d3] - 50%, half of Becke's 1988 exchange and LYP correlation :cite:`becke1993:half-and-half`
   * *x3lyp* [d3] - 21.8%, Xu and Goddard :cite:`xu2004`
   * *o3lyp* [d3] - 11.61%, B3LYP with OPTX exchange :cite:`cohen2001`
   * *mpw1pw91* [d3] - 25%, mPW91 :cite:`adamo1998`
   * *mpw1k* - 42.8%, mPW91 for barrier heights :cite:`lynch2000`
   * *pbe0* [d3] - The 1996 functional of Perdew, Burke and Ernzerhof, as made into a hybrid by Adamo :cite:`adamo1999`
   * *pbe38* [d3], *revpbe0* [d3] - PBE0 with 37.5% exact exchange; with the exchange of revPBE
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

   Double hybrids, which also contain a fraction of the MP2 correlation; the
   log gives their energy as ``total_mp2_energy``

   * *b2plyp* [d3] - combination of Becke's :cite:`becke1988:density-functional_exchange-energy_approximation` and HF exchange with the correlation functional of Lee, Yang, and Parr (LYP) :cite:`lee1988` and a perturbative second order part (MP2) :cite:`grimme2006`
   * *mpw2plyp* [d3] - combination of modified Perdew and Wang's exchange :cite:`adamo1998`, HF exchange, correlation of Lee, Yang, and Parr :cite:`lee1988` and a perturbative second order part (MP2) :cite:`schwabe2006`
   * *b2gp-plyp* [d3] - 65% exact exchange and 36% MP2 correlation :cite:`karton2008`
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
   functionals nor with VV10, and the coupled-perturbed properties
   (polarizabilities) are available neither with these nor with range-separated
   hybrids.

   With an auxiliary basis set (:yml:item:`aux_basis_set`) the Coulomb part is
   fitted, and the exact exchange of all hybrids is computed exactly.

.. yml:item:: dispersion:name

   Specifies whether to use additional dispersion correction. Possible *name* values are:

   * *none* (default) - no additional dispersion correction
   * *d3* - Grimme's D3 dispersion correction with zero damping
     :cite:`grimme2010,goerigk2017`. It needs parameters fitted for the
     functional, which those marked [d3] in the list of :yml:item:`theory`
     have; with others the calculation stops with an error. ``total_energy``
     includes the correction, as does ``total_mp2_energy`` of a double hybrid;
     ``dispersion_energy`` in the log is the correction itself, in hartree. The
     forces of a geometry optimization do not include it.

.. yml:item:: run_type:name

   Specifies the type of calculation to be done. Possible *name* values are:

   * *single_point* (default) - single point calculations for a given geometry
   * *geometry_optimization* - geometry optimization

.. yml:item:: symmetry_group:name

   The point group to use instead of the symmetry group of the molecule; it
   must be a subgroup of the latter, e.g. ``symmetry_group: Cs`` for water,
   whose group is C2v. The symmetry of the molecule is detected first (see
   :yml:item:`tol_dist`), and a group that is not one of its subgroups stops
   the calculation with an error. The group of the molecule itself changes
   nothing.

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
   ``Kh`` for linear molecules and atoms. With ``use_input_coords: true``,
   only C1 can be given.

.. yml:item:: charge:value

   Total charge of the system. Default *value* is *0*. 

.. yml:item:: multiplicity:value

   The multiplicity of the system. Default *value* is *1*.

.. yml:item:: basis_set:name

   Specifies name of the basis set to be used in calculations. All standard basis sets are
   available. Full list of defined basis sets is specified in the :ref:`basis sets <basis-sets>` section.
   Additional basis sets can be defined by user in a gaussian (g94) or molcas format.

   * *sto-3g* (default)


.. yml:item:: aux_basis_set:name

   Specifies the auxiliary basis set of density fitting in the SCF. If it is not
   specified, no density fitting is performed.

   Only the Coulomb matrix is fitted. The exact exchange of Hartree-Fock and of
   hybrid functionals still comes from the four-centre integrals, so it is the
   functionals without it that become much faster. *df-weigend*, *df-ahlrichs*,
   *df-demon*, *df-dgauss-a1* and *df-dgauss-a2* are meant for fitting the Coulomb
   matrix.

   The geometry optimization of the ground state uses the gradient of the fitted
   energy. What follows the SCF, i.e. excitation energies, MP2 (see
   :yml:item:`posthf_aux_basis_set`) and polarizabilities, takes its orbitals but
   uses exact integrals. Neither geometry optimization of excited states nor
   :yml:section:`coupled_cluster` is available with it.

.. yml:item:: posthf_aux_basis_set:name

   Specifies name of a basis set used during density fitting process during posthf calculations.
   If not specified no density fitting is performed. MP2 with density fitting needs a closed-shell
   *rhf* reference; with a *uhf* one the calculation crashes.

.. .. yml:item:: poisson_basis_set:name

..   Specifies name of a basis set used during MP2 
..   jw + MP2 poisson

.. yml:item:: external_electric_field:[x_value, y_value, z_value]

   Defines values of the external electric field vector, given as a list,
   e.g. ``external_electric_field: [0.004, 0.0, 0.0]``. Default is 0 0 0.

.. yml:item:: external_charges:list

   Specifies a list of external point charges. Each element of the list has
   the form ``x y z q``: the cartesian coordinates of the charge, in the length
   unit set in the :yml:section:`units` section, followed by its value in units
   of the elementary charge. For example::

      external_charges:
        - 2.4  6.0 -1.8  0.8
        - 1.0 -2.0  1.4  0.6

   The potential of the charges enters the one-electron Hamiltonian, and their
   interaction energy with the nuclei, with the external electric field and
   with one another is included in the total energy. The charges are not taken into account when
   the symmetry of the molecule is detected (see :yml:item:`tol_dist`).

.. yml:item:: atoms:list

   Specifies list of atoms and its coordinates. Each element of the list has
   the form ``symbol x y z``: the element symbol (case insensitive) followed by
   the cartesian coordinates in the length unit set in the :yml:section:`units`
   section. The symbol may be preceded by the mass number of an isotope, e.g.
   ``2 H 0.0 0.0 0.0``; the results do not depend on it at present. For more
   information see section :ref:`input <atoms>`.

.. yml:item:: tol_dist:value

   Tolerance used when the point group symmetry of the molecule is detected:
   atomic positions that differ by no more than *value* are treated as the
   same.
   *value* is given in the length unit set in the :yml:section:`units` section.
   The molecule is then moved to the standard frame (see
   :yml:section:`electric`) and its coordinates are symmetrized. Default
   *value* is *5e-3*.


.. yml:section:: units:

   This section controls various units in input and output files.

   .. yml:item:: energy:name

      Specifies energy units. Posible units are:

      * *hartree* (default)
      * *eV*

   .. yml:item:: length:name

      Specifies length (distance) units. Posible units are:

      * *angstrom*
      * *bohr* (default)

   .. yml:item:: storage:name

      Specifies storage units. Posible units are:

      * *byte*
      * *kilobyte*
      * *megabyte* (default)
      * *gigabyte*


.. yml:section:: limits:
    
   This section specifies system resources available during computations.

   .. yml:item:: cpu_time:value

      Maximal CPU time in seconds, default *value* is *604 800* (7 days). 


SCF
^^^

.. yml:section:: scf:

   Section consists of keywords controlling SCF calculations.

   .. yml:item:: method:name

      * *rhf* (default) - restricted Hartree-Fock
      * *rohf* - restricted open-shell Hartree-Fock (Longuet-Higgins and Pople approximation :cite:`longuet-higgins1955:electronic_spectra_aromatic`)
      * *uhf* - unrestricted Hartree-Fock

   .. yml:item:: initial_guess:name

      Specifies the initial guess for the Hartree-Fock wavefunction? 

      * *core_hamiltonian* - initial guess constructed from core hamiltonian
      * *fragments* (default) - initial guess constructed from promolecular fragments

   .. yml:item:: initial_guess_filename:name

      Accepted and not used yet: the initial guess cannot be read from a file.


   .. yml:item:: convergence_accelerator:name

      Specifies whether to use convergence acceleration during the SCF

      * *none* - no convergence acceleration
      * *diis* (default) - use Pulay’s direct inversion in the iterative subspace :cite:`pulay1982`.
   
   .. yml:item:: max_no_iterations:value

      Specifies maximum number of SCF iterations. Default *value* is *50*.
      If the SCF has not converged after them, niedoida does not go on to the
      results and ends with *termination: abnormal* and exit code 1.

   .. yml:item:: energy_threshold:value

      Sets the SCF convergence criterion to energy change lower than a *value*. Default *value* is 1e-6 (0.000001).

   .. yml:item:: density_threshold:value

      Sets the SCF convergence criterion to density? change lower than a *value*. Default *value* is 1e-6 (0.000001).

   .. yml:item:: occupations:name

      Specifies the way to determine orbital occupations during SCF calculations. Valid *names* are:

      * *aufbau* (default) - filling orbitals with respect to Aufbau principle
      * *fermi* - filling orbitals with respect to Fermi-Dirac distribution
      * *maximum_overlap* - filling orbitals most similar to the ones which were occupied in the previous SCF cycle

   .. yml:item:: degeneracy_threshold:value

      Used only when :yml:item:`occupations` is set to *aufbau*. Electrons are distributed equally between
      all orbitals, which energy differs from HOMO by less than *value*. When not set occupations are 
      allways a whole number.
 
   .. yml:item:: smear:value

      Used only when :yml:item:`occupations` is set to *fermi*. 
      Then electrons are distributed with respect to the Fermi-Dirac statistics with :math:`kT=value`. 
      Fermi level is set to :math:`(E_{HOMO} + E_{LUMO})/2`. The default *value* is *0.001*.

   .. yml:item:: symmetry:name

      Whether the SCF uses the point-group symmetry of the molecule. Valid
      *names* are:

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
        (``symmetry:`` in the output). A closed-shell molecule, or an open
        shell without a partly filled degenerate level, keeps the whole
        group in every iteration. In O2+, whose pi* level holds one
        electron, the densities have only the symmetry of the subgroup. For
        a molecule whose point group is abelian, *full* is the same as
        *abelian*.

      With *abelian* or *full* the orbitals keep the symmetry of the
      subgroup, so a solution of lower
      symmetry, such as a symmetry-broken UHF state, cannot be reached; use
      *none* for it. When an orbital level of the point group is partly
      filled, the orbitals occupied are the components of the level that
      come first in the blocks. Symmetry is not used, and a note in the
      output says why, when the molecule is kept in the input frame
      (``use_input_coords: true``), when external charges or a uniform
      electric field are present, or when the subgroup has no operation
      besides the identity (C3, for instance).

   .. yml:item:: shift_1:value
      
      This keyword controlls level shifting. *value* is a positive number. In RHF calculations
      sets a gap size between virtual and occupied orbitals, in ROHF between single-occupied
      and double-occupied orbitals and in UHF between virtual and occupied orbitals for spin α. 

   .. yml:item:: shift_2:value

      Used only during UHF calculations. Sets a gap size between virtual and occupied orbitals for spin β. 

   .. yml:item:: threshold_linear_independence:value

      Threshold for elimination of (quasi)linear dependence from the basis set. Default *value* is *0*.

   .. yml:item:: incremental:logical_value

      If *true*, the two-electron part of the Fock matrix is built
      incrementally, from the change of the density matrix since the previous
      iteration, whenever that change is small. A full build is done
      periodically, and convergence is always confirmed with a full build.
      An incremental build leaves out the terms below the integral
      threshold, and near convergence these add up to errors of the energy
      of about 1e-9 to 1e-8 hartree, so once the largest change of the
      density matrix is below ten times ``density_threshold`` all the
      remaining builds are full.
      Default *logical_value* is *true*.

.. .. yml:section:: cdft:

   .. yml:item:: population_type:name

      lowdin
      becke

   .. yml:item:: atomic_weights_alpha:

   .. yml:item:: atomic_weights_beta:

   .. yml:item:: constrained_value:

   .. yml:item:: initial_multiplier:

Geometry optimization
^^^^^^^^^^^^^^^^^^^^^



.. yml:section:: geometry_optimization:

   This section specifies parameters controlling the geometry optimization
   process.  The energy is minimized with the L-BFGS method of
   `DL-FIND <https://chemshell.org/dl-find/>`_ :cite:`kastner2009:dl-find`,
   with an energy-based trust radius.  The optimization has converged when
   the largest component of the gradient is below 4.5e-4 hartree/bohr and
   the gradient, the step and the energy change meet the criteria DL-FIND
   derives from it.
   The analytic gradient needs an RHF or a UHF reference (with DFT, RKS or
   UKS); an ROHF reference, whose energy in the Longuet-Higgins and Pople
   approximation is not stationary in all orbital rotations, is rejected.

   .. yml:item:: method:name

      Accepted for compatibility and ignored: the method is always L-BFGS.
      Valid *name* values are *nm* and *lmvm*.

   .. yml:item:: coords:name

      Coordinates used during the geometry optimization. Valid *name* values are:

      * *cartesian* (default) - optimization process performed in cartesian coordinates
      * *delocalized_internal* - optimization process performed in delocalized internal coordinates :cite:`baker1996:delocalized_internal_coordinates`

   .. yml:item:: threshold:value

      Accepted and not used yet. Default *value* is *1e-5*.

   .. yml:item:: max_no_steps:value

      Maximal number of energy and gradient evaluations during the
      optimization. Default *value* is *100*. An optimization that has not
      converged after them fails: niedoida writes the last geometry (*last
      coordinates*, in bohr), does no single point there, and ends with
      *termination: abnormal* and exit code 1.


Integration params
^^^^^^^^^^^^^^^^^^

.. yml:section:: integration_params:

   Set of integration parameters.

   .. yml:item:: engine:name

      Accepted and ignored: the integrals are computed in the same way with
      both. Valid *name* values are *naive* and *os1* (default).

   .. yml:item:: threshold:value

      Maximum value of integration error. Default *value* is *1e-12*.

   .. yml:item:: cache_size:value
     
      Memory for two-electron integrals, in the storage units of the
      ``units`` section (megabytes by default). The integrals are kept as
      they are computed, as long as they fit, and used again in the later
      SCF iterations, by the default MP2 method and by the excited states;
      the log gives the fraction found in the memory (``integral cache hit
      ratio``). Default *value* is *256*, in the same units. In megabytes
      this holds the integrals of benzene with cc-pVDZ; a larger molecule
      gains from more.

      This is a limit: a small molecule takes less. Every MPI process has a
      cache of this size for its share of the integrals, and the
      range-separated hybrids have another one, for the integrals of their
      exact exchange. The memory of a geometry is freed before the next one
      of a geometry optimization.

   .. yml:item:: aux_cache_size:value

      The same for the three-centre integrals of density fitting, which have
      a cache of their own. Default *value* is *256*.

   .. yml:item:: storage:name
 
      Accepted and ignored: the integrals are never stored on a disk, and
      *cache_size* and *aux_cache_size* set how many are kept in memory. Valid
      *name* values are *none* (default), *local*, *shared* and *in_core*.

Møller-Plesset
^^^^^^^^^^^^^^

.. yml:section:: moller_plesset:
   
   In this sections parameters controlling Møller-Plesset method are specified.

   The reference should be a closed-shell *rhf* or a *uhf* one. An *rohf*
   reference is accepted, but the unpaired electrons are then counted as pairs
   and the MP2 energy is wrong.

   .. yml:item:: order:logical_value

      Sets an order of perturbation to a *logical_value*. The default *logical_value* is *0* (no perturbation analysis). At the moment only *0* and *2* are valid options.

   .. yml:item:: dipole_moment:logical_value

      Accepted and not used yet: the MP2 dipole moment is not calculated.
      Default *logical_value* is *false*.

   .. yml:item:: degeneracy_corrected:logical_value

      If *true* then DCPT2 (near-degeneracy corrected second-order perturbation theory) energy expression 
      is applied instead of standard MP2 expression :cite:`assfeld1995`. The default *logical_value* is *false* meaning standard MP2 expression.
      Ignored with a *uhf* reference.

   .. yml:item:: memory_pool:value

      Maximal amount of memory to be used (in MB). Default *value* is *256*.

   .. yml:item:: no_frozen:value

      Specifies number of frozen molecular orbitals (removed from correlation window). Default *value* is *0*.
 
   .. yml:item:: no_deleted:value

      Number of omitted virtual orbitals. Default value is *0*.

   .. yml:item:: no_frozen_beta:value

      Number of frozen beta manifold occupied orbitals (relevant only for unrestricted case). Default *value* is *0*.

   .. yml:item:: no_deleted_beta:value

      Number of omitted beta virtual orbitals (relevant only for unrestricted case). Default value is *0*.

   .. yml:item:: type:name
      
      Sets the implementation of MP2 without density fitting for an *rhf*
      reference. Valid *name* values are:

      * *conventional* - reference, but very slow implementation of conventional MP2
      * *imp* - quite efficient implementation of conventional MP2
      * *minmem* - most efficient implementation of conventional MP2
      * *sec_imp* (default) - slow, but the least memory-demanding implementation of conventional MP2

      Ignored with density fitting (:yml:item:`posthf_aux_basis_set`) and
      with a *uhf* reference, which have one implementation each.

      Laplace-transformed MP2 is not available. Its types *laplace_mo*,
      *laplace_ao* and *laplace_ao_ls* are still accepted: with density
      fitting they are ignored like the others, so the result is that of the
      usual density-fitted MP2, and without it the calculation crashes.

   .. yml:item:: quadrature_type:name

      Accepted and ignored: meant for Laplace-transformed MP2, which is not
      available. Valid *name* values are *fitted_simple*,
      *fitted_normalized*, *em_static* (default), *em_simple* and
      *em_normalized*.

   .. yml:item:: no_points:value

      Accepted and ignored: the number of quadrature points in
      Laplace-transformed MP2, which is not available. Default *value* is
      *10*.

   .. yml:item:: eps:value

      Cutoff for prescreening small contributions. Default *value* is *1e-8*.

Coupled cluster
^^^^^^^^^^^^^^^

.. yml:section:: coupled_cluster:

   This section requests a coupled-cluster calculation after the SCF:
   closed-shell CCSD, optionally with the perturbative triples correction
   (CCSD(T)). The reference must be a canonical closed-shell Hartree-Fock
   determinant (*theory* *hf*, *scf* *method* *rhf*, *multiplicity* *1*,
   without *aux_basis_set*), and only single-point runs are supported.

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

   The log's ``coupled cluster`` section gives the MP2 correlation energy
   of the first-order amplitudes (``mp2_energy_correction``, with the same
   frozen and deleted orbitals), the CCSD iterations, ``ccsd converged``,
   ``ccsd_energy_correction`` and ``total_ccsd_energy``, the T1 diagnostic
   and the largest amplitudes, and for CCSD(T)
   ``triples_energy_correction`` and ``total_ccsd(t)_energy``. The AO
   integrals are screened with *threshold* of the
   :yml:section:`integration_params` section.

   .. yml:item:: method:name

      The coupled-cluster method. Possible *name* values are:

      * *none* (default) - no coupled-cluster calculation
      * *ccsd* - coupled cluster with single and double excitations
      * *ccsd(t)* - CCSD with the perturbative triples correction of
        Raghavachari et al.

   .. yml:item:: no_frozen:value

      Number of lowest occupied orbitals left out of the correlation
      treatment (frozen core). Default *value* is *0*.

   .. yml:item:: no_deleted:value

      Number of highest virtual orbitals left out of the correlation
      treatment. Default *value* is *0*.

   .. yml:item:: max_no_iterations:value

      Maximal number of CCSD iterations. Default *value* is *100*. If the
      equations do not converge, no CCSD or CCSD(T) energy is reported, and
      niedoida ends with *termination: abnormal* and exit code 1.

   .. yml:item:: energy_threshold:value

      The CCSD equations count as converged when the correlation energy
      changes by less than *value* between iterations and the amplitudes by
      less than :yml:item:`amplitude_threshold`. Default *value* is *1e-8*.

   .. yml:item:: amplitude_threshold:value

      Convergence threshold for the norm of the change of the singles and
      doubles amplitudes in one iteration. Default *value* is *1e-7*.

   .. yml:item:: diis_size:value

      Number of amplitude vectors kept for the DIIS extrapolation. Default
      *value* is *8*; *0* or *1* switches DIIS off.

Excited states
^^^^^^^^^^^^^^

.. yml:section:: td:

   This section decribes parameters controlling time dependent calculations.

   .. yml:item:: type:name

      Type of time dependent calculations. Without it no excited states are
      calculated. Possible *name* values are:

      * *tda* - Tamm-Dancoff approximation (in HF calculations results in CIS method)
      * *rpa* - random phase approximation, i.e. full linear response
        (Casida's equations): TDDFT, or time-dependent Hartree-Fock (TDHF)
        in HF calculations. Dressing with iterations
        (:yml:item:`max_no_dressing_iterations`) needs *tda*, that of
        :yml:item:`dress_method` *linear* works with both. If the
        reference is unstable (A + B or A - B not positive definite) the RPA
        has no real excitation energies and the calculation stops with an
        error.

      Excited states need an *rhf* reference with multiplicity *1* or a
      *uhf* reference (UHF or UKS) of any multiplicity; *rohf* is not
      supported. With a *uhf* reference the states are not spin-adapted:
      one set of states of mixed spin is computed (a closed-shell *uhf*
      reference gives its singlets and the :math:`M_S = 0` components of
      its triplets together), :yml:item:`multiplicity` is ignored, the
      output reports :math:`\langle S^2 \rangle` of every state and
      lists the alpha and beta amplitudes separately, and dressing is not
      available.

   .. yml:item:: multiplicity:value

      If *value* is set to *1* performs calculations only for singlets, *2* results in calculation only for triplets, *3* results
      in calculations for singlets and triplets.
      Default *value* is *3*. Ignored with a *uhf* reference.


   .. yml:item:: no_frozen:value

      Number of frozen (core) orbitals. Default *value* is *0*.

   .. yml:item:: no_deleted:value

      Number of omitted virtual orbitals. Default *value* is *0*.

   .. yml:item:: no_states:value

      Requested number of states. Default *value* is *3*.

   .. yml:item:: no_roots:value

      Dimension of Davidson diagonalization subspace. Default *value* is :math:`2 \cdot`:yml:item:`no_states`. 

   .. yml:item:: no_iterations:value

      Maximum number of Davidson diagonalization iterations. Default *value* is *50*.
      If fewer than :yml:item:`no_states` states have converged after them,
      the output has only those which have, and niedoida ends with
      *termination: abnormal*, the number of the states that converged, and
      exit code 1. If both singlets and triplets are requested, it computes
      both before that. If some of the undressed singlets are missing, there
      is no dressing.

   .. yml:item:: diagonalization_threshold:value

      Davidson diagonalization threshold: a state is converged when the norm
      of its residual vector is below *value*. For *rpa* the residual is
      :math:`\sqrt{(|R_+|^2 + |R_-|^2)/2}` with
      :math:`R_\pm = (A \pm B)(X \pm Y) - \omega (X \mp Y)`, which is the
      TDA residual when *B* vanishes. Default *value* is *1e-4* (Hartree).
      The deprecated spelling *dress_davidson_threshold* is still accepted;
      despite its name it sets this threshold, not that of the dressing
      iterations (see :yml:item:`dress_diagonalization_threshold`).

   .. yml:item:: integral_threshold:value

      Maximum value of integration error. Default *value* is *1e-10*.

   .. yml:item:: dress_method:name

      How the singlet states are coupled with a doubly excited configuration :math:`D`,
      :math:`j^2 \to b^2`, whose energy :math:`E_D` is given by :yml:item:`dress_double_energies`:

      * *iterative* (default) - only for CIS and TDA (*type* *tda*); one chosen state is made self-consistent with the frequency-dependent term of the
        configuration, see :yml:item:`max_no_dressing_iterations`. Without iterations, the default, there is no dressing.
      * *linear* - the configuration is one more row and column of the matrix :math:`A`, that of CIS or TDA,

        .. math:: \begin{pmatrix} A & H \\ H^T & E_D \end{pmatrix},

        where the elements of :math:`H` are the couplings of the configuration with all the single excitations. One
        diagonalization gives all the states, each consistent with its own energy, and one state more than there are
        single excitations. The state on which the iterations converge is one of them. The configuration is that of
        the highest occupied and the lowest unoccupied orbital, or :yml:item:`dress_double`.

        In full linear response, TDDFT or TDHF (*type* *rpa*), :math:`A` is extended in the same way and :math:`B` is not, as in
        second RPA. This keeps the sum of the oscillator strengths. The energies can become imaginary if :math:`E_D` is low and
        the couplings are large; the calculation stops then. Those of *type* *tda* are always real, and
        :yml:item:`dress_subtraction` makes those of *rpa* real too.

      With *linear* the keywords :yml:item:`max_no_dressing_iterations`, :yml:item:`max_no_davidson_dressing_iterations`,
      :yml:item:`dress_diagonalization_threshold`, :yml:item:`dress_delta_energy` and :yml:item:`dress_state` have no
      effect; :yml:item:`no_iterations` and :yml:item:`diagonalization_threshold` control the diagonalization.
      The :yml:item:`no_states` lowest states are printed, so a state made mostly of the configuration can replace one made of
      single excitations, or lie above them. The log gives *double excitation weights*, the weight of the configuration in each
      state, and its amplitudes above 0.05 (*double excitation coefficients*). The squares of the coefficients of the single
      excitations (for *rpa*, less those of the deexcitation coefficients) add up to the rest. With *rpa* the weight of the
      configuration is reduced in the same way, and can be slightly negative. The method for *tda* is due to
      Taylor and Maitra, `arXiv:2611.33377 <https://arxiv.org/abs/2611.33377>`_. For full linear response they propose another
      form, with the configuration in :math:`A + B` only.

      If :math:`j` or :math:`b` is one of several degenerate orbitals, the configuration does not have the symmetry of the
      molecule, and the results depend on the choice of the orbitals; the log has a warning then.

   .. yml:item:: dress_double:[j, b]

      Only with :yml:item:`dress_method` *linear*: the numbers, from 1, of the occupied orbital :math:`j` and the virtual orbital
      :math:`b` of the doubly excited configuration :math:`j^2 \to b^2`. By default they are the highest occupied and the lowest
      unoccupied orbital.

   .. yml:item:: dress_subtraction:flag

      Only with :yml:item:`dress_method` *linear*: if *true*, :math:`H H^T / E_D` is added to :math:`A`, so that the configuration
      changes nothing at zero frequency, where the adiabatic kernel should already be right. This is the subtraction method of
      second RPA. Default *flag* is *false*.

      * If the reference is stable, the energies of *type* *rpa* are real. That does not make them accurate if :math:`E_D` is much
        too low.
      * All the energies are higher than without the subtraction, or the same: the dressing lowers them less.
      * The static polarizability of *type* *rpa* is that without dressing. The sum of the oscillator strengths is larger than
        without dressing if the couplings have a component along the transition dipoles of the single excitations; in molecules
        with an inversion centre they have none.

   .. yml:item:: dress_diagonalization_threshold:value

      Davidson diagonalization threshold during dressing iterations. Default *value* is *1e-3* (Hartree).

   .. yml:item:: dress_delta_energy:value

      Energy window to scan for doubly excited configurations suitable for dressing. Default *value* is *0.2* (Hartree). 
      Only the configurations :math:`j^2 \to b^2` are considered; :yml:item:`dress_double_energies` chooses their
      energies.

   .. yml:item:: dress_double_energies:name

      Energy of the doubly excited configuration :math:`j^2 \to b^2` used in dressing:

      * *orbital* (default) - from the orbital energies, :math:`2(\varepsilon_b - \varepsilon_j)`. It depends strongly
        on the amount of exact exchange in the functional.
      * *excitation* - :math:`2\Omega_{jb}`, where :math:`\Omega_{jb}` is the energy, before dressing, of the calculated
        singlet state in which the single excitation :math:`j \to b` has its largest weight. A configuration whose
        single excitation is not among the calculated states (they hold less than half of it) is left out, so
        :yml:item:`no_states` must be large enough to include the states made of the relevant single excitations. With
        hybrid functionals these energies can be higher than the orbital ones; if the log lists no
        *found double excitation* or tells *no state to dress*, increase :yml:item:`dress_delta_energy`. With
        :yml:item:`dress_method` *linear* the calculation stops if the single excitation of the configuration is not among
        the calculated states, and the log has a warning if its largest weight in one state is below 0.8, as the energy is
        then uncertain.

   .. yml:item:: max_no_dressing_iterations:value

      Maximum number of dressing iterations of :yml:item:`dress_method` *iterative*. *0* means that dressing is disabled.
      Default *value* is *0*.

      Dressing (singlets, *type* *tda*) couples one excited state, see :yml:item:`dress_state`, with one doubly excited
      configuration :math:`D`: the term :math:`H_{qD} H_{Dq'} / (\omega - E_D)` is added to the matrix of CIS or TDA,
      where :math:`q` and :math:`q'` run over all single excitations and :math:`\omega` is the energy of the state in
      the previous iteration. The iterations stop when no energy changes by more than 1e-4 Hartree; near a degeneracy of the state
      and the configuration it can take tens of iterations. If *value* iterations are not enough, the output has the states
      of the last one, whose energies are not self-consistent, and niedoida ends with *termination: abnormal* and exit
      code 1. The log tells whether the dressing converged (*dressing converged*), which state is dressed (*dressed state*) and the *weight of
      the double excitation* in it. The coefficients of the state are normalized to 1 without the configuration, its
      transition dipole moment and oscillator strength take the weight into account. The term belongs to the dressed
      state: it also shifts the other states of the same symmetry, but their energies are not self-consistent.

   .. yml:item:: max_no_davidson_dressing_iterations:value

      Maximum number of Davidson diagonalization iterations during dressing iteration. Default *value* is the same as actual *value* of :yml:item:`no_iterations`.
      If fewer than :yml:item:`no_states` states have converged in the last dressing iteration, niedoida ends as described there.

   .. yml:item:: dress_state:value

      Number of the state to dress. Only states having non-negligible admixture of doubly excited configuration are counted:
      those for which the matrix element of the Hamiltonian between the state and a configuration within
      :yml:item:`dress_delta_energy` is above 1e-3 Hartree.
      The state is dressed with the nearest configuration it interacts with.
      Default *value* is *1* (dress the lowest state interacting with doubly excited configuration).

   .. yml:item:: state_of_interest:value

      Used only in excited-state geometry optimizations, i.e. when
      :yml:item:`run_type` is *geometry_optimization* and *type* in this
      section is set. *value* is the index of the excited state whose
      energy is minimized, counted from *0* (the lowest excited state).
      Singlet states are used if *multiplicity* in this section includes
      singlets, triplet states otherwise, and the states are computed with
      the *type* of this section: CIS or TDA (*tda*), TDHF or TDDFT
      (*rpa*). At every step of the optimization the state is followed by
      the overlap of its excitation amplitudes with those of the previous
      step. Default *value* is *0*.

      The analytic gradient of the excited state comes from the Lagrangian
      of Furche and Ahlrichs :cite:`furche2002:td_gradients`, with the
      relaxed density from a Z-vector equation. It needs an *rhf*
      reference, :yml:item:`no_frozen` and :yml:item:`no_deleted` *0* and
      no dressing; with DFT, only singlet states can be optimized. The
      exchange-correlation terms are integrated point by point on the
      grid; the third derivatives of the functional they need are central
      differences of its second derivatives in the density and its gradient
      at each point. Like the ground-state DFT gradient, the gradient lacks
      the derivatives of the grid weights.

Properties
^^^^^^^^^^

.. yml:section:: properties:

   This section specifies which additional properties of analysed system should be computed.

   .. yml:item:: max_multipole_moment_order:value

      Accepted and not used yet. The dipole and quadrupole moments are
      requested in the :yml:section:`electric` section.

   .. yml:section:: population_analyses:

      Set of parameters controlling population analyses. 

      .. yml:item:: mulliken:logical_value

         Mulliken population analysis :cite:`mulliken1955:electronic_population_analysis1`
         :cite:`mulliken1955:electronic_population_analysis2` :cite:`mulliken1955:electronic_population_analysis3` 
         :cite:`mulliken1955:electronic_population_analysis4` (default *logical_value* is *true*)
   
      .. yml:item:: lowdin:logical_value

         Löwdin population analysis (default *logical_value* is *true*).

      .. yml:item:: hirshfeld:logical_value

         Accepted and not used yet: there is no Hirshfeld population analysis
         (default *logical_value* is *false*).

      .. yml:item:: voronoi:logical_value

         Accepted and not used yet: there is no Voronoi population analysis
         (default *logical_value* is *false*).

      .. yml:item:: bader:logical_value

         Bader population analysis (default *logical_value* is *false*).


   .. yml:section:: bond_order_analyses:

      Set of parameters controlling bond order analyses. 

      .. yml:item:: mayer:logical_value

         Mayer bond order analysis :cite:`mayer1986:bond_orders_valences` 
         :cite:`mayer1983:charge_bond_order` (default *logical_value* is *true*).

      .. yml:item:: gopinathan_jug:logical_value

         Gopinathan-Jug bond order analysis :cite:`Gopinathan1983` (default *logical_value* is *true*).

      .. yml:item:: nalewajski:logical_value

         Nalewajski-Mrozek bond order analysis :cite:`nalewajski1994:modified_valence_indices`
         :cite:`nalewajski1996:quantum_chemical_valence`  :cite:`mrozek1998:exploring_bonding_patterns` (default *logical_value* is *true*).


   .. yml:section:: orbital_localization:

      .. yml:item:: cholesky:logical_value

         Accepted and not used yet: the orbitals are not localized. Default *logical_value* is *false*.

   .. yml:section:: electric

      Set of parameters controlling electric properties. They are computed
      from the SCF wave function at the end of a single-point calculation and
      printed in atomic units.

      Some properties can be computed in two coordinate frames. The *input
      frame* is the frame of the coordinates given in :yml:item:`atoms`. The
      *standard frame*, in which the calculations are carried out, has its
      origin at the centre of the nuclear charge and its axes in the standard
      orientation found when the symmetry of the molecule is detected (see
      :yml:item:`tol_dist`). Quadrupole moments are printed both as raw second
      moments and in traceless form.

      .. yml:item:: charge:logical_value

         If enabled calculate the total charge of the system from the nuclear
         charges and the electron density. Default *logical_value* is *false*.

      .. yml:item:: dipole_in_std_frame:logical_value

         If enabled calculate the dipole moment of the system in the standard
         frame. Default *logical_value* is *false*.

      .. yml:item:: dipole_in_inp_frame:logical_value

         If enabled calculate the dipole moment of the system in the input
         frame. Default *logical_value* is *false*.

      .. yml:item:: quadrupole_in_std_frame:logical_value

         If enabled calculate the quadrupole moment of the system in the
         standard frame. Default *logical_value* is *false*.

      .. yml:item:: quadrupole_in_inp_frame:logical_value

         If enabled calculate the quadrupole moment of the system in the input
         frame. Default *logical_value* is *false*.

      .. yml:item:: atomic_partial_mulliken_charges:logical_value

         If enabled calculate atomic partial charges from the Mulliken
         partitioning of the electron density. Default *logical_value* is
         *false*.

      .. yml:item:: atomic_partial_lowdin_charges:logical_value

         If enabled calculate atomic partial charges from the Löwdin
         partitioning of the electron density. Default *logical_value* is
         *false*.

      .. yml:item:: atomic_partial_mulliken_dipoles_in_std_frame:logical_value

         If enabled calculate atomic partial dipole moments, i.e. the dipole
         moments of the atomic parts of the electron density from the Mulliken
         partitioning, each with respect to its own nucleus, with components in
         the standard frame. Default *logical_value* is *false*.

      .. yml:item:: atomic_partial_mulliken_dipoles_in_inp_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_dipoles_in_std_frame`, with
         components in the input frame. Default *logical_value* is *false*.

      .. yml:item:: atomic_partial_lowdin_dipoles_in_std_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_dipoles_in_std_frame`, from the
         Löwdin partitioning. Default *logical_value* is *false*.

      .. yml:item:: atomic_partial_lowdin_dipoles_in_inp_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_dipoles_in_std_frame`, from the
         Löwdin partitioning and with components in the input frame. Default
         *logical_value* is *false*.

      .. yml:item:: atomic_partial_mulliken_quadrupoles_in_std_frame:logical_value

         If enabled calculate atomic partial quadrupole moments, i.e. the
         quadrupole moments of the atomic parts of the electron density from
         the Mulliken partitioning, each with respect to its own nucleus, with
         components in the standard frame. Default *logical_value* is *false*.

      .. yml:item:: atomic_partial_mulliken_quadrupoles_in_inp_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_quadrupoles_in_std_frame`, with
         components in the input frame. Default *logical_value* is *false*.

      .. yml:item:: atomic_partial_lowdin_quadrupoles_in_std_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_quadrupoles_in_std_frame`, from
         the Löwdin partitioning. Default *logical_value* is *false*.

      .. yml:item:: atomic_partial_lowdin_quadrupoles_in_inp_frame:logical_value

         As :yml:item:`atomic_partial_mulliken_quadrupoles_in_std_frame`, from
         the Löwdin partitioning and with components in the input frame.
         Default *logical_value* is *false*.

      .. yml:item:: polarizability:logical_value

         If enabled calculate polarizability of the system. Default *logical_value* is *false*.

      .. .. yml:item:: polarizability_DCPHF:logical_value

         false (default)

      .. yml:item:: hyperpolarizability:logical_value

         Accepted and not used yet: the hyperpolarizability is not calculated. Default *logical_value* is *false*.

      .. yml:item:: mesh_london_homo_lumo_swap:logical_value

         Used only with :yml:item:`mesh_london` in the :yml:section:`output`
         section: if enabled, the highest occupied and the lowest unoccupied
         α orbitals, together with their energies, are swapped before the
         files are written. Default *logical_value* is *false*.

      .. .. yml:item:: atom_atom_N_mulliken:logical_value

         false (default)

      .. .. yml:item:: atom_atom_N_lowdin:logical_value

         false (default)

      .. .. yml:item:: atom_atom_4N_mulliken:logical_value

         false (default)

      .. .. yml:item:: atom_atom_4N_lowdin:logical_value

         false (default)

      .. .. yml:item:: atom_atom_10N_mulliken:logical_value

         false (default)

      .. .. yml:item:: atom_atom_10N_lowdin:logical_value

         false (default)

      .. .. yml:item:: only_sos:logical_value

         false (default)

Output
^^^^^^

.. yml:section:: output:

   In this section additional output format can be specified. 
  
   .. yml:item:: binary:logical_value

      Accepted and not used yet: no binary output is written. Default *logical_value* is *false*.

   .. yml:item:: molden:logical_value

      When *logical_value* is set to *true* output readable by `MOLDEN <http://www.cmbi.ru.nl/molden/>`_ is generated. Default *logical_value* is *false*.

   .. yml:item:: output_verbosity:name

      Specifies the amount of information written to the output. Valid *name*
      values, in order of increasing verbosity, are:

      * *terse*
      * *normal* (default)
      * *verbose*
      * *debug*

   The keywords below write matrices and other data to text files, named
   ``<input_file>.<suffix>`` after the input file (see :doc:`running`).
   Unless stated otherwise, the files are in the ``arma_ascii`` format of the
   `Armadillo <https://arma.sourceforge.net/>`_ library: a header line, a line
   with the numbers of rows and columns, and then the matrix row by row.
   Matrices in the basis of atomic orbitals refer to the standard frame (see
   :yml:section:`electric`).

   .. yml:item:: dump_1e_matrices:logical_value

      If *true*, the overlap matrix, the kinetic energy matrix and the matrix
      of the potential of the nuclei, the external charges and the external
      electric field, in the basis of atomic orbitals, are written to
      ``<input_file>.overlap_matrix``, ``<input_file>.kinetic_matrix`` and
      ``<input_file>.external_potential_matrix``. Default *logical_value* is
      *false*.

   .. yml:item:: dump_external_charges_potential:logical_value

      If *true*, the matrix of the potential of the external charges (see
      :yml:item:`external_charges`) in the basis of atomic orbitals is written
      to ``<input_file>.external_charges_external_potential_matrix``. Default
      *logical_value* is *false*.

   .. yml:item:: dump_uef_potential:logical_value

      If *true*, the matrix of the potential of the uniform external electric
      field (see :yml:item:`external_electric_field`) in the basis of atomic
      orbitals is written to ``<input_file>.uef_external_potential_matrix``.
      Default *logical_value* is *false*.

   .. yml:item:: dump_multipole_matrices:logical_value

      If *true*, the matrices of the dipole (*x*, *y*, *z*) and second moment
      (*xx*, *xy*, *xz*, *yy*, *yz*, *zz*) operators in the basis of atomic
      orbitals are written to ``<input_file>.x``, ``<input_file>.y``, ...,
      ``<input_file>.zz``. Default *logical_value* is *false*.

   .. yml:item:: dump_scf_matrices:logical_value

      If *true*, after the SCF of a single-point calculation the molecular
      orbital coefficients, density matrices, orbital energies, Fock matrices
      and orbital occupations are written, separately for spin α and β, to
      ``<input_file>.alpha.C``, ``<input_file>.alpha.P``,
      ``<input_file>.alpha.E``, ``<input_file>.alpha.F``,
      ``<input_file>.alpha.occ`` and the corresponding ``beta`` files, and the
      numbers of α and β electrons to ``<input_file>.n_electrons``. Default
      *logical_value* is *false*.

   .. yml:item:: pimuel:logical_value

      If *true*, the atomic partial charges, and the atomic partial dipole and
      quadrupole moments in the input frame, requested in the
      :yml:section:`electric` section are also written to
      ``<input_file>.mulliken.*`` and ``<input_file>.lowdin.*`` files, as plain
      numbers without a header. Default *logical_value* is *false*.

   .. yml:item:: mesh_london:logical_value

      If *true*, after the SCF of a single-point calculation data for external
      programs are written, separately for spin α and β: the
      occupied-virtual blocks of the matrices, in the basis of molecular
      orbitals, of the dipole operator in the input frame and of the operators
      of the Löwdin atomic partial charge, dipole and quadrupole of every atom
      (files ``<input_file>.<operator>.alpha.mo`` and
      ``<input_file>.<operator>.beta.mo``), and the energies of the occupied
      and of the virtual orbitals (``<input_file>.epsilon_occ.alpha``,
      ``<input_file>.epsilon_virt.alpha`` and the corresponding ``beta``
      files). See also :yml:item:`mesh_london_homo_lumo_swap`. Default
      *logical_value* is *false*.

Grid
^^^^

.. yml:section:: grid:

   Specifies the integration grid to be used for numerical integrations in DFT.

   .. yml:item:: type:name

      Type of grid to be used during calculations. Valid *name* values are:

      * *simple* - simple grid (radial shells with equal number of angular points)
      * *pruned* - simple grid with fewer angular points near the nuclei: 26 in the core, and a quarter and a half of *max_no_angular_points* farther out
      * *angular_s_adaptive* - adaptive angular grid designed to reproduce S matrix
      * *angular_rho0_adaptive* (default) - adaptive angular grid designed to reproduce density of promolecule
      * *angular_vxc0_adaptive* - adaptive angular grid designed to reproduce exchange-correlation potential of promolecule
      * *full_rho0_adaptive* - full adaptive grid (angular and radial) designed to reproduce density of promolecule

      The *pruned*, *angular_rho0_adaptive* and *angular_vxc0_adaptive* grids
      use at most 26 angular points in the core, within 0.2 bohr of a nucleus
      (0.1 bohr for the d and f elements), where the density is nearly
      spherical. Around the core of the d and f elements, up to 3 bohr, they
      use at least 194 and 302 points, unless *max_no_angular_points* is
      lower: the promolecule is made of spherical atoms and does not show the
      partly filled d and f shells. A single atom gets the *pruned* grid
      instead of one adapted to its promolecule. All types but
      *full_rho0_adaptive* leave out the radial shells that no basis function
      reaches.

   .. yml:item:: angular:name

      Specifies type of angular mapping on grid. Valid *name* values are:

      * *gauss_legendre* - Gauss-Legendre quadrature 
      * *lebedev_laikov* (default) - Lebedev-Laikov quadrature :cite:`lebedev1999`

   .. yml:item:: radial_mapping:name

      The mapping that places the radial shells of the atomic grids: it takes
      the points of a Gauss-Chebyshev quadrature on a finite interval to radii
      between zero and infinity. Every *type* of grid uses it. Valid
      *name* values are:

      * *logm* (default) - :math:`r = \alpha \, \mathrm{artanh}^m x`, or
        :math:`r = \alpha (-\ln x)^m` for He, Li and Be, with :math:`\alpha`
        and :math:`m` optimized for every element up to Ne; the heavier ones
        use those of Ne. H and He get 0.8, and F and the heavier elements 1.1,
        of the number of shells given by :yml:item:`max_no_radial_points`.
      * *koester* - the radial grid of Krack and Köster (J. Chem. Phys. 108,
        3226 (1998)): :math:`r = \log_2 \frac{2}{1 - x}` on the points
        :math:`x` of the transformed Gauss-Chebyshev quadrature of the second
        kind, the same for every element. The shells end closer to the
        nucleus than those of *logm* (at 25 bohr with 75 shells), so very
        diffuse densities need more of them.
      * *treutler* - the mapping M4 of Treutler and Ahlrichs (J. Chem. Phys.
        102, 346 (1995)): :math:`r = \frac{\xi}{\ln 2} (1 + x)^{0.6} \ln
        \frac{2}{1 - x}` on the points :math:`x` of the Gauss-Chebyshev
        quadrature of the second kind, with :math:`\xi` optimized for every
        element: up to Kr by the authors, for the heavier ones the values
        used by PySCF and Psi4.

      With *koester* and *treutler* the elements of the third, fourth, fifth
      and sixth row get 1.1, 1.25, 1.4 and 1.5 of the number of shells given
      by :yml:item:`max_no_radial_points`, and the lighter ones, H and He
      included, just that number. The *full_rho0_adaptive* grid has no such
      factors, for any mapping.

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

   .. yml:item:: accuracy:value

      Minimal accuracy requested during grid adaptation. Default *value* is *1e-7*.
      The adaptive grids give each radial shell the smallest angular grid
      on which the integral of the partitioned promolecular density (or
      overlap, or exchange-correlation energy) over the shell agrees within
      *value* with those on the next smaller and the next larger angular
      grid. The angular grids chosen at the first geometry of a run are
      kept at its later geometries (geometry optimizations, gradients), so
      that the energy changes smoothly with the geometry and the analytic
      gradient is its derivative.

      With *1e-7* the angular grids cost less than 3e-7 hartree with B3LYP,
      but 1e-6 with TPSSh (the formyl radical) and more with functionals of
      the B97 family: 1e-5 with ωB97X-D3 (water) and 4e-6 with B97M-V (the
      formyl radical), of which *1e-8* leaves 2e-6 or less. A few excitation
      energies need *1e-8* too: the lowest one of triplet methylene is up to
      5e-4 eV off with *1e-7*.

   .. yml:item:: max_no_radial_points:value

      Maximal number of radial shells on grid, which the elements get times a
      factor, see :yml:item:`radial_mapping`. Default *value* is *110* with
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

      Maximal number of angular points on a shell, rounded up to the next
      angular grid there is; the log reports it as ``largest angular grid``.
      The Lebedev-Laikov grids have 14, 26, 38, 50, 86, 110, 146, 170, 194,
      302, 350, 434, 590, 770, 974, 1202, 1454, 1730, 2030, 2354, 2702,
      3074, 3470, 3890, 4334, 4802, 5294 or 5810 points, and the
      Gauss-Legendre ones 2 *n*\ :sup:`2` points for *n* from 5 to 119. A
      *value* above the largest of them (5810 and 28322) is an error.

      The *simple* grid has this many points on every shell, the adaptive
      grids at most this many, and the *pruned* grid takes 1/16, 1/4 and 1/2
      of *value*, rounded up in the same way, closer to the nuclei, but at
      most 26 points in the core and enough around d and f elements (see
      *type* above). By default the largest angular grid has 974 points with *lebedev_laikov*
      and 1568 with *gauss_legendre*, and the *pruned* grid takes the smaller
      ones as fractions of 1500 points.

      Points with negligible weights and negligible values of the basis
      functions are left out. The cut-offs follow the number of points of each
      atom, so that what they leave out does not grow with the grid: in
      B3LYP/def2-SVP with the *simple* grid and 400 radial points, the energy
      of HCl is within 5e-9 hartree of that without cut-offs from 974 to 5810
      angular points, and its TDDFT excitation energies are within 1e-9
      hartree.

   .. yml:item:: vv10_max_no_radial_points:value

      Maximal number of radial shells on the second grid, that of the
      non-local correlation VV10 of the functionals *b97m-v*, *wb97x-v* and
      *wb97m-v*. Default *value* is *50*. With it and 194 angular points the
      energies of water, HCl, benzene and the dimers of water and of methane
      (def2-SVP) are within 2e-6 hartree of those with 99 shells of 590
      points. For better energies increase both numbers: with 50 shells of 302
      points that of benzene is 5e-6 hartree off. The time of VV10 grows with the square of the number of points:
      the SCF calculation of C10H22 with def2-SVP takes twice as long with
      ωB97X-V as with ωB97X.

   .. yml:item:: vv10_max_no_angular_points:value

      Maximal number of angular points on a shell of the grid of VV10, as
      :yml:item:`max_no_angular_points`. Default *value* is *194*. The rest of
      the parameters of this grid is that of the main one.

   .. yml:item:: cache_size:value

      Memory for the values of the basis functions on the grid, in the
      storage units of the ``units`` section (megabytes by default). The
      values computed in the first SCF cycle are kept while they fit, and the
      later cycles reuse them; the log gives the fraction reused
      (``ao_cache_hit_ratio``). Default *value* is *64*, which holds a small
      part of them for a molecule of a few dozen atoms. All the values of
      C10H22 with B3LYP/def2-SVP take about 1.7 GB, and with them the grid
      integration of the SCF takes 26% less time and the whole calculation
      14% less; for benzene it is 0.5 GB, 23% and 16%. The grid of VV10 has
      a cache of its own, of the same size.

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
      Default *logical_value* is *true*.

.. .. todo:: co to jest tol_dist (default = 5e-3)

.. .. todo:: czy pola secondary_scf:basis_set oraz scf:mo_transpose_alpha scf:mo_transpose_beta sa uzywane czy nie
