import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# A hybrid meta-GGA with an unrestricted reference. PySCF 2.15 (UKS) gives
# -55.83635547, and niedoida -55.83635540 on a simple grid with 120 radial
# shells of 974 points.
class NiedoidaSmokeCaseMethodsUm062x(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-um062x")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -55.83635596, 6)


if __name__ == '__main__':
    unittest.main()
