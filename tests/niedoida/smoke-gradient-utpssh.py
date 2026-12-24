import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the formyl radical (doublet) with a hybrid
# meta-GGA and an unrestricted reference, at step 0 of a geometry
# optimization (the input frame, hartree/bohr). It agrees with PySCF 2.15
# (UKS, 100 radial shells, with the grid response) within 5e-5, the
# difference of the grids; xc_gradient of core_kit_test compares the
# exchange-correlation part with finite differences.
class NiedoidaSmokeCaseGradientUtpssh(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-utpssh", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.84954674, 6)

    def test_gradient(self):
        expected = [[-0.00037671, 0.01874709, 0.00059060],
                    [-0.01540265, 0.00236636, -0.00045399],
                    [0.01577935, -0.02111345, -0.00013661]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)

    def test_forces_sum_to_zero(self):
        for k in range(3):
            self.assertAlmostEqual(sum(row[k] for row in self.data.grads[0]),
                                   0, 7)


if __name__ == '__main__':
    unittest.main()
