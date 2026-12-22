import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDA of a state other than the lowest one (dress_state), 8.2137 eV
# without dressing, with frozen and deleted orbitals.
# Reference: the singlet TDA matrix of PySCF 2.15 with the term h h^T /
# (omega - E_D) iterated in the same way, the couplings h being matrix elements
# of the Hamiltonian between determinants.
class NiedoidaSmokeCaseMethodsDressedtdafrozen(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedtdafrozen")

    def test_excitation_energies(self):
        expected = [4.0911,
                    6.2673,
                    6.7295,
                    6.9270,
                    8.2468]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strength_of_dressed_state(self):
        self.assertAlmostEqual(self.data.etoscs[4], 0.061119, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
