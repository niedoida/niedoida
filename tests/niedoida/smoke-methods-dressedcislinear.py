import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed CIS in the linear form. The double excitation 8,8 -> 9,9 at twice
# the energy of the lowest state, 1.6610 eV, couples weakly with all the
# single excitations, so there is one state more, the second one, with the
# weight 0.9995 of the double excitation and without single excitations above
# the printing threshold. The iterations of dress_method: iterative do not
# find such a state.
# Reference: as in smoke-methods-dressedtdalinear.
class NiedoidaSmokeCaseMethodsDressedcislinear(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedcislinear")
        # too few iterations for the undressed states, on which the energy of
        # the double excitation depends: no dressing
        cls.short = cls.run_variant(
            "smoke-methods-dressedcislinear", "short",
            "dress_method: linear",
            "dress_method: linear\n  no_iterations: 5",
            reason="excited states did not converge: 1 of 5 singlet states "
                   "converged (no_iterations: 5)")

    def test_excitation_energies(self):
        # 1.6610, 7.3602, 9.8247, 9.8964 and 10.1430 without dressing
        expected = [1.6610,
                    3.3162,
                    7.3602,
                    9.8247,
                    9.8964]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_symmetry(self):
        # the double excitation is totally symmetric
        self.assertEqual(self.irreps(self.data),
                         ['A"', "A'", 'A"', "A'", 'A"'])

    def test_oscillator_strengths(self):
        expected = [0.001055, 0.000012, 0.001840, 0.208633, 0.011070]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=2e-5)

    def test_configurations(self):
        self.assertEqual([len(state) > 0 for state in self.data.etsecs],
                         [True, False, True, True, True])

    def test_undressed_not_converged(self):
        log = "smoke-methods-dressedcislinear-short.log"
        self.assertIsNone(self.log_value(log, "dressed with double excitation"))
        self.assertEqual(len(self.short.etenergies), 1)


if __name__ == '__main__':
    unittest.main()
