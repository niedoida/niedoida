import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# A double hybrid with the D3 correction, which the total energies include; it
# is that of the dftd3 package.
# PySCF 2.15 gives, without the correction, -76.28675833 for the SCF energy
# and -76.31483675 with the MP2 correlation.
class NiedoidaSmokeCaseMethodsPbe0dh(NiedoidaTestCase):

    dispersion = -0.00000426

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-pbe0dh")

    def test_dispersion_energy(self):
        energy = utils.convertor(self.data.dispersionenergies[0],
                                 'eV', 'hartree')
        self.assertAlmostEqual(energy, self.dispersion, 7)

    def test_scf_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.28675822 + self.dispersion, 6)

    def test_mp2_energy(self):
        energy = utils.convertor(self.data.mpenergies[0][0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.31483664 + self.dispersion, 6)


if __name__ == '__main__':
    unittest.main()
