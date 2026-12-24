import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# TDA with the non-local correlation VV10, whose kernel is left out, singlets
# and triplets.  PySCF 2.15, which leaves it out too, gives -76.37668948 and the
# same excitation energies within 2e-5 eV.  With the kernel, its singlets are
# 1e-3 eV higher and its triplets the same.
class NiedoidaSmokeCaseMethodsTdawb97xv(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-tdawb97xv")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.37668990, 6)

    def test_excitation_energies(self):
        expected = [7.61115505, 8.35328698, 9.70369978, 9.91697728,
                    10.39779080, 10.78228788, 11.83688332, 13.05967084]
        got = self.excitation_energies_ev(self.data)
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, 4)


if __name__ == '__main__':
    unittest.main()
