import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic UHF gradient of triplet methylene, cc-pVDZ, at step 0 of a
# geometry optimization (the input frame, hartree/bohr). The expected
# energy and gradient are PySCF 2.7's (UHF, conv_tol 1e-12):
#   E = -38.90796301742568
#   C  -0.00157419494  -0.04359639102  -0.00225719114
#   H   0.03323896108   0.02101635785   0.00052084127
#   H  -0.03166476614   0.02258003318   0.00173634987
# niedoida agrees within 5e-8. Before the unrestricted gradient, niedoida
# built a closed-shell density from the alpha orbitals and was off by
# 0.33 hartree/bohr.
class NiedoidaSmokeCaseGradientUhf(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-uhf", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -38.90796302, 6)

    def test_gradient(self):
        expected = [[-0.00157419, -0.04359639, -0.00225719],
                    [0.03323896, 0.02101636, 0.00052084],
                    [-0.03166477, 0.02258003, 0.00173635]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
