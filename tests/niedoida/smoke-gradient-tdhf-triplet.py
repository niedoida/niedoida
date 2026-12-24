import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the T1 state of water, TDHF/6-31G, at step 0 of a
# geometry optimization (the standard frame, hartree/bohr). The energy and
# the gradient agree with PySCF 2.15 (TDHF, td.nuc_grad_method()) within
# 3e-9 hartree and 4e-9 hartree/bohr, and the gradient with central finite
# differences of the energy within 6e-7 hartree/bohr.
class NiedoidaSmokeCaseGradientTdhfTriplet(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-tdhf-triplet", converges=False)

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -75.68274064, 7)

    def test_gradient(self):
        expected = [[0.0, 0.0, -0.11226688],
                    [0.0, -0.09881994, 0.05613344],
                    [0.0, 0.09881994, 0.05613344]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
