import unittest
from niedoida_test_case import NiedoidaTestCase


# Unrestricted TDA with SVWN (the spin-polarized LDA kernel) of the NH2
# radical. The excitation energies, oscillator strengths and <S^2> agree
# with PySCF 2.15 (TDA on UKS, grid level 5) within 6e-6 eV, 2e-7 and
# 2e-7.
# cclib has no attribute for the ground-state <S^2>, so it is read from
# the log directly.
class NiedoidaSmokeCaseMethodsUtdasvwn(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-utdasvwn")
        cls.td = cls.read_unrestricted_td_extras("smoke-methods-utdasvwn.log")

    def check(self, got, expected, places):
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, places)

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -1506.476781044369, 3)

    def test_ground_state_s2(self):
        self.assertAlmostEqual(self.td['ground state S^2'], 0.75186009, 6)

    def test_excitation_energies(self):
        # eV
        expected = [1.82066658,
                    6.65115682,
                    7.41795849,
                    8.13225058,
                    8.4474643]
        self.check(self.excitation_energies_ev(self.data), expected, 4)

    def test_oscillator_strengths(self):
        expected = [0.00414468,
                    0.0,
                    0.00773898,
                    0.00653335,
                    0.10430538]
        self.check(self.data.etoscs, expected, 5)

    def test_s2(self):
        expected = [0.75237523,
                    0.75216141,
                    2.61174309,
                    0.75134834,
                    0.89033735]
        self.check_spin_labels(expected)

    def test_no_deexcitation_weights(self):
        self.assertNotIn('deexcitation weights', self.td)

    def test_symmetry(self):
        self.assertEqual(self.irreps(self.data),
                         ['A1', 'B2', 'B1', 'A1', 'B1'])


if __name__ == '__main__':
    unittest.main()
