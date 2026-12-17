import unittest
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the S1 state of water, CIS/6-31G, at step 0 of a
# geometry optimization (the standard frame, hartree/bohr). The energy and
# the gradient agree with PySCF 2.15 (TDA on RHF, td.nuc_grad_method())
# within 2e-9 hartree and 6e-9 hartree/bohr, and the gradient with central
# finite differences of the energy within 6e-7 hartree/bohr.
class NiedoidaSmokeCaseGradientCis(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-cis")
        cls.steps = cls.read_geometry_steps("smoke-gradient-cis.log")

    def test_energy(self):
        self.assertAlmostEqual(self.steps[0]['energy'], -75.64235923, 7)

    def test_gradient(self):
        expected = [[0.0, 0.0, -0.10376887],
                    [0.0, -0.08753499, 0.05188444],
                    [0.0, 0.08753499, 0.05188444]]
        got = self.steps[0]['gradient']
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
