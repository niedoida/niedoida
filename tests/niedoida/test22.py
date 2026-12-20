import unittest
from niedoida_test_case import NiedoidaTestCase


class NiedoidaTestCaseTdaB3lyp(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("test22")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -10403.1374497064, 3)

    # singlets and triplets together, in increasing order; they agree with
    # PySCF 2.7 (xc 'b3lypg', grids.level 5)
    def test_excitation_energies(self):
        expected = [25374.2,
                    34344.6,
                    38029.7,
                    40182.0,
                    42779.5,
                    43165.9,
                    46179.6,
                    50209.7,
                    57353.4,
                    59836.7]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)


if __name__ == '__main__':
    unittest.main()
