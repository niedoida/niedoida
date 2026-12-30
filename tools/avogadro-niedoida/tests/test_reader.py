# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""The reader of logs on parts of real ones, which are in data/."""

import io
import unittest
from pathlib import Path

from support import read_log, run_plugin

from avogadro_niedoida.reader import LogError, read_log as read

DATA = Path(__file__).parent / "data"


class ReaderTest(unittest.TestCase):

    def assertAllClose(self, values, expected, delta):
        self.assertEqual(len(values), len(expected))
        for value, expected_value in zip(values, expected):
            self.assertAlmostEqual(value, expected_value, delta=delta)

    def test_optimization(self):
        result = read_log(DATA / "optimization.log")
        self.assertEqual(result["name"], "water opt")
        self.assertEqual(result["atoms"]["elements"]["number"], [8, 1, 1])

        coords = result["atoms"]["coords"]
        self.assertEqual(len(coords["3dSets"]), 6)
        self.assertEqual(coords["3dSetsActive"], 5)
        self.assertEqual(coords["3dSets"][-1], coords["3d"])
        self.assertAllClose(  # the input, moved to the standard frame
            coords["3dSets"][0],
            [0, 0, 0.10682, 0, 0.7852, -0.42728, 0, -0.7852, -0.42728], 1e-6)
        self.assertAllClose(
            coords["3d"],
            [0, 0, 0.119667, 0, 0.754164, -0.478670, 0, -0.754164, -0.478670],
            1e-6)

        properties = result["properties"]
        self.assertEqual(properties["energyUnit"], "Hartree")
        self.assertAllClose(
            properties["energies"],
            [-76.27457491, -76.27516074, -76.27586936, -76.27616612,
             -76.27634123, -76.27634128], 1e-9)
        self.assertAlmostEqual(
            properties["totalEnergy"], -76.27634128, delta=1e-9)
        self.assertEqual(properties["optimization"], "converged")
        self.assertNotIn("termination", properties)
        self.assertEqual(properties["pointgroup"], "C2v")
        self.assertAlmostEqual(properties["homoEnergy"], -8.3107, delta=1e-4)
        self.assertAlmostEqual(properties["lumoEnergy"], 1.7366, delta=1e-4)
        self.assertAllClose(properties["dipoleMoment"], [0, 0, -2.0311], 1e-4)
        self.assertAllClose(
            result["atoms"]["partialCharges"]["Mulliken"],
            [-0.30754738, 0.15377369, 0.15377369], 1e-8)

        # with these the input generator starts, in the spelling of its lists
        self.assertEqual(
            result["inputParameters"],
            {"basis": "def2-SVP", "functional": "PBE0",
             "task": "Geometry Optimization"})

    # An open shell, with the energies in eV.
    def test_open_shell_states(self):
        result = read_log(DATA / "open-shell-states.log")
        properties = result["properties"]
        self.assertEqual(properties["totalSpinMultiplicity"], 3)
        self.assertAlmostEqual(
            properties["totalEnergy"], -39.128239, delta=1e-6)
        self.assertNotIn("homoEnergy", properties)
        self.assertNotIn("3dSets", result["atoms"]["coords"])
        spectrum = result["spectra"]["electronic"]
        self.assertAllClose(
            spectrum["energies"],
            [4.86334761, 6.69324826, 8.27550132, 8.82621289], 1e-8)
        self.assertAllClose(
            spectrum["intensities"], [0.00038634, 0, 0.00155071, 0], 1e-8)

    # With use_input_coords the molecule stays where the input has it, turned
    # away from the standard frame, in which the dipole is (0, 0, -2.5006).
    def test_input_coordinates(self):
        result = read_log(DATA / "input-coordinates.log")
        self.assertAllClose(
            result["atoms"]["coords"]["3d"],
            [1.0756, -0.7198, 0.4205, 0.2458, -0.3825, 0.7360,
             1.2102, -1.6209, 0.6885],
            1e-4)
        self.assertAllClose(
            result["properties"]["dipoleMoment"], [-1.6270, -1.3194, 1.3657], 1e-4)

    # A calculation that still runs, or was killed, can end anywhere: the log
    # has no coordinates yet, or what there is of it is right.
    def test_incomplete_logs(self):
        for path in DATA.glob("*.log"):
            text = path.read_text(encoding="utf-8")
            whole = read(io.StringIO(text))
            sets = whole["atoms"]["coords"].get("3dSets", [])
            energies = whole["properties"].get("energies", [])
            no_molecules = 0
            for size in range(0, text.index("termination: normal"), 23):
                try:
                    result = read(io.StringIO(text[:size]))
                except LogError:
                    self.assertEqual(no_molecules, 0)
                    continue
                no_molecules += 1
                self.assertIn("still runs", result["properties"]["termination"])
                self.assertEqual(result["atoms"]["elements"],
                                 whole["atoms"]["elements"])
                part = result["atoms"]["coords"].get("3dSets", [])
                for i, coordinates in enumerate(part):
                    self.assertAllClose(coordinates, sets[i], 1e-6)
                self.assertEqual(
                    result["properties"].get("energies", []),
                    energies[:len(part)])
                for name, charges in result["atoms"].get(
                        "partialCharges", {}).items():
                    self.assertEqual(
                        charges, whole["atoms"]["partialCharges"][name])
            self.assertGreater(no_molecules, 0)

    def test_failure(self):
        text = (DATA / "optimization.log").read_text(encoding="utf-8")
        text = text.replace(
            "termination: normal", "termination: abnormal\nreason: no luck")
        result = read(io.StringIO(text))
        self.assertEqual(
            result["properties"]["termination"], "abnormal: no luck")

    def test_other_files(self):
        for path in (Path(__file__), DATA / "missing.log"):
            result, message = run_plugin(
                {"operation": "read", "filename": str(path)},
                "niedoida-log", "--read")
            self.assertIsNone(result)
            self.assertTrue(message)
            self.assertNotIn("Traceback", message)


if __name__ == "__main__":
    unittest.main()
