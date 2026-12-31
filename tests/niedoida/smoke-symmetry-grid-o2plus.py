import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# O2+, UKS PBE/cc-pVDZ, with symmetry: full. The exchange-correlation
# potential is integrated over one point of each orbit of the grid under the
# 16 operations of D4h, and of the 8 of D2h once the pi* level is half filled.
class NiedoidaSmokeCaseSymmetryGridO2plus(NiedoidaTestCase):

    log = "smoke-symmetry-grid-o2plus.log"
    log_c1 = "smoke-symmetry-grid-o2plus-c1.log"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-grid-o2plus")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-grid-o2plus", "c1", "symmetry: full", "symmetry: none")

    def test_unique_points(self):
        self.assertEqual(
            self.log_values(self.log, "no_symmetry_operations"), ["16", "8"])
        self.assertEqual(
            self.log_values(self.log_c1, "no_symmetry_operations"), [])
        # the points of the whole grid
        n = int(self.log_values(self.log, "no_points")[-1])
        self.assertEqual(n, int(self.log_values(self.log_c1, "no_points")[-1]))
        # some lie on symmetry planes
        unique = [int(x) for x in self.log_values(self.log, "no_unique_points")]
        self.assertLess(unique[0], 1.5 * n / 16)
        self.assertLess(unique[1], 1.5 * n / 8)

    def test_same_as_without_symmetry(self):
        energy = utils.convertor(self.data.scfenergies[-1], 'eV', 'hartree')
        energy_c1 = utils.convertor(self.data_c1.scfenergies[-1], 'eV', 'hartree')
        self.assertAlmostEqual(energy, energy_c1, 7)


if __name__ == '__main__':
    unittest.main()
