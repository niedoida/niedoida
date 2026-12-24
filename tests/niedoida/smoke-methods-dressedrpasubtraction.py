import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDDFT with dress_subtraction. The double excitation 2,2 -> 3,3 is so
# low, 3.305 eV, that without subtraction A + B and A - B are not positive
# definite and the calculation stops. The first state is the double excitation
# to 74.5%.
# Reference: as in smoke-methods-dressedrpalinear, with h h^T / E added to A,
# where h are the couplings of the double excitation and E its energy.
class NiedoidaSmokeCaseMethodsDressedrpasubtraction(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedrpasubtraction")

    def test_excitation_energies(self):
        # 2.2388, 3.2335, 3.2335 and 6.3750 without dressing
        expected = [0.6792,
                    3.2335,
                    3.2335,
                    6.3003]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strengths(self):
        expected = [0.009453, 0.256675, 0.256675, 0.008224]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=5e-5)


if __name__ == '__main__':
    unittest.main()
