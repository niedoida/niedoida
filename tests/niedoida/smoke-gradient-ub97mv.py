import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the formyl radical (doublet) with the non-local
# correlation VV10, at step 0 of a geometry optimization (the input frame,
# hartree/bohr).  With 300 radial shells the gradient is within 1e-6 of that of
# PySCF 2.15 (150 shells, with the grid response).  On the default grid, as
# here, the energy is 4.3e-6 and the gradient 2.8e-5 off those with 200 shells
# of 974 points; most of the error of the energy is that of the angular grids,
# and with accuracy 1e-8 it is 1e-7.
class NiedoidaSmokeCaseGradientUb97mv(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-ub97mv", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.82135140, 6)

    def test_gradient(self):
        expected = [[-0.01390111, 0.02018402, 0.00017198],
                    [-0.00066596, 0.00108897, 0.00001270],
                    [0.01456706, -0.02127299, -0.00018467]]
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
