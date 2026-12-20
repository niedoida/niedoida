import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the S1 state of water, TDA-PBE/6-31G, at step 0
# of a geometry optimization (the standard frame, hartree/bohr). The
# ground-state part includes the derivatives of the grid weights, the
# excitation part does not; with grid: weights_gradient: false the gradient
# changes by up to 1.2e-5 and agrees with PySCF 2.15 (grid level 6, no grid
# response) within 2.4e-5, mostly the difference of the grids in the ground
# state. With a fine grid (100 radial points) the excitation part of the
# gradient agrees with PySCF within 4e-7.
class NiedoidaSmokeCaseGradientPbeTda(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-pbe-tda")

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.02493063, 6)

    def test_gradient(self):
        expected = [[0.0, 0.0, -0.12645285],
                    [0.0, -0.09500535, 0.06322907],
                    [0.0, 0.09500535, 0.06322907]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
