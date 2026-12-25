import re
import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# With 200 radial shells (treutler) of 974 points the energy is
# -2548.42083009.  With angular grids that follow the promolecule alone, with
# no lower bound around the core of Cu, full_rho0_adaptive gave -2548.42524703,
# and with 95 radial shells and the right angular grids -2548.42080517.
class NiedoidaSmokeCaseGridFullAdaptive(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-grid-full-adaptive")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -2548.4208301, delta=3e-6)

    # as many as the default grid, 67808
    def test_number_of_points(self):
        with open("smoke-grid-full-adaptive.log") as log:
            points = re.findall(r"^no_points: +(\d+)", log.read(), re.M)
        self.assertLess(int(points[-1]), 75000)


if __name__ == '__main__':
    unittest.main()
