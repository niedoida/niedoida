import unittest
from niedoida_test_case import NiedoidaTestCase


# Only the triplet states are requested (multiplicity: 2).  The excitation
# energies agree with PySCF 2.7 (xc 'pbe,pbe', grids.level 5) within
# 0.3 cm-1.
class NiedoidaSmokeCaseMethodsTdapbetriplets(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-tdapbetriplets")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -2076.1908124957918, 3)

    def test_excitation_energies(self):
        expected = [52333.7,
                    67661.5,
                    70576.9,
                    84476.0,
                    100676.4]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)


if __name__ == '__main__':
    unittest.main()
