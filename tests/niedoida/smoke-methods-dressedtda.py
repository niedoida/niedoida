import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDA. The second state (2 1Ag), 7.2094 eV without dressing, is dressed
# with HOMO,HOMO -> LUMO,LUMO and becomes the first one.
# Reference: the singlet TDA matrix of PySCF 2.15 with the term h h^T /
# (omega - E_D) iterated in the same way, the couplings h being matrix elements
# of the Hamiltonian between determinants.
class NiedoidaSmokeCaseMethodsDressedtda(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedtda")

    def test_excitation_energies(self):
        expected = [5.5051,
                    6.7117,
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
