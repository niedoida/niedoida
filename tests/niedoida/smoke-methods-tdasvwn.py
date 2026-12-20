import unittest
from niedoida_test_case import NiedoidaTestCase


# The excitation energies and oscillator strengths agree with PySCF 2.7
# (xc 'svwn', grids.level 5) within 0.3 cm-1 and 1e-5.
class NiedoidaSmokeCaseMethodsTdasvwn(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-tdasvwn")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -2063.118345020361, 3)

    def test_excitation_energies(self):
        expected = [52802.5,
                    58599.8,
                    67714.3,
                    71585.2,
                    75908.4,
                    77565.5,
                    85586.2,
                    97547.0,
                    101391.4,
                    112937.1]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)

    def test_oscillator_strengths(self):
        expected = [0.0,
                    0.01047,
                    0.0,
                    0.0,
                    0.0,
                    0.11682,
                    0.0,
                    0.08236,
                    0.0,
                    0.49591]
        self.assertEqual(len(self.data.etoscs), len(expected))
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, 4)


if __name__ == '__main__':
    unittest.main()
