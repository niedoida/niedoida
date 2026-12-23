import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# A range-separated hybrid meta-GGA with the non-local correlation VV10.
# PySCF 2.15 gives -76.37500325 (150 radial shells of 974 points, and 60 of 302
# for VV10), and niedoida -76.37500323 on a simple grid with 200 shells.
class NiedoidaSmokeCaseMethodsWb97mv(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-wb97mv")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.37500427, 6)


if __name__ == '__main__':
    unittest.main()
