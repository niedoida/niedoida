# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""The inputs, and the tables of methods.py compared with niedoida's sources."""

import re
import tomllib
import unittest

from support import NIEDOIDA_ROOT, PLUGIN, WATER, default_options, generate

from avogadro_niedoida.elements import SYMBOLS, in_ranges
from avogadro_niedoida.methods import BASIS_SETS, MADE_FOR_D3, METHODS

WATER_INPUT = """\
title: "a \\"title\\""
run_type: single_point
theory: pbe0
basis_set: def2-svp
charge: 0
multiplicity: 1
properties:
  electric:
    dipole_in_std_frame: true
output:
  molden: true
units:
  length: angstrom
atoms:
  - O      0.00000000     0.00000000     0.10680000
  - H      0.00000000     0.78520000    -0.42730000
  - H      0.00000000    -0.78520000    -0.42730000
"""


def molecule(*numbers):
    """Atoms on the z axis."""
    coords = [x for i in range(len(numbers)) for x in (0.0, 0.0, 1.5 * i)]
    return {"atoms": {"elements": {"number": list(numbers)}, "coords": {"3d": coords}}}


class GeneratorTest(unittest.TestCase):
    def check(self, cjson, options, present=(), absent=(), warnings=()):
        """The input has the texts PRESENT and not the texts ABSENT, and there
        are exactly as many WARNINGS as given, each with its text."""
        contents, got = generate(cjson, **options)
        for text in present:
            self.assertIn(text, contents)
        for text in absent:
            self.assertNotIn(text, contents)
        self.assertEqual(len(got), len(warnings), got)
        for text, warning in zip(warnings, got):
            self.assertIn(text, warning)

    def test_default(self):
        contents, warnings = generate(WATER, Title=' a "title"\n')
        self.assertEqual(contents, WATER_INPUT)
        self.assertEqual(warnings, [])

    def test_open_shell(self):
        self.check(
            WATER,
            {"Charge": 1, "Multiplicity": 2, "Excited States": "TDA (CIS)"},
            ["charge: 1\nmultiplicity: 2\nscf:\n  method: uhf\n",
             "td:\n  type: tda\n  no_states: 5\n"])

    def test_electrons(self):
        message = "9 electrons cannot have the multiplicity 1"
        self.check(WATER, {"Charge": 1}, warnings=[message])
        self.check(WATER, {"Charge": 10}, warnings=["no electrons"])
        self.check(molecule(1, 1), {"Multiplicity": 5}, warnings=["multiplicity 5"])
        self.check(molecule(1, 1), {"Multiplicity": 3})

    def test_wave_function_methods(self):
        self.check(
            WATER, {"Theory": "MP2"},
            ["theory: hf\n", "moller_plesset:\n  order: 2\n  no_frozen: 1\n"])
        self.check(
            WATER, {"Theory": "CCSD(T)", "Frozen Core": False},
            ["theory: hf\n", "coupled_cluster:\n  method: ccsd(t)\n"], ["no_frozen"])
        self.check(
            WATER, {"Theory": "CCSD", "Charge": 1, "Multiplicity": 2,
                    "Calculation Type": "Geometry Optimization"},
            warnings=["only for closed shells", "only for single points"])
        self.check(
            WATER, {"Theory": "MP2", "D3 Dispersion": True},
            absent=["dispersion"], warnings=["not for MP2"])

    def test_double_hybrid(self):
        self.check(
            WATER, {"Theory": "B2PLYP", "Calculation Type": "Geometry Optimization"},
            ["theory: b2plyp\n", "moller_plesset:\n  no_frozen: 1\n"],
            warnings=["without it"])

    def test_frozen_core(self):
        # 1 for C, 5 for Cl, 9 for Zn
        self.check(molecule(6, 17, 30, 17), {"Theory": "MP2"}, ["  no_frozen: 20\n"])
        self.check(
            molecule(8, 1), {"Theory": "MP2", "Multiplicity": 2},
            ["  no_frozen: 1\n  no_frozen_beta: 1\n"])
        self.check(molecule(1, 1), {"Theory": "MP2"}, absent=["no_frozen"])
        self.check(
            molecule(3), {"Theory": "MP2", "Multiplicity": 2},
            absent=["no_frozen"], warnings=["No orbitals are frozen"])

    def test_dispersion(self):
        self.check(WATER, {"D3 Dispersion": True}, ["dispersion: d3\n"])
        self.check(
            WATER, {"Theory": "wB97X-V", "D3 Dispersion": True},
            ["dispersion: d3\n"], warnings=["VV10"])
        self.check(
            WATER, {"Theory": "HF", "D3 Dispersion": True,
                    "Calculation Type": "Geometry Optimization"},
            ["dispersion: d3\n"], warnings=["does not enter the forces"])
        self.check(WATER, {"Theory": "wB97X-D3"}, warnings=["made for the D3"])

    def test_excited_states(self):
        self.check(
            WATER, {"Excited States": "RPA (TDDFT, TDHF)", "States": "Triplets"},
            ["td:\n  type: rpa\n  multiplicity: 2\n  no_states: 5\n"],
            ["state_of_interest"])

    def test_ground_state_optimization_has_no_excited_states(self):
        self.check(
            WATER, {"Excited States": "TDA (CIS)",
                    "Calculation Type": "Geometry Optimization"},
            ["run_type: geometry_optimization\n"], ["td:"], ["left out"])

    def test_excited_state_optimization(self):
        optimization = {"Calculation Type": "Excited-State Optimization"}
        tda = {"Excited States": "TDA (CIS)"}
        self.check(
            WATER, optimization | tda | {"Optimized State": 2, "States": "Singlets"},
            ["run_type: geometry_optimization\n",
             "td:\n  type: tda\n  multiplicity: 1\n  no_states: 5\n"
             "  state_of_interest: 1\n"])
        self.check(
            WATER, optimization | {"Optimized State": 7},
            ["  type: tda\n", "  no_states: 7\n  state_of_interest: 6\n"],
            warnings=["has TDA", "raised to 7"])
        self.check(
            WATER, optimization | tda | {"States": "Triplets"},
            warnings=["only singlet"])
        self.check(WATER, optimization | tda | {"States": "Triplets", "Theory": "HF"})
        self.check(
            WATER, optimization | tda | {"Theory": "wB97M-V"}, warnings=["meta-GGA"])
        self.check(
            WATER, optimization | tda | {"Theory": "wB97X-V"}, warnings=["VV10"])
        self.check(
            WATER, optimization | tda | {"Charge": 1, "Multiplicity": 2},
            warnings=["closed-shell"])

    def test_basis(self):
        optimization = {"Calculation Type": "Geometry Optimization"}
        self.check(
            WATER, optimization | {"Basis": "def2-TZVP"}, warnings=["f functions on O"])
        self.check(molecule(1, 1), optimization | {"Basis": "def2-TZVP"})
        self.check(
            molecule(30, 53, 53), {"Basis": "def2-TZVP"},
            warnings=["no functions for I."])

    def test_molecule(self):
        self.check({}, {}, ["atoms: []\n"], warnings=["no atoms"])
        self.check(
            {"atoms": {"elements": {"number": [1]}}}, {}, ["atoms: []\n"],
            warnings=["no 3D coordinates"])
        self.check(
            molecule(1, 0, 1), {}, ["  - H  ", "3.00000000\n"], ["Xx"],
            ["dummy atoms"])

    def test_every_option(self):
        """All the values of the lists give an input."""
        for name, option in default_options(whole=True).items():
            for value in option.get("values", ()):
                with self.subTest(name=name, value=value):
                    generate(WATER, **{name: value})


class TablesTest(unittest.TestCase):
    """methods.py says about the methods and the basis sets what niedoida's
    sources and manual do."""

    @staticmethod
    def read(path):
        return (NIEDOIDA_ROOT / path).read_text(encoding="utf-8")

    def test_options(self):
        options = default_options(whole=True)
        self.assertEqual(options["Theory"]["values"], list(METHODS))
        self.assertEqual(options["Basis"]["values"], list(BASIS_SETS))

    def test_pyproject(self):
        with open(PLUGIN / "pyproject.toml", "rb") as file:
            avogadro = tomllib.load(file)["tool"]["avogadro"]
        for path in (avogadro["input-generators"][0]["user-options"],
                     avogadro["input-generators"][0]["highlight-styles"]):
            self.assertTrue((PLUGIN / path).is_file())

    def test_methods(self):
        source = self.read("xc_kit/src/xc_methods.cpp")
        source = source[source.index("return {"):source.index("std::string normalized(")]
        # {"name", "display name", functional, exact exchange, MP2, D3{...}, ...
        entries = {
            name.lower(): rest for name, rest in
            re.findall(r'\{"[^"]*", "([^"]*)",(.*?)\},\n(?= *(?:\{"|//|\n|\}))',
                       source, re.S)}
        kinds = {}
        kind = ""
        for line in source.splitlines():
            if line.strip().startswith("//"):
                kind = line.strip()[2:].strip()
            elif match := re.match(r' *\{"([^"]*)"', line):
                kinds[match[1]] = kind
        for name, method in METHODS.items():
            if method.correlation:
                continue
            with self.subTest(name=name):
                self.assertEqual(method.d3, "D3{" in entries[name.lower()])
                self.assertEqual(method.vv10, "VV10{" in entries[name.lower()])
                self.assertEqual(method.meta, "meta-GGA" in kinds[name.lower()])
                self.assertEqual(method.mp2, kinds[name.lower()] == "double hybrids")
        for name in MADE_FOR_D3:
            self.assertTrue(METHODS[name].d3)

    def test_basis_sets(self):
        config = self.read("data/niedoida.cfg")
        files = {
            name: (kind, path) for name, kind, path in
            re.findall(r"name: '?([^'\n]+)'?\s+type: (\w+)\s+file: (\S+)", config)}
        for name, basis_set in BASIS_SETS.items():
            with self.subTest(name=name):
                kind, path = files[name.lower()]
                # niedoida has no h functions
                highest = {
                    z: l for z, l in
                    self.highest_l(kind, self.read("data/" + path)).items() if l < 5}
                elements = range(1, len(SYMBOLS))
                self.assertEqual(
                    [z for z in elements if in_ranges(z, basis_set.elements)],
                    sorted(highest))
                self.assertEqual(
                    [z for z in elements if in_ranges(z, basis_set.f_functions)],
                    sorted(z for z, l in highest.items() if l >= 3))

    @staticmethod
    def highest_l(kind, text):
        """The highest angular momentum of each element of a file."""
        symbols = {symbol.upper(): z for z, symbol in enumerate(SYMBOLS)}
        highest = {}
        if kind == "g94":
            for line in text.splitlines():
                if match := re.match(r"\s*-?([A-Za-z]{1,2})\s+0\s*$", line):
                    z = symbols[match[1].upper()]
                    highest[z] = 0
                elif match := re.match(r"\s*([A-Za-z]+)\s+\d+\s+[\d.]+\s*$", line):
                    l = max("SPDFGHI".index(c) for c in match[1].upper())
                    highest[z] = max(highest[z], l)
        else:  # molcas: "<name> / inline", then the charge and the highest l
            for match in re.finditer(r"/ *inline.*\n\s*(\d+)\.?\s+(\d+)", text):
                highest[int(match[1])] = int(match[2])
        return highest


if __name__ == "__main__":
    unittest.main()
