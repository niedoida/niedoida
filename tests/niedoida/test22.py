import unittest
from niedoida_test_case import NiedoidaTestCase


class NiedoidaTestCaseTdaB3lyp(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("test22")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -10403.1374497064, 3)

    def test_excitation_energies(self):
        [self.assertAlmostEqual(x[0], x[1], 0)
         for x in zip(self.data.etenergies,
                      [28357.3,
                       38363.8,
                       39504.4,
                       43022.5,
                       43311.1,
                       44162.6,
                       47092.9,
                       50276.1,
                       57831.8,
                       59841.0])]


if __name__ == '__main__':
    unittest.main()
