import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDA with dress_double_energies: excitation. The second state
# (2 1Ag), 7.2094 eV without dressing, is dressed with HOMO,HOMO -> LUMO,LUMO
# at twice the energy of the state HOMO -> LUMO, 2 * 6.7118 eV, and becomes
# the first one.
# Reference: as in smoke-methods-dressedtda, with that energy of the double
# excitation.
class NiedoidaSmokeCaseMethodsDressedtdaexcitation(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedtdaexcitation")

    def test_double_excitation_energy(self):
        # hartree; the lowest one
        found = self.log_value("smoke-methods-dressedtdaexcitation.log",
                               "found double excitation")
        self.assertAlmostEqual(float(found), 0.493305, delta=2e-5)

    def test_excitation_energies(self):
        expected = [5.8998,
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
