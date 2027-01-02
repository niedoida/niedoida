import math
import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Geometry optimization with f functions: the gradients of the HF ground state
# (cc-pVTZ) and of the lowest singlet of CIS (def2-TZVP) of a distorted water
# molecule, in the frame of the input, and the HF/def2-TZVP minimum.  The
# references are PySCF 2.7's.  niedoida used to stop with "geometry
# optimization for systems with orbitals f or higher not yet implemented".
class NiedoidaSmokeCaseGradientOptF(NiedoidaTestCase):

    NAME = "smoke-gradient-opt-f"

    @classmethod
    def setUpClass(cls):
        cls.ground = cls.run_calculations(cls.NAME, converges=False)
        cls.excited = cls.run_variant(
            cls.NAME, "cis", "basis_set: cc-pvtz\n",
            "basis_set: def2-tzvp\n"
            "td:\n"
            "  type: tda\n"
            "  multiplicity: 1\n"
            "  no_states: 4\n"
            "  state_of_interest: 0\n"
            "  diagonalization_threshold: 1e-7\n",
            converges=False)
        cls.minimum = cls.run_variant(
            cls.NAME, "minimum",
            "basis_set: cc-pvtz\n"
            "theory: hf\n"
            "use_input_coords: true\n"
            "\n"
            "geometry_optimization:\n"
            "  max_no_steps: 1\n",
            "basis_set: def2-tzvp\n"
            "theory: hf\n"
            "\n"
            "geometry_optimization:\n"
            "  gradient_tolerance: 1e-5\n")

    def check_gradient(self, data, expected):
        got = data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)

    def test_ground_state(self):
        energy = utils.convertor(self.ground.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.05320868, 6)
        self.check_gradient(self.ground,
                            [[0.00330509, 0.03941404, 0.02633513],
                             [0.00112431, 0.01652592, -0.00082834],
                             [-0.00442940, -0.05593996, -0.02550679]])

    def test_excited_state(self):
        self.check_gradient(self.excited,
                            [[-0.00155792, -0.00058091, -0.06890031],
                             [-0.00237964, -0.04615727, 0.03684101],
                             [0.00393755, 0.04673818, 0.03205930]])

    def test_minimum(self):
        log = self.NAME + "-minimum.log"
        self.assertEqual(self.log_value(log, "status"), "converged")
        self.assertAlmostEqual(float(self.log_value(log, "total_energy")),
                               -76.05957882, 6)
        o, h1, h2 = self.minimum.atomcoords[-1]
        r1, r2 = math.dist(o, h1), math.dist(o, h2)
        self.assertAlmostEqual(r1, 0.94205, delta=1e-4)
        self.assertAlmostEqual(r2, 0.94205, delta=1e-4)
        angle = math.acos((r1**2 + r2**2 - math.dist(h1, h2)**2) /
                          (2 * r1 * r2))
        self.assertAlmostEqual(math.degrees(angle), 106.508, delta=0.02)


if __name__ == '__main__':
    unittest.main()
