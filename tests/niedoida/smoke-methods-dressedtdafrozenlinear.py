import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDA in the linear form with frozen and deleted orbitals and
# dress_double, the double excitation 13,13 -> 15,15 at twice the energy of
# the third state, 6.7264 eV without dressing. It mixes with that state, which
# becomes the second one.
# Reference: as in smoke-methods-dressedtdalinear, without the rows and
# columns of the frozen and deleted orbitals.
class NiedoidaSmokeCaseMethodsDressedtdafrozenlinear(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-methods-dressedtdafrozenlinear")

    def test_double_excitation(self):
        log = "smoke-methods-dressedtdafrozenlinear.log"
        self.assertEqual(self.log_value(log, "dressed with double excitation"),
                         "13->15,13->15")
        # hartree
        self.assertAlmostEqual(
            float(self.log_value(log, "energy of the double excitation")),
            0.494379, delta=2e-5)

    def test_excitation_energies(self):
        expected = [4.0910,
                    5.9267,
                    6.2674,
                    6.8073,
                    8.2137]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strengths(self):
        # the weight of the double excitation in the second state is 0.0974
        expected = [0.000702, 0.032399, 0.002119, 0.002130, 0.066935]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
