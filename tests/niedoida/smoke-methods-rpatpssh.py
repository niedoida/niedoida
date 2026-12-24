import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# TDDFT with a hybrid meta-GGA. The excitation energies and oscillator
# strengths agree with PySCF 2.15 (100 radial shells) within 5e-5 eV and
# 5e-6.
class NiedoidaSmokeCaseMethodsRpatpssh(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-rpatpssh")

    def check(self, got, expected, places):
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, places)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -76.40150346, 6)

    def test_excitation_energies(self):
        # eV
        expected = [8.24147163,
                    10.26841562,
                    10.57586526,
                    12.78661139,
                    15.06106873]
        self.check(self.excitation_energies_ev(self.data), expected, 4)

    def test_oscillator_strengths(self):
        expected = [0.01633209,
                    0.0,
                    0.09388681,
                    0.09165770,
                    0.40088103]
        self.check(self.data.etoscs, expected, 5)


if __name__ == '__main__':
    unittest.main()
