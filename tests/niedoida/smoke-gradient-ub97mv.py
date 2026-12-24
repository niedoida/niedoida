import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the formyl radical (doublet) with the non-local
# correlation VV10, at step 0 of a geometry optimization (the input frame,
# hartree/bohr).  With 300 radial shells the gradient is within 1e-6 of that of
# PySCF 2.15 (150 shells, with the grid response); with the default 75, as here,
# within 9e-5.
class NiedoidaSmokeCaseGradientUb97mv(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-ub97mv", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.82135797, 6)

    def test_gradient(self):
        expected = [[-0.01381904, 0.02017608, 0.00017390],
                    [-0.00076029, 0.00109298, 0.00001013],
                    [0.01457933, -0.02126906, -0.00018403]]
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
