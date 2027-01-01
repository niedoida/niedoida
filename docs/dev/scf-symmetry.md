# Symmetry in the SCF

`scf: symmetry: abelian` makes the SCF use the largest abelian subgroup H of
the point group whose elements are diagonal in the standard frame: D2h or
one of its subgroups. Every element of H is its own inverse and maps each
AO to ± an AO (`SymmetryData::ao_image`, `ao_sign`), so the group acts on
the AOs by signed permutations, and on the shells and shell pairs by plain
permutations.

The symmetry is used in two places:

* **the orbitals**: the Fock matrix is diagonalized in the symmetry
  orbitals, one irreducible representation at a time, so every orbital
  belongs to one of them and the density is invariant under H;
* **the two-electron part of the Fock matrix**: J and K are built from one
  shell quartet of each orbit of H, a skeleton, and then projected onto the
  invariant matrices.

`scf: symmetry: full` keeps the orbitals in the blocks of H, but J, K,
the exchange-correlation potential and the initial guess use the whole
point group G whenever the densities are invariant under it (see [The full
point group](#the-full-point-group)).

The default is `full`. With `none`, `System::scf_symmetry` is empty, and
the program does what it did before symmetry, with the same quartets in
the same order.

## The pieces

| Piece | Where |
|---|---|
| the subgroup, its action on the AOs, its irreducible representations, `symmetrize()`; G with `full` | `core_kit/symmetry_data.hpp` |
| a group of point operations acting on the AOs (H by signed permutations, G by Wigner blocks per shell) | `core_kit/ao_group_action.hpp` |
| the orthonormal basis in symmetry blocks | `core_kit/orthonormal_basis.hpp`, `niedoida::prepare_scf_basis` |
| the blocked diagonalization | `scf_kit/diagonalize_fock_matrix.hpp` (`LinIndDiagonalizeFockMatrix`) |
| the unique points of the integration grid | `grid_kit/grid_symmetry.hpp`, `grid::GridFactory::symmetry` |
| the exchange-correlation energy, potential and gradient from them | `gto_kit/symmetric_xc_integral_engine.hpp`, made by `gto::XCIntegralEngineFactory` |
| the exchange-correlation kernel and the gradient of an excited state from them | `td_kit/xc_kernel_generator.hpp`, `td_kit/transition_densities.hpp` |
| the shell pairs in orbits and the distinct quartets, for H and G; the choice of the group per build | `core_kit/symmetric_shell_pairs.hpp` (`ReducedShellPairs`), `core::choose_reduction` |
| the skeleton J and K | `StandardJMatrixGenerator`, `StandardKMatrixGenerator`, `CombinedJKMatrixGenerator` |
| the two-electron part of the gradients from the distinct quartets | `core_kit/gradient_quartets.hpp` |
| the operations that leave a state unchanged, for its gradient | `core_kit/gradient_symmetry.hpp` |
| the initial guess averaged over H | `niedoida::initial_density_matrices` |
| the rounding errors of each new density averaged out | `core::restore_symmetry`, called by `scf::RHF`, `UHF` and `ROHF` |
| the degenerate levels of the orbitals, for MP2 and (T) | `posthf_kit/src/levels.hpp` |

`prepare_scf_basis` decides whether the symmetry can be used and says why
not in the `SCF symmetry` section of the log: the molecule kept in the
input frame, external charges, an electric field, no element of H besides
E, or different basis sets on equivalent atoms.

## The skeleton J and K

For a density P invariant under H, the two-electron matrix G(P) is
invariant too, and (Dupuis and King, IJQC 11, 613 (1977))

    G(P) = Π( Σ_q w_q G_q(P) ),

where q runs over one shell quartet of each orbit of H, G_q is the
contribution of quartet q alone, as the builders compute it without
symmetry, w_q is the number of quartets in the orbit of q, and
Π A = (1/|H|) Σ_h h A h⁻¹ is the projection onto the invariant matrices
(`SymmetryData::symmetrize`). The quartets are unordered pairs of shell
pairs, so the elements that swap the bra and the ket count when the orbit
is measured: w_q = |H| / |Stab(q)|, with Stab(q) the elements that map q
to itself, swapped or not.

### Pairs and orbits

`SymmetricShellPairs` starts from the significant pairs of
`SignificantShellPairsGenerator`, adds their images under the group (an
image of a significant pair may be just below the threshold), and sorts the
list into orbits. For each pair it keeps its stabilizer as a bit mask (up
to 128 elements), its orbit and a transporter, an element that takes the
first pair of the orbit to it. The image of a pair under an element is
computed when needed, from the images of its shells and a table of the
pairs by their shells, so the memory does not grow with the order of the
group. The Schwarz factor of a pair is
the largest of its orbit, so all the quartets of an orbit pass or fail the
screening together. Without symmetry the pairs are exactly those of
`SignificantShellPairsGenerator`, in its order, with their own factors.

### The distinct quartets

`DistinctShellQuartetIndexGenerator` runs the bra p over the first pair of
each orbit and the ket k over the pairs from p on, and keeps (p|k) when k
is the smallest of its images under the stabilizer of p:
k = min { h k : h ∈ Stab(p) }. Each orbit of quartets then gives exactly one
(p|k). Because the elements are involutions and H is abelian, a quartet
whose bra and ket are swapped by some element is still met once. The unit
test `symmetry_data/test_symmetric_shell_pairs` checks this, the weights
(Σ w_q = the number of all quartets) and Burnside's count on seven
molecules.

The quartet is handed to the builders as (ab|cd) with (a, b) ≤ (c, d),
the orientation `SignificantShellQuartetIndexGenerator` uses. The
contraction loops (the `AACC` and general cases, which run k from i on),
the accumulation into the upper triangle and the keys of the integral
cache all rely on it.

### When the skeleton is used

Each call of `set_density_matrix` decides it anew (`choose_reduction`):
the densities of both spins, and in an incremental build their changes,
must be symmetric and invariant under H to 1e-10 of their largest element;
with `full`, also under G, or the build reduces with H only.
The largest deviation is reduced over the MPI processes, so all of them
take the same quartets. If the test passes, the densities are replaced by
their projections, the shell-block maxima of the density used for the
screening are taken over each orbit (`SymmetricShellPairs::orbit_max`), the
contraction multiplies each integral by w_q after the threshold test on the
integral itself, and J and K are projected at the end, after the reduction
over threads and processes. Otherwise all the quartets are contracted with
weight 1, as without symmetry.

The log has `symmetry: D2h` (the name of the group used, G or H) or
`symmetry: C1` in each `forming JK` (`forming J`, `forming K`) section
when the SCF uses symmetry; with `output_verbosity: verbose` also the wall
times of the choice and of the projections. C1 is expected for an
incremental build after a density that was not invariant.

### Densities of other irreps

A response or transition density of an irrep Gamma of H has
R(h) P R(h)^T = chi_Gamma(h) P. The matrices of the image of a quartet
under h are then those of the quartet itself, transformed and multiplied by
chi_Gamma(h), so the distinct quartets are enough here too, and the
projection at the end is

    J = 1/|H| sum_h chi_Gamma(h) R(h) J' R(h)^T.

The builders find Gamma from the densities (`SymmetryData::common_irrep`);
the caller does nothing but keep each density in one irrep:

* `ReducedShellPairs::choose` tries this after G and H, for the densities of
  both spins together (CPHF); the log then has the name of H.
* `PseudoFockMultiMatrixGenerator` (TD, the Z-vector equations) takes many
  densities at a time, which may be of different irreps, but each of one;
  if any has parts in several, all the quartets are used for all of them.

G does not help: a density of a degenerate irrep is not multiplied by a
number under all its elements.

In an incremental build the accumulated matrix of the previous densities
is projected along with the new contribution. That is harmless when the
previous build used all the quartets: its matrix is then invariant up to
the error of its density.

### The initial guess

The guess from atomic fragments averages each atom over the degenerate
orbitals of its highest shell; the result is spherical only as far as the
atomic SCF converged, which is not to 1e-10. `initial_density_matrices`
projects the guess, so the first J and K can use the skeleton too. For
Hartree-Fock this changes nothing else: J and K are linear in P, and the
blocked diagonalization already discarded the part of the first Fock
matrix that is not invariant.

## The full point group

With `full`, `SymmetryData` also holds G, the finite point group of the
molecule (D4h for a linear molecule, Ih for an atom, as the symmetry
detection gives them), as an `AOGroupAction` whose subgroup is H. An
element g takes the shells of atom a to the same shells of atom g a
(`perm_rep`), and the AOs of a shell to combinations of the AOs of its
image, by the block of `atomic_ao_rotation` for the shell. The products
come from the 3x3 matrices of the elements, and the unit test checks that
R(g) R(h) = R(gh) and that S and T are invariant.

### The projection and the test

Averaging over all of G would cost |G| dense transforms (120 for Ih). With
one element t of each left coset tH,

    Π_G A = (1/[G:H]) Σ_t R(t) (Π_H A) R(t)ᵀ,

where Π_H takes signed permutations only, and the [G:H] transforms (15 for
Ih, 3 for D6h) run on the threads. A matrix invariant under H is invariant
under G when it is invariant under a few elements that generate G
together with H (`AOGroupAction::generators`: one for D6h and Ih, two for
Td), so the test costs one or two transforms per matrix. A transform
R(t) A R(t)ᵀ goes down whole columns, a shell block at a time, in both of
its passes: C = A R(t)ᵀ, then R(t) C as (Cᵀ R(t)ᵀ)ᵀ. A closed shell checks
and projects its alpha matrices only and copies them to beta.

### The distinct quartets

The bra p is again the first pair of an orbit, and the ket k runs from p
on; (p|k) is kept when k is the smallest of the kets the elements fixing
p leave the quartet with. For an abelian group of involutions these are
the h k, h ∈ Stab(p). In general, when k = t p lies in the orbit of p, the
quartet also comes back with p as the bra and t⁻¹ p as the ket, so the
kets h t⁻¹ p count too (`SymmetricShellPairs::is_distinct`). For C3 or C5,
(p|a p) and (p|a⁻¹ p) are one orbit of quartets but two orbits of
Stab(p). The weight is |G| / |Stab(p) ∩ Stab(k)| plus the elements that
swap p and k, which lie in the coset t Stab(p). The unit test counts the
orbits by Burnside and checks that the distinct quartets cover each
quartet once, for C3v, D3h, Td, D3d, D5h, D6h, D4h, Oh and Ih.

### Which group a build uses

`ReducedShellPairs` holds the pairs of H and of G. Each build takes G if
its densities (and their changes) are invariant under G, H if they are
invariant under H only, and all the quartets otherwise. The exchange-
correlation potential is averaged over the same group (see [The integration
grid](#the-integration-grid)), and the initial guess over G: a potential
averaged only over H would break G by the grid error, about 1e-6, and every
build from the second on would fall back to H.

The orbitals are made in the blocks of H, and the members of a level of G
come from different blocks, so the density has the symmetry of G only up to
the errors of the diagonalizations. These are the rounding errors divided by
the smallest eigenvalues of the overlap matrix: with diffuse functions, or
in a large molecule, 1e-10 to 1e-9, enough to fail the test. One build with
H then makes it worse. The integrals it neglects are not the same for
quartets that only G relates, so the Fock matrix is off by 1e-10, the
densities after it by 1e-6 to 1e-5, and the SCF never comes back to G.
`RHF`, `UHF` and `ROHF` therefore pass each new density to
`core::restore_symmetry`. It averages the densities of both spins over G if
they are invariant to 1e-5, else over H, and the errors do not add up: they
stay below 1e-9 in every iteration. The limit is far from both sides, as a
density that breaks the symmetry is off by more than 1e-3. With
`output_verbosity: verbose` the log has the deviation before the average,
`asymmetry of the density`.

A closed-shell molecule keeps G throughout. An open shell keeps it unless
a degenerate level is partly filled: in O2+ one pi* orbital (of the
blocks of H) is occupied, the alpha density is invariant under D2h only,
and the builds from the second on use D2h. The SCF is the same as with
`abelian` then, except for the first build.

## The integration grid

The angular grids are all oriented along the axes of the standard frame, and
the weights of the partitioning depend on distances only. An operation of
the molecule that takes the angular grids into themselves therefore takes
the points of each atom to those of its image, with the same weights. The
Lebedev grids have the symmetry of the cube, so these are the operations
that only permute the axes and reverse some of them: all of H, and of G the
subgroup K = G ∩ Oh, with Oh along the axes of the frame. K is all of Td, Oh
and D4h (24, 48 and 16 elements), Th in Ih (24 of 120), D2h in D6h (8 of 24)
and H in the groups with an axis of odd order, such as C3v and D5d. The
Gauss-Legendre grids allow only the reversals, so there K is H.

`GridSymmetry` holds these operations and gives the points a multiplicity:
the size of the orbit for one point of each orbit, 0 for the others. For
densities invariant under G,

    E_xc = Σ_u m_u w_u e(u),    V_xc = Π_G( Σ_u m_u w_u v(u) ),

with u over the unique points. The points of K give the average of the
whole grid's V over K, and the average over G ⊇ K of that is the average
over G of V itself. So the energy and the potential are those that the
whole grid gave, to rounding: no result depends on whether the grid is
reduced. With all of G in place of K they would: the elements outside K do
not take the grid into itself, and the energy would change by the error of
the grid.

`SymmetricXCIntegralEngine` chooses the group in each iteration as the J and
K builders do, with `core::choose_reduction`:

| The densities are invariant under | Points | V averaged over |
|---|---|---|
| G | unique under K | G |
| H only | unique under H | H |
| neither | all | nothing |

It averages the densities over the group first, so that the unique points see
exactly symmetric ones, and makes a new grid only when the operations change
(H and K are often the same).

What else to know about the grids:

* Points are left out for their small weights by the same rule as in the
  whole grid, before the multiplication with m, so the unique points are
  those of the same grid.
* The types that adapt the angular grids choose them for the unique atoms
  only, and the other atoms get those of their unique atom.
* Later geometries use the angular grids of the first one again. If the
  first geometry had less symmetry, equivalent atoms may have different
  angular grids. The operations that relate such atoms are left out.
* `angular_s_adaptive` compares norms of the lower triangle of the overlap
  matrix, which depend on the order of the atoms, so its first grid is not
  reduced.
* The grid of VV10 has a symmetry of its own, found in the same way. Its
  double sum goes over pairs of a unique point and any point (see
  [below](#vv10)).
* The kernel of the excited states and polarizabilities uses the points
  unique under H (see [below](#the-exchange-correlation-kernel)).
* The gradients use the unique points, too (see
  [below](#the-gradient)). The properties use the whole grid.

The section `molecular grid construction` of the log has the number of
points of the whole grid (`no_points`), and for a reduced one the number of
operations (`no_symmetry_operations`) and of the points left
(`no_unique_points`).

### VV10

The non-local correlation is a double sum over the points of its own grid,

    E = Σ_i w_i ρ_i (β + F_i/2),    F_i = Σ_j w_j ρ_j Φ_ij

F_i is the same for a point and its images, so the sum over i takes the unique
points with the weights m w, as any other functional does. The sum over j needs
all the points, but nothing has to be computed for them: `VV10IntegralEngine`
evaluates the density at the unique points only, and `grid::VV10` gives each of
their images (`GridSymmetry::other_images`) the same ρ, ω and κ and an equal
part of the weight. The time falls by the number of operations, not by its
square.

The derivatives of E with respect to the density, the weight and the
coordinates of a point include both sums. They are those of the point in the
whole grid, so the potential and the gradient follow from the unique points
like those of the rest of the functional, with the same averages. The average
of the gradient is over the operations of the grid of VV10. They may differ
from those of the main grid: after a less symmetric first geometry, equivalent
atoms may have different angular grids in one of the two only.
`SymmetricXCIntegralEngine` therefore makes its engine again when the
operations of either grid change.

The section `vv10` of the log has the number of points with a density
(`number of points`) and of the unique ones among them
(`number of unique points`).

## What it gains

The quartets fall by up to |H|, but a symmetry plane that holds the whole
molecule maps every shell onto itself, so for planar molecules the orbits
of quartets have at most |H|/2 members: four in D2h. Times of the J and K
builds and of the whole SCF on 24 cores (Xeon Silver 4310), single points
to the default convergence, with the energies equal to the 1e-8 hartree
printed and the same number of iterations:

| Molecule | H | J and K, s (none → abelian) | SCF, s (none → abelian) |
|---|---|---|---|
| benzene HF/cc-pVTZ | D2h | 11.0 → 3.1 (3.5×) | 11.4 → 3.6 |
| naphthalene HF/cc-pVTZ | D2h | 68.0 → 17.7 (3.8×) | 69.1 → 18.6 |
| coronene HF/cc-pVDZ | D2h | 62.5 → 15.1 (4.1×) | 63.6 → 16.0 |
| adamantane B3LYP/cc-pVDZ | D2 | 8.3 → 2.1 (4.0×) | 12.3 → 6.6 |
| C60 HF/6-31G*, 5 iterations | D2h | 177.9 → 25.9 (6.9×) | 179.9 → 27.4 |

These times are from before the grid was reduced; for the exchange-
correlation part see the end of this section.

With `full` the quartets fall by up to |G| (by up to |G|/2 for planar
molecules), and fewer quartets also find more of their integrals in the
integral cache. Times on 8 cores (Xeon E5620), the same single points and
SF6 and ferrocene besides, with the same energies to 1e-8 hartree:

| Molecule | H, G | J and K, s (none / abelian / full) | full vs abelian | SCF, s (none / abelian / full) |
|---|---|---|---|---|
| benzene HF/cc-pVTZ | D2h, D6h | 57.2 / 12.4 / 2.8 | 4.4× | 58.9 / 13.7 / 4.4 |
| coronene HF/cc-pVDZ | D2h, D6h | 341.2 / 80.6 / 24.0 | 3.4× | 346.9 / 85.3 / 29.0 |
| adamantane B3LYP/cc-pVDZ | D2, Td | 45.5 / 7.7 / 0.9 | 8.7× | 66.4 / 28.5 / 21.7 |
| C60 HF/6-31G*, 5 iterations | D2h, Ih | 987.9 / 123.1 / 11.4 | 10.8× | 1000.2 / 132.1 / 20.9 |
| SF6 HF/cc-pVTZ | D2h, Oh | 31.0 / 5.1 / 0.9 | 5.9× | 32.2 / 6.0 / 1.8 |
| ferrocene (D5d) HF/cc-pVDZ | C2h, D5d | 261.5 / 41.1 / 2.0 | 20.9× | 264.5 / 43.4 / 3.3 |
| naphthalene HF/cc-pVTZ | D2h, D2h | 376.3 / 91.6 / 91.6 | 1.0× | 382.3 / 96.4 / 96.4 |

Every build of these used G. The ferrocene SCF took 35, 32 and 14
iterations: the initial guess averaged over C2h alone is not invariant
under D5d (the first energies differ by 0.03 hartree), while with `full`
the guess and every density are; per iteration J and K are 9.1 times
faster than with `abelian`. The none and abelian runs, and the full runs,
were separate jobs on the same node. The
checks of invariance cost 0.03-0.3 s and the projections 0.15-2.9 s
(C60) over a whole SCF. Naphthalene has no symmetry beyond D2h, so `full`
is `abelian` there.

The unique points of the grid, against the whole grid with the potential
averaged, both with `full`: 6-31G* on 4 cores (Xeon X3460), the same
energies to 1e-8 hartree and the same iterations. The time of the
exchange-correlation part includes the construction of the grid.

| Molecule | Operations | Points | Exchange-correlation, s | SCF, s |
|---|---|---|---|---|
| water B3LYP | 4 | 63631 → 17131 | 0.7 → 0.3 (2.6×) | 1.1 → 0.8 |
| ammonia B3LYP | 2 | 74004 → 38143 | 0.8 → 0.5 (1.5×) | 1.3 → 0.9 |
| methane TPSS | 24 | 98554 → 5393 | 2.1 → 0.2 (9.5×) | 2.5 → 0.7 |
| SF6 PBE | 48 | 142824 → 4072 | 4.7 → 0.2 (20.6×) | 5.4 → 1.0 |
| benzene B3LYP | 8 | 224364 → 30145 | 7.2 → 1.0 (7.5×) | 8.2 → 1.8 |
| adamantane B3LYP | 24 | 502658 → 23783 | 39.2 → 2.0 (19.6×) | 41.3 → 4.0 |
| coronene B3LYP | 8 | 704190 → 92952 | 90.5 → 12.7 (7.1×) | 109.2 → 31.8 |
| ferrocene (D5d) B3LYP | 4 | 408260 → 103543 | 39.6 → 10.5 (3.8×) | 42.6 → 13.1 |
| C60 PBE | 24 | 1073244 → 45286 | 438.4 → 22.1 (19.9×) | 514.1 → 100.8 |

VV10 on the unique points, against VV10 on its whole grid with the rest of
the functional on the unique points in both: 6-31G* on 4 cores of a Xeon Silver
4310 (8 cores for the last four molecules), `full`. The energies are the same to
all the digits printed.

| Molecule | Operations | Points | VV10, s | Run, s |
|---|---|---|---|---|
| water ωB97X-V | 4 | 9883 → 2837 | 0.37 → 0.14 (2.6×) | 1.3 → 1.1 |
| ammonia B97M-V | 2 | 12761 → 6734 | 0.49 → 0.25 (2.0×) | 1.6 → 1.3 |
| methane ωB97M-V | 24 | 15636 → 1029 | 0.75 → 0.08 (9.4×) | 1.6 → 1.0 |
| SF6 ωB97X-V | 48 | 21556 → 796 | 1.96 → 0.17 (11.5×) | 3.0 → 1.4 |
| benzene ωB97X-V | 8 | 38928 → 5557 | 4.2 → 0.7 (6.3×) | 5.6 → 2.1 |
| ferrocene (D5d) ωB97X-V | 4 | 69262 → 17807 | 11.4 → 3.1 (3.7×) | 16.5 → 8.1 |
| adamantane B97M-V | 24 | 76894 → 4094 | 10.5 → 0.8 (13.9×) | 13.1 → 3.3 |
| decane B97M-V | 4 | 99316 → 25882 | 17.8 → 4.7 (3.8×) | 24.3 → 11.5 |
| coronene B97M-V | 8 | 113984 → 15890 | 21.5 → 3.1 (6.9×) | 34.2 → 15.2 |

Only the points with a density are counted.

## After the SCF

`scf::SCF::mo_irreps(spin)` gives the irrep of H of each MO, as an index into
`System::scf_symmetry` (`character`, `irrep_label`). It is exact, for the
orbitals of a degenerate level too, because every MO comes from one block. The
labels in the log are those of G, for orbitals that `core::symmetrize_mo`
has mixed within each level; the two sets of orbitals must not be confused.

The response of the closed- or open-shell reference has no elements between
excitations i -> a of different irreps Gamma_i x Gamma_a of H:

* Excited states: `td::excitation_irreps` gives the irrep of each excitation,
  and the Davidson solvers (`misc::davidson_liu_diagonalize`,
  `misc::davidson_rpa`) take them as blocks. Every block has a subspace of its
  own, the products of all of them are computed together, and the roots are
  merged by energy (misc_kit/src/davidson_blocks.hpp). The next root of each
  block is followed until it is certainly above the last one wanted, so no
  state is missed for want of a starting vector in its irrep. A doubly
  excited configuration i -> a, j -> b of the dressed methods is of the irrep
  Gamma_i x Gamma_a x Gamma_j x Gamma_b (`td::DoubleCouplings::irrep`).
* CPHF: `CPHF_Hessian::responses` divides the perturbations into their parts in
  the irreps and solves for an orthonormal basis of those of each irrep. The
  dipole in any frame takes three solutions, those of x, y and z of the
  standard frame, or combinations within an irrep.
* Coupled cluster: see below.
* The label of an excited state is the irrep of G of its transition density
  (`core::MatrixSymmetry`), also for a component of a degenerate state.

### The gradient

The gradient is computed on one atom of each orbit and copied to the
others. The operations that may copy it are those that leave the density of
the state unchanged, which are fewer than G for a component of a degenerate
state. `core::GradientSymmetry` finds them, from the densities and the
transition densities (which may change sign). When they are not all of G the
forces distort the molecule; if the input fixes the group with
`symmetry_group`, the gradient is averaged over it. None of this depends on
`scf: symmetry`, unlike the parts of the gradient below.

Matrices in the AO basis belong to one standard frame, and the frame may turn
by 90 degrees from one step of an optimization to the next.
`core::ao_rotation` turns them; `evaluate_gradient` uses it for the density
and the excited state that it takes from the last step.

#### The two-electron part

The derivatives of the integrals come from the [distinct quartets](#the-distinct-quartets)
(`core::GradientQuartets`). If the densities are invariant under a group, the
quartet g q gives atom g a what q gives atom a, rotated by g, so (Dupuis and King,
J. Chem. Phys. 68, 3998 (1978))

    g_b = 1/|G| Σ_g g g'_a, a = g^-1 b,    g'_a = Σ_q w_q f_a(q),

where q runs over one quartet of each orbit and f_a(q) is the derivative of its
energy with respect to atom a (`core::average_gradient`). g' is needed on all the
atoms of the distinct quartets, also when the gradient is wanted on the unique
ones only. Before, those were the only saving: all the quartets with a centre on
a unique atom were calculated, half of them all for benzene and adamantane.

| | Group |
|---|---|
| ground state, `core::two_electron_energy_gradient` and `exchange_energy_gradient` (also the exchange with density fitting) | G, H or none, as for J and K (`choose_reduction`) |
| excited state, `td::two_electron_gradient` | S, the operations of G (of H with `abelian`) that leave the state unchanged |

For an excited state the integrals are multiplied with products of two
matrices: the density of the ground state and the relaxed difference density,
the transition density and itself, and for a dressed state the matrices of its
couplings. An operation may be used if it leaves both unchanged or turns both
into their negatives. `GradientSymmetry` finds these operations in
`excitation_energy_gradient`, and `scf_group()` makes them a group that acts on the
AOs. That is G for a state that is not degenerate. One component of a degenerate
state has a smaller group, at least H: D2d in methane, D2h in benzene.

The amplitudes have the symmetry of H, because each irrep is solved
separately, but that of G only to the error of their convergence, and so do the
densities made of them. `restore_symmetry` averages these errors out, with the
signs of the transition densities, before any term of the gradient is
calculated. The whole gradient is then the average over S of that without
symmetry, but for terms quadratic in the errors. Averaging the two-electron part
alone would spoil the cancellation of the errors between the terms.

The section `two-electron gradient` of the log gives the group, as `symmetry`, and
the `number of shell quartets`.

Times against all the quartets with a centre on a unique atom, on the same kind
of node (Xeon Silver 4310) with 4 cores; 6-31G*, the first step of an
optimization. The run has the SCF and, for an excited state, the excitation
energies:

| Ground state | Group | Quartets, times fewer | Run, s |
|---|---|---|---|
| adamantane HF | Td | 10.7 | 7.4 → 2.0 |
| adamantane PBE | Td | 10.7 | 7.7 → 2.6 |
| SF6 HF | Oh | 9.9 | 1.5 → 0.5 |
| coronene HF | D6h | 4.6 | 29.5 → 14.0 |
| coronene B3LYP | D6h | 4.6 | 35.3 → 20.2 |
| benzene B3LYP | D6h | 4.9 | 1.45 → 1.00 |
| the same, optimization in 4 steps | D6h | 4.9 | 4.8 → 3.2 |
| decane B3LYP | C2h | 3.0 | 11.1 → 8.3 |

| Excited state | Group | Excited part, s | Run, s |
|---|---|---|---|
| adamantane TDA-PBE, degenerate | D2d | 22.2 → 14.8 | 40.1 → 25.5 |
| adamantane CIS/6-31G, degenerate | D2d | 6.1 → 4.0 | 13.2 → 7.4 |
| benzene TD-CAM-B3LYP | D6h | 2.22 → 1.36 | 6.1 → 3.8 |
| benzene CIS | D6h | 1.03 → 0.48 | 2.5 → 1.5 |
| benzene CIS, E1u | D2h | 1.47 → 0.77 | 3.5 → 2.1 |

The second column counts the quartets by the numbers of shells of the atoms,
without the screening. The energies are the same. The gradients agree to
4e-8 hartree/bohr, in coronene to 1.3e-7, and in the optimization of benzene to
8e-8. That is less than the error of the screening, 3e-7 in adamantane: with a
threshold of 1e-13 instead of 1e-10 both ways give the same digits there.

#### The exchange-correlation part

The exchange-correlation part comes from the
[unique points of the grid](#the-integration-grid). A point u adds a vector
f_a(u) to the gradient on every atom a: through the functions of a, through
the point itself, which moves with its atom, and through the derivatives of
its weight. The image k u adds k f_a(u) to the image of a. So the gradient of
the whole grid is the average

    g_b = 1/|K| Σ_k k g'_a, a = k^-1 b,    g'_a = Σ_u m_u w_u f_a(u)

(`GridSymmetry::average_gradient`), and g' is needed on all the atoms, also
when the gradient is wanted on the unique ones only.

| | Points |
|---|---|
| ground state, `SymmetricXCIntegralEngine::energy_gradient` | as for the potential: unique under K or H, or all |
| excited state, `XCMultiKernelGenerator::excitation_gradient` | unique under H if the ground state and the relaxed difference density are invariant and the transition density belongs to an irrep, else all |

The average is over the operations of the grid only. The potential is averaged
over G, but the gradient of the whole grid does not have the rest of G, and the
one from the unique points is to be the same. The terms of an excited state are
quadratic in its transition density, so they are invariant under H also for
one component of a degenerate state.

Time of the grid part of the gradient and of the whole run, against the
gradient over the whole grid, on the same node with 4 cores: the first step of
an optimization, or all of them where the number is given. For an excited state
the time is that of the excited part of the gradient with all its integrals.

| Ground state | Operations | Grid part, s | Run, s |
|---|---|---|---|
| benzene B3LYP/6-31G* | 8 | 0.76 → 0.07 | 2.6 → 1.9 |
| the same, optimization in 4 steps | 8 | 7.84 → 0.85 | 17.1 → 9.5 |
| benzene cation B3LYP/6-31G* | 8 | 2.89 → 0.34 | 8.2 → 5.0 |
| benzene ωB97X-V/6-31G*, with VV10 | 8 | 1.44 → 0.19 | 8.9 → 3.3 |
| adamantane PBE/6-31G* | 24 | 3.44 → 0.14 | 10.5 → 6.6 |
| SF6 PBE/6-31G* | 48 | 1.27 → 0.04 | 5.1 → 3.4 |
| coronene PBE/6-31G* | 8 | 6.53 → 0.83 | 39.6 → 33.2 |
| ferrocene (D5d) B3LYP/3-21G | 4 | 4.94 → 1.00 | 15.7 → 11.6 |

| Excited state | Operations | Excited part, s | Run, s |
|---|---|---|---|
| benzene TD-B3LYP/6-31G* | 8 | 2.98 → 1.68 | 7.1 → 4.8 |
| ethylene TD-B3LYP/6-31G* | 8 | 1.27 → 0.47 | 3.2 → 2.2 |
| adamantane TDA-PBE/6-31G* | 4 | 52.8 → 40.3 | 91.5 → 71.1 |
| decane TD-B3LYP/6-31G* | 4 | 39.2 → 29.3 | 90.5 → 74.5 |

The grid part falls by more than the number of operations when the whole grid
had to be made for the gradient alone. What is left of the excited part is
mostly the derivatives of the two-electron integrals. The gradients and
energies are the same in all the digits printed.

### The exchange-correlation kernel

The solvers above need the potentials of densities between occupied and virtual
orbitals only, dP = C_o X C_v^T + C_v X^T C_o^T, and only their elements
between the same orbitals. `td::XCMultiKernelGenerator::response` uses this
(`td::TransitionDensities`, td_kit/src/transition_densities.cpp). With phi_i the
occupied orbitals, chi_m the SOs at a point of the grid and Y = C_v X^T,

    rho = 2 sum_i phi_i A_i,    A_i = sum_m chi_m Y_mi.

If the density has the irrep Gamma, phi_i meets only the SOs of the irrep
Gamma_i x Gamma, which divides the work by about |H|.

The potential of such a density belongs to Gamma as well, when the ground state
is invariant under H: V(h r) = chi_Gamma(h) V(r). So phi_i V phi_a has the same
value at all the points of an orbit if Gamma_i x Gamma_a = Gamma, and adds up to
zero over the orbit otherwise. The [unique points of the grid](#the-integration-grid)
under H therefore give the elements in Gamma that the whole grid gives, and the
others are zero. G is of no use here: a density may be one component of a
degenerate irrep of G, and then V(g r) is not plus or minus V(r).
`XCMultiKernelGenerator` chooses in each call:

| The densities | Points | Elements in other irreps |
|---|---|---|
| the ground state is invariant under H, and each of the others belongs to an irrep | unique under H | zero |
| otherwise | all | computed |

The densities of the solvers of the excited states and of the coupled-perturbed
equations belong to irreps, and so do those of the gradient of an excited state (the
relaxed density and the Z-vector), which `set_density_matrix` takes as matrices
in the AO basis. The potential with the third derivatives of the functional in
the equations for the Z-vector (`excitation_potential`) is quadratic in the
transition density, so it is invariant under H. The choice is made on all the
MPI processes together.

A block of the grid drops the functions that are negligible at its points
(`xc_kernel_ao_error`). The blocks of the unique points are smaller and drop
more, which changes the elements by up to 4e-8 of the largest one, within what
the threshold allows; with nothing dropped they agree to 1e-11.

A block of the grid is integrated in the way with the fewest operations, as
estimated in `TransitionDensityIntegrator::set_block`. Multiplications in
matrix products per point and density with a GGA functional, n functions in
the block and o occupied orbitals:

| | matrix products | for benzene/6-31G*, D2h (n = 102, o = 21) |
|---|---|---|
| with the gradients of A_i | 8 n o / \|H\| | 2,142 |
| with grad rho from A_i and W_m = sum_i phi_i Y_mi | 4 n o / \|H\| | 1,071 |
| with the matrices dP, as before | 2 n^2 | 20,808 |

The second way has more products element by element, which take about four times
as long as those in matrix products: it is the fastest without or with
little symmetry, the first one with much symmetry and for meta-GGA functionals,
the third one in large molecules, where a block has few functions but all
the occupied orbitals. Symmetry gains less there, too: a block at one end of
the molecule has few functions together with their images, so almost every
function gives an SO in every irrep. The values of the functions at the points
and the SOs are computed once per pass, whatever the number of densities, and
are most of what is left when it has only a few. Kernel in the excited
states or coupled-perturbed equations, seconds on 4 cores of a Xeon Silver 4310,
before and after:

| | H | kernel | whole calculation |
|---|---|---|---|
| benzene, 6 + 6 TDA states, TPSS/6-31G* | D2h | 31.5 → 6.1 | 39.5 → 14.1 |
| benzene, 10N matrix, PBE0/6-31G* | D2h | 28.0 → 7.5 | 32.8 → 12.5 |
| benzene, 12 + 12 TD-B3LYP states, 6-31G* | D2h | 31.8 → 9.5 | 38.1 → 15.1 |
| benzene cation, 6 TDA states, PBE0/6-31G* | D2h | 12.0 → 4.3 | 18.2 → 10.4 |
| benzene, polarizability, PBE/aug-cc-pVDZ | D2h | 6.6 → 2.9 | 20.2 → 15.6 |
| benzene, 12 + 12 TD-B3LYP states, 6-31G* | none | 50.0 → 31.8 | 62.0 → 43.6 |
| decane, 2 + 2 TD-B3LYP states, 6-31G* | C2h | 38.3 → 34.1 | 62.2 → 58.5 |
| the same | none | 73.7 → 73.4 | 174.9 → 174.1 |

These times are from before the grid was reduced. With the unique points, against
the whole grid, on the same node with 4 cores (Xeon Silver 4310, or X3460 where
marked with *), both with the orbitals blocked by irreps:

| | H | kernel | whole calculation |
|---|---|---|---|
| benzene, 6 + 6 TD-B3LYP states, 6-31G* (*) | D2h | 24.7 → 3.4 (7.3×) | 29.1 → 7.7 |
| benzene, 6 + 6 TDA states, TPSS/6-31G* | D2h | 6.1 → 0.9 (6.8×) | 8.7 → 3.3 |
| benzene, 10N matrix, PBE0/6-31G* | D2h | 8.1 → 1.1 (7.4×) | 10.6 → 3.5 |
| benzene, polarizability, PBE/aug-cc-pVDZ | D2h | 3.0 → 0.4 (7.5×) | 8.5 → 5.9 |
| benzene cation, 6 TDA states, PBE0/6-31G* | D2h | 4.5 → 0.6 (7.5×) | 6.9 → 2.8 |
| adamantane, 6 + 6 TDA states, PBE/6-31G* | D2 | 26.5 → 7.2 (3.7×) | 39.8 → 21.5 |
| coronene, 4 + 4 TDA states, PBE/6-31G* (*) | D2h | 222.3 → 31.9 (7.0×) | 375.2 → 184.2 |
| ferrocene (D5d), 4 + 4 TDA states, B3LYP/6-31G* (*) | C2h | 73.7 → 18.7 (3.9×) | 114.7 → 59.6 |
| decane, 2 + 2 TD-B3LYP states, 6-31G* (*) | C2h | 32.7 → 8.2 (4.0×) | 49.9 → 25.4 |
| benzene, gradient of a TD-B3LYP state, 6-31G* (*) | D2h | 18.4 → 2.5 (7.3×) | 35.4 → 16.6 |

In the last row the kernel is that of the excitation energies (11.1 → 1.5 s) and
of the equations for the Z-vector. The energies, oscillator strengths,
gradients and polarizabilities are the same in all the digits printed, except
for components of a gradient that are zero by symmetry: formaldehyde (PBE0) had
forces of 4e-6 out of its plane, which are now zero.

### Coupled cluster

`posthf::RHFCoupledCluster` stores and computes only the integrals (pq|rs)
and amplitudes whose irreps of H have a totally symmetric product, as the
direct product decomposition of Stanton, Gauss, Watts and Bartlett, J. Chem.
Phys. 94, 4334 (1991), does. The code is in posthf_kit/src:

* `make_orbitals` sorts the correlated orbitals by irrep, and numbers the
  irreps so that the product of g and h is `g ^ h`. Without symmetry, or if
  an orbital has parts in several irreps, there is one irrep, and the same
  code works on dense tensors.
* `Range` gives the orbitals of an index by irrep, `cc::Layout` the place
  of the elements: a tensor is one matrix for each irrep, with the pairs (or
  whatever the indices before the `split` are) with this product as its rows
  and the others as its columns. `cc::einsum` makes one matrix product for
  each irrep of the summed indices, so the equations look the same as without
  symmetry. Operands that are not stored as the product needs them are copied
  first, irrep by irrep; the equations avoid it for the tensors with three or
  more virtual orbitals.
* `cc::transform_integrals` computes the (pq|rs) for one shell pair pq of
  each orbit of H, and transforms rs in blocks, by way of the symmetry
  orbitals. In the second half the (pq|tu) of the pairs pq computed, times
  the size of the orbit, are added to the blocks in the symmetry orbitals
  that the irrep of tu allows; the others would cancel out over the orbit.
* `cc::Triples` keeps, for a triple ijk, the W_ijk^abc whose abc have the
  irrep of ijk, 1/|H| of them, in blocks by the irreps of a and b.
* With MPI the virtual orbitals of each irrep are shared out, so that the
  processes have equal parts of every block.

Each product runs over 1/|H| of the elements of both operands, of the result
too: the (ac|bd) tau_ij^cd and the (T) correction take up to |H|^2 = 64 times
fewer operations with D2h, and the memory is divided by 8. The blocks are
small, and copying and adding them takes a larger part of the time, so the
gain is less than that for small molecules. Seconds on 4 cores of a Xeon
Silver 4310, cc-pVDZ with a frozen core, before and after:

| | integrals | CCSD | (T) | memory of the process |
|---|---|---|---|---|
| benzene | 1.7 → 0.6 | 5.8 → 1.0 | 11.2 → 0.5 | 1.25 → 0.57 GB |
| naphthalene | 9.7 → 2.1 | 88.2 → 4.5 | 195 → 6.7 | 6.1 → 1.3 GB |

### MP2

`posthf::RHF_MP2_IMP_2` (the default `sec_imp`), `posthf::UHF_MP2_IMP_2` and
`posthf::DF_RHF_MP2` take the orbitals by irrep from the same
`make_orbitals` as coupled cluster (posthf_kit/src/orbitals.hpp); for UHF both
spins use symmetry or none does. They share two pieces:

* `KetTransformer` (half_transformation.hpp) makes (x|ai) from the (x|qs) of
  a few functions x, which are AO pairs or auxiliary functions: q in tiles of
  AOs into i, then the SOs of s into the a of their irrep.
* `pair_energy` (mp2_pair_energy.hpp) sums the energy of a pair ij over the
  blocks of K(a,b) = (ai|bj) that symmetry allows.

Between them, conventional MP2 (mp2_imp_2.cpp) computes the integrals of one
shell pair of each orbit of H and stores the (sj|ai), s being an SO, with a
totally symmetric product of the irreps. The (pr|ai) of the pairs pr computed,
times the size of the orbit, are added for each SO s that r is a part of: as
in the transformation of coupled cluster, the images add the same to the
elements kept. All the kinds of pairs of UHF orbitals go through one pass over
the integrals.

Density-fitted MP2 (df_rhf_mp2.cpp) needs the SOs of the auxiliary basis set,
from `core::SymmetryData::basis_set_symmetry`, which gives nothing if atoms
related by symmetry have different auxiliary shells. The matrix J of the
(A|B) and the (ai|A) have a block for each irrep, made from one auxiliary
shell of each orbit, and the (ai|A) are multiplied by the inverse of the
Cholesky factor of J block by block.

The number of integrals falls by up to |H|, and so does the memory; the
products that make the K(a,b) take up to |H|^2 times fewer operations.
Conventional MP2 spends most of its time on the integrals. Seconds of the MP2
part on 4 cores of a Xeon X3460, cc-pVDZ with a frozen core, all D2h, before
and after:

| | MP2 | UHF-MP2 | density-fitted MP2 |
|---|---|---|---|
| benzene | 1.8 → 0.45 | 17.9 → 0.50 | 0.22 → 0.03 |
| naphthalene | 9.1 → 1.5 | 97.5 → 1.9 | 1.07 → 0.11 |
| coronene | 182 → 40 | - | 31 → 1.5 |

Part of the gain does not come from symmetry: the transformation is made of
matrix products now, and UHF-MP2 runs on all the cores and computes the
integrals once instead of three times. With `symmetry: none` naphthalene takes
7.9, 9.9 and 0.63 s.

### Degenerate levels in MP2 and (T)

The rest of G saves work, too: the energies of MP2 and (T) are computed for one
orbital of a degenerate occupied level (posthf_kit/src/levels.hpp). Let F(i,j)
be the energy of a pair, summed over all virtual orbitals. It is a diagonal
element of a matrix over the products ij that G leaves invariant. Summed over
the orbitals j of a whole level, it becomes a diagonal element of an invariant
matrix over the level of i. By Schur's lemma, the symmetric part of this matrix
is a multiple of the identity if the level belongs to one irrep, so that the
sum is the same for each of its orbitals. One orbital i, times their number, is
enough, and this for the more degenerate of the two levels. For a triple it is
one orbital of the most degenerate of three levels. The orbitals within a level
may be any orthonormal ones: an SCF in the blocks of H leaves those of the same
irrep of H undetermined (H_g of I_h has two in the irrep A_g of D2h).

* `occupied_levels` finds the levels from what the elements of G outside H do
  to the orbitals, D(g) = C^T S R(g) C, not from their energies. If D(g) mixes
  occupied with virtual orbitals, or orbitals of different energies, or is not
  orthogonal, the orbitals do not have the symmetry of G, or a level is split
  between the active and the frozen or deleted ones: then all pairs and triples
  are used. An SCF that uses G leaves errors of up to 1e-8 (coronene); the limit
  is 1e-7.
* A level may be larger than an irrep, when two irreps have the same energy by
  accident and their orbitals are mixed. One of its orbitals is then not
  enough. The characters tell: (1/|G|) sum_g [chi(g)^2 + chi(g^2)] / 2 is the
  number of independent symmetric invariant matrices, which has to be 1.
* `distinct_pairs` and `distinct_triples` give the pairs and triples to
  compute, with weights. In a pair, i is the orbital that stands for its level,
  so that conventional MP2 transforms and stores the (sj|ai) for fewer i and j.
  They are what fills its passes, so that it needs fewer of them.
  With a UHF reference the levels of both spins go into one list.
* DCPT2 uses all pairs. Its energy is not linear in the products of the
  integrals, so F is not such a matrix.

The time of (T) falls as the number of triples. Seconds on 4 cores of a Xeon
X3460, with a frozen core, before and after:

| | basis set | G | triples | (T) |
|---|---|---|---|---|
| benzene | cc-pVTZ | D6h | 680 → 385 | 32 → 18 |
| SF6 | cc-pVTZ | Oh | 2600 → 980 | 67 → 26 |
| adamantane | cc-pVDZ | Td | 4060 → 1509 | 196 → 72 |
| coronene | 6-31G | D6h | 27720 → 14763 | 406 → 212 |

MP2 gains less. In conventional MP2 the pairs share the AO integrals, which
take most of the time: 43 → 36 s for coronene (cc-pVDZ, 1485 → 837 pairs),
5.7 → 5.0 s for SF6 (cc-pVTZ, 300 → 112 pairs). The transformed integrals take
as many times less memory as there are fewer pairs, so where they need several
passes, the number of passes falls by this factor. In density-fitted MP2 only
the pair energies become faster, 0.36 → 0.22 s of 1.5 s for coronene.

## Not done

* The derivatives of J and K that the analytic Hessian needs
  (`*CoreGradientGenerator`), and the density-fitted J and its gradient, use
  all the quartets.
* The older implementations of MP2 (`conventional`, `imp` and `minmem`) do
  not use symmetry.
* The integrals of MP2 and coupled cluster are computed for one shell pair of
  each orbit of H, not of G, and CCSD treats all the orbitals of degenerate
  levels.
* The pairs and triples that MP2 and (T) compute for one orbital of a
  degenerate level are not all distinct in the cubic groups: with one orbital
  x of a T2 level fixed, xy and xz have the same energy.
* The orbitals keep the blocks of H, and their labels: blocks of the
  irreducible representations of G (degenerate ones included) are not
  done.
* With `full`, a pure rotation group of odd order (C3, C5) has no
  abelian subgroup besides E and is still refused.
* The elements that map a shell onto itself, such as the plane of a
  planar molecule, save nothing: that needs integrals over symmetry
  orbitals within the shells.
