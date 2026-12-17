import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the S2 state of water, TDDFT-B3LYP/6-31G, at step
# 0 of a geometry optimization (the standard frame, hartree/bohr). With the
# default grid the gradient agrees with PySCF 2.15 (B3LYPG, grid level 6)
# within 2e-5 hartree/bohr, mostly the difference of the grids in the
# ground state. With a fine grid (100 radial points) the excitation part of
# the gradient agrees with PySCF within 6e-7.
class NiedoidaSmokeCaseGradientB3lypRpa(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-b3lyp-rpa")

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.03008777, 6)

    def test_gradient(self):
        expected = [[0.0, 0.0, 0.01902399],
                    [0.0, -0.10144426, -0.00952155],
                    [0.0, 0.10144426, -0.00952155]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
