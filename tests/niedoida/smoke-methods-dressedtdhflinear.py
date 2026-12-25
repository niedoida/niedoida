import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDHF. The double excitation 8,8 -> 9,9 at twice the energy of the
# lowest state, 1.3817 eV, makes one state more, the second one, with the weight
# 0.9996 of the double excitation; see also smoke-methods-dressedcislinear.
# Reference: as in smoke-methods-dressedrpalinear.
class NiedoidaSmokeCaseMethodsDressedtdhflinear(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedtdhflinear")

    def test_excitation_energies(self):
        # 1.3817, 7.0080, 9.3902, 9.7179 and 9.7234 without dressing
        expected = [1.3817,
                    2.7578,
                    7.0080,
                    9.3902,
                    9.7179]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_symmetry(self):
        # the double excitation is totally symmetric
        self.assertEqual(self.irreps(self.data)[:3], ['A"', "A'", 'A"'])

    def test_oscillator_strengths(self):
        expected = [0.000434, 0.000007, 0.000866, 0.213571, 0.009443]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
