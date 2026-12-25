import unittest
from niedoida_test_case import NiedoidaTestCase


# How a geometry optimization ends when only the SCF of the single point at
# the optimized geometry runs out of iterations.  The first step needs 39 at
# this short bond length, and the later ones start from the density of the
# step before; the single point starts from the initial guess again and needs
# 59.  It used to end with "termination: normal"; run_calculations checks that
# it fails.
class NiedoidaSmokeCaseGradientOptSCF(NiedoidaTestCase):

    NAME = "smoke-gradient-opt-scf"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            cls.NAME, reason="SCF did not converge in 49 iterations")

    def test_optimization_converged(self):
        log = self.NAME + ".log"
        self.assertEqual(self.log_value(log, "status"), "converged")
        self.assertIsNotNone(self.log_value(log, "optimized coordinates"))

    def test_single_point_failed(self):
        log = self.NAME + ".log"
        # the steps, then the single point
        no_steps = len(self.log_values(log, "geometry step"))
        self.assertGreater(no_steps, 1)
        self.assertEqual(self.log_values(log, "scf converged"),
                         ["1"] * no_steps + ["0"])
        self.assertIsNone(self.log_value(log, "total_energy"))
        self.assertFalse(self.data.metadata["success"])


if __name__ == '__main__':
    unittest.main()
