import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed CIS. The lowest state, 4.6500 eV without dressing, is dressed with
# 13,13 -> 14,14; the coupling of 13 -> 14 itself is among the largest ones.
# Reference: the singlet TDA matrix of PySCF 2.15 with the term h h^T /
# (omega - E_D) iterated in the same way, the couplings h being matrix elements
# of the Hamiltonian between determinants.
class NiedoidaSmokeCaseMethodsDressedcis(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedcis")
        # too few Davidson iterations for all the states: the dressing itself
        # converges, but it used to end with "termination: normal"
        cls.short = cls.run_variant(
            "smoke-methods-dressedcis", "short",
            "max_no_dressing_iterations: 60",
            "max_no_dressing_iterations: 60\n"
            "  max_no_davidson_dressing_iterations: 4",
            reason="excited states did not converge: 2 of 5 singlet states "
                   "converged (max_no_davidson_dressing_iterations: 4)")
        # the undressed states do not converge: no dressing
        cls.run_variant(
            "smoke-methods-dressedcis", "undressed",
            "max_no_dressing_iterations: 60",
            "max_no_dressing_iterations: 60\n  no_iterations: 7",
            reason="excited states did not converge: 2 of 5 singlet states "
                   "converged (no_iterations: 7)")

    def test_excitation_energies(self):
        expected = [4.6139,
                    7.4119,
                    8.5687,
                    9.6918,
                    10.5341]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strength_of_dressed_state(self):
        self.assertAlmostEqual(self.data.etoscs[0], 0.000802, delta=2e-5)

    def test_not_converged(self):
        self.assertEqual(self.log_value("smoke-methods-dressedcis-short.log",
                                        "dressing converged"), "1")
        got = self.excitation_energies_ev(self.short)
        self.assertEqual(len(got), 2)
        for x, y in zip(got, self.excitation_energies_ev(self.data)):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_undressed_not_converged(self):
        log = "smoke-methods-dressedcis-undressed.log"
        self.assertIsNone(self.log_value(log, "dress iteration"))
        self.assertIsNone(self.log_value(log, "dressing converged"))


if __name__ == '__main__':
    unittest.main()
