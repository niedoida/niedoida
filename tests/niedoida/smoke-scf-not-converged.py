import unittest
from niedoida_test_case import NiedoidaTestCase


# How a calculation ends when its SCF runs out of iterations.  A single point,
# also the one at the end of a geometry optimization, used to stop without
# results and with "termination: normal"; run_calculations checks that it fails.
class NiedoidaSmokeCaseSCFNotConverged(NiedoidaTestCase):

    NAME = "smoke-scf-not-converged"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            cls.NAME,
            reason="SCF did not converge in 10 iterations (max_no_iterations)")
        # At the start 39 iterations are enough, and the steps that follow
        # start from the density of the last one.  The single point at the
        # optimized geometry starts from the initial guess and needs 59.
        cls.run_variant(
            cls.NAME, "opt",
            "run_type: single_point\nscf:\n  max_no_iterations: 10\n",
            "run_type: geometry_optimization\nscf:\n  max_no_iterations: 49\n",
            reason="SCF did not converge in 49 iterations (max_no_iterations)")

    def test_single_point(self):
        log = self.NAME + ".log"
        self.assertEqual(self.log_values(log, "scf converged"), ["0"])
        self.assertEqual(len(self.log_values(log, "i")), 10)
        self.assertIsNone(self.log_value(log, "total_energy"))
        self.assertFalse(self.data.metadata["success"])

    def test_end_of_optimization(self):
        log = self.NAME + "-opt.log"
        self.assertEqual(self.log_value(log, "status"), "converged")
        self.assertIsNotNone(self.log_value(log, "optimized coordinates"))
        # the steps, then the single point
        no_steps = len(self.log_values(log, "geometry step"))
        self.assertGreater(no_steps, 1)
        self.assertEqual(self.log_values(log, "scf converged"),
                         ["1"] * no_steps + ["0"])
        self.assertIsNone(self.log_value(log, "total_energy"))


if __name__ == '__main__':
    unittest.main()
