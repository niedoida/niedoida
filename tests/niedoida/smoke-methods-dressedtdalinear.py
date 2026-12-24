import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDA in the linear form, dress_method: linear, with HOMO,HOMO ->
# LUMO,LUMO: the calculation of smoke-methods-dressedtda without iterations.
# Reference: the singlet TDA matrix of PySCF 2.15 with one more row and
# column, the couplings of the double excitation, being matrix elements of the
# Hamiltonian between determinants, and its energy, diagonalized directly.
class NiedoidaSmokeCaseMethodsDressedtdalinear(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedtdalinear")

    def test_excitation_energies(self):
        # the dressed state, the first one, is also that of the iterations
        expected = [5.5056,
                    6.7118,
                    7.4295,
                    8.1071,
                    8.4604]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_symmetry(self):
        # Bu, Ag, Au, Au, Bg without dressing
        self.assertEqual(self.irreps(self.data),
                         ['Ag', 'Bu', 'Au', 'Au', 'Bg'])


if __name__ == '__main__':
    unittest.main()
