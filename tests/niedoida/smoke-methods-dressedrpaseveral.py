import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDDFT in the linear form with several double excitations: 8,8 -> 9,9,
# 8,7 -> 9,9, and 8 -> 9, 7 -> 10, whose four orbitals are different, so it has
# two singlets. Their energies are the sums of those of the states of the
# single excitations, 0.9119 (8 -> 9), 5.1194 (7 -> 9) and 10.9988 eV (7 -> 10)
# without dressing.
# Reference: PySCF orbitals and matrices A and B, couplings from the integrals
# (their formulas were checked against the elements of the full CI matrix),
# diagonalization of the whole problem, A bordered and B not, with numpy.
class NiedoidaSmokeCaseMethodsDressedrpaseveral(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedrpaseveral")

    def test_excitation_energies(self):
        # the second and the fourth state are made mostly of the first two
        # double excitations
        expected = [0.8128,
                    1.8133,
                    4.5797,
                    5.5881,
                    6.8505,
                    7.8786,
                    8.4611,
                    9.6566]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strengths(self):
        expected = [0.000158, 0.000000, 0.002521, 0.008231, 0.071822,
                    0.005816, 0.029838, 0.084034]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
