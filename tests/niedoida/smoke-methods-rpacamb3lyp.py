import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Full TDDFT (RPA) with a range-separated hybrid and spherical d functions,
# singlets and triplets.  The excitation energies and the oscillator strengths
# agree with PySCF 2.15 (HYB_GGA_XC_CAM_B3LYP, 100 radial shells, niedoida's
# def2-SVP file) within 0.1 cm-1 and 1e-5.
class NiedoidaSmokeCaseMethodsRpacamb3lyp(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-rpacamb3lyp")

    def test_energy(self):
        # PySCF: -114.36419343
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -114.36419507, 6)

    def test_excitation_energies(self):
        expected = [25775.5,
                    32104.8,
                    43125.5,
                    63452.1,
                    63994.1,
                    69966.7,
                    73923.2,
                    76586.5,
                    78601.7,
                    83948.6]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)

    def test_oscillator_strengths(self):
        expected = [0.0,
                    0.0,
                    0.0,
                    0.0,
                    0.0,
                    0.15113,
                    0.00155,
                    0.0,
                    0.01565,
                    0.0]
        self.assertEqual(len(self.data.etoscs), len(expected))
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, 4)


if __name__ == '__main__':
    unittest.main()
