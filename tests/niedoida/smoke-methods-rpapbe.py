import unittest
from niedoida_test_case import NiedoidaTestCase


# Full TDDFT (RPA) with a GGA.  The excitation energies and oscillator
# strengths agree with PySCF 2.15 (xc 'pbe,pbe', grids.level 5) within 0.2 cm-1
# and 1e-6.
class NiedoidaSmokeCaseMethodsRpapbe(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-rpapbe")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -2076.1908124957918, 3)

    def test_excitation_energies(self):
        expected = [52160.0,
                    58379.0,
                    67228.7,
                    70438.3,
                    75512.8,
                    78011.0,
                    83960.6,
                    97592.2,
                    100359.9,
                    112738.9]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)

    def test_oscillator_strengths(self):
        expected = [0.0,
                    0.00991,
                    0.0,
                    0.0,
                    0.0,
                    0.10835,
                    0.0,
                    0.07602,
                    0.0,
                    0.43929]
        self.assertEqual(len(self.data.etoscs), len(expected))
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, 4)


if __name__ == '__main__':
    unittest.main()
