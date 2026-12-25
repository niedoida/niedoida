import re
import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The default grid gives the radial shells the angular grids that the density
# and the exchange-correlation energy of the promolecule need.  With 974
# points on every shell the energy is -76.32079710, with 5810 -76.32079718.
# With the grids that the density alone asks for it is -76.32074775, 49
# microhartree off, and with 26 points in the core -76.32078982.
class NiedoidaSmokeCaseGridXCAdaptive(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-grid-xc-adaptive")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.3207972, delta=3e-6)

    # not by means of many more points: 64209 for the density alone
    def test_number_of_points(self):
        with open("smoke-grid-xc-adaptive.log") as log:
            points = re.findall(r"^no_points: +(\d+)", log.read(), re.M)
        self.assertLess(int(points[-1]), 75000)


if __name__ == '__main__':
    unittest.main()
