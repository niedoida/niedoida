# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Runs niedoida on inputs of the generator and reads the logs, so that a change
of the input or of the log which the plugin does not follow shows.

The environment variable NIEDOIDA is the path to the program.
"""

import os
import re
import subprocess
import tempfile
import unittest
from pathlib import Path

from support import NIEDOIDA_ROOT, WATER, generate, read_log

from avogadro_niedoida.methods import METHODS
from avogadro_niedoida.reader import BOHR_TO_ANGSTROM

NIEDOIDA = os.environ.get("NIEDOIDA")

FORMALDEHYDE = {
    "atoms": {
        "elements": {"number": [6, 8, 1, 1]},
        "coords": {"3d": [0, 0, -0.53, 0, 0, 0.67, 0, 0.94, -1.12, 0, -0.94, -1.12]},
    }
}


@unittest.skipUnless(NIEDOIDA, "NIEDOIDA is not set")
class NiedoidaTest(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.directory = Path(directory.name)
        data = NIEDOIDA_ROOT / "data"
        config = (data / "niedoida.cfg").read_text(encoding="utf-8")
        (self.directory / "niedoida.cfg").write_text(
            config.replace("basis_sets/", (data / "basis_sets").as_posix() + "/"),
            encoding="utf-8")

    def run_niedoida(self, cjson, succeeds=True, **options):
        """The molecule read from the log of a calculation."""
        contents, _ = generate(cjson, **options)
        (self.directory / "job.inp").write_text(contents, encoding="utf-8")
        command = [os.path.abspath(NIEDOIDA)]
        if "NUMBER_OF_PROCESSORS" in os.environ:
            command.append("--no-cores=" + os.environ["NUMBER_OF_PROCESSORS"])
        process = subprocess.run(
            [*command, "job.inp"], cwd=self.directory, capture_output=True,
            encoding="utf-8")
        log = self.directory / "job.log"
        self.assertTrue(log.exists(), process.stderr)
        self.assertEqual(
            process.returncode == 0, succeeds,
            contents + log.read_text(encoding="utf-8")[-2000:])
        return read_log(log)

    def check_close(self, got, expected, delta):
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, delta=delta)

    def test_optimization(self):
        result = self.run_niedoida(
            WATER, **{"Title": 'water: "opt" ąę', "Calculation Type":
                      "Geometry Optimization"})
        self.assertEqual(result["name"], 'water: "opt" ąę')
        atoms = result["atoms"]
        self.assertEqual(atoms["elements"]["number"], [8, 1, 1])
        coords = atoms["coords"]
        steps = coords["3dSets"]
        self.assertGreater(len(steps), 2)
        self.assertEqual(coords["3dSetsActive"], len(steps) - 1)
        self.assertEqual(coords["3d"], steps[-1])
        distances = [
            sum((step[i] - step[i + 3]) ** 2 for i in range(3)) ** 0.5
            for step in (steps[0], steps[-1])]
        self.check_close(distances, [0.9496, 0.9584], 5e-3)
        properties = result["properties"]
        self.assertEqual(properties["optimization"], "converged")
        self.assertEqual(properties["energyUnit"], "Hartree")
        self.assertEqual(len(properties["energies"]), len(steps))
        self.assertAlmostEqual(
            properties["energies"][-1], properties["totalEnergy"], delta=1e-6)
        self.assertAlmostEqual(properties["totalEnergy"], -76.276341, delta=1e-4)
        self.check_molden(result, [2.0] * 5, 24)
        self.assertEqual(properties["pointgroup"], "C2v")
        # from the hydrogens to the oxygen in the convention of physics, the
        # hydrogens are at the lower z
        self.check_close(properties["dipoleMoment"], [0, 0, -2.0311], 5e-3)
        self.assertEqual(result["inputParameters"], {
            "basis": "def2-SVP", "functional": "PBE0",
            "task": "Geometry Optimization"})

    def test_excited_states(self):
        result = self.run_niedoida(
            FORMALDEHYDE, **{"Excited States": "RPA (TDDFT, TDHF)",
                             "Number of States": 3})
        spectrum = result["spectra"]["electronic"]
        # three triplets and three singlets
        self.assertEqual(len(spectrum["energies"]), 6)
        self.assertEqual(spectrum["energies"], sorted(spectrum["energies"]))
        self.check_close(spectrum["energies"][:2], [3.17, 4.01], 0.1)
        self.assertEqual(len(spectrum["intensities"]), 6)
        self.assertGreater(max(spectrum["intensities"]), 0.01)
        self.assertEqual(
            set(result["atoms"]["partialCharges"]), {"Mulliken", "Lowdin"})
        properties = result["properties"]
        self.assertLess(properties["homoEnergy"], properties["lumoEnergy"])

    def test_excited_state_optimization(self):
        result = self.run_niedoida(
            FORMALDEHYDE, **{
                "Theory": "HF", "Basis": "3-21G", "Excited States": "TDA (CIS)",
                "Calculation Type": "Excited-State Optimization",
                "States": "Singlets", "Number of States": 2})
        z = result["atoms"]["coords"]["3d"][2::3]
        self.assertGreater(abs(z[0] - z[1]), 1.21)
        self.assertEqual(len(result["spectra"]["electronic"]["energies"]), 2)

    def test_open_shell(self):
        result = self.run_niedoida(
            WATER, **{"Theory": "MP2", "Basis": "6-31G*", "Charge": 1,
                      "Multiplicity": 2, "Excited States": "TDA (CIS)",
                      "Number of States": 2})
        properties = result["properties"]
        self.assertEqual(properties["totalCharge"], 1)
        self.assertEqual(properties["totalSpinMultiplicity"], 2)
        self.assertEqual(properties["theory"], "MP2")
        # PySCF, with the frozen core
        self.assertAlmostEqual(properties["totalEnergy"], -75.745252, delta=1e-5)
        self.assertNotIn("homoEnergy", properties)
        self.assertEqual(len(result["spectra"]["electronic"]["energies"]), 2)
        self.check_molden(result, [1.0] * 9, 2 * 18)

    def test_coupled_clusters(self):
        result = self.run_niedoida(WATER, **{"Theory": "CCSD(T)", "Basis": "cc-pVDZ"})
        # PySCF, with the frozen core
        self.assertAlmostEqual(
            result["properties"]["totalEnergy"], -76.238779, delta=1e-5)
        self.assertEqual(result["inputParameters"]["functional"], "CCSD(T)")
        self.check_molden(result, [2.0] * 5, 24)

    def check_molden(self, result, occupied, no_orbitals):
        """The Molden file, in the form that Avogadro reads: the geometry is
        that of RESULT, and there are NO_ORBITALS orbitals, the first ones with
        the occupation numbers OCCUPIED."""
        text = (self.directory / "job.molden").read_text(encoding="utf-8")
        atoms = text.split("[Atoms] AU\n")[1].split("[GTO]\n")[0].splitlines()
        self.check_close(
            [float(x) * BOHR_TO_ANGSTROM for atom in atoms for x in atom.split()[3:]],
            result["atoms"]["coords"]["3d"], 1e-6)
        occupations = [float(x) for x in re.findall(r"^ Occup= (\S+)$", text, re.M)]
        self.assertEqual(len(occupations), no_orbitals)
        self.assertEqual([x for x in occupations if x], occupied)
        self.assertEqual(len(re.findall(r"^ Ene= \S+$", text, re.M)), no_orbitals)

    def test_failure(self):
        result = self.run_niedoida(
            WATER, succeeds=False,
            **{"Basis": "def2-TZVP", "Calculation Type": "Geometry Optimization"})
        self.assertRegex(result["properties"]["termination"], "^abnormal: .")

    def test_methods(self):
        """niedoida knows all the theories."""
        hydrogen = {"atoms": {"elements": {"number": [1, 1]},
                              "coords": {"3d": [0, 0, 0, 0, 0, 0.74]}}}
        for theory, method in METHODS.items():
            with self.subTest(theory=theory):
                result = self.run_niedoida(
                    hydrogen, **{"Theory": theory, "Basis": "STO-3G",
                                 "D3 Dispersion": method.d3})
                self.assertEqual(result["inputParameters"]["functional"], theory)


if __name__ == "__main__":
    unittest.main()
