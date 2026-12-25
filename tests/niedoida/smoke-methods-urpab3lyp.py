import unittest
from niedoida_test_case import NiedoidaTestCase


# Unrestricted TDDFT with B3LYP of triplet methylene. The excitation
# energies, oscillator strengths, <S^2> and de-excitation weights agree
# with PySCF 2.15 (TDDFT on UKS with b3lypg, grid level 5) within
# 4e-5 eV, 1e-7, 5e-7 and 2e-7.
# The first state depends on the angular grid: 4.61734 eV with accuracy 1e-8,
# as here, whatever the number of radial shells, and with 974 points on every
# shell, but between 4.6168 and 4.6173 with the default 1e-7 and 75 to 150
# shells.
# cclib has no attribute for the ground-state <S^2> and the
# de-excitation weights, so they are read from the log directly.
class NiedoidaSmokeCaseMethodsUrpab3lyp(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-urpab3lyp")
        cls.td = cls.read_unrestricted_td_extras("smoke-methods-urpab3lyp.log")

    def check(self, got, expected, places):
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, places)

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -1064.0113465090085, 3)

    def test_ground_state_s2(self):
        self.assertAlmostEqual(self.td['ground state S^2'], 2.0037278, 6)

    def test_excitation_energies(self):
        # eV
        expected = [4.61734238,
                    6.38391774,
                    7.51400384,
                    8.41625826,
                    9.81013316]
        self.check(self.excitation_energies_ev(self.data), expected, 4)

    def test_oscillator_strengths(self):
        expected = [0.00015644,
                    0.0,
                    0.00709031,
                    0.0,
                    0.04323038]
        self.check(self.data.etoscs, expected, 5)

    def test_s2(self):
        expected = [2.01596514,
                    2.00846024,
                    2.00341522,
                    2.00310736,
                    2.07526056]
        self.check_spin_labels(expected)

    def test_deexcitation_weights(self):
        # |Y|^2 of each state, with |X|^2 - |Y|^2 = 1
        expected = [0.00235307,
                    0.00105169,
                    0.00092297,
                    0.00045346,
                    0.00091557]
        self.check(self.td['deexcitation weights'], expected, 5)

    def test_symmetry(self):
        self.assertEqual(self.irreps(self.data),
                         ['A2', 'B1', 'A1', 'B1', 'B2'])


if __name__ == '__main__':
    unittest.main()
