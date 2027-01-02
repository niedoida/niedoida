import math
import unittest
from niedoida_test_case import NiedoidaTestCase


# The tolerance of a geometry optimization, gradient_tolerance: two argon
# atoms (HF-D3/6-31G*) from 4.2 to 3.894 angstrom, where the sum of the
# gradients of PySCF 2.7 and of the dftd3 package vanishes.  At 4.2 angstrom
# it is 3.2e-4 hartree/bohr, less than the default tolerance.
class NiedoidaSmokeCaseGradientOptTolerance(NiedoidaTestCase):

    NAME = "smoke-gradient-opt-tolerance"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.NAME)
        cls.data_default = cls.run_variant(
            cls.NAME, "default", "  gradient_tolerance: 1e-5",
            "  coords: cartesian")
        cls.run_variant(cls.NAME, "zero", "gradient_tolerance: 1e-5",
                        "gradient_tolerance: 0", reason="wrong input")

    def test_minimum(self):
        self.assertTrue(self.data.optdone)
        self.assertAlmostEqual(math.dist(*self.data.atomcoords[-1]), 3.8940, 3)

    def test_default(self):
        log = self.NAME + "-default.log"
        self.assertEqual(float(self.log_value(log, "gradient_tolerance")),
                         4.5e-4)
        self.assertTrue(self.data_default.optdone)
        self.assertEqual(len(self.log_values(log, "geometry step")), 1)
        self.assertAlmostEqual(math.dist(*self.data_default.atomcoords[-1]),
                               4.2, 6)

    def test_zero(self):
        self.assertEqual(self.log_value(self.NAME + "-zero.log", "error"),
                         "gradient_tolerance has to be larger than 0")


if __name__ == '__main__':
    unittest.main()
