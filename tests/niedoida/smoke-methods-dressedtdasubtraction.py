import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDA with dress_subtraction, otherwise as
# smoke-methods-dressedtdafrozenlinear, where the energy of the third state,
# 6.7264 eV without dressing, falls to 5.9267 eV. Here it is 6.3333 eV.
# Reference: as in smoke-methods-dressedrpasubtraction, for A alone.
class NiedoidaSmokeCaseMethodsDressedtdasubtraction(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedtdasubtraction")

    def test_excitation_energies(self):
        expected = [4.0910,
                    6.2671,
                    6.3333,
                    6.8077,
                    8.2137]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strengths(self):
        expected = [0.000691, 0.001426, 0.033297, 0.002321, 0.066956]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
