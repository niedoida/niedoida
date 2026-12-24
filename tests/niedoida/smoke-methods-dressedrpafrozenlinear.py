import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDDFT with frozen and deleted orbitals and dress_double, the double
# excitation 13,13 -> 15,15 at twice the energy of the third state, 6.6798 eV
# without dressing. It mixes with that state, which becomes the second one.
# Reference: as in smoke-methods-dressedrpalinear, without the rows and
# columns of the frozen and deleted orbitals.
class NiedoidaSmokeCaseMethodsDressedrpafrozenlinear(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedrpafrozenlinear")

    def test_double_excitation_energy(self):
        # hartree
        self.assertAlmostEqual(
            float(self.log_value("smoke-methods-dressedrpafrozenlinear.log",
                                 "energy of the double excitation")),
            0.490955, delta=2e-5)

    def test_excitation_energies(self):
        expected = [4.0308,
                    5.8751,
                    6.2165,
                    6.7625,
                    7.8517]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strengths(self):
        # the weight of the double excitation in the second state is 0.0986
        expected = [0.000556, 0.027244, 0.002075, 0.004237, 0.094366]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
