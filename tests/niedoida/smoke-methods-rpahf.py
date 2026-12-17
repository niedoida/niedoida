import unittest
from niedoida_test_case import NiedoidaTestCase


# TDHF.  The excitation energies and oscillator strengths agree with PySCF
# 2.15 (TDHF) within 0.1 cm-1 and 1e-6.
class NiedoidaSmokeCaseMethodsRpahf(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-rpahf")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -2067.514252572821, 3)

    def test_excitation_energies(self):
        expected = [64059.0,
                    72478.2,
                    76782.6,
                    81105.7,
                    87063.9,
                    88592.2,
                    93935.5,
                    104501.4,
                    109384.2,
                    117680.5]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)

    def test_oscillator_strengths(self):
        expected = [0.0,
                    0.01211,
                    0.0,
                    0.0,
                    0.0,
                    0.0,
                    0.11963,
                    0.0,
                    0.05428,
                    0.50823]
        self.assertEqual(len(self.data.etoscs), len(expected))
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, 4)


if __name__ == '__main__':
    unittest.main()
