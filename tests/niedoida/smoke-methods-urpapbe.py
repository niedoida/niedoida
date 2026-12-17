import unittest
from niedoida_test_case import NiedoidaTestCase


# Unrestricted TDDFT with PBE (the spin-polarized GGA kernel) of the NH2
# radical. The excitation energies, oscillator strengths, <S^2> and
# de-excitation weights agree with PySCF 2.15 (TDDFT on UKS, grid level
# 5) within 5e-5 eV, 4e-7, 2e-6 and 2e-7.
# cclib reads the SCF but not the excited states of an unrestricted
# reference, so they are read from the log directly.
class NiedoidaSmokeCaseMethodsUrpapbe(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-urpapbe")
        cls.td = cls.read_excited_states("smoke-methods-urpapbe.log")

    def check(self, got, expected, places):
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, places)

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -1517.769029096653, 3)

    def test_ground_state_s2(self):
        self.assertAlmostEqual(self.td['ground state S^2'], 0.75165883, 6)

    def test_excitation_energies(self):
        # eV
        expected = [2.18660377,
                    7.04331737,
                    7.46040866,
                    8.25239926,
                    8.52935498]
        self.check(self.td['energies (eV)'], expected, 4)

    def test_oscillator_strengths(self):
        expected = [0.00463961,
                    0.0,
                    0.00385078,
                    0.00812893,
                    0.10133793]
        self.check(self.td['oscillator_strength'], expected, 5)

    def test_s2(self):
        expected = [0.75254234,
                    0.75232909,
                    2.66583449,
                    0.75120563,
                    0.83651074]
        self.check(self.td['S^2'], expected, 5)

    def test_deexcitation_weights(self):
        # |Y|^2 of each state, with |X|^2 - |Y|^2 = 1
        expected = [0.00130102,
                    0.00101165,
                    0.00187866,
                    0.00079819,
                    0.00223879]
        self.check(self.td['deexcitation weights'], expected, 5)

    def test_symmetry(self):
        self.assertEqual(self.td['symmetry'], ['A1', 'B1', 'B2', 'A1', 'B2'])


if __name__ == '__main__':
    unittest.main()
