import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# An element that was unusable unless its mass number was given: antimony had
# no default isotope. PySCF 2.7 gives -6287.35942388 with the same basis set.
class NiedoidaSmokeCaseScfSbh3(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-scf-sbh3")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -6287.35942388, 6)


if __name__ == '__main__':
    unittest.main()
