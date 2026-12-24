import unittest
from niedoida_test_case import NiedoidaTestCase


# How a single point ends (water, CIS/cc-pVDZ) when its SCF converges, and
# when max_no_iterations stops it.  Then it used to skip the results and the
# excited states and end with "termination: normal"; run_variant checks that
# it fails.
class NiedoidaSmokeCaseSCFNotConverged(NiedoidaTestCase):

    NAME = "smoke-scf-not-converged"

    @classmethod
    def setUpClass(cls):
        cls.run_calculations(cls.NAME)
        cls.data_short = cls.run_variant(
            cls.NAME, "short", "max_no_iterations: 30", "max_no_iterations: 3",
            converges=False)

    def test_converged(self):
        log = self.NAME + ".log"
        self.assertEqual(self.log_value(log, "scf converged"), "1")
        self.assertEqual(self.log_value(log, "termination"), "normal")
        self.assertIsNotNone(self.log_value(log, "total_energy"))
        self.assertIsNotNone(self.log_value(log, "energies (eV)"))

    def test_out_of_iterations(self):
        log = self.NAME + "-short.log"
        self.assertEqual(len(self.log_values(log, "i")), 3)
        self.assertFalse(self.data_short.metadata["success"])
        self.assertIsNone(self.log_value(log, "total_energy"))
        self.assertIsNone(self.log_value(log, "energies (eV)"))


if __name__ == '__main__':
    unittest.main()
