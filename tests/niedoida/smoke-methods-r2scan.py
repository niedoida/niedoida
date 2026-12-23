import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# A meta-GGA. PySCF 2.15 gives -76.36424718 with 200 radial shells, and
# niedoida -76.36424703; the default 75 shells are few for r2SCAN.
class NiedoidaSmokeCaseMethodsR2scan(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-r2scan")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.36424743, 6)


if __name__ == '__main__':
    unittest.main()
