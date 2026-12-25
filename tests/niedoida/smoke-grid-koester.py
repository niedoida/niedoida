import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# grid: radial_mapping: koester on the default grid.  The energy converges to
# the same value with all mappings: with 150 radial shells and 974 angular
# points on each, -76.38593788 with koester and -76.38593784 with logm.  The
# default grids are 5e-7 (koester) and 2e-7 (logm) off, too close to tell them
# apart, so the test looks up in the log which mapping was used.
class NiedoidaSmokeCaseGridKoester(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-grid-koester")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.3859379, delta=2e-6)

    def test_radial_grid(self):
        with open("smoke-grid-koester.log") as log:
            generators = {line.split(':', 1)[1].strip() for line in log
                          if line.startswith("radial grid generator:")}
        self.assertEqual(generators, {"gc-koester"})


if __name__ == '__main__':
    unittest.main()
