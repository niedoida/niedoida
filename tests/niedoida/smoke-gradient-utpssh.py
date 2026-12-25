import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the formyl radical (doublet) with a hybrid meta-
# GGA and an unrestricted reference, at step 0 of a geometry optimization
# (the input frame, hartree/bohr). With 75 radial shells it agrees with PySCF
# 2.15 (UKS, 100 radial shells, with the grid response) within 5e-5, the
# difference of the grids; on the default grid, as here, the energy is 6e-7
# and the gradient 1.9e-5 off those with 200 radial shells of 974 points.
# xc_gradient of core_kit_test compares the exchange-correlation part with
# finite differences.
class NiedoidaSmokeCaseGradientUtpssh(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-utpssh", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.84954742, 6)

    def test_gradient(self):
        expected = [[-0.00042308, 0.01871789, 0.00058835],
                    [-0.01534327, 0.00236607, -0.00045214],
                    [0.01576634, -0.02108396, -0.00013620]]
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
