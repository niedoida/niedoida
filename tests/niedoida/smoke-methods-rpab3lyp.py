import unittest
from niedoida_test_case import NiedoidaTestCase


# Full TDDFT (RPA) with a hybrid and spherical d functions.  The excitation
# energies and oscillator strengths agree with PySCF 2.15 (xc 'b3lypg',
# grids.level 5, niedoida's def2-SVP file) within 0.2 cm-1 and 1e-6.
class NiedoidaSmokeCaseMethodsRpab3lyp(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-rpab3lyp")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -3113.3949520040223, 3)

    def test_excitation_energies(self):
        expected = [26050.2,
                    32317.2,
                    44017.6,
                    60972.9,
                    62786.0,
                    66423.3,
                    73297.6,
                    73656.1,
                    76744.5,
                    82754.4]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)

    def test_oscillator_strengths(self):
        expected = [0.0,
                    0.0,
                    0.0,
                    0.0,
                    0.0,
                    0.13884,
                    0.00164,
                    0.0,
                    0.00066,
                    0.0]
        self.assertEqual(len(self.data.etoscs), len(expected))
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, 4)


if __name__ == '__main__':
    unittest.main()
