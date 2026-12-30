# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""The input generator: makes a niedoida input of the options of the dialog and
the molecule.

The input is what the options say, also when niedoida would reject it; the
warnings then tell why.  Options which would only make niedoida calculate
something else than what they seem to mean are left out, with a warning too.
"""

import json

from .elements import SYMBOLS, in_ranges
from .methods import BASIS_SETS, MADE_FOR_D3, METHODS

# the codes of niedoida's td.multiplicity
_STATES = {"Singlets": 1, "Triplets": 2, "Singlets and Triplets": 3}

# the noble-gas core: the elements after it and its number of orbitals
_CORES = ((86, 43), (54, 27), (36, 18), (18, 9), (10, 5), (2, 1), (0, 0))


def _no_core_orbitals(z):
    return next(orbitals for noble_gas, orbitals in _CORES if z > noble_gas)


def _listed(symbols):
    return ", ".join(dict.fromkeys(symbols))


def _atoms(cjson, warnings):
    """The atomic numbers and the coordinates in angstroms."""
    atoms = cjson.get("atoms") or {}
    numbers = (atoms.get("elements") or {}).get("number") or []
    coords = (atoms.get("coords") or {}).get("3d") or []
    if len(coords) != 3 * len(numbers):
        warnings.append("The molecule has no 3D coordinates.")
        return []
    result = [(z, coords[3 * i : 3 * i + 3]) for i, z in enumerate(numbers)]
    known = [(z, r) for z, r in result if 0 < z < len(SYMBOLS)]
    if len(known) != len(result):
        warnings.append("The dummy atoms are left out: niedoida has none.")
    if not known:
        warnings.append("The molecule has no atoms.")
    return known


def _check_electrons(no_electrons, multiplicity, warnings):
    if no_electrons <= 0:
        warnings.append("The charge leaves no electrons in the molecule.")
    elif multiplicity - 1 > no_electrons or (no_electrons - multiplicity) % 2 == 0:
        warnings.append(
            f"A molecule with {no_electrons} electrons cannot have the "
            f"multiplicity {multiplicity}: change the charge or the multiplicity."
        )


def _check_basis(basis, atoms, optimization, warnings):
    basis_set = BASIS_SETS.get(basis)
    if basis_set is None:
        return
    missing = [z for z, _ in atoms if not in_ranges(z, basis_set.elements)]
    if missing:
        warnings.append(
            f"The basis set {basis} has no functions for "
            f"{_listed(SYMBOLS[z] for z in missing)}."
        )
    if optimization:
        with_f = [z for z, _ in atoms if in_ranges(z, basis_set.f_functions)]
        if with_f:
            warnings.append(
                f"niedoida cannot optimize the geometry with {basis}, which has "
                f"f functions on {_listed(SYMBOLS[z] for z in with_f)}. Choose a "
                "smaller basis set, for example def2-SVP or 6-311G**."
            )


def _check_dispersion(theory, method, dispersion, optimization, warnings):
    if dispersion:
        if not method.d3:
            warnings.append(
                f"There are no parameters of the D3 correction for {theory}: "
                "niedoida stops with an error."
                + (
                    " The functional has its own non-local correlation (VV10)."
                    if method.vv10
                    else ""
                )
            )
        elif optimization:
            warnings.append(
                "The D3 correction does not enter the forces: the optimized "
                "geometry is that without it."
            )
    elif theory in MADE_FOR_D3:
        warnings.append(
            f"{theory} was made for the D3 correction, which niedoida does not "
            "turn on by itself."
        )


def _check_excited_state_optimization(theory, method, states, open_shell, warnings):
    if open_shell:
        warnings.append(
            "niedoida optimizes excited states only of closed-shell molecules."
        )
    if method.hf:
        return
    if states == "Triplets":
        warnings.append(
            "With a functional niedoida optimizes only singlet excited states."
        )
    if method.meta or method.vv10:
        warnings.append(
            f"niedoida cannot optimize excited states with {theory}: it is "
            + ("a meta-GGA." if method.meta else "a functional with VV10.")
        )


def generate_input(options, cjson):
    """The answer to Avogadro: the files and the warnings."""
    warnings = []

    theory = options["Theory"]
    basis = options["Basis"]
    charge = int(options["Charge"])
    multiplicity = int(options["Multiplicity"])
    calculation = options["Calculation Type"]
    td = options["Excited States"]
    states = options["States"]

    optimization = calculation != "Single Point"
    excited_state = calculation == "Excited-State Optimization"
    open_shell = multiplicity > 1
    method = METHODS[theory]
    correlated = bool(method.correlation) or method.mp2

    atoms = _atoms(cjson, warnings)
    no_electrons = sum(z for z, _ in atoms) - charge
    if atoms:
        _check_electrons(no_electrons, multiplicity, warnings)
    _check_basis(basis, atoms, optimization, warnings)

    # the lines of the input: strings, and (section, [(keyword, value), ...])
    lines = []

    title = " ".join(str(options.get("Title") or "").split())
    if title:
        lines.append(f"title: {json.dumps(title, ensure_ascii=False)}")
    lines.append(
        "run_type: " + ("geometry_optimization" if optimization else "single_point")
    )
    lines.append(f"theory: {'hf' if method.hf else theory.lower()}")
    lines.append(f"basis_set: {basis.lower()}")

    dispersion = bool(options["D3 Dispersion"])
    if dispersion and method.correlation:
        dispersion = False
        warnings.append(
            "The D3 correction is left out: niedoida has the parameters for "
            f"Hartree-Fock, not for {theory}."
        )
    _check_dispersion(theory, method, dispersion, optimization, warnings)
    if dispersion:
        lines.append("dispersion: d3")

    lines.append(f"charge: {charge}")
    lines.append(f"multiplicity: {multiplicity}")

    if open_shell:
        lines.append(("scf", [("method", "uhf")]))

    # electron correlation
    section, keywords = "moller_plesset", []
    if method.correlation:
        section, *keyword = method.correlation
        keywords.append(keyword)
    if section == "coupled_cluster":
        if open_shell:
            warnings.append(f"{theory} is available only for closed shells.")
        if optimization:
            warnings.append(
                f"niedoida has no forces of {theory}: it is available only for "
                "single points."
            )
    elif correlated and optimization:
        warnings.append(
            f"The MP2 part of {theory} does not enter the forces: the optimized "
            "geometry is that of "
            + ("Hartree-Fock." if method.hf else "the functional without it.")
        )
    if correlated and options["Frozen Core"]:
        frozen = sum(_no_core_orbitals(z) for z, _ in atoms)
        no_beta = (no_electrons - multiplicity + 1) // 2
        if frozen and frozen >= no_beta:
            warnings.append(
                "No orbitals are frozen: there are no electron pairs outside "
                "the cores."
            )
        elif frozen:
            keywords.append(("no_frozen", frozen))
            if open_shell:
                keywords.append(("no_frozen_beta", frozen))
    if keywords:
        lines.append((section, keywords))

    # excited states
    if excited_state and td == "None":
        td = "TDA (CIS)"
        warnings.append(
            "No method for the excited states is chosen: the input has TDA."
        )
    if td != "None" and optimization and not excited_state:
        td = "None"
        warnings.append(
            "The excited states are left out: with them niedoida would optimize "
            "the geometry of an excited state. Calculate them in a single point "
            "at the optimized geometry."
        )
    if td != "None":
        keywords = [("type", "tda" if td.startswith("TDA") else "rpa")]
        no_states = int(options["Number of States"])
        state = int(options["Optimized State"])
        if excited_state and state > no_states:
            no_states = state
            warnings.append(
                f"The number of states is raised to {state}, that of the "
                "optimized one."
            )
        if not open_shell:
            keywords.append(("multiplicity", _STATES[states]))
        keywords.append(("no_states", no_states))
        if excited_state:
            # counted from 0 in the input, and from 1 in the log
            keywords.append(("state_of_interest", state - 1))
            _check_excited_state_optimization(
                theory, method, states, open_shell, warnings
            )
        if correlated:
            warnings.append(
                "The excitation energies are those "
                + (
                    "of Hartree-Fock orbitals, without the correlation."
                    if method.hf
                    else f"without the MP2 part of {theory}."
                )
            )
        lines.append(("td", keywords))

    lines.append("properties:\n  electric:\n    dipole_in_std_frame: true")
    if options["Write Orbitals"]:
        lines.append(("output", [("molden", "true")]))
    lines.append(("units", [("length", "angstrom")]))

    contents = ""
    for line in lines:
        if isinstance(line, tuple):
            section, keywords = line
            line = f"{section}:" + "".join(f"\n  {k}: {v}" for k, v in keywords)
        contents += line + "\n"
    if atoms:
        contents += "atoms:\n"
        for z, (x, y, z_coord) in atoms:
            contents += f"  - {SYMBOLS[z]:<2} {x:14.8f} {y:14.8f} {z_coord:14.8f}\n"
    else:
        contents += "atoms: []\n"

    name = f"{options.get('Filename Base') or 'job'}.inp"
    return {
        "files": [
            {"filename": name, "contents": contents, "highlightStyles": ["default"]}
        ],
        "mainFile": name,
        "warnings": warnings,
    }
