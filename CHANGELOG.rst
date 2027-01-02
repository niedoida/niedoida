Release notes
=============

Version numbers have the form YY.MM.S: the year and the month of the release,
and S, the number of the release within that month, counted from 0.

Unreleased
----------

Excited states beyond TDA: full TDHF and TDDFT, unrestricted references, and
analytic gradients for excited-state geometry optimization. A fix of the
TDA-TDDFT exchange-correlation kernel changes every TDA excitation energy
computed with a functional, and a fix of the built-in GGA functionals changes
diffuse virtual orbitals and the excited states made of them. DFT gradients
include the derivatives of the grid weights. Closed-shell CCSD and CCSD(T)
are new, and so are meta-GGA functionals, range-separated hybrids and
functionals with non-local correlation: ``theory`` has 66 more functionals, from
BP86 to CAM-B3LYP, MN15, ωB97M-V and the r2SCAN double hybrids.

Results that change
~~~~~~~~~~~~~~~~~~~

Results of the calculations below differ from those of 26.12.0. The new values
were checked against PySCF, the libxc back end or finite differences, as
noted.

* **External electric field.** The atoms and the external charges are given in
  the frame of the input, and moved with the molecule to its standard
  orientation, but the field of ``external_electric_field`` was applied
  unrotated, as if it were given in the standard frame, so the energy depended
  on the orientation of the input: for test34, acetaldehyde in a field of
  0.004 au, it was 4e-4 hartree off. The field is now rotated with the
  molecule, and test34 agrees with test33, the same input with
  ``use_input_coords: true``.
* **TDA-TDDFT exchange-correlation kernel.** The beta-beta block of the kernel
  was never computed for a closed-shell density, so the singlet and triplet
  kernels were 1/2 f_aa + f_ab and 1/2 f_aa - f_ab instead of f_aa + f_ab and
  f_aa - f_ab. TDA excitation energies with every functional were wrong in
  all earlier releases (CIS is unaffected), too high in all cases checked: by
  0.15-0.21 eV for water with PBE and B3LYP, and by up to 0.5 eV for the
  divinylbenzene triplets of the test suite. Singlet and triplet energies and
  oscillator strengths now agree with PySCF to 4e-5 eV and 1e-5 (water,
  6-31G, SVWN, PBE and B3LYP) and to 0.1 cm⁻¹ (divinylbenzene, STO-3G,
  B3LYP).
* **Dressed TDA.** The coupling of a single excitation i -> a with the doubly
  excited configuration j,j -> b,b was that of one spin component instead of
  the singlet combination, sqrt(2) times too small, so the dressing was half
  as strong as it should be; the coupling of j -> b itself was left out.
  All earlier releases are affected: the 2 1Ag state of trans-butadiene
  (B3LYP/6-31G), 7.21 eV without dressing, is now at 5.51 eV instead of
  6.26 eV. Also:

  - the single excitations with amplitudes up to 0.05 in the state were not
    coupled with the configuration;
  - with ``no_frozen`` or ``no_deleted`` the couplings were put in the wrong
    elements of the matrix;
  - ``dress_state`` counted the pairs of a state and a configuration, not the
    states;
  - when the dressing moved the state out of the ``no_states`` lowest ones,
    it went on with the energy of an unrelated state;
  - the oscillator strength of the dressed state did not account for the
    weight of the double excitation in it.

  The log gives the dressed state, the weight of the double excitation and
  whether the dressing converged. The converged energies agree to 1e-5
  hartree, and the oscillator strengths to 1e-5, with a reference made of the
  TDA matrix of PySCF and matrix elements between determinants, which were
  checked against full CI.
* **B88 exchange far from the nuclei.** The built-in GGA functionals set their
  derivatives with respect to gamma_aa, gamma_ab and gamma_bb to zero wherever
  that gamma was below machine epsilon, i.e. where the density gradient is
  below 1.5e-8, far from the nuclei. The derivatives do not vanish there, and
  those of B88 exchange grow like 1/\|grad rho\|, so the exchange-correlation
  potential of B88, BLYP, B3LYP, B3LYP5, mB3LYP, B2PLYP and B3PW91 lacked part
  of its slowly decaying tail, and was about 2e-7 relative short of the
  derivative of the XC energy. Diffuse virtual orbitals and the excited states
  made of them were affected: for water with B3LYP/aug-cc-pVDZ, virtual
  orbital energies were too high by up to 1.4e-3 hartree and TDA excitation
  energies by up to 0.03 eV. Total energies and occupied orbital energies
  change by less than 1e-6 hartree. The other GGA functionals had the same
  defect with smaller effects: virtual orbital energies move by up to 4e-6
  hartree with mPW91, 8e-7 with PW91 and 3e-8 with PBE. A gradient now counts
  as zero only below machine epsilon (gamma below its square), and orbital
  and TDA excitation energies agree with those of the libxc back end to all
  printed digits.
* **DFT gradients include the derivatives of the grid weights.** The grid
  points move with their atoms and the Becke/Stratmann-Scuseria-Frisch
  partition weights depend on the positions of all the atoms; the analytic
  gradient now includes both, so it is the exact derivative of the DFT energy
  computed on the grid. It agrees with finite differences to about 1e-7
  hartree/bohr (previously 3e-5 with the default grid and 4e-4 with a coarse
  one) and the forces on the atoms sum to zero. Geometry optimizations end at
  the minimum of the grid energy and, with coarse grids, take fewer steps.
  ``grid: weights_gradient: false`` gives the previous fixed-grid gradient.
* **Grids other than the default.** The ``angular_s_adaptive`` and
  ``angular_vxc0_adaptive`` grids chose the angular grid of every radial
  shell from uninitialized memory: the products of basis functions whose
  integrals they compare were never computed. They now adapt to the overlap
  matrix and the exchange-correlation energy, as documented. With
  ``angular: gauss_legendre`` the points lost basis functions that reach
  them, and with ``max_no_radial_points`` of 12 or less every hydrogen atom
  got no grid points at all. Energies with the default grid do not change;
  those of the regression suite agree to all printed digits.
* **The default grid.** The default (``angular_rho0_adaptive``) grid chose
  the angular grid of each radial shell from a scrambled density: the values
  of the basis functions were copied into the matrix in the wrong order. It
  now integrates the promolecular density it is meant to, takes the
  smallest angular grid that agrees within ``accuracy`` with both the next
  smaller and the next larger one (two consecutive sizes can agree by chance
  before the integral converges), and ``accuracy`` defaults to 1e-7 instead
  of 1e-6. On ten small molecules with B3LYP/def2-SVP the grid has 0.31-0.37
  of the points it had and the SCF takes 0.2-0.75 of the time; the energies
  change by less than 0.3 microhartree (2 microhartree for HCl) and agree as
  well as before with those of much larger grids.
* **DFT energies of transition metal compounds.** The default
  (``angular_rho0_adaptive``) and the ``angular_vxc0_adaptive`` grids adapt
  to the promolecule, whose atoms are spherical, so they did not see the
  partly filled d shells of a molecule and took as few as 26 angular points
  where about 200 are needed. Between 0.1 and 3 bohr from the nuclei of
  the d elements they now take at least 194 points (302 for the f elements,
  untested, as none of the basis sets distributed with niedoida has them).
  With the default grid the B3LYP energies of CuCl2, NiCl2 and Fe(CO)5 were
  939, 908 and 217 microhartree too low with 3-21G and 58, 198 and 299 with
  def2-SVP, compared with 974 angular points on every radial shell, and are
  now within 0.9 microhartree; the largest errors of the 3-21G gradients drop from
  2.6e-5, 2.3e-4 and 2.0e-4 to at most 3e-6 hartree/bohr. The energy of
  AgCl2 changes by 2.5 and that of TiCl4 by 0.5 microhartree. The grids of
  these molecules have 1-5% more points. Molecules without d elements keep
  their grids and energies.
* **Initial guess and grids of transition metal compounds.** The atoms of
  the promolecule, from which the initial guess and the default grid are
  made, were not spherical in the d elements: the electrons of the last
  subshell were spread over the orbitals next in energy, a mixture of 3d and
  4s. The atoms now have whole subshells occupied. H2O, NH3, CH3OH, C10H22,
  NO2, SiH4, H2S, HCl, GeH4, HBr and HI keep their grid points, energies (to
  1e-8 hartree) and numbers of SCF iterations. For CuCl2, NiCl2, AgCl2, TiCl4
  and Fe(CO)5:

  - the number of points of the default grid changes by up to 1% (1.5% for
    NiCl2 with r2SCAN/def2-SVP). The energy changes by up to 0.6 microhartree
    (CuCl2, B3LYP/3-21G) where the SCF ends in the same solution;
  - most SCFs take fewer iterations, such as 15 instead of 56 for CuCl2 with
    B3LYP/3-21G and 15 instead of 75 with HF/3-21G, but some take more: 87
    instead of 20 for CuCl2 with TPSS/3-21G and 80 instead of 69 for NiCl2
    with PBE/3-21G;
  - **the SCF of NiCl2 can end in another solution, with a higher energy**:
    by 2.3 millihartree with B3LYP/def2-SVP, in 14 iterations instead of 161,
    by 6.9 with r2SCAN/def2-SVP, in 13 instead of 98, and by 15.6 with
    HF/3-21G, in 15 instead of 47. PySCF finds the new HF and B3LYP
    solutions, too, from its guesses made of spherical atoms (the energies
    agree to 1e-8 hartree with HF and 6e-5 with B3LYP), and its stability
    analysis shows that they are not minima. The old HF solution, which had
    lost the axial symmetry of the molecule, was not the lowest either: PySCF
    finds one 3.1 millihartree lower.
* **Default grids of compounds of Li, Na and K with some functionals.** The
  atoms of the promolecule are better converged now, or Hartree-Fock ones
  where the functional has no solution (see "Convergence of the atoms of the
  promolecule" below). Of LiH, NaH and KH with B3LYP, HCTH407, M06-L, M06-2X,
  M06-HF and SCAN (def2-SVP), the energy changes the most for LiH with SCAN,
  by -13.9 microhartree; its error against 974 angular points drops from 15.3
  to 1.4. The energy of LiH with M06-L changes by -1.3 microhartree, and its
  error grows from 0.7 to 1.9. The other changes are 0.6 microhartree or less.
* **Adaptive grids keep their angular grids through a run.** The adaptive
  grids chose the angular grids anew at every geometry, so in geometry
  optimizations and finite-difference gradients the energy jumped wherever
  a radial shell switched sizes, and the analytic gradient was not its
  derivative. The angular grids chosen at the first geometry of a run are
  now kept for all the later ones: on a scan of a hydrogen of H2O2 the
  third differences of the energy drop from 1e-4 to 1e-9 hartree, and the
  analytic gradient agrees with finite differences to 2e-10 hartree/bohr.
* **Screening of the basis functions on the grid.** The
  exchange-correlation integrals dropped the value of a basis function at
  the points of a block when its contribution stayed below 1e-10 at all of
  them, and the dropped contributions add up over the points: with 974
  angular points on 150 radial shells the energies of HCl and H2S were 2.1
  and 1.3 microhartree off, and the finer the grid, the larger the error.
  The threshold is now 1e-8 divided by the number of points of the atom,
  about 1e-12 on the default grid, so that what is dropped does not grow
  with the number of points. The same rule gives the smallest weight of a
  grid point that is kept. The energies of HCl and H2S are now within
  1e-9 hartree of those without cut-offs on that grid, and with 400 radial
  shells and 974 to 5810 angular points those of HCl, HBr and HI are within
  5e-9 hartree. The grids choose the functions that reach each radial shell
  from the same threshold instead of a far smaller one (near 1e-19) for all
  shells. The range of a shell of basis functions is now the distance at
  which its functions fall below the threshold (it was up to 2.8 times
  larger for p to f shells, and slightly too small for s and p shells).
  Energies of molecules of light elements with the default grid change by
  less than 1e-8 hartree; a calculation on C10H22 takes 3% longer.
* **Screening of the basis functions in TDDFT.** The exchange-correlation
  kernel of the excited states, and the terms of their gradients, had a fixed
  threshold of the same kind, 1e-10, and their errors grew with the grid in
  the same way: with 5810 angular points on 400 radial shells the TDA and RPA
  excitation energies of HCl, HBr and HI (B3LYP) were up to 1.9e-7 hartree
  off and the gradients up to 1.0e-6 hartree/bohr. The threshold is now 1e-6
  divided by the number of points of the atom, and the energies are within
  1e-9 hartree, the gradients within 3e-9 hartree/bohr, of those without the
  cut-off. On the default grid the threshold is about what it was, and the
  excitation energies change by less than 1e-10 hartree.
* **TDDFT kernel where the density is low.** The second derivatives of GGA and
  meta-GGA functionals grow without limit where the density and its gradient
  vanish. In the tail of a molecule with diffuse functions, at densities of
  1e-10 to 1e-7, a few points of the grid could then change an excitation
  energy by 0.1 eV and more, so that it depended on the grid: the lowest seven
  singlets of LiH (aug-cc-pVDZ, B3LYP and BLYP) by up to 0.22 eV between eight
  grids, those of NaH (def2-SVPD, PBE) by up to 0.37 eV. SCAN and B1B95 gave
  states with energies that mean nothing. The kernel now leaves out a spin
  whose density is below 5e-10, with a smooth transition up to 1.5e-9, and for
  GGA functionals takes the gradient of a spin density to be at least half of
  that density, a limit that decreases to zero as the density goes to 1e-5. The
  same energies now agree within 0.03 eV, those of LiH with SCAN within 0.07 eV;
  M06-L (0.16 eV) is not better than before. What is left is a property of the
  functionals. TDA and RPA excitation energies with GGA and
  meta-GGA functionals change, by up to 5e-4 eV for the lowest seven singlets
  of water, HF, methane and ammonia (B3LYP/aug-cc-pVDZ), 2e-3 eV for ethylene,
  7e-3 eV for BH and, depending on the functional, 0.06 eV for LiH, whose
  densities are more diffuse; those with LDA functionals do not. The gradients of the excited states follow; for a state
  of BH they were 0.08 hartree/bohr off.
* **Radial mapping of the grid.** ``grid: radial_mapping`` was read, but no
  grid used it: ``koester`` gave the grid of ``logm``, the default, in all
  earlier releases. Every type of grid now takes its radial shells from the
  mapping named, and ``koester`` is the radial grid of Krack and Köster
  (J. Chem. Phys. 108, 3226 (1998)), with 85 radial shells by default for
  the elements up to Ne and more for each heavier row of the periodic table.
  Energies with ``koester`` change, and converge to those of ``logm``: with
  300 shells they agree to 1e-8 hartree. An unknown value stops the
  calculation with a message that gives the valid ones, and the log gives the
  mapping used (``radial grid generator``).
* **More radial shells by default.** The default of ``grid:
  max_no_radial_points`` is 110 instead of 75, as the number of radial
  shells was by far the largest error of the default grid. **Every DFT energy
  computed without the keyword changes**, with B3LYP by 1e-6 to 5e-5 hartree.
  For 17 molecules with elements from H to I (B3LYP, def2-SVP and 3-21G),
  compared with 200 shells of 974 points:

  - the error of the energy drops from 1.6e-5 to 1.9e-6 hartree on average
    and from 4.4e-5 (NiCl2) to 6.4e-6 (GeH4) at most;
  - the largest error of a gradient component drops from 1.4e-4 to 2.4e-5
    hartree/bohr on average and from 4.7e-4 to 8.6e-5 (both HBr) at most;
  - the grids have 1.4-1.5 times as many points. The SCF calculation and
    the gradient of C10H22 with def2-SVP take 15% longer, those of small
    molecules 25-45%.

  Meta-GGA functionals gain more: the error of water with SCAN/6-31G* drops
  from 1.1e-3 to 1.6e-4 hartree. The mapping, ``logm``, is the same.
* **The default grid follows the functional.** The default
  (``angular_rho0_adaptive``) grid gave each radial shell the angular grid
  that the density of the promolecule needs, whatever the functional. That is
  enough for B3LYP and PBE, but the energies with others, mostly meta-GGA
  functionals and those of the B97 family, were up to 7e-5 hartree off. With
  a GGA or meta-GGA functional the exchange-correlation energy of the
  promolecule now has to agree within ``accuracy`` as well, and with meta-GGA
  functionals the core of the atoms has 50 angular points instead of 26, in
  the ``pruned`` and ``angular_vxc0_adaptive`` grids too. For water, H2S and
  the formyl radical with all 83 functionals (def2-SVP), compared with 974
  angular points on the same radial shells:

  - the error of the energy drops from 3.3e-6 to 7e-7 hartree on average.
    It was above 1e-5 hartree with 12 functionals, and now is with one,
    M08-HX (4.4e-5; 1.0e-5 with ``accuracy: 1e-8``). The largest errors with
    BMK drop from 4.9e-5 to 5e-7, with M06 from 4.8e-5 to 6e-6, with B97M-V
    from 2.1e-5 to 9e-7 and with ωB97X-D3 from 1.4e-5 to 1.8e-6;
  - the error of hexane drops from 1.9e-4 to 4e-6 hartree with M06, from
    7.4e-5 to 5e-6 with M06-2X and from 1.2e-5 to 7e-6 with B97M-V, but with
    ωB97X-D3 only from 2.3e-5 to 1.9e-5 (7e-7 with ``accuracy: 1e-8``);
  - the largest error of a component of the gradient drops from 3.6e-5 to
    5e-6 hartree/bohr on average and from 3.3e-4 to 4.3e-5 at most, for 11
    molecules without d elements and 11 functionals from B3LYP to BMK; with
    M08-HX it stays at 2.6e-4 (1.9e-5 with ``accuracy: 1e-8``);
  - the grids have 4% more points on average, from less than 1% (B3LYP) to
    10% (SCAN). The SCF calculation and the gradient take 2% (B3LYP) and
    5% (M06) longer for C10H22, and 7% and 17% for methanol.

  Energies with B3LYP, PBE and similar functionals change by 3e-7 hartree or
  less, those with SVWN and other LDA functionals not at all.
* **The full_rho0_adaptive grid has been removed.** An input with
  ``type: full_rho0_adaptive`` stops with an error; use
  ``angular_rho0_adaptive``, the default. The type adapted the number of
  radial shells to the promolecule as well, but had rules of its own for the
  angular grids: with B3LYP the energies of NiCl2 and CuCl2 were 0.2 to 4.4
  millihartree off, those of single O and Cl atoms 1.3e-4 hartree. With the
  angular grids of the default type it was as accurate as that one, but not
  more accurate for the same number of points, and slower. Results of the
  other types do not change.
* **max_no_angular_points above 974.** The Lebedev grids stopped at 974
  points, which any larger value gave without a message. Now a value from 975
  to 5810 gives the grid asked for, rounded up to the next size (see New
  features), and a larger one stops the calculation with an error, also for
  the Gauss-Legendre grids (more than 28322 points). Calculations that do not
  set ``max_no_angular_points`` do not change: by default the largest Lebedev
  grid still has 974 points, and energies are the same to the last digit.
* **Symmetry recognition.** The point group of a molecule was found
  reliably only when its coordinates were close to exact. With the default
  ``tol_dist`` of 5e-3 Å, coordinates rounded to 1e-4 Å cost methane,
  allene and staggered ferrocene part of their symmetry in some
  orientations (T, Ci and Ci instead of Td, D2d and D5d), and with random
  deviations of 1e-3 Å nearly every symmetric molecule got a subgroup
  (water C2 or C1, ammonia C1, methane S4 or C1). Some of these inputs
  crashed, cubane rounded to 1e-4 Å among them, and for methane with
  deviations of 1e-3 Å the detection did not end.
  Exact C60, dodecahedrane and B12H12 came out as Th in some orientations.
  The detection now looks for the symmetry elements along the directions
  given by the atoms themselves, compares them within the tolerances,
  closes the group they generate, and matches it with the largest
  predefined group it contains, rotated to fit if need be. On 1146 test
  geometries (every predefined group and 25 molecules, each in several
  orientations, exact, rounded to 1e-4 Å and randomly displaced by 1e-3 Å)
  it finds the expected group every time. Where the group was found before,
  the standard orientation, and with it the labels of the irreducible
  representations, is the same. For 200 atoms the detection takes 4 ms
  instead of 7 minutes.
* **Symmetrized coordinates.** The coordinates a calculation uses were
  symmetric only to about the size of the deviations of the input from
  symmetry, and changed the symmetric part of the geometry as well: for test32
  (acetaldehyde, Cs) the interatomic distances changed by up to 8.5e-4 Å and
  the energy by 1.1e-5 hartree from those of the input coordinates, which
  test31 uses unchanged. They are now the averages over the
  symmetry-equivalent atoms, symmetric to rounding, rotated to fit the input
  coordinates best. This removes only the asymmetric part of the deviations,
  which changes the energy in second order: the distances of test32 change by
  up to 2.5e-4 Å and its energy by 3e-10 hartree.
* **Labels of the irreducible representations.** D2 and D2h had theirs
  labelled as if they had a principal axis, A1, A2, B1 and B2 (A1g to B2u);
  they are now A, B1, B2 and B3 (Ag to B3u), symmetric under the C2 axes
  along z, y and x. In C2v, C6v, D6 and D6h, B1 and B2 were swapped with
  respect to Cotton's tables: B1 is now symmetric under the C2' axes along x
  and the sigma_v planes through x. A planar C2v molecule lies in the yz
  plane, so the out-of-plane lone pair of water is now 1b1 and its lowest
  excited singlet 1B1 (b2 and B2 before), and the highest pi orbital of
  benzene, whose C2' axes pass through the atoms, is b2g (b1g before). In Td,
  O and Oh, the numbers 1 and 2 of the A and T representations were swapped:
  the occupied orbitals of methane are now a1 and t2 (a2 and t1 before), its
  bright excited states T2 (T1 before), and the highest occupied orbitals of
  SF6 t1g (t2g before). Only the labels change.
* **Gradients with unrestricted references.** The ground-state gradient
  ignored the spin: it built a closed-shell density from the occupied alpha
  orbitals, so geometry optimizations with ``scf: method: uhf`` (UHF and
  UKS) of open-shell molecules followed a wrong gradient, 0.33 hartree/bohr
  off for triplet CH2 with UHF/cc-pVDZ. The gradient now takes the alpha and
  beta density matrices and the energy-weighted density matrix of both
  spins: the Coulomb term of the total density, the Fock exchange of each
  spin, and, for UKS, the spin-polarized exchange-correlation term with the
  grid response. UHF gradients agree with PySCF within 5e-8 hartree/bohr
  (triplet CH2 and the formyl radical, cc-pVDZ). UKS gradients agree with
  central differences of the energy on a ``simple`` grid, whose angular
  grids do not change with the geometry, within 7e-8 (CH2, PBE) and,
  extrapolated, 3e-10 (formyl, B3LYP); with SVWN, PBE, PBE0 and B3LYP they
  agree with PySCF (grid level 9) within 1e-5 for CH2 and 7e-5 for the
  formyl radical with 75 radial shells, and within 3e-6 with 150. Closed-shell gradients do not change. A geometry optimization
  with ``scf: method: rohf`` now stops before the SCF: niedoida's ROHF, the
  Longuet-Higgins and Pople approximation, diagonalizes the average of the
  alpha and beta Fock matrices, and its energy is not stationary in all
  orbital rotations (for triplet CH2/cc-pVDZ it is 0.020 hartree above that
  of PySCF's ROHF), so the gradient formula does not apply to it.
* **Gradients of degenerate states.** The gradient is computed on one atom
  of each set that symmetry relates and copied to the others, but one
  component of a degenerate excited state, or an unrestricted reference with
  a partly filled degenerate level, has a density of lower symmetry than the
  molecule. As long as the molecule kept its symmetry, the optimization
  followed a wrong gradient, whose components did not add up to zero: for the
  first E state of ammonia (CIS/6-31G) -0.043 instead of -0.176 hartree/bohr
  along the N-H stretch. Only the operations that leave the density unchanged
  are now used to copy it, and the log has a warning. The forces may distort
  the molecule; with ``symmetry_group`` they are averaged over that group,
  which keeps it. The gradients of this state and of the methane cation
  (UHF/6-31G) agree with PySCF and with finite differences of the energy, and
  so does the distorted minimum of the cation. States without degeneracy do
  not change.
* **Density and excited state between optimization steps.** The SCF of a step
  starts from the density of the last one, which is now turned when the
  standard frame of the molecule turns. Without that, the hole of the methane
  cation stayed along x of the new frame when the distortion had made its
  axis z: the energy rose and the optimization did not converge. The excited
  state followed is the one whose transition density overlaps most with the
  last one; the amplitudes compared before depend on the signs of the MOs and
  on the combinations within degenerate levels, which vary between steps.
* **Properties in the input frame after a geometry optimization.** The dipole
  and quadrupole moments "in inp-frame", of the molecule and of its atoms, the
  polarizabilities and the matrices of ``atom_atom_10N_mulliken`` and
  ``atom_atom_10N_lowdin`` were those in the standard frame of the geometry
  that the optimization started from: water (RHF/6-31G) turned away from it
  had a dipole moment of (0, 0, -0.984) au instead of (-0.640, -0.519, 0.537),
  and the moments that depend on the origin, such as the dipole moments of
  ions, were wrong for a molecule that was only moved. They are now those of a
  single point at the optimized geometry in the frame of the input. The log
  gives the rotation and the translation from that frame to the standard frame
  of the optimized geometry after its coordinates.
* **Linear molecules in delocalized internal coordinates.** Geometry
  optimizations with ``coords: delocalized_internal`` could end with
  *converged* far from the minimum if the molecule was linear or became so:
  DL-FIND optimizes 3N-6 internal coordinates, one too few then, and did not
  see the force along the one left out. HCN (HF/STO-3G), started with bonds of
  1.1 and 1.2 angstrom, ended with 1.130 and 1.170 instead of 1.070 and 1.153,
  and with forces of 0.05 hartree/bohr. Molecules of two atoms did not run.
  Such molecules are now optimized in DL-FIND's hybrid coordinates, which add
  the Cartesian ones, and so are those whose Cartesian gradient is still large
  when DL-FIND has converged. Others, and optimizations in Cartesian
  coordinates, the default, do not change.
* **Missed excited states.** The excited states were sought from the
  configurations with the ``no_roots`` lowest orbital energy differences. In
  a symmetric molecule a state with no share of these could not be found, and
  the one above it was printed in its place: for pyrazine (CIS/6-31G*) with
  ``no_states: 1`` the state at 6.18 eV instead of the lowest one at 5.22 eV,
  and for formaldehyde with ``no_states: 2`` the one at 10.23 eV instead of
  the one at 9.88 eV. The states of each irreducible representation of the
  abelian subgroup that the SCF uses are now sought separately, and the
  lowest of all are printed. This needs the symmetry of the SCF: with
  ``scf: symmetry: none``, or in a molecule without symmetry elements, states
  can still be missed, and a larger ``no_roots`` helps. An instability of the
  reference is now also reported if it is in a representation to which none
  of those configurations belongs.
* **Symmetry of excited states.** The irreducible representation of an excited
  state is now that of its transition density (times that of the reference if
  it is unrestricted). It was that of the largest configuration, which is not
  known for one between two degenerate levels, such as the HOMO -> LUMO
  states of benzene (``?symmetry`` in the log).

* **Polarizabilities with functionals.** The coupled-perturbed equations of
  ``polarizability``, ``atom_atom_10N_mulliken`` and ``atom_atom_10N_lowdin``
  were those of Hartree-Fock with every functional: with the whole exact
  exchange and without the kernel of the functional. The results were wrong in
  all earlier releases, often by a factor of two or more, and for radicals even
  negative; the xx element of ammonia with PBE0/6-31G* was 17.73 au instead of
  8.54. The equations now have the exact exchange and the kernel of the
  functional, for RKS and UKS, and agree with finite fields and with PySCF to
  3e-4 au. Hartree-Fock and the sum over states do not change. With an ROHF
  reference of an open shell the equations were not valid, whatever the
  theory, and now stop with an error; use UHF or ``only_sos``.
* **D3 dispersion energies.** The table of the cut-off radii of the D3
  correction was read in the wrong order, so that only the pairs H-H and H-He
  had their own radii, and the energies were wrong in all earlier releases:
  -1.0 instead of -3.2 kcal/mol for benzene, -4.4 instead of -10.5 for two
  benzenes stacked at 3.9 Å (B3LYP), and -97 kcal/mol instead of -0.06 for
  I\ :sub:`2`. They could also depend on the order of the atoms. Besides, pairs
  farther than 24 Å apart were left out, 1.5e-3 kcal/mol in a chain of 100
  carbon atoms; now all pairs count. The energies of all pairs of elements up to
  radon agree with those of the dftd3 package to 6e-9 (relative).
* **D3 in geometry optimizations.** With ``dispersion: d3`` the energies of the
  steps and the forces include the correction, for ground and excited states;
  it was only added to the energy at the end, and the geometry was that
  without it. The gradient is analytic, with the derivatives of the
  coordination numbers, and agrees with that of the dftd3 package to 5e-8
  (relative). The warning about the forces is gone.
* **D3 dispersion correction.** ``total_energy`` left out the correction:
  the log gave ``dispersion_energy`` and the uncorrected total. It is now the
  sum of the two, as is ``total_mp2_energy`` of a double hybrid. With a
  functional for which no parameters are known the correction was silently
  skipped; the calculation now stops with an error. Parameters are known for
  more functionals, and for Hartree-Fock.
* **Level shifts.** The energies of the orbitals that ``scf: shift_1`` and
  ``shift_2`` raise, the virtual ones and in ROHF the singly occupied ones,
  still contained the shift after the SCF, so everything calculated from them
  was wrong: MP2 and coupled cluster energies, excitation energies and the
  gradients of excited states, polarizabilities and the orbital energies in
  the output. For water with HF/6-31G, ``shift_1: 0.5`` raised the MP2 energy
  by 0.028 hartree and the lowest TDA singlet from 9.50 to 23.10 eV. The
  orbitals and their energies are now those of the converged Fock matrix
  without the shift, and the results agree with those without a shift within
  the thresholds of the SCF. The occupied orbitals stay the first ones even
  when one of them ends up above a virtual one, as in singlet O2 with PBE,
  whose orbital energies agree with PySCF within 1e-6 hartree. The SCF energy
  does not change.
* **Unsupported combinations that gave wrong results.** These calculations
  ended normally, and now stop with an error before the SCF:

  - MP2, also that of double hybrids, from an ROHF reference of an open
    shell. The unpaired electrons were counted as pairs; use UHF.
  - Geometry optimizations with ``external_charges`` or an
    ``external_electric_field``. Every step, and the final single point,
    computed the molecule alone.
* **Occupation numbers with a level shift.** ``scf: occupations: fermi``, and
  ``aufbau`` with a ``degeneracy_threshold``, took the occupation numbers from
  orbital energies that contained the shift of ``scf: shift_1`` and
  ``shift_2``. The gap was too large by the shift, so the electrons were
  smeared too little, and degenerate orbitals were not filled equally: for
  water (HF/6-31G) with ``smear: 0.1`` the energy with ``shift_1: 0.5`` was
  0.066 hartree below the one without a shift. The occupation numbers now
  follow the orbital energies without the shift in every iteration, and the
  shift does not change the energy and the occupation numbers of a converged
  state; the energies agree with PySCF. Calculations without a shift, or with
  whole occupation numbers (``aufbau`` without a ``degeneracy_threshold``,
  the default, and ``maximum_overlap``), do not change.
* **Extended Hückel orbitals** (``theory: eh``). The basis functions overlap,
  but the overlap was left out: the orbitals were the solutions of H C = C E
  instead of H C = S C E, and they were not orthonormal. For water twice the
  sum of the energies of the 4 occupied orbitals was -7.94 hartree and is now
  -5.92 hartree. The energies of water and F2 agree to 1e-6 hartree with those
  from overlap integrals and a generalized eigenvalue solver outside of
  niedoida. ``scf: threshold_linear_independence`` is respected, too.
* **Excited states and MP2 with linearly dependent basis functions.** When
  ``scf: threshold_linear_independence`` left combinations of basis functions
  out, the virtual orbitals were counted as if it had not, and memory past the
  end of the orbitals was used as further ones. Excited states of an RHF
  reference were wrong, including the lowest ones, and there were too many of
  them; MP2 with ``type: conventional``, ``imp`` or ``minmem`` gave infinite
  energies or "nan". For a rectangle of 4 hydrogen atoms (HF/6-31G) with 7
  orbitals left of 8, the lowest singlet was at 0.225 instead of 0.211 hartree,
  under a state at -0.357 hartree that does not exist. All of them now agree to
  1e-6 hartree with a program written for the test. The default type of MP2,
  density-fitted MP2 and coupled cluster, and excited states of a UHF reference
  do not change, nor do calculations in which nothing is left out.

New features
~~~~~~~~~~~~

* **Meta-GGA and more functionals** (``theory``): the meta-GGA TPSS, revTPSS,
  SCAN, r2SCAN, M06-L, revM06-L and MN15-L; the hybrid meta-GGA TPSSh, TPSS0,
  revTPSSh, SCAN0, r2SCANh, r2SCAN0, r2SCAN50, B1B95, BB1K, mPW1B95, mPWB1K,
  PW6B95, BMK, M05, M05-2X, M06, M06-2X, M06-HF, revM06, M08-HX and MN15; the
  GGA BP86, OLYP, revPBE, RPBE, mPBE, PBEsol, B97-D and HCTH/93, /120, /147
  and /407; the hybrids B1LYP, BHandHLYP, X3LYP, O3LYP, mPW1PW91, mPW1K, PBE38,
  revPBE0, B97, B97-1, B97-2 and B97-3; and the double hybrids B2GP-PLYP,
  PBE0-DH, PBE-QIDH, r2SCAN0-DH, r2SCAN-CIDH and r2SCAN-QIDH. Energies,
  ground-state gradients with the grid response, and TDA and RPA excitation
  energies, of closed and open shells, are available with all of them. Not
  available with meta-GGA functionals are excited-state geometry optimization
  and the coupled-perturbed properties. The energy densities of the
  functionals agree with libxc 7.2.1 to 1e-9 relative or better.
  SCAN needs more radial shells than the default (``grid:
  max_no_radial_points: 150``).
  Case and punctuation do not matter in the name of a functional.
  The functionals are now one list, from which the build, the libxc back end
  and the tests are made; ``docs/dev/xc-functionals.md`` tells how to add one.
  The libxc back end needs libxc 5.1 or newer (5.0 before), for r2SCAN.
* **Range-separated hybrids** (``theory``): CAM-B3LYP, LC-BLYP, HSE06,
  ωB97, ωB97X and ωB97X-D3, with the exact exchange of electrons that repel each
  other with (α + β erf(ωr)) / r. Energies, with density fitting of the Coulomb
  part too, ground-state gradients, TDA and RPA excitation energies, of closed
  and open shells, dressed TDA and geometry optimization of excited states are
  available with them; the coupled-perturbed properties are not. The electron
  repulsion integrals and their derivatives are computed for this operator by
  the default engine, and the integrals by libint too. An SCF calculation makes
  the Coulomb and the exchange matrix of different integrals: that of benzene
  with 6-31G* takes 1.4 times as long with CAM-B3LYP as with B3LYP, on 8 cores.
  The energy densities agree with libxc 7.2.1 to 1e-9 relative; the energies,
  gradients and excitation energies of water and NH2 agree with PySCF to 2e-7
  hartree, 1e-5 hartree/bohr and 2e-5 eV with the same number of grid points.
  The energies with HSE06 depend on the grid more, by 6e-6 hartree for water
  with the default 110 radial shells, and agree with PySCF to 1e-7 with 800: the
  functional jumps where the reduced gradient of the density is 1.
* **Non-local correlation VV10** (``theory``): B97M-V, ωB97X-V and ωB97M-V,
  which describe the dispersion interaction from the density. VV10 is a double
  integral over a second, coarser grid (``grid: vv10_max_no_radial_points``,
  *50* by default, and ``vv10_max_no_angular_points``, *194*); its energy is
  ``vv10_energy`` in the log. Energies and ground-state gradients with the grid
  response, of closed and open shells, are available, and TDA and RPA
  excitation energies without the kernel of VV10, which is worth 1e-3 to 5e-3
  eV in water and formaldehyde. Geometry optimization of excited states and the
  coupled-perturbed properties are not. The energies of water and NH2 agree
  with PySCF to 2e-7 hartree with fine grids and to 5e-7 with the default one
  for VV10, and the gradients with finite differences. The time of VV10 grows
  with the square of the number of points: C10H22 with def2-SVP takes twice as
  long with ωB97X-V as with ωB97X.
* **Full TDHF and TDDFT** (``td: type: rpa``): the random phase
  approximation (Casida's equations) for closed-shell RHF and RKS references,
  singlets and triplets, with LDA, GGA and hybrid functionals, solved by the
  Davidson method of Stratmann, Scuseria and Frisch. An unstable reference
  (A + B or A - B not positive definite) stops the calculation with a
  message. Excitation energies and oscillator strengths agree with PySCF to
  4e-5 eV and 2e-6 (water/6-31G with HF, SVWN, PBE and B3LYP;
  formaldehyde/def2-SVP with HF and B3LYP).
* **Unrestricted excited states**: CIS, TDA, TDHF and TDDFT from UHF and UKS
  references of any multiplicity (``scf: method: uhf`` with ``td: type: tda``
  or ``rpa``), with LDA, GGA and hybrid functionals. The states are not
  spin-adapted: the log gives the expectation value of S² of the reference
  and of every state (``S^2``), and the alpha and beta amplitudes separately
  (``alpha coefficients``, ``beta coefficients``). Excitation energies,
  oscillator strengths and S² agree with PySCF to 2e-6 eV (HF), 1e-4 eV
  (DFT), 3e-6 and 1e-4 (NH2/6-31G and triplet CH2/def2-SVP with HF, SVWN,
  PBE and B3LYP), and S² with a determinant expansion of the states.
* **Excited-state geometry optimization** (``run_type:
  geometry_optimization`` with ``td: type: tda`` or ``rpa``): analytic
  gradients of CIS, TDHF, TDA and TDDFT states of closed-shell RHF and RKS
  references, from the Lagrangian of Furche and Ahlrichs with a Z-vector
  equation for the orbital relaxation; singlets and triplets with HF,
  singlets with LDA, GGA and hybrid functionals. The state
  ``td: state_of_interest`` is followed through the optimization by the
  overlap of its amplitudes. The gradients agree with PySCF to 3e-8
  hartree/bohr with HF; with SVWN, PBE, BLYP, PBE0 and B3LYP their
  excitation part agrees to 1e-6 for water/6-31G and 2.3e-6 for HOF/6-31G
  (B3LYP), and the total gradients differ by up to 5e-6 because the two
  programs' grids differ. Like the ground-state DFT gradient, the
  exchange-correlation part includes the grid response, the derivatives of
  the positions and weights of the grid points: along the symmetric modes of
  water (6-31G, PBE-TDA and B3LYP-RPA, pruned and 974-point grids) the
  gradients agree with finite differences of the excited-state energy to
  6e-7 hartree/bohr, against 4e-5 without it. ``grid: weights_gradient:
  false`` leaves it out, as in the comparison with PySCF above. The old CIS
  gradient, which crashed, is gone.
* **Excited-state output.** With ``td: type: rpa`` the log gives the
  de-excitation weight \|Y\|² of each state (``deexcitation weights``) and its
  de-excitation amplitudes above 0.05 (``deexcitation coefficients``, labelled
  ``i<-a``); ``coefficients`` remain the excitation amplitudes X. The natural
  transition orbitals come from the transition density X + Y, normalized so
  that the contributions add up to 1, and the NTO blocks number the states
  from 1, like the rest of the excited-state output (they counted from 0).
* ``weights_gradient`` in the ``grid`` section switches the derivatives of
  the grid weights in the DFT and excited-state gradients on (the default)
  and off.
* **The radial grid of Treutler and Ahlrichs** (``grid: radial_mapping:
  treutler``), their mapping M4 (J. Chem. Phys. 102, 346 (1995)) with a
  parameter of every element, for every type of grid. With equal numbers of
  radial shells it is the most accurate of the three mappings: for hydrides of
  the elements of the second, third and fourth row 75 shells on that element
  leave median errors of 0.02, 0.09 and 1.9 microhartree, with ``logm`` 0.7,
  1.0 and 11.5. On the default grid ``logm`` puts many of its shells where
  they cost few points or none, so with equal numbers of points both are about
  as accurate, and ``logm`` remains the default. ``treutler`` has 70 shells by
  default and, like ``koester``, more for the heavier rows of the periodic
  table. The radii and weights agree with PySCF's formula to 1e-12 relative.
* **Lebedev grids of 1202 to 5810 points**, exact for the spherical
  harmonics up to degrees 59 to 131, for all the grid types:
  ``grid: max_no_angular_points`` takes values up to 5810. In B3LYP/def2-SVP
  with the ``simple`` grid, 974 points already give water to 5e-9 hartree
  (400 radial points) and benzene to 2e-7 hartree (150 radial points), and
  from 1454 points on benzene stays within 7e-8 hartree.
* **Coupled cluster** (``coupled_cluster: method: ccsd`` or ``ccsd(t)``):
  CCSD and CCSD(T) energies from a closed-shell RHF reference, with frozen
  occupied (``no_frozen``) and deleted virtual (``no_deleted``) orbitals.
  The spin-adapted CCSD equations of Hirata et al. (as in PySCF) are solved
  with DIIS, and the (T) correction is computed by the algorithm of Rendell,
  Lee and Komornicki. The log gives the MP2, CCSD and (T) correlation
  energies, the total energies, the T1 diagnostic and the largest T1 and T2
  amplitudes. The correlation energies agree with PySCF to 3e-10 hartree
  (water/STO-3G, cc-pVDZ and cc-pVTZ, NH3/6-31G**, N2/aug-cc-pVDZ and
  formaldehyde/def2-SVP, with frozen cores and deleted virtuals).
  With MPI the processes share the work and the integrals with three and four
  virtual orbitals, so that a calculation too large for the memory of one node
  can run on several.
* **Lower symmetry on request** (``symmetry_group``): the calculation uses
  the requested point group, a subgroup of the symmetry group of the
  molecule, instead of the latter, e.g. Cs for water; a group that is not a
  subgroup stops it with an error, and the group of the molecule itself
  changes nothing. The molecule is moved to the standard orientation of the
  requested group, which is in general not that of the group of the
  molecule, and its coordinates are symmetrized with the requested group
  only, so that a distortion within ``tol_dist`` that the group allows is
  kept; geometry optimizations keep the group. The key was read before, but
  ignored. The log gives the group found as ``detected_group``.
* **Symmetry-adapted SCF** (``scf: symmetry: abelian``): the orbitals of
  RHF, UHF, ROHF and Kohn-Sham calculations are made from the symmetry
  orbitals of the largest abelian subgroup of the point group whose elements
  leave the axes of the standard orientation in place (D2h and its
  subgroups), and the Fock matrix is diagonalized one irreducible
  representation at a time. The orbitals keep that symmetry, and the SCF
  takes the same iterations to the same energy as without symmetry, to the
  1e-8 hartree printed, for benzene (RHF, D2h), triplet O2 (UHF, D2h),
  triplet methylene (ROHF, C2v), ammonia (B3LYP, Cs) and water (CAM-B3LYP,
  C2v), and at every step of a geometry optimization of water; benzene and
  O2 agree with PySCF to 4e-9 hartree. The Coulomb and exchange matrices
  are built from one shell quartet of each orbit of the subgroup, times the
  size of the orbit, and then averaged over the subgroup (the skeleton
  matrices of Dupuis and King), whenever the density is invariant under it:
  they take 3.5 to 4 times less time for benzene and naphthalene
  (HF/cc-pVTZ), coronene (HF/cc-pVDZ) and adamantane (B3LYP/cc-pVDZ, D2),
  and 7 times less for C60 (HF/6-31G*), with the same energies. Each time
  the matrices are formed, the log says ``symmetry: D2h`` (the subgroup)
  or ``C1``, for a density that is not invariant, such as the transition
  densities of TD.
  The ``SCF symmetry`` section of the log gives the subgroup and the number
  of orbitals of each irreducible representation, or why symmetry is not
  used (external charges, an electric field, ``use_input_coords``, no
  element besides E, or different basis sets on equivalent atoms). The
  exchange-correlation potential is averaged over the subgroup. ``simple``
  is the same as ``abelian``.
* **The whole point group in the SCF** (``scf: symmetry: full``): the
  orbitals keep the blocks of the abelian subgroup, but the Coulomb and
  exchange matrices are built from one shell quartet of each orbit of the
  whole point group (D6h for benzene, Td for adamantane, Ih for C60),
  whenever the densities are invariant under it, and of the subgroup
  otherwise. The exchange-correlation potential and the initial guess are
  averaged over the same group. Against ``abelian``, the matrices take
  4.4 times less time for benzene (HF/cc-pVTZ), 3.4 times less for
  coronene (HF/cc-pVDZ), 8.7 times less for adamantane (B3LYP/cc-pVDZ),
  5.9 times less for SF6 (HF/cc-pVTZ) and 10.8 times less for C60
  (HF/6-31G*), with the same energies and iterations; against ``none``,
  14 to 86 times less. Ferrocene (D5d, HF/cc-pVDZ) also converges in 14
  iterations instead of 32: its initial guess averaged over C2h alone is
  not invariant under D5d. A closed shell keeps the whole group in every
  iteration; in O2+, whose pi* level holds one electron, the builds from
  the second on use D2h. The density is averaged over the group in every
  iteration, so that rounding errors, large with diffuse functions, do not
  break its symmetry. The log gives the group as ``reduction group`` in the
  ``SCF symmetry`` section and in each build (``symmetry: D6h``). For a
  molecule with an abelian point group, ``full`` is the same as
  ``abelian``.
* **Fewer grid points by symmetry**: the exchange-correlation energy and
  potential of the SCF are computed at one point of each set of equivalent
  points of the integration grid. The operations used are those of the
  molecule that take the grid into itself: those that permute or reverse the
  axes, which are all of Td, Oh and D4h, 24 of Ih, 8 of D6h and those of
  the abelian subgroup otherwise. That leaves 2 (Cs) to 35 (Oh) times fewer
  points, and the energies are the same to all the digits printed. The SCF
  of benzene (B3LYP/6-31G*, 4 cores) takes 1.8 s instead of 8.2 s, that of
  coronene 32 s instead of 109 s and that of adamantane 4.0 s instead of
  41 s. The numbers of operations and of points left are in the log as
  ``no_symmetry_operations`` and ``no_unique_points``; ``no_points`` is
  still the size of the whole grid.
* **Fewer grid points for excited states and polarizabilities**: the
  exchange-correlation kernel is integrated over the points of the grid that
  are distinct under the abelian subgroup, 2 (Cs) to 8 (D2h) times fewer. This
  holds for TDA and TDDFT, closed and open shells, the coupled-perturbed
  equations of the polarizabilities, and in the gradients of excited states for
  the excitation energies and the Z-vector. The results are the same to all
  the digits printed. The kernel takes 4 (D2, C2h) to 7 (D2h) times less
  time: 6 singlets and 6 triplets of benzene (TD-B3LYP/6-31G*, 4 cores) take
  7.7 s instead of 29 s with the SCF, and the gradient of an excited state 17 s
  instead of 35 s. Without symmetry nothing changes.
* **Fewer grid points for gradients**: the exchange-correlation part of the
  gradient comes from the same distinct points, those of the SCF for the ground
  state and those of the abelian subgroup for an excited state. The gradients
  are the same to all the digits printed. This part takes 8 to 10 times less
  time for benzene and coronene and 25 times less for adamantane, and the
  whole-grid points are no longer made for it: the optimization of benzene
  (B3LYP/6-31G*, 4 steps, 4 cores) takes 9.5 s instead of 17 s, and the
  gradient of an excited state 4.8 s instead of 7.1 s with the SCF.
* **Faster VV10 by symmetry**: the outer one of the two sums over the grid of
  the non-local correlation (B97M-V, ωB97X-V, ωB97M-V) takes one point of each
  set of equivalent points, in the SCF and in the gradient. The energies and
  gradients are the same to all the digits printed. VV10 takes 2 (Cs) to 14
  (Td) times less time: the SCF of benzene (ωB97X-V/6-31G*, 4 cores) 2.1 s
  instead of 5.6 s and that of adamantane (B97M-V/6-31G*, 8 cores) 3.3 s
  instead of 13 s. The log has the ``number of unique points`` in the section
  ``vv10``.
* **Fewer integrals for gradients**: the two-electron part of the gradient comes
  from one shell quartet of each set of equivalent ones, under the whole point
  group for the ground state, and under the operations that leave the state
  unchanged for an excited one. Before, all the quartets with a centre on one of
  the unique atoms were calculated, 3 (C2h) to 11 (Td) times more. The gradients
  agree to 1e-7 hartree/bohr, the error of the neglected integrals. One step
  of an optimization with 4 cores and 6-31G* takes 2.0 s instead of 7.4 s for
  adamantane (HF), 14 s instead of 30 s for coronene (HF) and 26 s instead of
  40 s for an excited state of adamantane (TDA-PBE), with the SCF. The group and
  the ``number of shell quartets`` are in the section ``two-electron gradient``
  of the log.
* **Symmetry is on by default**: ``scf: symmetry`` defaults to ``full``.
  The orbitals then keep the symmetry of the abelian subgroup, so a
  solution of lower symmetry, such as a symmetry-broken UHF state, needs
  ``scf: symmetry: none``. A calculation that cannot use symmetry (a
  subgroup with no element besides E, as for C1, C3 and C5, external
  charges, an electric field, ``use_input_coords: true`` or different
  basis sets on equivalent atoms) runs as before, and the log says why.
* **Energies of the doubles in dressed TDA** (``td: dress_double_energies:
  excitation``): the energy of the doubly excited configuration j,j -> b,b is
  twice the calculated energy of the single excitation j -> b instead of
  2 (eps_b - eps_j), which depends strongly on the amount of exact exchange in
  the functional. The default, ``orbital``, gives the same results as before.
* **Dressed CIS, TDA, TDHF and TDDFT without iterations** (``td: dress_method:
  linear``): the doubly excited configuration is one more row and column of
  the matrix A, so a single diagonalization gives all the states, each
  consistent with its own energy, including the additional state that the
  iterations on one chosen state (``iterative``, still the default, only for
  CIS and TDA) cannot find. For HNO (CIS/6-31G, ``dress_double_energies:
  excitation``) that is a state at 3.32 eV made to 99.95% of the double
  excitation. In TDHF and TDDFT (``type: rpa``) the sum of the oscillator
  strengths does not change. The configuration is HOMO,HOMO -> LUMO,LUMO, or
  those of ``dress_double``: ``[j, b]`` for j,j -> b,b, ``[i, a, j, b]`` for
  i -> a, j -> b, which states that are not totally symmetric need, or a list
  of these. The log gives the weight of the configurations in each state.
  ``dress_subtraction: true`` removes the effect of the configurations at zero
  frequency, which keeps the energies of TDHF and TDDFT real.
* **Geometry optimization with doubly excited configurations**: excited-state
  optimizations work with both dressing methods, in CIS, TDA, TDHF and TDDFT.
  The gradient is analytic, and includes the change of the couplings and of the
  energies of the configurations with the orbitals. The state and the orbitals
  of its configurations are followed by their overlaps with those of the
  previous step. With ``max_no_dressing_iterations`` the optimized state is
  the dressed one, whatever ``state_of_interest``. The log of any
  excited-state optimization has a warning when the excitation energy is
  negative.
* **Avogadro 2.** A plugin of Avogadro 2.1 or newer, in
  ``tools/avogadro-niedoida``, prepares inputs for the molecule on the screen
  and opens the logs: the geometry, the steps of an optimization, the energies,
  the charges, the dipole moment and the spectrum. The new chapter *Avogadro* of
  the manual tells how to install and use it.
* **The accuracy of geometry optimizations** (``geometry_optimization:
  gradient_tolerance``): the largest component of the gradient, in
  hartree/bohr, at which an optimization ends. It was always 4.5e-4, still the
  default, which is too large for complexes held together only by dispersion:
  the optimization of two argon atoms (B3LYP-D3/6-31G*) from 4.2 Å ended at the
  first step; with 1e-5 it finds the minimum at 3.71 Å. With a tolerance below
  the default a step gains symmetry only within a smaller distance of the
  symmetric geometry than the 1e-3 bohr within which it keeps it: otherwise
  hydrogen peroxide (HF/6-31G*) went in and out of C2 until it ran out of
  steps. ``threshold`` of the same section is still ignored.
* **Geometry optimization with f and g functions**, i.e. with *def2-tzvp*,
  *cc-pvtz*, *cc-pvqz* and the other large basis sets. They used to stop with
  "geometry optimization for systems with orbitals f or higher not yet
  implemented". All the optimizations can use them: of closed and open shells,
  with functionals and density fitting, and of excited states. The gradients
  agree with PySCF within 4e-8 hartree/bohr for HF and CIS, and with finite
  differences of the energies within 7e-7 for B3LYP, density-fitted PBE and a
  TDDFT state.
* **Faster gradients with the cc basis sets**: the two-electron part no longer
  does the primitive functions with zero contraction coefficients, of which
  these sets are full. With exact exchange it takes a quarter of the time in
  *cc-pvdz* (water, HF: 0.05 s instead of 0.19 s on one core).

Other fixes
~~~~~~~~~~~

* **Molden files.** The file that ``output: molden: true`` writes after a
  single-point calculation had no orbitals, only an empty ``[MO]`` section.
  It has them now, and other programs can read it:

  - each contraction is written as a shell of its own. Generally contracted
    basis sets (cc-pVDZ and the others in the MOLCAS format) were written with
    shells such as ``sss``, which the format does not have, and PySCF does not
    read the ``sp`` shells of the Pople basis sets either;
  - the contractions are normalized, which those of the def2 basis sets are
    not, and the orbital coefficients refer to the normalized functions;
  - the doubly occupied orbitals of RHF and ROHF have the occupation number 2;
  - g functions are marked as spherical (``[9G]``);
  - when linearly dependent basis functions are left out, the orbitals have
    the coefficients of all the basis functions, not only of as many as there
    are orbitals;
  - the numbers have more digits;
  - Avogadro 2 reads it. It had the atoms 1.9 times too far apart, no energies
    and no electrons, and wrong orbitals with f functions and with generally
    contracted basis sets. The unit of the coordinates is in capitals
    (``[Atoms] AU``) and there is a space after ``Ene=`` and the like, as in the
    description of the format, the keyword of spherical functions is ``[5D7F]``
    instead of ``[5D]``, which means the same, and the primitives that a
    contraction does not have are left out instead of being written with the
    coefficient 0.
* **Antimony.** An input with ``Sb`` stopped with *Isotope not found: Sb* unless
  the mass number was given (``121 Sb``), as the table of default isotopes had
  its entry under the symbol of lead. It was the only such element. The energy
  of SbH₃ (RHF/3-21G) agrees with PySCF to 1e-8 hartree.
* **Almost linear molecules.** Molecules a little out of line, such as water
  with the oxygen atom 0.01 to 0.07 bohr from the line of the hydrogen atoms,
  stopped with *symmetry detection: the symmetry operations do not permute
  the atoms*, whatever ``tol_dist`` or ``symmetry_group``, and so did
  geometry optimizations that passed through such a geometry. A molecule
  counted as linear if its smallest moment of inertia was below a fixed
  threshold, which allowed atoms further from the axis than the operations
  of the linear group do, and the axis was taken from the first two atoms.
  It is now linear if no atom is further than ``tol_dist`` from its principal
  axis, and is then made exactly linear; otherwise it gets the symmetry it
  has when bent, C2v for water. Symmetric molecules bent by less than that
  are D*h (they were C*v where the bend exceeded about half of
  ``tol_dist``), and with a large ``tol_dist`` slightly bent molecules no
  longer get D8, D8h or D6d.
* **The rotation to the standard orientation** was made of the directions of
  symmetry elements that are perpendicular only within the accuracy of the
  coordinates, so for many molecules it was not exactly a rotation: off by
  2e-4 with coordinates rounded to 1e-4 Å. What is rotated with the
  molecule, such as external charges and the electric field, was distorted by
  as much. It is now exact. Molecules given with exactly symmetric
  coordinates are not affected.
* **SCF convergence with incremental Fock builds.** An incremental build
  leaves out the terms dP_kl (ij|kl) below the integral threshold, and near
  convergence, where the change of the density matrix dP is small, that is
  most of them. Their sum, different in every build, added up over as many
  as 11 incremental builds in a row, so the energy wandered by 1e-9 to 1e-8
  hartree after the density matrix had converged, and the SCF stopped only
  when a full build happened to land within the energy threshold of the
  incremental energy before it. When that happened depended on rounding
  noise from the order in which the threads add up J and K, so the same
  input took a different number of iterations from run to run: SF6/6-31G*
  with thresholds 1e-9 and 1e-8 took 21 to 45 iterations or did not
  converge in 50, against 12 with ``incremental: false``, and
  test-basis-6-311-plus-plus-g-2p2d of the test suite, with the default
  thresholds, took 15 iterations in six runs of nine, 25 and 35 in two, and
  did not converge in 50 in one. Once the largest element of dP is below ten
  times ``density_threshold``, the remaining builds are now all full; these
  SCFs take 12 and 15 iterations in every run, and the energies do not
  change. The last two or three builds of an SCF are full instead of
  incremental, which makes test-basis-cc-pvqz, an SCF that converged without
  the tail, about 4% slower.
* **SCFs in which the aufbau rule swaps orbitals for ever.** The SCF of
  linear CuCl2 (UKS, PBE/def2-SVP) did not converge in 200 iterations on any
  grid. The molecule has a hole in its pi_g* level, and with a functional
  that has no exact exchange the empty one of the two orbitals is 1.1
  millihartree lower than the filled one, whichever it is (with B3LYP it is
  higher, by 73), so each iteration filled the other one. After 12 iterations
  with such a swap the occupied orbitals are now held to the end of the SCF by
  a small level shift, which is taken out of the orbital energies, and the
  occupied orbitals come first, also in the lists of the log. CuCl2 converges
  in 30 iterations with the default thresholds. The energy, -2559.828722
  hartree, agrees with that of the same solution in PySCF (maximum overlap
  method) to 3e-6, and PySCF's stability analysis shows that it is a minimum.
  The next steps of a geometry optimization hold them from the start. CuCl2
  with BLYP, and CuCl2, NiCl2 and AgCl2 with PBE/3-21G, which did not
  converge in 100 iterations either, converge in 27 to 48. SCFs with fewer
  than 12 such swaps do not change, among them all the older ones of the test
  suite and 220 others of small molecules and atoms, 146 of them with a 3d
  metal. A Cu atom with PBE/3-21G still does not converge.
* **SCFs in which DIIS goes from one saddle point to another.** The SCFs of
  CuCl2, MnO and CoO with HF/def2-SVP did not converge in 150 iterations,
  although no orbitals were swapped: the energy went up and down 30 to 100
  millihartree above that of the states they now converge to. DIIS makes the
  commutator of the Fock and the density matrix small, which it also is at
  saddle points. After 25 iterations with an energy more than 1 millihartree
  above the lowest one so far, the SCF now goes back to the density of the
  lowest energy, and combines the Fock matrices by the energy (ADIIS) until the
  largest element of the commutator is below 0.01. If DIIS wanders off again,
  ADIIS comes back sooner and goes on ten times closer to convergence. The
  three take 46, 47 and 56 iterations. The energies agree with those of the
  same solutions in PySCF. That of MnO is the lowest one known, and a minimum
  by PySCF's stability analysis; CuCl2 and CoO have solutions 8 and 46
  millihartree lower, with other occupied orbitals or a lower symmetry. Of 230
  SCFs of small molecules and atoms, 155 of them with a 3d metal, 224
  converged before, and only one of these changes: NiO with HF/3-21G ends in a
  state 136 millihartree lower. ADIIS is not used with ROHF, a
  ``degeneracy_threshold``, nor occupations other than the aufbau ones.
* **Densities that turn about the axis of a molecule.** Without symmetry
  (``use_input_coords: true`` or ``symmetry: none``) the density of a linear
  molecule or an atom with a partly filled degenerate level can turn at no cost
  in energy. The integration grid, which is not symmetric about the axis, kept
  turning it, and DIIS made the turns larger: the energy converged, but the
  density did not. This torque is now left out of the Fock matrix, and the
  density stays at the angle at which it is. With thresholds of 1e-9 hartree
  and 1e-7 for the density, CuCl2/def2-SVP takes 13 iterations with r2SCAN (160
  before, or no convergence in 200 on other grids) and 16 with M06-2X (50 or
  more), as many as with symmetry; OH takes 10 with PBE (41), NO 12 (61), and
  an F atom, which did not converge in 150, 8. The energy is no longer that of
  the angle the grid prefers, so it changes by the error of the grid: by 1e-7
  hartree or less in most cases, 1e-6 for CuCl2 with M06-2X and for CuO, and
  5e-6 for CuCl2 with SCAN. Calculations with symmetry, the default, do not
  change.
* **The frame of the steps of a geometry optimization.** Each step moves
  the molecule to a standard orientation, and its SCF starts from the
  density matrix of the step before. A symmetric top has several standard
  orientations, related by the rotations that take its group onto itself:
  for NH3 (C3v), turns about z by multiples of 60 degrees, half of which
  mirror the H triangle. Which one a step got was decided by the principal
  axes of the degenerate pair, which are arbitrary, so by rounding noise.
  Whenever it changed from one step to the next, the density matrix of the
  step before no longer fitted the molecule (the first energy of a step of
  test37 was -68.248 instead of -68.332 hartree), and both that step and
  the next took two more SCF iterations, so test37 took 103 to 109 SCF
  iterations from run to run. The steps now take the standard orientation
  nearest to the coordinates they are given, which are in the orientation
  of the start, and test37 takes 103 in every run. Energies and geometries
  do not change. The coordinates logged at each step stay in the frame of
  the start; before, even the first step could be turned away from it.
* ``use_input_coords: true`` can be used: the calculation stopped with "Do
  not apply.". The molecule is kept where the input puts it, its
  coordinates are not symmetrized and it is treated as C1, also in geometry
  optimizations, which before moved it to the standard orientation in the
  first step.
* **Properties in the standard frame with** ``use_input_coords: true``. The
  dipole and quadrupole moments "in std-frame", of the molecule and of its
  atoms, were those in the frame of the input, and the dipole moment of the
  molecule was that of the electrons alone, which is the total only if the
  origin is at the centre of the nuclear charge: water (RHF/6-31G) moved away
  from there had a dipole moment of (-9.449, -5.669, -0.983) au instead of
  (0, 0, -0.984). They are now the same as without ``use_input_coords``, also
  for ions, whose dipole moment depends on the origin, and the log gives the
  rotation and the translation to the standard frame with them. No release is
  affected, as 26.12.0 stops with ``use_input_coords: true``. The properties
  "in inp-frame" were right.
* The grids of all the geometries of a geometry optimization or a
  finite-difference calculation were kept in memory to the end of the run;
  at most four are kept now.
* **Occupations by the maximum overlap.** ``scf: occupations:
  maximum_overlap`` ended in a segmentation fault before the first SCF
  iteration, with RHF, UHF and ROHF and with every initial guess, in all
  earlier releases: it needed the orbitals of an initial guess read from a
  file, which is not implemented. The orbitals to compare with are now the
  occupied ones of the first diagonalization of the SCF. The energies agree
  with PySCF to 1e-8 hartree: for water in its ground state, and for a state
  of N2 4.58 hartree above it, which is that of the orbitals of the core
  Hamiltonian. There an occupied orbital is higher in energy than some empty
  ones; the occupied orbitals come first in the log, and MP2, the excited
  states, the polarizabilities and the level shift take them for the occupied
  ones. Geometry optimizations with ``maximum_overlap`` are rejected with a
  message, as the state could change from one step to the next.
* TDA with an LDA functional (``slater``, ``svwn``, ``hfvwn``) stopped with
  "std::get: wrong index for variant", and TDA with a functional crashed when
  only triplets were requested (``multiplicity: 2``). Both work now.
* Inputs that crashed the program are rejected with a message before the SCF:
  MP2 and double hybrids with ``posthf_aux_basis_set`` and a UHF reference,
  the Laplace types of ``moller_plesset`` without density fitting, and a
  ``fragments`` section.
* Inputs the excited-state code cannot handle are rejected with a message
  before the SCF instead of crashing or giving wrong results: an ROHF
  reference, dressing with ``type: rpa`` or a UHF reference, and
  excited-state geometry optimizations the gradient does not cover (a UHF
  reference, frozen or deleted orbitals, and DFT triplets).
* **Excited-state gradients of molecules from about the size of benzene.**
  They could stop with "td gradient: the Z-vector equations did not
  converge", with HF and with DFT: the residual stalled at the noise of the
  screened two-electron integrals, which grows about as the square of the
  number of basis functions. The integrals are now screened relative to the
  vectors of the iteration. Benzene with B3LYP/def2-SVP converges in 8
  iterations instead of failing after 200, and its gradient agrees with
  finite differences of the excited-state energy to 7e-7 hartree/bohr (2e-7
  with HF/6-31G). The error message gives the residual and the threshold in
  scientific notation, not as 0.000000.
* Dressed CIS (``max_no_dressing_iterations`` with ``theory: hf``) works: it
  crashed in the first dressing iteration, in all earlier releases.
* **Natural transition orbitals.** The holes (``h coeffs``) and the electrons
  (``e coeffs``) were computed separately, so when two pairs of a state had
  equal contributions, as in the excitations between degenerate orbitals of
  benzene, the hole of one could be printed with the electron of the other,
  or with a mixture of both, and the sign of an electron relative to its hole
  was arbitrary in every state. All earlier releases are affected. They now
  come from one singular value decomposition, and the pairs, multiplied by the
  square roots of their contributions, add up to the transition density. The
  contributions were right and do not change, nor do the energies and
  oscillator strengths.
* The threshold of the Davidson diagonalization of the ``td`` section is now
  spelled ``diagonalization_threshold``; the old ``dress_davidson_threshold``
  still works and gives a deprecation warning.
* **Exchange-correlation integration.** The integrators copied the values of
  the basis functions on every block of grid points, and their derivatives,
  into new matrices before each use, screened them in several passes, and
  symmetrized the contribution of each block to the Kohn-Sham matrix under
  the lock that serializes the blocks. They now work on the values in place
  and symmetrize the matrices once, and the screening takes one pass; Gaussian
  primitives below exp(-70) at a point are skipped. The exchange-correlation
  part of a B3LYP SCF iteration takes 46% less time for C10H22/def2-SVP and
  40% less for C40H82/STO-3G (4 cores), and the energies do not change.
  ``ao_cache_hit_ratio`` counted the blocks missing from the cache only in the
  first SCF cycle and approached 1 however few blocks the cache held; it is
  now the fraction of the blocks found there. The documentation of ``grid:
  cache_size`` gives its unit and what a larger cache saves.
* **Memory of the basis functions on the grid.** The cache of ``grid:
  cache_size`` counted the values of the basis functions at about twice the
  memory they take, in all earlier releases, so that the default of 64 MB
  held 33 MB. It now holds what fits in ``cache_size``, and half the old
  ``cache_size`` is enough for the same values. With the default, benzene and
  C10H22 with B3LYP/def2-SVP take 30 MB more memory and the grid integration
  of the SCF 2% less time. The energies do not change.
* **DFT gradients take one pass over the grid instead of two.** Every gradient
  with a functional, in all steps of a geometry optimization, first integrated
  the exchange-correlation matrices again, which nothing used, and kept values
  of the basis functions up to ``grid: cache_size`` that were of no use to the
  gradient. With VV10 the double sum over the points was done twice, too. The
  part of a step after the SCF takes 19% less time for benzene, 13% for C10H22
  and 10% for C20H42 (B3LYP/def2-SVP), and 28% less for benzene with ωB97X-V;
  the whole step takes 3 to 7% less time, and with B3LYP the calculation 60
  to 70 MB less memory. Excited-state gradients gain the same number of
  seconds. The energies and gradients do not change.
* **Two-electron integral cache.** ``cache_size`` and ``aux_cache_size`` of
  ``integration_params`` were taken in bytes, not in the storage units of the
  ``units`` section, so that the default of 64 held 8 integrals instead of
  64 MB, in all earlier releases. The default is now 256 MB. The integrals
  are kept as they are computed, in every SCF iteration instead of the first
  one only, where the superposition of atomic densities leaves most of the
  four-centre integrals out; the memory is taken as it is needed, and the
  index of the integrals counts towards the limit. The exchange of
  range-separated hybrids has one cache, which the excited states use again,
  and the default MP2 method no longer reads its cache while another thread
  writes to it. The log gives the hit ratio of the molecule (``integral cache
  hit ratio``), not only those of the atoms of the promolecule. With the
  default input and 4 cores of a Xeon X3460, HF/cc-pVDZ of benzene takes
  2.2 s instead of 8.3 s, HSE06/cc-pVDZ 14 s instead of 26 s, B3LYP/def2-SVP
  of cysteine 22 s instead of 30 s, PBE/cc-pVDZ of C10H22 with density
  fitting 41 s instead of 55 s, and HF/def2-SVP of C10H22 54 s instead of
  60 s, or 41 s with ``cache_size: 1024``. The energies do not change.
* **Grid construction for large molecules.** The Stratmann-Scuseria-Frisch
  partition weight of a point looped over all the atoms of the molecule. It
  now stops at the neighbours beyond the cut-off of the partition, where
  every remaining factor is exactly 1 or 0, so the weights and their
  gradient do not change. Building the default grid takes 11% less time for
  C20H42 and 28% less for C40H82, and a B3LYP/STO-3G gradient of C40H82 4%
  less in all.
* **Grid points that contribute nothing.** The points of the atomic grids
  where no basis function is significant, and those the partitioning gives
  a zero weight, were meant to be dropped, but the trimming worked on a copy
  of each block and kept every point, in all earlier releases. They are now
  dropped: the default grid of water (B3LYP/def2-SVP) has 44,261 points
  instead of 47,920, that of C10H22 422,364 instead of 476,364, and the
  energies do not change. The atomic grids are also built in parallel, an
  atom per thread, instead of one atom after another: building the default
  grid takes 6.6 s instead of 20.7 s for C10H22/def2-SVP and 16 s instead of
  51 s for C40H82/STO-3G (4 cores).
* **Convergence of the atoms of the promolecule.** The thresholds of the
  atomic SCFs, 1e-8 for the energy and 1e-6 for the density, were passed as
  level shifts, so the atoms converged only to the default 1e-2, and their
  densities differed between runs by up to 5e-5 (Fe, B3LYP/def2-SVP). They
  now converge to the thresholds in at most 19 iterations, and to the same
  density in every run: to 1e-8 with HF and B3LYP, for the 54 elements up to
  Cs of the basis sets distributed with niedoida, and to 2e-6 with all the
  other functionals, for the elements up to Kr with def2-SVP. The exceptions
  are Sc to Zn with cc-pVQZ and aug-cc-pVQZ, which have h functions (see the
  known issues) and still stop with an error, and the atoms below.

  With some functionals an alkali atom has no density to converge to: the
  exchange potential of the single s electron jumps at the node of its
  orbital, and the node falls on a radial shell of the grid. If the SCF of an
  atom does not converge in 30 iterations, or drifts away from a density it
  was close to, the promolecule now takes the Hartree-Fock atom, with a
  warning in the log. In these tests it happened for Li with B3LYP/cc-pVTZ
  and, with def2-SVP, for Li (SCAN, SCAN0, revTPSSh, HCTH407, M06-L,
  revM06-L, M06-HF), Na (HCTH407, M06-L) and K (M06-L, M06-2X, M06-HF, wB97).
* DIIS leaves out the error vectors that depend linearly on the newer ones.
  Their coefficients were made of rounding errors, and in small systems, such
  as an H atom with two s functions, the SCF could stop at a density that was
  not converged. The SCFs of the molecules tested have no such vectors and
  do not change.
* **Fewer angular points where the density is spherical.** The ``pruned``
  grid takes 26 angular points within 0.2 bohr of a nucleus (0.1 bohr for
  the d elements) instead of up to a quarter of ``max_no_angular_points``:
  it has 5% fewer points for C10H22/def2-SVP and up to 28% fewer for heavy
  atoms (HI/3-21G). The B3LYP energies change by less than 0.1 microhartree,
  those with meta-GGA functionals by up to 3 microhartree (water with M06-L),
  which is less than the error of the default grid with these functionals.
  The default grid already had 26 points there and now takes them without
  computing trial spheres. The atomic SCFs of the promolecule use 50 angular
  points (110 with functions beyond g) instead of up to 974, enough to
  integrate their densities exactly: the promolecule of water
  (B3LYP/def2-SVP) takes 0.09 s instead of 0.56 s (4 cores of a Xeon X3460).
  The radial shells that no basis function reaches are skipped before their
  angular points are made; those points were dropped before.
* **Values of the basis functions on the grid.** They were computed point by
  point, each point going over a list of the shells in range of it, and
  these lists were kept with every point of the grid (about 260 MB per
  million points). They are now computed shell by shell for 64 points at a
  time, in loops the compiler vectorizes, and a block of points keeps its
  shells and, for each, a bit mask of the points in its range. The
  exchange-correlation part of a B3LYP SCF iteration takes 20% less time
  for C10H22/def2-SVP and 26% less for C40H82/STO-3G (4 cores of a Xeon
  X3460; 27% and 29% on a Xeon Silver 4310), building the grid 10% less,
  and the largest memory use of these runs drops from 467 MB to 197 MB and
  from 669 MB to 215 MB. The energies and gradients do not change.
* **Ground state in the TDDFT kernel.** Every iteration of the excited-state
  solvers, and of the Z-vector equations of the gradients, computed the
  ground-state density and the second derivatives of the functional on the
  grid again. They are now computed in the first iteration and kept in a
  reduced form: 7 numbers per grid point for a closed shell with a GGA
  functional, 24 for an open one. The whole B3LYP/def2-SVP calculation of 3
  singlets and 3 triplets with TDA, SCF included, takes 25% less time for
  water and 7% less for benzene, and that of the gradient of an excited state
  of formamide 15% less (4 cores of a Xeon X3460). It takes about 5 MB more
  memory for benzene. The results change only by rounding.
* **One TDDFT kernel matrix per state.** For a closed-shell ground state the
  exchange-correlation kernel integrated two matrices for every trial vector,
  f_aa and f_ab applied to it, but the excited-state solvers and gradients use
  only their sum (singlets) or their difference (triplets). The sum or the
  difference is now taken at the grid points, and one matrix is integrated.
  The kernel takes about a third less time; the calculations above take 22%
  less time for benzene, 14% less for water and 21% less for the gradient of
  formamide, and 7 MB less memory for benzene. The results change only by
  rounding.
* **Symmetry in excited states and polarizabilities.** The excited states
  (CIS, TDA, TDHF, TDDFT, dressed and unrestricted) and the coupled-perturbed
  equations are solved for the irreducible representations of the abelian
  subgroup that the SCF uses, and their Coulomb and exchange matrices are
  built from the shell quartets that are distinct under it. Whole
  calculations, SCF included, on 4 cores of a Xeon X3460: 8 CIS states of
  benzene and naphthalene (cc-pVDZ) take 5.2 s instead of 15.3 s and 25 s
  instead of 107 s, 4 of coronene (6-31G*) 145 s instead of 548 s; the
  polarizability of naphthalene 6.6 s instead of 81 s. With B3LYP, where most
  of the time is the exchange-correlation kernel on the grid, which symmetry
  does not reduce, 8 states of naphthalene take 258 s instead of 420 s.
* **Many response densities at a time.** The Coulomb and exchange matrices of
  many densities, which the excited states and now also the coupled-perturbed
  equations need, are built with the elements of all the densities next to
  each other in memory, and with 6 instead of 16 updates per integral for
  symmetric densities (10 otherwise). The calculation of 12 CIS states of
  benzene (6-31G*), SCF included, takes 3.9 s instead of 16.4 s, that with
  TD-B3LYP 141 s instead of 175 s (4 cores of a Xeon X3460). The results do
  not change.
* **Coupled-perturbed equations solved together.** The equations of all the
  perturbations of ``polarizability``, ``atom_atom_10N_mulliken`` and
  ``atom_atom_10N_lowdin`` are solved at the same time, those of an
  irreducible representation in a common subspace, instead of one after
  another. One pass over the integrals and the grid serves all of them, and
  fewer response densities are needed: 476 instead of 728 for the 10N matrix
  of benzene (PBE0/6-31G*), which takes 124 s instead of 345 s, and with
  Hartree-Fock 3.3 s instead of 14.9 s (4 cores of a Xeon X3460); it needs
  600 MB of memory instead of 270 MB. The polarizability of benzene takes
  13.2 s instead of 14.7 s. The polarizabilities change by up to 1e-4 au,
  which was the error of the former solver; that of the new one is about
  1e-8 au.
* **Response of the exchange-correlation potential from orbitals.** The
  excited states (TDA, TDDFT, dressed and unrestricted) and the
  coupled-perturbed equations integrate the kernel of the functional with the
  occupied orbitals and the response of each of them, instead of with density
  matrices in atomic orbitals, and when the SCF uses symmetry, with the
  symmetry orbitals of the irreducible representations that can contribute.
  Whole calculations for benzene with 6-31G*, SCF included, on 4 cores of a
  Xeon Silver 4310: 12 singlets and 12 triplets with TD-B3LYP take 15.1 s
  instead of 38.1 s, 6 and 6 with TDA and TPSS 14.1 s instead of 39.5 s, and
  the 10N matrix with PBE0 12.5 s instead of 32.8 s. Without symmetry the gain
  is smaller, 43.6 s instead of 62.0 s for TD-B3LYP. In long molecules such as
  decane, where each part of the grid has few basis functions but all the
  occupied orbitals, both ways cost about the same, the cheaper one is taken
  for each part, and the time hardly changes. The energies do not change.
* **Symmetry in coupled cluster.** When the SCF uses symmetry, the integrals
  and amplitudes of CCSD and CCSD(T) are stored and multiplied by irreducible
  representations of its abelian subgroup, without those that are zero by
  symmetry, and the integrals are transformed from the shell pairs that are
  distinct under it. After the SCF, CCSD(T) of benzene (cc-pVDZ, frozen core,
  D2h) takes 2.0 s instead of 18.7 s, and that of naphthalene 13 s instead of
  294 s (4 cores of a Xeon Silver 4310); the largest memory use of the latter
  falls from 6.1 GB to 1.3 GB. The energies do not change. The log has the
  correlated orbitals of each representation. Without symmetry the (T)
  correction takes 17% less time than before.
* **Symmetry in MP2.** When the SCF uses symmetry, density-fitted MP2, the
  default conventional MP2 (``type: sec_imp``) and MP2 with a UHF reference
  leave out the transformed integrals that are zero by symmetry, and compute
  the others from the shell pairs, or the auxiliary shells, that are distinct
  under the abelian subgroup. After the SCF, with cc-pVDZ, a frozen core and 4
  cores of a Xeon X3460, density-fitted MP2 of naphthalene and coronene (D2h)
  takes 0.11 s instead of 1.07 s and 1.5 s instead of 31 s, conventional MP2
  1.5 s instead of 9.1 s and 40 s instead of 182 s. MP2 with a UHF reference
  now runs on all the cores and computes the integrals once instead of three
  times: 1.9 s instead of 98 s for naphthalene. The log has the correlated
  orbitals of each representation in the section ``mp2``.
* **MP2 without symmetry** is faster, too: naphthalene as above takes 7.9 s
  with conventional and 0.63 s with density-fitted MP2.
* **Degenerate levels in MP2 and (T).** With the default ``symmetry: full`` the
  energies of MP2 and of the triples correction are computed for one orbital of
  a degenerate occupied level instead of all of them. The triples correction
  takes 26 s instead of 67 s for SF6 (cc-pVTZ), 72 s instead of 196 s for
  adamantane (cc-pVDZ) and 18 s instead of 32 s for benzene (cc-pVTZ), on 4
  cores of a Xeon X3460. Conventional MP2 needs up to 2.7 times less memory for
  the transformed integrals of these molecules, and as many times fewer passes
  if they do not fit in ``memory_pool``; one pass takes 10 to 15% less time.
  The energies do not change. The log has the numbers of pairs and triples
  (``no_pairs``, ``no_distinct_pairs``, ``no_triples``,
  ``no_distinct_triples``). DCPT2 still uses all pairs.
* **MP2 passes smaller than one orbital.** The default MP2 method and MP2 with
  a UHF reference needed a ``memory_pool`` with room for all the pairs of an
  occupied orbital. If it is smaller, they now split these pairs into several
  passes.
* **Two-electron gradient.** The derivatives of the electron repulsion
  integrals come from new generated kernels that take a contracted shell
  quartet at once: the work that depends on the exponents is done for each
  primitive quartet and summed in four sums, and the horizontal recursion
  and the derivatives with respect to all four centres follow once per
  contracted quartet. Pairs of primitives whose overlap factor is below
  exp(-60) are left out. The gradient of cysteine with HF/cc-pVDZ takes
  218 s instead of 2871 s after the SCF on one core (Xeon X3460), and the
  CIS gradient of water 0.7 s instead of 3.0 s. Per shell quartet, the
  kernels are 1.03 to 2.8 times as fast as libint 2.12 for quartets with d
  shells; libint is faster only for the smallest ones, (ss|ss) to (pp|ps)
  with one primitive per shell, by up to 2.3 times, and contracted (ss|ss)
  and (ps|ss), by at most 15%. The gradients do not change (within 1e-8).
* **Analytic gradients on all the cores.** The loops over shell quartets
  that add up the two-electron part of the HF, Kohn-Sham and excited-state
  gradients, and the derivatives of the Coulomb and exchange matrices, ran
  in one thread while the SCF used all the cores (``--no-cores``). The
  quartets are now shared out among the threads: the gradient of cysteine
  with cc-pVDZ after the SCF takes 65 s instead of 220 s with HF, 71 s
  instead of 225 s with B3LYP and 70 s instead of 223 s with PBE (4 cores of
  a Xeon X3460). The gradients change only by rounding.
* **Analytic gradients on several nodes.** With more than one MPI process
  every process computed the whole two-electron part of the gradient, so that
  a gradient took as long on many nodes as on one. The processes now share
  out the shell quartets: the gradient of cysteine with HF/cc-pVDZ after the
  SCF takes 34 s on 2 nodes, 17 s on 4 and 12 s on 6 instead of 65 s (nodes
  with the 4 cores of a Xeon X3460). The processes of a geometry optimization
  keep to the geometry of the first one: a rounding difference between them,
  which the threads of the gradient bring about, made the excited-state
  solver fail. The user's guide describes how to run on several nodes.
* **Excited states that do not converge** in the ``no_iterations`` of the
  ``td`` section, or, with dressing, in its
  ``max_no_davidson_dressing_iterations``, were left out of the results
  without a message, and the calculation ended with "termination: normal",
  even when no state converged at all. It now prints the states that
  converged, the triplets, too, if singlets are missing, and ends with
  "termination: abnormal", their number, and exit code 1. This holds for CIS,
  TDA, TDHF and TDDFT, with closed-shell and unrestricted references. When
  some of the undressed states are missing, there is no dressing. A dressing
  that does not converge in ``max_no_dressing_iterations`` ends the
  calculation in the same way, after the states of its last iteration; only
  "dressing converged: 0" in the log used to tell.
* **Geometry optimizations that do not converge** end with "termination:
  abnormal", the reason, and exit code 1. They used to write "status: not
  converged", go on to the single point at the last geometry, called the
  optimized one, and end with "termination: normal". Now the last geometry
  is written as *last coordinates*, and there is no single point. An
  optimization that converges at the very last of its ``max_no_steps``
  evaluations no longer counts as not converged.
* **Single points whose SCF does not converge** end with "termination:
  abnormal", the reason, and exit code 1, too. They used to stop after "scf
  converged: 0", without an energy or any of the properties, excited states
  and correlation energies asked for, but with "termination: normal" and exit
  code 0. The same holds for the single point at the end of a geometry
  optimization, whose SCF starts again from the initial guess, and for CCSD
  calculations that do not converge.
* **Accuracy of conventional MP2.** With the default ``eps`` of
  ``moller_plesset`` the default method and MP2 with a UHF reference left out
  small contributions one by one, which added up to 1e-7 hartree in
  naphthalene and 5e-7 hartree in coronene. They now leave out only whole
  shell quartets, and the energies agree with those of a tighter ``eps``
  within 1e-8 hartree.
* **MP2 with too little memory.** If ``memory_pool`` is too small for the
  smallest pass, the default MP2 method ends with "termination: abnormal" and
  the memory it needs. It used to abort.
* **Geometry optimization with density fitting.** Every geometry optimization
  with ``aux_basis_set`` ended in a segmentation fault at the first gradient,
  and RI-MP2 (``posthf_aux_basis_set``) after an optimization in one, too: the
  copies of the molecule at the new geometries had no auxiliary basis sets.
  The gradient is now that of the fitted energy. The only one there was, with
  exact Coulomb integrals, differs from it by up to 8e-5 hartree/bohr in
  triplet CH2 (UHF, cc-pVDZ with cc-pVDZ-RI). It agrees with finite
  differences of density-fitted PySCF energies within 5e-9 hartree/bohr for
  HF and, with 150 radial shells and an accuracy of 1e-10, within 3e-6 for
  PBE and B3LYP. The auxiliary functions may have any angular momentum, the
  regular ones up to d, as before. Functionals without exact exchange need no
  derivatives of four-centre integrals: the gradient of cysteine
  (PBE/cc-pVDZ, df-weigend) takes 7 s instead of 71 s after the SCF on a
  4-core Xeon X3460. The optimization of an excited state with density fitting
  now stops before the SCF.
* **Basis sets for density fitting.** *df-demon*, *df-dgauss-a1*,
  *df-dgauss-a2* and *df-weigend*, listed in the user's guide and installed
  with the program, were missing from ``niedoida.cfg``, so the program did
  not know them.
* **The basis set cndo** is no longer in ``niedoida.cfg``. Its file was never
  part of the program, so ``basis_set: cndo`` stopped with "can't open basis
  set file".
* **Files of the dipole operator written by** ``output: mesh_london``. The x
  and z components were swapped: the ``.px.alpha.mo`` and ``.px.beta.mo``
  files had the z component and the ``.pz.alpha.mo`` and ``.pz.beta.mo`` files
  the x component. Each file now has the component in its name. All earlier
  releases are affected, so a program that reads these files and swaps them
  back has to stop doing so. The files of the atomic charges, dipoles and
  quadrupoles were right.
* **Occupation numbers of extended Hückel calculations** (``theory: eh``). The
  basis set *eht* has the functions of the valence shells only, but the core
  electrons were counted, too. The file of ``output: molden`` had 5 alpha and 5
  beta electrons in the 6 orbitals of water, which has 8 valence electrons, and
  for F2, with 9 alpha electrons and 8 orbitals, the program wrote past the end
  of an array, with or without ``molden``. Only the valence electrons are
  counted now, also in the checks of ``charge`` and ``multiplicity``. A charge
  that leaves more alpha or beta electrons than there are orbitals ends the
  calculation with "termination: abnormal".
* **SCFs with more electrons than orbitals.** With more alpha or beta electrons
  than orbitals, e.g. for H\ :sup:`2-` in STO-3G, the occupation numbers were
  written past the end of an array, and the calculation went on without the
  electrons left over: it gave H\ :sub:`2`\ :sup:`-` in one orbital the energy
  of H\ :sub:`2`. It now ends with "termination: abnormal" and says how many
  electrons do not fit. The orbitals are counted without those that ``scf:
  threshold_linear_independence`` leaves out. Also:

  - with ``scf: occupations: fermi`` the calculation crashed or read past the
    end of an array if the electrons of a spin filled all the orbitals or none,
    as in the hydrogen atom;
  - the basis set *eht*, which has no functions for the core electrons, gave
    meaningless energies with a theory other than *eh*. Molecules with any of
    the elements B-F now stop with a message.
* **DIIS with linearly dependent basis functions.** SCFs in which ``scf:
  threshold_linear_independence`` left combinations of basis functions out
  converged slowly or not at all, unless the threshold was small: the error
  that DIIS minimizes contained the coupling of the orbitals with these
  combinations, which does not vanish. It is now that of the functions left.
  Water in 6-31G with a threshold of 0.1 now converges in 10 iterations, where
  100 were not enough. Benzene in aug-cc-pVDZ with a threshold of 1e-3 needs 10
  iterations instead of 20, and 11 with ``density_threshold: 1e-8``, where 60
  were not enough. SCFs in which nothing is left out do not change.
* **PBE and PW91 correlation where the density gradient is small.** Where
  grad rho_a = -grad rho_b, as at the centre of a broken-symmetry singlet, the
  total density gradient vanishes while the spin gradients do not. There the
  built-in PBE and PW91 correlation returned NaN for the derivatives with
  respect to gamma_aa, gamma_ab and gamma_bb, and NaN for the energy as well
  where rounding made the total gamma slightly negative. They now give finite
  values, the limits of the derivatives. Wherever the reduced density
  gradient is small, their second derivatives with respect to the gammas,
  which the TD kernels use, had also lost digits: up to 1e-6 relative for PBE
  (3e-5 in density tails) and 1e-7 for PW91. They now agree with a 60-digit
  evaluation to about 1e-14. TDA excitation energies of water with
  PBE/aug-cc-pVDZ do not change in the 8 printed decimals. Energies and
  first derivatives change only by rounding. The third derivatives with
  respect to the gammas were wrong there too, and two of them, with respect
  to (rho_a, gamma_ab, gamma_bb) and (gamma_ab, gamma_bb, gamma_bb), were
  zero everywhere. No calculation uses them yet.
* With more than one MPI process, the exchange-correlation part of the DFT
  gradient was summed only over the grid blocks integrated by each process.
* Grid construction no longer reads past the end of an empty range for a
  point without basis functions, no longer prints "argh" to standard
  output, and logs the largest angular grid used instead of NaN averages
  for an atom without points.
* **Third derivatives of PBE and PW91 correlation in density tails.** Those
  with respect to the densities overflowed to inf or NaN where the spin
  densities were below about 1e-11, and were wrong by orders of magnitude
  just above. They are now finite and accurate to a few 1e-6 relative
  there. No calculation uses them yet. The other values change only by
  rounding.
* **Correlation where the density is almost fully polarized.** VWN, PW92,
  PBE and PW91 correlation computed 1 - zeta, zeta being the spin
  polarization, as a difference, and lost digits where one spin density was
  much smaller than the other, the more the smaller it was. Where it was
  1e-12 of the other, the first derivatives of PBE and PW91 correlation
  (the potential) were off by up to 2e-3 relative, their second derivatives
  (the TD kernels) by up to 4e-4, and the second derivatives of VWN and PW92
  by up to 8e-5. 1 + zeta and 1 - zeta are now computed as 2 rho_a / rho
  and 2 rho_b / rho, and the derivatives of zeta as 2 rho_b / rho^2 and
  -2 rho_a / rho^2; there the first and second derivatives now agree with a
  128-bit evaluation to 1e-10 or better at moderate reduced gradients.
  Energies, and everything where the density is not almost fully
  polarized, change only by rounding.
* **Correlation at low densities.** PW92 correlation, and with it PBE and
  PW91 correlation, computes ln(1 + x) where x is small at low densities
  (about 5e-8 at a density of 1e-14), and PBE and PW91 correlation
  exp(y) - 1 where y is; they were computed as the logarithm of 1 + x and as
  the difference, which keep only the leading digits of x and y. Below
  densities of 1e-10 the energy of PW92 was off by up to 8e-9 relative and
  its second and third derivatives by up to 3e-4; below densities of 1e-4
  and at moderate reduced gradients, the second derivatives of PBE and PW91
  correlation by up to 1.2e-8. VWN correlation lost fewer digits, in
  ln(x^2 / X(x)), a logarithm of a ratio close to 1. They are now computed
  with log1p and expm1, and agree with a 128-bit evaluation: below densities
  of 1e-10 PW92 to 5e-15 in the energy and its first derivatives and 5e-10
  in the higher ones, VWN5 to 3e-9 instead of 5e-8; below 1e-4 and at
  moderate reduced gradients, PBE and PW91 to 4e-11 in all their derivatives
  up to the third. Where the reduced gradient is large (100 to 1000) in
  these tails, PBE and PW91 correlation, epsilon_c + H, is a cancellation of
  two terms of opposite sign, which still costs their first derivatives up
  to 7e-7 (1e-4 before). Elsewhere results change only by rounding.
* **GGA functionals at low densities.** B88, PW91, mPW91, PBE and revPBE
  exchange and PBE and PW91 correlation added 1e-16 to the denominators of
  their reduced density gradients (rho_s^(4/3), kF rho or phi ks rho),
  which changed them where the density is small: s by 6e-7 relative where
  a spin density is 1e-8 and by 3e-4 where it is 1e-10. Where the spin
  densities were between 1e-11 and 1e-8, PW91, PBE and revPBE exchange were
  off by up to 1e-3 relative in the energy and 1.5e-2 in the derivatives
  with respect to gamma, B88 and mPW91 exchange by up to 4e-5, and PBE and
  PW91 correlation by up to 7e-5 and 3e-4; below 1e-11, by up to 0.5 %
  (B88, mPW91) and 24 % (the others). The reduced gradients no longer
  include it, and the term of each spin in the exchange functionals is
  zero where its density is below machine epsilon. In these tails the
  functionals now agree with libxc as closely as at higher densities: to
  5e-15 relative in the energy and 2e-14 in the first derivatives (mPW91
  to 1.5e-8 and 6e-6, as everywhere, its constants differing slightly from
  those of libxc). The third derivatives of PBE and PW91 correlation and of
  PW91 and mPW91 exchange were inf or NaN where the reduced gradient
  exceeded about 1e8, and those of PW91 correlation also at some of the
  lowest densities; they are now finite for reduced gradients up to 1e12.
  No calculation uses them yet. The exchange-correlation energies of the
  hydrogen-like densities of H and He change by less than 1e-13 hartree.
* **Calculations that run out of memory.** Under a limit on the address
  space (``ulimit -v``) they could hang for ever, in a queue until the time
  limit of the job. OpenBLAS maps a buffer of 128 MB for each thread, and
  tries again without end if it cannot; if a thread could not be started,
  the program waited for ever for the threads it had already started; and
  with MPI, the processes that had not failed waited for the one that had.
  An allocation that failed in a thread ended the program without a word in
  the log. Now the buffers of OpenBLAS are reserved at the start, and such a
  calculation ends with ``termination: abnormal``, a reason, such as
  ``memory ran out: std::bad_alloc``, and exit code 1. With MPI, a process
  that fails while the others go on writes the reason to the log and stops
  them all. Results do not change.

Build and dependencies
~~~~~~~~~~~~~~~~~~~~~~

* The kernels of the derivatives of the electron repulsion integrals
  (``gto_d1_kit``) have a generator in the source tree,
  ``gto_d1_kit/generator``, with the history of the old ones. With
  ``NIEDOIDA_GENERATE_GTO_D1`` the build makes them again, in 20 seconds,
  and checks them against the committed ones. The 329 files of the old
  kernels, and their templates and scripts, are gone; the library is 7.2 MB
  instead of 9.1 MB. ``gto_d1_kit_test`` passes, so CI no longer counts it
  as a known failure.
* The user manual is built for every pull request, and an error or a warning
  in it, such as a reference to a keyword that does not exist, fails the check
  (``.github/workflows/manual.yml``). The manual was corrected against the
  program, and has new sections on reading the log, writing the input and
  adding basis sets. New chapters are a tutorial, a guide to choosing the
  method, with tables of what works with what, and troubleshooting. The list
  of keywords is grouped by subject, with those that have no effect at the end
  of each section.
* The built-in functionals are generated as a graph of their
  subexpressions, shared by the energy and all its derivatives. Generating
  each of them (``NIEDOIDA_GENERATE_XC_FUNCTIONALS``) takes a few
  seconds instead of up to 1 h 40 min (PW91 correlation), and the code of
  the correlation functionals is 10 to 30 times smaller. The generated
  functionals are rebuilt when the generator scripts change.
* The code generators use yacas 26.12.0 instead of 1.8.0: run
  ``conan create conan/recipes/yacas --version 26.12.0 --build=missing -s
  compiler.cppstd=23`` once before the next ``conan install``. This version has
  what niedoida's own yacas scripts added to the old one, the derivatives of the
  inverse hyperbolic functions, ``CppForm``, and code generation with common
  subexpressions, so those scripts are gone. All generated code was made
  again. Constants in it are right to the last bit; some of the
  normalization factors of d to h functions on the grid were off by up to
  1e-14 relative. The gradients of the one-electron integrals take 0.9 MB
  of source instead of 1.7 MB. Results change by rounding errors only.

Known issues
~~~~~~~~~~~~

* The symmetry of the molecule is found without regard to the external
  charges and the external electric field; where they break it, the labels
  of the irreducible representations are those of the molecule alone.
* Geometry optimizations cannot have external charges or an external
  electric field.
* The ``fragments`` input key does not work; an input with it is rejected.
* Laplace-transformed MP2 is not available. The types ``laplace_mo``,
  ``laplace_ao``, ``laplace_ao_ls`` and ``laplace_cholesky_df`` of
  ``moller_plesset`` are ignored with density fitting or a UHF reference and
  rejected otherwise.
* MP2 of open shells needs a UHF reference, not ROHF, and cannot use density
  fitting.
* h functions cannot be used: the basis set readers stop at g, and the
  built-in integrals over h functions are wrong.
* Excited states cannot be computed from an ROHF reference, and geometry
  optimizations cannot use one either.
  Excited-state geometry optimization needs an RHF reference with all
  orbitals active and without density fitting, and with DFT it is available
  for singlets only.
* Coupled cluster needs a closed-shell RHF reference without density
  fitting and runs in single-point calculations only. All integrals over the
  active orbitals are kept in memory, the four-virtual block among them
  (about 0.4 GB for 100 virtual orbitals), which the MPI processes share.
* With MPI, excited states need nodes with processors of the same kind.
  Where OpenBLAS uses different kernels, the orbitals of the processes differ
  by rounding, and the excited-state solver, which magnifies the difference,
  hangs or fails.

niedoida 26.12.0
----------------

The first release since 18.10. It brings the build up to date (C++23, Conan 2,
no more bundled third-party packages), adds libint and libxc as optional
back ends, and fixes a number of bugs, several of which change computed
results.

Results that change
~~~~~~~~~~~~~~~~~~~

Results of the calculations below differ from those of 18.10. The new values
were checked against finite differences, PySCF, ORCA or Gaussian, as noted.

* **B88, PW91 and mPW91 exchange.** The generated code dropped the derivatives
  of the inverse hyperbolic functions, so the first and higher derivatives of
  these functionals were wrong (de/dgamma by about 2 %). This affected the
  Kohn-Sham potential, the TDA/TDDFT kernels and the gradients of BLYP, B3LYP,
  B3LYP5, mB3LYP, B2PLYP, PW91, mPW91, mPW91LYP, B3PW91 and mPW2PLYP. B3LYP
  TDA excitation energies in the test suite change by up to 22 cm⁻¹.
* **Analytic SCF gradients with d functions.** One derivative-integral kernel,
  (dp|ds) with respect to the centre of the s function, was wrong, so
  gradients with basis sets containing d functions were wrong and geometry
  optimizations often stopped with "line search does not converge".
* **GGA gradients.** The second derivatives of the atomic orbitals on the grid
  were wrong for all kinds of shells, and the GGA term of the gradient lacked
  a density matrix factor. Analytic DFT gradients now agree with finite
  differences of the energy to about 3e-5 hartree/bohr (the grid weight
  derivatives are not included).
* **TDA oscillator strengths and excited-state symmetry labels.** The
  transition densities of TDA and dressed TDA mixed up the occupied-virtual
  pairs, so oscillator strengths were wrong (divinylbenzene B3LYP/STO-3G:
  0.0003 instead of 1.18 for the bright 1Bu state), and the symmetry labels
  of the states were often wrong. They now agree with ORCA.
* **Nalewajski-Mrozek valences and bond orders.** The results depended on the
  arbitrary orientation of degenerate free-atom orbitals, and so on the
  machine. The reference densities are now symmetric and the configuration
  average is taken in closed form over all orientations; the values change
  (benzene C-C bond order: 1.566, previously between 1.52 and 1.55).
* **g functions with the built-in integrals.** Some rows of the
  cartesian-to-spherical transformation of g (and h) functions were wrong.
  Cysteine HF/cc-pVQZ moves by 3.7e-7 hartree, and its Mulliken charges by a
  few 1e-3 e.
* **Precision of the built-in integrals.** The Boys function is now accurate
  to 3e-15 relative (it lost up to 8e-7 relative for high orders and large
  arguments), and the electron transfer step of the two-electron and density
  fitting integrals is done in the numerically stable direction for each
  primitive. Four-centre integrals in def2-QZVP now agree with libint to
  about 1e-11 (previously up to 1e-5).
* **Density fitting in the SCF.** Density-fitted SCF (a top-level
  ``aux_basis_set``) crashed or produced a zero Coulomb matrix. DF-HF now
  agrees with PySCF to 1e-8 hartree.
* **Electrostatic properties of charged molecules with an input in
  angstrom.** Symmetry was detected before the coordinates were converted to
  bohr, which shifted the origin of the input-frame multipoles.
* **Functionals at full spin polarization.** Built with ``-ffast-math``, the
  spin interpolation of several functionals gave NaN where one of the spin
  densities vanishes, which made the promolecule guess of hydrogen atoms
  loop forever with PW91, mPW91, B3PW91, PBE0 and others. The functionals
  are now built without ``-ffast-math`` and the atomic SCFs are bounded.
* **CPHF.** The linear-response equations are now solved with Eigen's GMRES;
  HF and UHF polarizabilities change by at most 3e-6 au.

New features
~~~~~~~~~~~~

* **libint** (optional, ``NIEDOIDA_USE_LIBINT``, Conan option
  ``with_libint``) computes the one-electron integrals, the four-centre
  electron repulsion integrals and the integrals of density fitting in place
  of the built-in OS1 engine. SCF energies agree with those of the built-in
  engine to 1e-8 hartree.
* **libxc** (optional, ``NIEDOIDA_USE_LIBXC``, Conan option ``with_libxc``)
  evaluates the exchange-correlation functionals in place of the built-in
  code; the functionals offered in the input stay the same.
* **Geometry optimization with DL-FIND**, in cartesian or delocalized internal
  coordinates, in place of PETSc's TAO. The SCF of each step is logged like a
  single point, and a failing SCF ends the job with "termination: abnormal"
  and its reason instead of a truncated log.
* **Regression tests registered with CTest** (``ctest -L smoke`` for the smoke
  tests, ``-DNIEDOIDA_REGRESSION_SUITE=all`` for the full set).
* **Symmetry recognition** was rewritten (2018); ground and excited RCIS states
  are labelled with their irreducible representations, and the principal axis
  of cubic groups and irrep labels with 10-fold and higher axes are handled.

Build and dependencies
~~~~~~~~~~~~~~~~~~~~~~

* C++23 is required (GCC 13, Clang 17, Apple Clang 15, Visual Studio 2022
  17.6 or newer) and CMake 3.23.
* Third-party libraries are managed with Conan 2 instead of the bundled
  ``external_packages``; MPI comes from the system. See the installation
  instructions.
* Armadillo was replaced by Eigen (with OpenBLAS through BLAS and LAPACKE),
  PETSc by DL-FIND and Eigen's GMRES, and many Boost facilities by their
  C++ standard equivalents.
* Binary packages are built for Linux, macOS and Windows, each with the
  built-in integrals and functionals and with libint and libxc.

Other fixes
~~~~~~~~~~~

* The CIS/TDDFT initial guess works for small orbital spaces, requesting more
  excited states than there are fails with a message, and the default number
  of excited states is 3.

Known issues
~~~~~~~~~~~~

* ``use_input_coords: true`` cannot be used: the calculation stops with "Do
  not apply.".
* The ``fragments`` input key does not work.
* h functions cannot be used: the basis set readers stop at g, and the
  built-in integrals over h functions are wrong.

niedoida 18.10
--------------

The first public release (October 2018).
