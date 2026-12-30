# TDDFT / TDKS in niedoida — implementation plan

Base: `dev` = `revival` at 66f5bc4 (2026-12-17). Work happens on the branch
`tddft`.

**Status (2026-12-17):** Phases 1 to 5 are done (in Phase 3, without the optional velocity gauge and rotatory strengths). The table in §1
describes `dev` before Phase 1.

**Terminology.** This plan follows the naming in `td_kit`. **TDKS** means
linear-response time-dependent Kohn–Sham (`TDKS_TDA`, `TDKS_RPA`). **TDDFT**
means the full (non-TDA, Casida/RPA) response. **TDHF** means the same problem
with a Hartree–Fock reference. Real-time propagation of the TDKS equations is a
separate track, outlined at the end.

---

## 1. What `dev` has today

| Path | Status |
|---|---|
| CIS (`td::RCIS`), HF, singlet + triplet | **Correct.** Matches PySCF to 1e-5 eV, oscillator strengths included |
| TDA-TDKS (`td::TDKS_TDA`), GGA / hybrid | **Runs, wrong numbers.** 0.15–0.21 eV too high (§2.1) |
| TDA-TDKS, LDA (svwn, slater, hfvwn) | **Throws** `std::get: wrong index for variant` (§2.2) |
| TDA-TDKS, `multiplicity: 2` only | **Segfault** (§2.3) |
| `type: rpa` (TDHF and TDDFT) | **Segfault.** Parsed but never dispatched (§2.4) |
| Dressed CIS / dressed TDA | Built. Same kernel bug as TDA-TDKS |
| Open-shell reference (UHF/UKS/ROHF) | **Silently wrong.** The restricted code runs on α orbitals only |
| TD geometry optimization | HF singlet: null-deref crash. DFT: TDKS energy combined with a CIS gradient (wrong) |
| Legacy RPA (`tdks_rpa.*`, `tdks_hybrid_rpa.*`, `hybrid_rpa.hpp`) | Dead code: pre-Eigen, uBLAS, old namespaces, not in CMake. Hybrid version only dumps the matrix to a file |
| `xc_kernel_generator.cpp`, `u_matrices.cpp` | Dead code, not in CMake |
| Polarized XC kernel (`update_block_{lda,gga}_polarized`) | Empty stubs |
| Davidson (`misc::davidson_liu_diagonalize`) | Symmetric eigenproblems only. Multi-vector σ is supported |
| Kernel nuclear gradient (`XCMultiKernelGenerator::gradient`), CIS gradient, `d_Fock_oo_vv`, `sigma_gradient` | Present; only the CIS gradient is wired up |
| Tests | `test22`, `smoke-methods-tdab3lyp` (B3LYP TDA; references contain the bug), `test23` (CIS, correct). No `td_kit` unit tests |

Reusable building blocks:
- `core::PseudoFockMultiMatrixGenerator` takes batches of non-symmetric pseudo-densities. One build gives J[P] and K[P].
- `XCMultiKernelGenerator` is a batched f_xc contraction on the grid, for LDA and GGA, unpolarized.
- The small-subspace initial guess is in `RestrictedTD`.
- NTO analysis, symmetry labels and transition dipoles are already in place.

### Measured baseline (H₂O / 6-31G, test23 geometry, excitation energies in eV)

PySCF 2.7.0 references, grid level 5. Niedoida's `b3lyp` = PySCF `b3lypg`; ground-state energies agree to < 1 µEh.

| | S1 | S2 | S3 | S4 | S5 | T1 | T2 | T3 |
|---|---|---|---|---|---|---|---|---|
| HF CIS — niedoida | 9.05046 | 10.87426 | 11.74151 | 13.66375 | 14.64936 | 8.07158 | 9.91061 | 10.18996 |
| HF CIS — PySCF | 9.05046 | 10.87426 | 11.74151 | 13.66375 | 14.64936 | 8.07158 | 9.91061 | 10.18996 |
| B3LYP TDA — niedoida | 7.68673 | 9.73744 | 10.21803 | 12.49259 | 14.45991 | 6.91056 | 8.93814 | 9.15329 |
| B3LYP TDA — PySCF | 7.53619 | 9.57715 | 10.05674 | 12.35074 | 14.12303 | 6.74148 | 8.67625 | 8.98100 |
| PBE TDA — niedoida | 7.44778 | 9.55985 | 9.99409 | 12.35435 | 14.53382 | 6.70105 | 8.72931 | 8.96029 |
| PBE TDA — PySCF | 7.25902 | 9.36573 | 9.77753 | 12.17043 | 14.08008 | 6.48853 | 8.38895 | 8.75040 |
| **TDHF (RPA) — PySCF target** | 8.98615 | 10.79454 | 11.64652 | 13.56191 | 14.59052 | 7.94230 | 9.51984 | 10.05583 |
| **B3LYP RPA — PySCF target** | 7.51439 | 9.57170 | 9.96139 | 12.29195 | 14.03829 | 6.71236 | 8.60142 | 8.95578 |
| **PBE RPA — PySCF target** | 7.23805 | 9.36237 | 9.67211 | 12.09987 | 13.97784 | 6.46699 | 8.33529 | 8.73321 |

Length-gauge oscillator strengths (PySCF):
- TDHF RPA: 0.01211, 0, 0.11963, 0.05428, 0.50823
- B3LYP RPA: 0.00978, 0, 0.10626, 0.06955, 0.45501

---

## 2. Bugs found in the existing TD path

### 2.1 Missing f_ββ kernel block (TDA-TDKS energies wrong; present since the initial public release)
For a closed-shell density the integrator computes only the αα and αβ kernel
blocks. `xc_ints[ββ]` stays zero. `TDKS_TDA` (and `TDKS_DressedTDA`) still form
`fxc_s = 0.5*faa + fab + 0.5*fbb` and `fxc_t = 0.5*faa - fab + 0.5*fbb`. With
`fbb = 0` the effective kernels become ½f_αα ± f_αβ instead of f_αα ± f_αβ.

**Verified:** rebuilding PySCF's A matrix with exactly this defective kernel
reproduces niedoida's PBE and B3LYP singlets and triplets to 1e-4 eV. Everything
else is already correct: the J and c_x·K scaling, the GGA kernel terms and the
transition dipoles.

Related: `XCMultiKernelGenerator::set_density_matrix` declares a local
`const bool m_polarized` (xc_multi_kernel_generator.cpp:82). It shadows the
member, so `reduce()` and `gradient()` read an uninitialized flag.

### 2.2 LDA dispatch
In `do_td.cpp`, `xc_functional.index() == 0` is meant to select
`LocalXCFunctional`, but index 0 is `NoneXCFunctional`. Every LDA therefore
falls into `std::get<GGAXCFunctional>` and throws. Use `std::visit`, or reuse
`XCMultiKernelGeneratorFactory`, which already takes the variant.

### 2.3 Triplet-only DFT
`xc_kernel_gen` is created only inside the singlet block, so `multiplicity: 2`
passes a null pointer to `TDKS_TDA`.

### 2.4 `type: rpa`
Neither branch matches, `rtd` stays null, and the next line dereferences it.

### 2.5 Input keyword
`td_params.diagonalization_threshold` is read from the key
`dress_davidson_threshold` (input_data_specification.yaml:162).
`diagonalization_threshold`, which is the key `docs/user/input_keywords.txt`
lists, is rejected as an unknown field.

### 2.6 No open-shell guard
`do_td` never checks `scf->is_restricted()`.

### 2.7 TD geometry optimization (`evaluate_gradient.cpp`)
- HF singlets construct `TDKS_TDA` with a null kernel factory.
- DFT adds the TDKS energy but uses `energy_gradient_cis`.
- *(Found in Phase 1.)* The CIS gradient itself crashes in
  `td::gradient_from_z_vector` (sigma_gradient.cpp), for triplets too and
  with the pre-change binary as well. On reading:
  - per-unique-atom arrays are indexed by the atom number (`atoms[un_it]`);
  - the no-overlap branch of `CIS_gradient` pushes three empty matrices into
    `u_z_virt_occ` and none into x/y;
  - all three Cartesian components use the same `z_vec[1] - z_vec[0] + z_vec[2]`.

  So TD geometry optimization has never worked on `dev`.

  *(Resolved in Phase 5.)* The old CIS gradient (`cis_gradient`,
  `sigma_gradient`, `d_Fock_oo_vv` and the `gradient` members of the
  `RestrictedTD` classes) is gone; one Lagrangian gradient covers CIS, TDHF,
  TDA and TDDFT.

### 2.8 Dressed CIS crashes *(found in Phase 2)*
`max_no_dressing_iterations` with `theory: hf` segfaults in the first dressing
iteration, at the end of the `restricted dressed cis` section. This happens
with the Phase 1 binary too. Dressed TDA (DFT) runs, and Phase 2 leaves its
results unchanged. No regression test covers dressing.

*(Resolved.)* Dressed CIS and dressed TDA now share one class, which uses
`ResponseBuilder`; `smoke-methods-dressed*` cover them.

---

## 3. Phases

Rough size: S ≈ day(s), M ≈ a week, L ≈ several weeks. Each phase ends with
PySCF-validated regression tests and its own commit(s).

### Phase 0 — Reference harness (S)
- Add `tests/reference/td/make_refs.py` (PySCF): TDA and RPA, singlet and
  triplet, energies and length-gauge f, for:
  - H₂O / 6-31G (above);
  - one molecule with d functions, e.g. formaldehyde / def2-SVP, to exercise spherical AOs;
  - later an open-shell case (NH₂ or CH₂ ³B₁).
- Fix functional equivalences by ground-state energy first: `b3lyp`↔`b3lypg`,
  `b3lyp5`↔`b3lyp5`; check whether `svwn` is VWN5 or VWN-RPA.
- Add `td_kit/test` (ctest), modelled on `core_kit/test`:
  - **Kernel finite-difference test:** f_xc[ΔP] vs.
    (V_xc[P+hΔ] − V_xc[P−hΔ])/2h, using the SCF XC matrix (already validated),
    for symmetric ΔP, for LDA and GGA, in αα, αβ and ββ. This catches §2.1-type
    bugs without PySCF.
  - **Pseudo-Fock test:** J[P] and K[P] for a non-symmetric P, against explicit
    ERIs. Check the full matrix, including the vo block, because Phase 2 needs
    K[P]ᵀ.

**Finite-difference tests done (2026-12-19).** `td_kit/test` (ctest
`td_kit_test`, about 8 s) checks the XC code of `XCMultiKernelGenerator`
against central finite differences of the SCF's XC matrices V_α and V_β
(`gto::XCIntegralEngine`) on the same grid, for SVWN, PBE and B3LYP on water
with d functions:
- V itself, as the derivative of the XC energy;
- the closed-shell f_aa + f_ab and f_aa − f_ab;
- the spin-resolved response potentials, for open-shell and closed-shell
  ground states;
- `excitation_potential`, against differences of the singlet kernel along
  the transition density;
- `excitation_gradient`, against differences in the nuclear coordinates,
  with the grid fixed in space (no grid response, as in the analytic
  gradient).

The ground-state densities occupy every virtual orbital by 0.02, so that
every perturbation density is bounded by a multiple of the ground-state
density. With idempotent densities, perturbations reaching beyond the
occupied orbitals gave finite-difference errors up to 1e-3.

The relative errors are below 2e-8 for all three functionals (8e-8 with
PBE and 1.3e-7 with B3LYP for `excitation_potential`, whose third
derivatives are themselves differences); the tolerance is 1e-6. B3LYP used
to stop at 2e-7 to 6e-7 because of B88 exchange: the GGA code zeroed the
gamma derivatives below machine epsilon, so the B88 potential differed from
the derivative of its energy by 2e-7 relative, whatever the step. The fix
(04e21bd) came with the merge of dev on 2026-12-20.

The pseudo-Fock test is not done; J and K are checked through the agreement
of TDHF with PySCF.

### Phase 1 — Make the existing TDA-TDKS correct (S, do first)
1. Fill the ββ block for unpolarized densities (alias αα). Then build
   `fxc_s = faa + fab` and `fxc_t = faa - fab` explicitly in `TDKS_TDA`,
   `TDKS_DressedTDA` and anywhere else that combines blocks. Fix the shadowed
   `m_polarized`.
2. Make `do_td` build the kernel generator once, before the singlet and triplet
   blocks, through `XCMultiKernelGeneratorFactory` (fixes §2.2 and §2.3).
3. Add guards. `type: rpa` raises a clear "not implemented yet" until Phase 2.
   An open-shell SCF raises a clear error until Phase 4. Every TD geometry
   optimization is rejected until Phase 5, because the CIS gradient crashes
   (§2.7). The guards live in `check_input.cpp`, so they fire before the SCF.
4. Rename the input key to `diagonalization_threshold` and keep
   `dress_davidson_threshold` as a deprecated alias. Update
   `input_data_specification.yaml`, the generated headers and
   `docs/user/input_keywords.txt`.
5. Re-baseline `test22` and `smoke-methods-tdab3lyp` to the PySCF values. Add
   LDA-TDA, triplet-only and PBE-TDA tests at 1e-4 eV.
6. Add a CHANGELOG entry. The changed B3LYP TDA numbers are a correctness fix.

**Done when:** H₂O/6-31G PBE and B3LYP TDA match the PySCF rows above to ≤ 2e-4 eV, singlets and triplets.

### Phase 2 — Full linear response: TDHF and TDDFT (M)
**σ-builder.** One J/K/f_xc build per trial vector b gives both products, so no
extra integrals are needed compared with TDA. With P = C_o b C_vᵀ:
- (A+B)b = Δε∘b + C_oᵀ [ 2J[P] + c_x(K[P] + K[P]ᵀ) + 2f_xc[P_sym] ] C_v
- (A−B)b = Δε∘b + c_x C_oᵀ (K[P] − K[P]ᵀ) C_v

Spin and sign conventions are as in the current `TDKS_TDA` (`F_A = c_x K + J + f`
there). For triplets, drop J and use f_T. HF is c_x = 1 with no kernel, and gives TDHF.

**Refactor.** `RCIS::MultiSigma` and `TDKS_TDA::MultiSigma` are near-duplicates.
Merge them into one `td::ResponseBuilder`, parameterized by:
- c_x;
- an optional kernel generator;
- multiplicity;
- frozen/deleted windows;
- mode (TDA → A·b; RPA → (A+B)b and (A−B)b).

**Solver.** Add `misc::davidson_rpa` (Stratmann–Scuseria–Frisch, JCP 109, 8218 (1998)):
- subspace M± = bᵀ(A±B)b;
- reduced problem via the Cholesky factor or square root of M−; ω² from
  M−^{½} M+ M−^{½};
- recover X+Y and X−Y; residuals; (Δε − ω)⁻¹ preconditioner;
- collapse and restart like the existing Davidson; TDA guess as the start.

Detect a non-positive-definite M± and report a singlet or triplet instability
instead of taking √ of a negative number. This matters for hybrid triplets. Do
not revive the legacy (A−B)(A+B) symmetric-Davidson trick: it is only valid for
c_x = 0, and the legacy preconditioner was wrong there too (Δε instead of Δε²).

**Classes.**
- `td::RTDHF` and `td::TDKS_RPA`, new implementations on the shared builder.
- Delete the legacy files: `tdks_rpa.*`, `tdks_hybrid_rpa.*`, `hybrid_rpa.hpp`,
  `xc_kernel_generator.cpp`.
- Store X and Y separately; normalize (X+Y)ᵀ(X−Y) = 1.
- Transition dipole = √2 Σ (X+Y)_ia μ_ia; f = ⅔ ω |μ|².

**Driver.** Rewrite `do_td` as a single table {HF, DFT} × {TDA, RPA} × {S, T}.
The singlet and triplet blocks are copy-paste today; the printing and NTO code
is shared. Dressed TDA stays TDA-only.

**Done when:**
- TDHF, PBE-RPA and B3LYP-RPA singlets and triplets on H₂O/6-31G match the table to ≤ 2e-4 eV;
- f matches to ≤ 1e-4;
- the formaldehyde case passes;
- new regression tests are in place.

**Done (2026-12-17).**
- `td::ResponseBuilder` (response_builder.cpp) gives A·b, (A+B)·b and
  (A−B)·b from one J/K/f_xc build; `RCIS` and `TDKS_TDA` use it too.
  Dressed CIS/TDA keep their own sigma.
- `misc::davidson_rpa` (misc_kit/src/davidson_rpa.cpp) is the SSF solver.
  It throws `misc::RPAInstability` when M− or M+ is not positive
  definite. Unit tests are in misc_kit/test (dense comparison, subspace
  collapse, B = 0, both instabilities).
- `td::TDKS_RPA` and `td::RTDHF` are in tdks_rpa.cpp. The starting vectors
  are the unit vectors of the lowest Δε: a TDA guess in their span gives the
  same first subspace. (Since then all the solvers start like this, and work
  by the irreps of the excitations: see scf-symmetry.md, "After the SCF".)
- `do_td` is one loop over the multiplicities with a {HF, DFT} × {TDA, RPA}
  dispatch. `check_input` rejects dressing with `type: rpa`.
- The legacy RPA files and `xc_kernel_generator.cpp` are deleted.
- Against PySCF 2.15 (grids.level 5): every water/6-31G case (HF, SVWN,
  PBE, B3LYP; TDA and RPA; S and T, 5 states) to ≤ 3.3e-5 eV and f to
  ≤ 1.4e-6. Formaldehyde/def2-SVP (HF, B3LYP; TDA and RPA) is within
  1.4e-5 eV and 1e-6.
- New tests: smoke-methods-rpahf, smoke-methods-rpapbe (water) and
  smoke-methods-rpab3lyp (formaldehyde, d functions).

### Phase 3 — Output and tooling (S)
- Print dominant X (and Y) amplitudes. Report |Y|² per state for RPA. Use X+Y for NTOs.
- Keep the `energies` / `oscillator_strength` log blocks unchanged so the cclib
  niedoida parser (fork `grzegorzmazur/cclib`, branch `niedoida`) keeps working.
  Extend it if new blocks are added.
- Optional: velocity-gauge f, rotatory strengths (needs ∇ and r×∇ AO integrals).

**Done (2026-12-17).**
- `coefficients` stay the X amplitudes above 0.05 (labels `i->a`), so the
  cclib parser's `etsecs` are unchanged. For `type: rpa` the log adds
  `deexcitation weights` (|Y|² per state, after `energies (eV)`) and, per
  state, `deexcitation coefficients` (Y above 0.05, labels `i<-a`; left out
  when there are none).
- The NTOs come from the transition density X + Y (X for CIS and TDA),
  normalized so that the contributions add up to 1. The NTO blocks number
  the states from 1, like the rest of the output (they counted from 0).
- Against PySCF 2.15 (water/6-31G and formaldehyde/def2-SVP; HF and B3LYP;
  TDA and RPA; S and T): |Y|² to ≤ 1.7e-6, |X| amplitudes to ≤ 2.1e-6, NTO
  contributions to ≤ 2.4e-6. CIS/TDA logs are unchanged; RPA logs change
  only in the NTO block. smoke-methods-rpahf checks |Y|² and the leading
  NTO contributions, reading the log directly, since cclib reads neither.
- The cclib parser needs no change for the new blocks. Since
  grzegorzmazur/cclib c432a598 it also reads `restricted tdhf` as
  `excited_states_method = "RPA"` (the cclib name for TDHF), and the
  transition dipoles as `etdips`.
- The velocity gauge and rotatory strengths are not done. niedoida has no ∇
  or r×∇ integrals, and the overlap derivatives of gto_d1_kit, from which ∇
  could be built, fail their own finite-difference test (gto_d1_kit_test,
  failing before the TD work).

### Phase 4 — Unrestricted response: UCIS, UTDHF, UTDA, UTDDFT (M–L)
- Implement the empty polarized integrators (LDA and GGA, all three spin blocks).
  Extend the Phase 0 finite-difference kernel test to polarized densities.
- Add an unrestricted builder on (X_α, X_β):
  - J from Pα+Pβ;
  - K per spin;
  - f_xc per spin pair;
  - separate o/v windows per spin.

  The same TDA and RPA solvers then work on the concatenated vector.
- Report ⟨S²⟩ for each excited state.
- References: UHF/UKS on NH₂ and CH₂ (PySCF `TDA`/`TDDFT` on UKS).

**Done (2026-12-17).**
- `XCMultiKernelGenerator` has spin-polarized LDA and GGA integrators. A
  spin-resolved `set_density_matrix(Pα, Pβ, δP, true)` takes the ground-state
  density of each spin and one pseudo-density per spin and perturbation, and
  `response_potential(n, s)` returns δV_s = Σ_t f_st δρ_t (with the GGA terms
  through δγ_αα, δγ_αβ, δγ_ββ). The closed-shell path is unchanged and throws
  if given a spin-polarized ground state.
- `td::UnrestrictedTD` builds A, A + B and A − B on the concatenated
  (X_α, X_β) vector: J of P_α + P_β, K and δV_xc per spin, separate occupied
  and virtual windows per spin (`no_frozen` and `no_deleted` apply to both
  spins). TDA uses `davidson_liu_diagonalize` and RPA `davidson_rpa`, with
  unit-vector guesses on the lowest Δε of either spin.
- ⟨S²⟩ of each state from the amplitudes X/|X| (for RPA too) and the overlap
  S = C_αᵀ S_AO C_β of the alpha and beta MOs:
  ⟨S²⟩ = ⟨S²⟩₀ + ‖S_vv X_βᵀ − X_αᵀ S_oo‖² − ‖X_α S_vo‖² − ‖S_vo X_β‖², with
  ⟨S²⟩₀ = S_z² + (N_α + N_β)/2 − ‖S_oo‖² (blocks over all occupied and virtual
  MOs; first index alpha, second beta). It agrees with a brute-force
  determinant expansion (NH₂/STO-3G) to 1e-15.
- `do_td` sends a UHF/UKS reference to the unrestricted path. The log
  section `excited states` holds `energies`, `energies (eV)`, `deexcitation
  weights` (RPA), `ground state S^2`, `S^2`, then per state `state`, `energy
  (eV)`, `symmetry` (from the transition densities, and from the dominant
  configuration, through a spin-resolved `core::state_symmetry`, if they do
  not give it), `alpha coefficients` and `beta
  coefficients` (labelled with each spin's MO numbers) and, for RPA, `alpha
  deexcitation coefficients` and `beta deexcitation coefficients`; then the
  transition dipoles and `oscillator_strength`. There are no NTOs.
  `td: multiplicity` is ignored. `check_input` accepts UHF, still rejects
  ROHF, and rejects dressing with a UHF reference.
- Against PySCF 2.15 (NH₂/6-31G with HF, SVWN, PBE, B3LYP; triplet
  CH₂/def2-SVP with HF, PBE, B3LYP; TDA and RPA; 8 states): excitation
  energies to ≤ 1.5e-6 eV (HF) and ≤ 8.3e-5 eV (DFT, the largest in a
  near-degenerate pair), oscillator strengths to ≤ 3.2e-6, |Y|² to ≤ 2e-7,
  ⟨S²⟩ to ≤ 1.1e-4 (≤ 2e-6 below the near-degenerate pairs), |X| amplitudes
  to ≤ 4e-5. Closed-shell water with UHF, UKS (B3LYP) and frozen/deleted
  orbitals gives exactly the restricted singlets and triplets.
- Smoke tests: smoke-methods-ucis, -utdhf, -utdasvwn, -urpapbe and
  -urpab3lyp. They read the excited states through cclib (its niedoida
  parser reads the unrestricted section since 95841a2d; ⟨S²⟩ comes as the
  spin label √(1 + 4⟨S²⟩) of `etsyms`). Only the ground-state ⟨S²⟩ and
  the de-excitation weights, which cclib has no attribute for, are read
  from the log (`NiedoidaTestCase.read_unrestricted_td_extras`).
- The polarized kernels are checked through the UKS excitation energies,
  and since 2026-12-19 against finite differences of the UKS XC potential
  by `td_kit_test` (see Phase 0).
- The cclib niedoida parser reads the unrestricted section (`etenergies`,
  `etoscs`, `etsyms`, `etsecs` with both spins) since grzegorzmazur/cclib
  95841a2d.

### Phase 5 — Excited-state gradients (L)
- TDA-TDKS gradient first:
  - relaxed density via a Z-vector (CPKS with the kernel; see `cphf_kit`,
    `core_kit/test/DFT_LDA_cpks_test.cpp`, `u_matrices_from_cphf.cpp`);
  - kernel nuclear derivatives (`XCMultiKernelGenerator::gradient` exists);
  - third functional derivatives for GGA. The `d3e_*` fields exist in
    `XCFunctionalData`; verify they are filled for every functional.
- Then RPA gradients (Furche & Ahlrichs, JCP 117, 7433 (2002)).
- Validate against central finite differences and PySCF `td.nuc_grad_method()`.
- Wire them into `evaluate_gradient.cpp` per method and remove the CIS-gradient fallback.
- Fix the CIS gradient first (§2.7) and check it with finite differences.
  Then lift the `check_input` ban on TD geometry optimization, method by method.

**Done (2026-12-17).**
- `td::excitation_energy_gradient` (`td_kit/excited_state_gradient`) is the
  gradient of the excitation energy of a closed-shell reference, from the
  Lagrangian of Furche and Ahlrichs, for CIS, TDHF, TDA and TDDFT (TDA is
  Y = 0). With the normalization (X+Y)ᵀ(X−Y) = 1 and D = 2 C_o C_oᵀ:
  - the unrelaxed difference density T (oo and vv blocks), and the
    potentials of T, of sym(C_o(X+Y)C_vᵀ) and of antisym(C_o(X−Y)C_vᵀ)
    (J, K and the singlet or triplet kernel, through `ResponseBuilder`'s
    pseudo-Fock generator);
  - the Z-vector equation (A+B) Z = −R with the singlet orbital Hessian of
    the ground state, by preconditioned conjugate gradients restarted from
    the true residual every 20 steps;
  - the energy-weighted density W from the Lagrangian blocks and the
    relaxed density P = T + Z;
  - the gradient: one-electron derivatives with P, the overlap derivative
    with W, and the two-electron derivatives of the density products
    (D,P), (X+Y,X+Y), (X−Y,X−Y) contracted shell quartet by shell quartet
    with the OS1 integral gradient engine (`two_electron_gradient`);
  - XC (singlets): `XCMultiKernelGenerator::excitation_potential` (the
    third-derivative term of the right-hand side) and
    `excitation_gradient` (the nuclear derivatives of the kernel term and
    of the XC energy along P), integrated point by point with the
    functional's analytic first and second derivatives; the third
    derivatives are central differences of the second derivatives in ρ and
    γ at each point, with relative steps 1e-4. A first version took global
    finite differences of the integrated XC potential, kernel and
    gradient along the transition density; it was noisy with LYP (errors
    up to 4.5e-5), from tail points where the displaced density goes
    negative.
  - The response builds and the two-electron gradient screen at
    min(`integral_threshold`, 1e-12): with 1e-10 the Z-vector residual
    stalls near 1e-8 and the iterations did not converge.
    The noise of the screened products grows about as the square of the
    number of basis functions, and with 1e-12 the residual still stalled for
    benzene, at 2e-9 to 4e-8. The solver therefore scales the vectors
    shorter than 1 to the norm 1 before the screening, so the noise is
    relative to them; benzene (B3LYP/def2-SVP) then converges in 8
    iterations, to the residual of a screening at 1e-14.
- `evaluate_gradient.cpp` computes the excited state at every step (TDA or
  RPA from `td: type`, CIS for HF with TDA), follows `state_of_interest` by
  the overlap of the X amplitudes with the previous step, and adds the
  excitation gradient to the ground-state gradient. `check_input` allows
  TD geometry optimization with an RHF reference, `no_frozen` and
  `no_deleted` 0, and with DFT singlets only. Dressing: see below.
- Validation (water and HOF/6-31G, step 0 of an optimization, against
  PySCF 2.15 `td.nuc_grad_method()` and central finite differences of the
  niedoida energies, step 1e-4 bohr):
  - HF (CIS and TDHF, singlets and triplets, S1 and a higher state):
    PySCF ≤ 3.2e-8 hartree/bohr (water ≤ 5.5e-9), finite differences
    ≤ 5.5e-7 (the 8 printed decimals of the energy).
  - DFT with a fine grid (100 radial points), the excitation part against
    PySCF: SVWN TDA 5.6e-7, PBE TDA 3.8e-7, PBE RPA 4.0e-7, BLYP TDA 9.0e-7,
    PBE0 TDA 3.6e-7, B3LYP TDA 7.0e-7 (S1) and 6.0e-7 (S2), B3LYP RPA
    5.8e-7 (water) and 2.3e-6 (HOF). The total gradients differ by
    ≤ 5.4e-6, the difference of the two programs' ground-state DFT
    gradients on their grids. Finite differences (B3LYP and BLYP TDA): the
    excitation part within 3.6e-6 and the ground state within 6.3e-6;
    neither includes the derivatives of the grid weights.
  - The S1 (n → π*) state of formaldehyde, CIS/6-31G, optimizes from a
    pyramidal start to a planar structure in 14 steps; PySCF's gradient
    at the final geometry is below 2.5e-5.
- Smoke tests: smoke-gradient-cis, -tdhf-triplet, -pbe-tda, -b3lyp-rpa
  (energy and gradient at step 0, from cclib's `scfenergies` and `grads`)
  and -opt-cis (the optimization, converged by cclib's `optdone`, which
  reads niedoida's `status: converged` since grzegorzmazur/cclib
  df04fc47).
- Not covered: unrestricted references, frozen or deleted orbitals,
  DFT triplets (they need the spin-flip kernel's third
  derivatives) and the grid-weight derivatives of the excitation part.
  The ground-state DFT gradient has had them since niedoida/niedoida
  PR 59, merged into tddft on 2026-12-20 (`grid: weights_gradient`,
  default true), so the total excited-state DFT gradient now mixes a
  ground state with grid response and an excitation part without.

**Gradients of dressed states** (December 2026).
- Every dressed state is an eigenvector of a bordered matrix
  ((S, H), (H^T, E)), with S = A or A ± B, also the one on which the
  iterations of `dress_method: iterative` converge, and its energy is
  stationary in the normalized amplitudes (X, Y, and those of the
  configurations). With these fixed,

      d omega = d(XY part) + sum_D V^D . d h_D + sum_D w_D d E_D,

  where h_D are the couplings, V^D and w_D come from
  `DoublesBorder::derivatives` (which includes the subtraction). With
  E_D from orbital energies the last term is a set of weights of
  eps_p; with E_D from excitation energies it adds the undressed states of
  the single excitations, each with its weight. So
  `excitation_energy_gradient` takes a weighted sum of states, couplings and
  orbital energies (`ExcitationEnergyTerms`), with one Z-vector equation.
- The couplings use the Hartree-Fock Fock matrix of the orbitals, whatever
  the functional.
- h_D and eps_p depend on particular orbitals, not only on the occupied and
  the virtual spaces, so the Lagrangian also needs multipliers of F_pq = 0
  within each of them, (N_pq - N_qp) / (eps_p - eps_q) up to a factor. For
  degenerate p and q the numerator is zero if the energy does not depend on
  their choice. If it is not, there is no gradient, and the calculation stops.
- `ExcitedStateFollower` follows the state (overlap of all the amplitudes)
  and the orbitals of the configurations (overlap of the orbitals). At the
  first geometry with `iterative` it runs the iterations and takes the state
  they find. The undressed state is not enough to choose it: for FOOH (PBE)
  the most similar bordered state was another one at one of five geometries
  0.008 bohr apart.
- Validation, 4-point finite differences along two random directions
  (6-31G; HNO, H2CO, stretched H2CO, FOOH, NH3, BH; HF, PBE, PBE0, B3LYP,
  CAM-B3LYP; TDA and RPA, both kinds of E_D, subtraction, configurations of
  three and four different orbitals; weights of the configurations up to 1;
  fixed grid): within 8e-7 hartree/bohr, except near the avoided crossing of
  FOOH, where the error of the finite differences falls from 3.3e-5 to 4e-7
  as the step goes from 0.008 to 0.002 bohr. Degenerate states have no such
  derivative and are off, with opposite signs in the two components.
- Smoke tests: smoke-gradient-dressedtda, -dressedrpa, -dressediterative,
  -opt-dressedrpa, -opt-dressediterative.

### Phase 6 — Performance (M, optional)
- DF-J (and, for hybrids, DF-K) in the response builder. The SCF already has
  `denfit_j_matrix_generator` and `combined_jk_matrix_generator`.
- Irrep-blocked guesses (labels are already computed after the fact).
- Tune `integral_threshold` and screening for response densities.

### Out of scope for now
- **Range-separated hybrids** (CAM-B3LYP, ωB97X). The ground state has no
  erf-attenuated exchange; this needs attenuated ERIs in both SCF and TD.
- **Meta-GGA kernels.** `xc::XCFunctional` has no meta-GGA alternative.
- **Real-time TDKS.** If that is what "TDKS" is meant to be, it is a separate
  module:
  - complex density matrix and Fock builds (complex P in J/K/V_xc);
  - an ETRS or Magnus-2 propagator;
  - δ-kick and dipole time series → spectrum via FFT.

  It could reuse the SCF Fock generators and the Phase 1/2 results as a
  cross-check (linear-response limit).

---

## 4. Suggested order and checkpoints
1. Phase 0 kernel and pseudo-Fock unit tests, then Phase 1 → commit (bug-fix release candidate).
2. Phase 2 → commit (TDHF/TDDFT feature).
3. Phase 3.
4. Phase 4 and Phase 5 are independent of each other once Phase 2 lands, and can proceed in parallel.
5. Phase 6 when production-size molecules are needed.
