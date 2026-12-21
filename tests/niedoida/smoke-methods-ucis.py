import unittest
from niedoida_test_case import NiedoidaTestCase


# UCIS (TDA with a UHF reference) of the NH2 radical. The excitation
# energies, oscillator strengths and <S^2> agree with PySCF 2.15 (TDA on
# UHF) within 2e-6 eV, 1e-7 and 1e-6, and <S^2> with a determinant
# expansion of the states.
# cclib has no attribute for the ground-state <S^2>, so it is read from
# the log directly.
class NiedoidaSmokeCaseMethodsUcis(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-ucis")
        cls.td = cls.read_unrestricted_td_extras("smoke-methods-ucis.log")

    def check(self, got, expected, places):
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, places)

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -1511.1112687690766, 3)

    def test_ground_state_s2(self):
        self.assertAlmostEqual(self.td['ground state S^2'], 0.75683474, 6)

    def test_excitation_energies(self):
        # eV
        expected = [2.09639189,
                    7.74123596,
                    8.94776554,
                    10.06646775,
                    10.17305138]
        self.check(self.excitation_energies_ev(self.data), expected, 4)

    def test_oscillator_strengths(self):
        expected = [0.00476046,
                    0.0,
                    0.01090224,
                    0.00881089,
                    0.01148725]
        self.check(self.data.etoscs, expected, 5)

    def test_s2(self):
        expected = [0.75839956,
                    0.76001561,
                    2.56407576,
                    0.75581077,
                    2.63042315]
        self.check_spin_labels(expected)

    def test_no_deexcitation_weights(self):
        self.assertNotIn('deexcitation weights', self.td)

    def test_symmetry(self):
        self.assertEqual(self.irreps(self.data),
                         ['A1', 'B2', 'B1', 'A1', 'A2'])


if __name__ == '__main__':
    unittest.main()
