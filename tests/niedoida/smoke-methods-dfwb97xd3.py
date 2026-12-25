import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# A range-separated hybrid with density fitting, of the Coulomb part only, and
# the D3 correction.  PySCF 2.15 gives, without the correction,
# -76.38820189 (density_fit(only_dfj=True), 200 radial shells), as does niedoida
# with 200 shells of 974 points.  The default grid is 4e-6 off: with this
# functional its angular grids, chosen with accuracy 1e-7, cost 1e-5, of which
# 2e-6 is left with 1e-8.
class NiedoidaSmokeCaseMethodsDfwb97xd3(NiedoidaTestCase):

    dispersion = -0.00000145

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dfwb97xd3")

    def test_dispersion_energy(self):
        energy = utils.convertor(self.data.dispersionenergies[0],
                                 'eV', 'hartree')
        self.assertAlmostEqual(energy, self.dispersion, 7)

    def test_scf_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.38820589 + self.dispersion, 6)


if __name__ == '__main__':
    unittest.main()
