import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the S2 state of water, TDDFT-B3LYP/6-31G, at step
# 0 of a geometry optimization (the standard frame, hartree/bohr). The
# ground-state and the excitation parts include the grid response, the
# derivatives of the positions and weights of the grid points, so the forces
# sum to zero. The energy is 2e-7 and the gradient 8e-6 off those with 200
# radial shells of 974 points. With 75 shells the gradient agrees with PySCF
# 2.15 (B3LYPG, grid level 9) within 1.3e-5; with grid: weights_gradient:
# false it changes by up to 7e-6 and agrees with PySCF (grid level 6, no grid
# response) within 2e-5, mostly the difference of the grids in the ground
# state; with 100 shells its excitation part agrees with PySCF within 6e-7.
class NiedoidaSmokeCaseGradientB3lypRpa(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-b3lyp-rpa", converges=False)

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.03009021, 6)

    def test_gradient(self):
        expected = [[0.0, 0.0, 0.01903692],
                    [0.0, -0.10145206, -0.00951846],
                    [0.0, 0.10145206, -0.00951846]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
