import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the S1 state of water, TDA-PBE/6-31G, at step 0
# of a geometry optimization (the standard frame, hartree/bohr). The
# ground-state and the excitation parts include the grid response, the
# derivatives of the positions and weights of the grid points, so the forces
# sum to zero; the gradient agrees with PySCF 2.15 (grid level 9) within
# 1.2e-5. With grid: weights_gradient: false it changes by up to 1.2e-5 and
# agrees with PySCF (grid level 6, no grid response) within 2.4e-5, mostly
# the difference of the grids in the ground state; with a fine grid (100
# radial points) its excitation part agrees with PySCF within 4e-7.
class NiedoidaSmokeCaseGradientPbeTda(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-pbe-tda", converges=False)

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.02493066, 6)

    def test_gradient(self):
        expected = [[0.0, 0.0, -0.12644635],
                    [0.0, -0.09499727, 0.06322318],
                    [0.0, 0.09499727, 0.06322318]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
