import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed CIS. The lowest state, 4.6500 eV without dressing, is dressed with
# 13,13 -> 14,14; the coupling of 13 -> 14 itself is among the largest ones.
# Reference: the singlet TDA matrix of PySCF 2.15 with the term h h^T /
# (omega - E_D) iterated in the same way, the couplings h being matrix elements
# of the Hamiltonian between determinants.
class NiedoidaSmokeCaseMethodsDressedcis(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedcis")

    def test_excitation_energies(self):
        expected = [4.6148,
                    7.4120,
                    8.5701,
                    9.6885,
                    10.5337]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strength_of_dressed_state(self):
        self.assertAlmostEqual(self.data.etoscs[0], 0.000801, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
