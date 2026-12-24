import unittest
from niedoida_test_case import NiedoidaTestCase


# How a geometry optimization ends (water, HF/cc-pVDZ): converged, in
# cartesian and in delocalized internal coordinates, at the minimum (PySCF
# 2.15 gives -76.0270535127 hartree there, see smoke-gradient-opt-rimp2), or
# out of steps.  Then it used to go on to the single point and end with
# "termination: normal"; run_variant checks that it fails.
class NiedoidaSmokeCaseGradientOptSteps(NiedoidaTestCase):

    NAME = "smoke-gradient-opt-steps"

    @classmethod
    def setUpClass(cls):
        cls.run_calculations(cls.NAME)
        cls.run_variant(cls.NAME, "internal", "coords: cartesian",
                        "coords: delocalized_internal")
        cls.data_short = cls.run_variant(
            cls.NAME, "short", "max_no_steps: 20", "max_no_steps: 2",
            converges=False)

    def check_converged(self, log):
        self.assertEqual(self.log_value(log, "status"), "converged")
        self.assertEqual(self.log_value(log, "termination"), "normal")
        self.assertIsNotNone(self.log_value(log, "optimized coordinates"))
        self.assertAlmostEqual(float(self.log_value(log, "total_energy")),
                               -76.0270535, 6)

    def test_cartesian(self):
        self.check_converged(self.NAME + ".log")

    def test_internal(self):
        self.check_converged(self.NAME + "-internal.log")

    def test_out_of_steps(self):
        log = self.NAME + "-short.log"
        self.assertEqual(len(self.log_values(log, "geometry step")), 2)
        self.assertFalse(self.data_short.optdone)
        self.assertFalse(self.data_short.metadata["success"])
        # the last geometry, to go on from, but no results for it
        self.assertIsNotNone(self.log_value(log, "last coordinates"))
        self.assertIsNone(self.log_value(log, "optimized coordinates"))
        self.assertIsNone(self.log_value(log, "total_energy"))


if __name__ == '__main__':
    unittest.main()
