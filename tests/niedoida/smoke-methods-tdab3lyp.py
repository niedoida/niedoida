import unittest
from niedoida_test_case import NiedoidaTestCase


# The excitation energies and oscillator strengths agree with PySCF 2.7
# (xc 'b3lypg', grids.level 5).
class NiedoidaSmokeCaseMethodsTdab3lyp(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-tdab3lyp")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -10403.1374497064, 3)

    def test_excitation_energies(self):
        expected = [43165.9,
                    46179.6,
                    50209.7,
                    57353.4,
                    59836.7]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)

    def test_oscillator_strengths(self):
        expected = [0.00634,
                    1.17004,
                    0.0,
                    0.21845,
                    0.0]
        self.assertEqual(len(self.data.etoscs), len(expected))
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, 4)


if __name__ == '__main__':
    unittest.main()
