# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""The reader of niedoida logs: makes a CJSON molecule of a log.

A log consists of the sections "begin <name>" ... "end <name>", one within
another, and of the lines "key: value".  A vector is

    key: <n>, <number of values in a row>

and then, for each row of values, a line of labels and a line of values.  A
matrix is

    key: <rows>x<columns>, <number of columns side by side>

and then, for each group of columns, a line of their labels, the rows, which
start with their labels, and an empty line.

Coordinates are in bohr, in niedoida's standard frame, or with use_input_coords
in that of the input.  Dipoles are in e bohr, in the frame that their name says.
"""

import tomllib
from pathlib import Path

from .elements import ATOMIC_NUMBERS

# CODATA 2018
BOHR_TO_ANGSTROM = 0.529177210903
HARTREE_TO_EV = 27.211386245988
E_BOHR_TO_DEBYE = 2.541746473

# Calculations that only help the one the user asked for.
_AUXILIARY_SECTIONS = {"promolecule", "initial guess", "energy gradient"}

_EXCITED_STATE_SECTIONS = {"singlet states", "triplet states", "excited states"}

# The energies of a single point, the best one the last.
_TOTAL_ENERGIES = (
    "total_energy",
    "total_mp2_energy",
    "total_ccsd_energy",
    "total_ccsd(t)_energy",
)

_CALCULATION_TYPES = {
    "single point": "Single Point",
    "geometry optimization": "Geometry Optimization",
}


class LogError(Exception):
    """The file is not a log this reader can use."""


def _read_vector(lines, size):
    n = int(size.split(",")[0])
    values = []
    while len(values) < n:
        next(lines)
        values += [float(value) for value in next(lines).split()]
    return values


def _read_matrix(lines, size):
    """The labels of the rows, and the rows."""
    dimensions, side_by_side = size.split(",")
    no_rows, no_columns = (int(n) for n in dimensions.split("x"))
    side_by_side = int(side_by_side)
    labels = [""] * no_rows
    rows = [[] for _ in range(no_rows)]
    for first in range(0, no_columns if no_rows else 0, side_by_side):
        n = min(side_by_side, no_columns - first)
        next(lines)
        for i in range(no_rows):
            tokens = next(lines).split()
            labels[i] = " ".join(tokens[:-n])
            rows[i] += [float(value) for value in tokens[-n:]]
        next(lines)
    return labels, rows


def _atomic_number(label):
    symbol = "".join(c for c in label if c.isalpha()).upper()
    return 1 if symbol in ("D", "T") else ATOMIC_NUMBERS[symbol]


def _rounded(x, digits):
    return round(x, digits) + 0.0  # which makes -0.0 0.0


def _angstroms(rows):
    return [_rounded(x * BOHR_TO_ANGSTROM, 8) for row in rows for x in row]


class _Log:
    """What the reader takes from the log."""

    def __init__(self):
        self.info = {}
        self.termination = None
        self.reason = None
        self.numbers = None
        self.coordinates = None  # the latest ones
        self.steps = []  # (coordinates, energy) of an optimization
        self.optimization_status = None
        self.point_group = None
        self.energies = {}
        self.orbitals = {}  # (energies, occupations) of each spin
        self.charges = {}
        self.dipoles = {}  # in e bohr, in the frames "std" and "inp"
        self.rotation = None  # to "std" from the frame of the coordinates
        self.states = {}  # (energies in eV, oscillator strengths) of a section

    def read(self, lines):
        sections = []
        step_energy = None

        for line in lines:
            if line.startswith("begin "):
                sections.append(line[6:].strip())
                if sections[-1] == "symmetry":
                    detected_group = None
                continue
            if line.startswith("end "):
                if sections and sections[-1] == line[4:].strip():
                    sections.pop()
                continue
            key, colon, value = line.partition(":")
            if not colon:
                continue
            value = value.strip()
            section = sections[-1] if sections else ""

            if key == "termination":
                self.termination = value
            elif key == "reason":
                self.reason = value
            elif section == "job info":
                self.info[key] = value

            # The group of the molecule, if it is not the one whose irreducible
            # representations are used, comes before it.
            elif section == "symmetry" and key in ("detected_group", "group"):
                detected_group = detected_group or value
            elif section == "symmetry" and key == "finite_group":
                self.point_group = detected_group or value

            elif _AUXILIARY_SECTIONS.intersection(sections):
                continue

            elif key in ("coordinates", "optimized coordinates", "last coordinates"):
                labels, rows = _read_matrix(lines, value)
                self.numbers = [_atomic_number(label) for label in labels]
                self.coordinates = _angstroms(rows)
                if key != "coordinates":
                    # those of the last step, but exactly symmetric
                    if self.steps:
                        self.steps[-1] = (self.coordinates, self.steps[-1][1])
                elif step_energy is not None:
                    self.steps.append((self.coordinates, step_energy))
                    step_energy = None
            elif section == "Geometry optimization" and key == "energy":
                step_energy = float(value)
            elif section == "Geometry optimization" and key == "status":
                self.optimization_status = value

            elif key in _TOTAL_ENERGIES:
                energy = float(value)
                if key == "total_energy" and self._in_ev():
                    energy /= HARTREE_TO_EV
                self.energies[key] = energy
            elif section == "results" and key.endswith("_orbital_energies"):
                spin = key.partition("_")[0]
                self.orbitals[spin] = (_read_vector(lines, value), [])
            elif section == "results" and key.endswith("_orbital_occupations"):
                spin = key.partition("_")[0]
                if spin in self.orbitals:
                    self.orbitals[spin][1][:] = _read_vector(lines, value)
            elif key.endswith(" atomic charges"):
                self.charges[key.partition(" ")[0]] = _read_vector(lines, value)
            elif key.startswith("dipoles (in std-frame) [total"):
                self.dipoles["std"] = _read_vector(lines, value)
            elif key == "dipole (in inp-frame) [total]":
                self.dipoles["inp"] = _read_vector(lines, value)
            elif section == "el-stat-prop" and key == "rotation_to_std_frame":
                self.rotation = _read_matrix(lines, value)[1]

            # With dressing there are several sets of energies, the last ones
            # those of the final states.
            elif section in _EXCITED_STATE_SECTIONS and key == "energies (eV)":
                self.states[section] = (_read_vector(lines, value), [])
            elif section in _EXCITED_STATE_SECTIONS and key == "oscillator_strength":
                if section in self.states:
                    self.states[section][1][:] = _read_vector(lines, value)

    def _in_ev(self):
        return self.info.get("energy unit", "").lower() == "ev"

    def frontier_orbitals(self):
        """The energies of the HOMO and the LUMO of a closed shell in eV."""
        if self.info.get("multiplicity") != "1" or "alpha" not in self.orbitals:
            return None, None
        energies, occupations = self.orbitals["alpha"]
        no_occupied = sum(occupation > 1e-8 for occupation in occupations)
        return tuple(
            round(energies[i] * HARTREE_TO_EV, 4) if 0 <= i < len(energies) else None
            for i in (no_occupied - 1, no_occupied)
        )

    def dipole(self):
        """The dipole moment in debyes, in the frame of the coordinates."""
        # With use_input_coords the coordinates stay in the frame of the input,
        # and the rotation to the standard frame comes with the dipole in it.
        if self.rotation and "std" in self.dipoles:
            dipole = [
                sum(r * x for r, x in zip(column, self.dipoles["std"]))
                for column in zip(*self.rotation)
            ]
            return [_rounded(x * E_BOHR_TO_DEBYE, 5) for x in dipole]

        # The coordinates are in the standard frame if the origin is at the
        # centre of the nuclear charge, and in that of the input otherwise.
        xyz = [self.coordinates[i::3] for i in range(3)]
        nuclear_charge = sum(self.numbers)
        centered = all(
            abs(sum(z * x for z, x in zip(self.numbers, axis))) < 1e-3 * nuclear_charge
            for axis in xyz
        )
        dipole = self.dipoles.get("std" if centered else "inp")
        return dipole and [_rounded(x * E_BOHR_TO_DEBYE, 5) for x in dipole]

    def theory(self):
        """The method of the total energy."""
        theory = self.info.get("theory", "")
        if theory == "HF":
            for method in ("CCSD(T)", "CCSD", "MP2"):
                if f"total_{method.lower()}_energy" in self.energies:
                    return method
        return theory

    def spectrum(self):
        """The excited states of all multiplicities as (energy, oscillator
        strength), sorted by the energy."""
        states = []
        for energies, strengths in self.states.values():
            if len(strengths) != len(energies):
                strengths = [0.0] * len(energies)
            states += zip(energies, strengths)
        return sorted(states)


def _option(option, value):
    """The spelling of value in the list of the generator."""
    text = (Path(__file__).parent / "options.toml").read_text(encoding="utf-8")
    for name in tomllib.loads(text)[option]["values"]:
        if name.lower() == value.lower():
            return name
    return value


def read_log(file):
    """The CJSON molecule of an open log."""
    log = _Log()
    # without a last line that is not complete yet, whose number may be cut
    lines = (line for line in file if line.endswith("\n"))
    if next(lines, "").strip() != "begin niedoida":
        raise LogError("not a log of niedoida")
    try:
        log.read(lines)
    except StopIteration:
        pass  # the calculation still runs, or was killed
    if not log.coordinates:
        raise LogError(
            "the log has no coordinates" + (f": {log.reason}" if log.reason else "")
        )
    return _cjson(log)


def _cjson(log):
    info = log.info
    cjson = {
        "chemicalJson": 1,
        "name": info.get("job title") or info.get("job name") or "niedoida",
        "atoms": {
            "elements": {"number": log.numbers},
            "coords": {"3d": log.coordinates},
        },
    }

    properties = {
        "totalCharge": int(info.get("charge", 0)),
        "totalSpinMultiplicity": int(info.get("multiplicity", 1)),
    }
    if len(log.steps) > 1:
        coords = cjson["atoms"]["coords"]
        coords["3dSets"] = [coordinates for coordinates, _ in log.steps]
        coords["3dSetsActive"] = len(log.steps) - 1
        properties["energies"] = [energy for _, energy in log.steps]
        properties["energyUnit"] = "Hartree"

    # The total energy is that of the last geometry: a single point follows an
    # optimization that has converged.
    if log.energies:
        properties["totalEnergy"] = next(
            log.energies[key] for key in reversed(_TOTAL_ENERGIES) if key in log.energies
        )
    elif log.steps:
        properties["totalEnergy"] = log.steps[-1][1]
    homo, lumo = log.frontier_orbitals()
    if homo is not None:
        properties["homoEnergy"] = homo
    if lumo is not None:
        properties["lumoEnergy"] = lumo
    dipole = log.dipole()
    if dipole:
        properties["dipoleMoment"] = dipole
    if log.point_group:
        properties["pointgroup"] = log.point_group
    theory = log.theory()
    if theory:
        properties["theory"] = theory
    if info.get("basis set"):
        properties["basis set"] = info["basis set"]
    if log.optimization_status:
        properties["optimization"] = log.optimization_status
    if log.termination is None:
        properties["termination"] = "none: the calculation still runs, or was killed"
    elif log.termination != "normal":
        properties["termination"] = f"{log.termination}: {log.reason}"
    cjson["properties"] = properties

    charges = {
        name: values
        for name, values in log.charges.items()
        if len(values) == len(log.numbers)
    }
    if charges:
        cjson["atoms"]["partialCharges"] = charges

    states = log.spectrum()
    if states:
        cjson["spectra"] = {
            "electronic": {
                "energies": [energy for energy, _ in states],
                "intensities": [strength for _, strength in states],
            }
        }

    # with these the input generator starts from the same settings
    parameters = {}
    if info.get("basis set"):
        parameters["basis"] = _option("Basis", info["basis set"])
    if theory:
        parameters["functional"] = _option("Theory", theory)
    if info.get("run type"):
        parameters["task"] = _CALCULATION_TYPES.get(info["run type"], info["run type"])
    if parameters:
        cjson["inputParameters"] = parameters

    return cjson
