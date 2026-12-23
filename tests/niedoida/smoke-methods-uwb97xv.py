import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The non-local correlation VV10 with an unrestricted reference.
# PySCF 2.15 (UKS) gives -55.84639638 with 150 radial shells of 974 points, and
# 50 of 194 for VV10, and -55.84639641 with finer grids; niedoida gives
# -55.84639642 on a simple grid with 200 shells, and 100 of 590 points for VV10.
class NiedoidaSmokeCaseMethodsUwb97xv(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-uwb97xv")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -55.84639761, 6)


if __name__ == '__main__':
    unittest.main()
