import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDA with dress_double_energies: excitation and with frozen and
# deleted orbitals. The lowest state, 4.0911 eV without dressing, is dressed
# with 13,13 -> 14,14 at twice its own energy.
# Reference: as in smoke-methods-dressedtdafrozen, with that energy of the
# double excitation.
class NiedoidaSmokeCaseMethodsDressedtdafrozenexcitation(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-methods-dressedtdafrozenexcitation")

    def test_double_excitation_energies(self):
        # hartree; 13 -> 14, 12 -> 14 and 11 -> 14 (both have their largest
        # weight in the second state), 13 -> 15, 10 -> 14
        expected = [0.300688, 0.460638, 0.460638, 0.494379, 0.500802]
        found = self.log_values("smoke-methods-dressedtdafrozenexcitation.log",
                                "found double excitation")
        self.assertEqual(len(found), len(expected))
        for x, y in zip(sorted(map(float, found)), expected):
            self.assertAlmostEqual(x, y, delta=2e-5)

    def test_excitation_energies(self):
        expected = [4.0710,
                    6.2673,
                    6.7249,
                    6.7741,
                    8.2052]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strength_of_dressed_state(self):
        self.assertAlmostEqual(self.data.etoscs[0], 0.000675, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
