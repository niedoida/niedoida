import unittest
from niedoida_test_case import NiedoidaTestCase


# Unrestricted TDHF of triplet methylene. The excitation energies,
# oscillator strengths, <S^2> and de-excitation weights agree with PySCF
# 2.15 (TDHF on UHF) within 2e-6 eV, 1e-8, 1e-7 and 1e-8.
# cclib has no attribute for the ground-state <S^2> and the
# de-excitation weights, so they are read from the log directly.
class NiedoidaSmokeCaseMethodsUtdhf(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-utdhf")
        cls.td = cls.read_unrestricted_td_extras("smoke-methods-utdhf.log")

    def check(self, got, expected, places):
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, places)

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -1057.8126974863371, 3)

    def test_ground_state_s2(self):
        self.assertAlmostEqual(self.td['ground state S^2'], 2.01283756, 6)

    def test_excitation_energies(self):
        # eV
        expected = [5.99442042,
                    7.39822967,
                    9.10916198,
                    9.68412634,
                    10.78391075]
        self.check(self.excitation_energies_ev(self.data), expected, 4)

    def test_oscillator_strengths(self):
        expected = [9.109e-05,
                    0.0,
                    0.01247108,
                    0.0,
                    3.54e-06]
        self.check(self.data.etoscs, expected, 5)

    def test_s2(self):
        expected = [2.05842185,
                    2.02259157,
                    2.01229668,
                    2.00775124,
                    3.32065422]
        self.check_spin_labels(expected)

    def test_deexcitation_weights(self):
        # |Y|^2 of each state, with |X|^2 - |Y|^2 = 1
        expected = [0.00418299,
                    0.00105816,
                    0.00218537,
                    0.0020814,
                    0.01471499]
        self.check(self.td['deexcitation weights'], expected, 5)

    def test_symmetry(self):
        self.assertEqual(self.irreps(self.data),
                         ['A2', 'B2', 'A1', 'B2', 'B1'])


if __name__ == '__main__':
    unittest.main()
