import unittest
from niedoida_test_case import NiedoidaTestCase


# How a calculation ends when some of the requested excited states do not
# converge.  They used to be left out without a message, and the calculation
# ended with "termination: normal", even without any state; run_calculations
# checks that it fails.  The states that converge are still printed.
class NiedoidaSmokeCaseTDNotConverged(NiedoidaTestCase):

    NAME = "smoke-td-not-converged"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            cls.NAME,
            reason="excited states did not converge: "
                   "2 of 3 singlet states converged (no_iterations: 4); "
                   "1 of 3 triplet states converged (no_iterations: 4)")
        cls.none = cls.run_variant(
            cls.NAME, "none", "no_iterations: 4", "no_iterations: 2",
            reason="excited states did not converge: "
                   "0 of 3 singlet states converged (no_iterations: 2); "
                   "0 of 3 triplet states converged (no_iterations: 2)")
        # enough iterations: the reference for the states of the others
        cls.full = cls.run_variant(
            cls.NAME, "full", "no_iterations: 4", "no_iterations: 50")
        # here only triplets are missing
        cls.tda = cls.run_variant(
            cls.NAME, "tda",
            "type: rpa\n  no_states: 3\n  no_iterations: 4",
            "type: tda\n  no_states: 3\n  no_iterations: 5",
            reason="excited states did not converge: "
                   "1 of 3 triplet states converged (no_iterations: 5)")
        cls.uhf = cls.run_variant(
            cls.NAME, "uhf", "method: rhf", "method: uhf",
            reason="excited states did not converge: "
                   "2 of 3 states converged (no_iterations: 4)")
        cls.uhf_none = cls.run_variant(
            cls.NAME + "-uhf", "none", "no_iterations: 4", "no_iterations: 2",
            reason="excited states did not converge: "
                   "0 of 3 states converged (no_iterations: 2)")

    def states(self, data, multiplicity=''):
        """the labels ("Singlet-B1") and energies (eV) of the states, from
        the lowest one"""
        return [state for state in zip(data.etsyms,
                                       self.excitation_energies_ev(data))
                if state[0].startswith(multiplicity)]

    def check_states(self, got, expected):
        self.assertEqual([label for label, _ in got],
                         [label for label, _ in expected])
        self.check_energies(got, expected)

    def check_energies(self, got, expected):
        self.assertEqual(len(got), len(expected))
        for (_, x), (_, y) in zip(got, expected):
            self.assertAlmostEqual(x, y, 5)

    def test_success(self):
        self.assertTrue(self.full.metadata["success"])
        self.assertFalse(self.data.metadata["success"])

    def test_converged_states(self):
        for multiplicity, no_converged in (("Singlet", 2), ("Triplet", 1)):
            full = self.states(self.full, multiplicity)
            self.assertEqual(len(full), 3)
            self.check_states(self.states(self.data, multiplicity),
                              full[:no_converged])

    def test_converged_states_tda(self):
        self.assertEqual(len(self.states(self.tda, "Singlet")), 3)
        self.assertEqual(len(self.states(self.tda, "Triplet")), 1)

    def test_converged_states_uhf(self):
        # singlets and triplets together, with other labels
        self.check_energies(self.states(self.uhf), self.states(self.full)[:2])

    def test_no_states(self):
        for data in (self.none, self.uhf_none):
            self.assertFalse(hasattr(data, "etenergies"))


if __name__ == '__main__':
    unittest.main()
