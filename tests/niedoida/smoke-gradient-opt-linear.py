import math
import unittest
from niedoida_test_case import NiedoidaTestCase


# DL-FIND optimizes 3N-6 delocalized internal coordinates, one too few for a
# linear molecule.  HCN (HF/STO-3G) kept its length of 2.3 angstrom and was
# said to have converged, with a gradient of 0.05 hartree/bohr, and hydrogen
# fluoride, with no coordinate left, did not run.  The references are minima
# found with the energies and gradients of PySCF 2.7.
class NiedoidaSmokeCaseGradientOptLinear(NiedoidaTestCase):

    NAME = "smoke-gradient-opt-linear"

    NITROGEN = " - N  0.0  0.0  1.2\n"

    @classmethod
    def setUpClass(cls):
        cls.linear = cls.run_calculations(cls.NAME)
        cls.cartesian = cls.run_variant(
            cls.NAME, "cartesian", "coords: delocalized_internal",
            "coords: cartesian")
        # an angle of 130 degrees
        cls.bent = cls.run_variant(
            cls.NAME, "bent", cls.NITROGEN, " - N  0.0  0.92  0.77\n")
        cls.diatomic = cls.run_variant(
            cls.NAME, "diatomic",
            " - H  0.0  0.0 -1.1\n - C  0.0  0.0  0.0\n" + cls.NITROGEN,
            " - H  0.0  0.0  0.0\n - F  0.0  0.0  1.0\n")

    def check(self, suffix, data, energy, distances):
        log = self.NAME + suffix + ".log"
        self.assertEqual(self.log_value(log, "status"), "converged")
        self.assertAlmostEqual(float(self.log_value(log, "total_energy")),
                               energy, 6)
        coords = data.atomcoords[-1]
        for (a, b), r in distances.items():
            self.assertAlmostEqual(math.dist(coords[a], coords[b]), r,
                                   delta=1e-3)

    def check_hcn(self, suffix, data):
        self.check(suffix, data, -91.6752090,
                   {(0, 1): 1.06991, (1, 2): 1.15300, (0, 2): 2.22291})

    def test_linear(self):
        self.check_hcn("", self.linear)

    def test_cartesian(self):
        self.check_hcn("-cartesian", self.cartesian)

    def test_bent(self):
        self.check_hcn("-bent", self.bent)

    def test_diatomic(self):
        self.check("-diatomic", self.diatomic, -98.5728473, {(0, 1): 0.95546})


if __name__ == '__main__':
    unittest.main()
