import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# grid: radial_mapping: treutler on the default grid.  With many radial shells
# of 974 points the energy is -460.77517313 (250 with treutler) and
# -460.77517312 (300 with logm).  The default grids are less than 2e-6 off
# with both mappings, too close to tell them apart, so the test looks up in
# the log which mapping was used, and with how many shells: 70, where logm
# has 110.
class NiedoidaSmokeCaseGridTreutler(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-grid-treutler")

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -460.7751731, delta=2e-6)

    def test_radial_grid(self):
        with open("smoke-grid-treutler.log") as log:
            lines = [line.split(':', 1) for line in log if ':' in line]
        values = {key: {v.strip() for k, v in lines if k == key}
                  for key in ("radial grid generator", "max_no_radial_points")}
        self.assertEqual(values["radial grid generator"], {"gc-treutler"})
        self.assertEqual(values["max_no_radial_points"], {"70"})


if __name__ == '__main__':
    unittest.main()
