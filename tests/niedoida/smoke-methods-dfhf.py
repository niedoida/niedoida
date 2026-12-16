import unittest
from niedoida_test_case import NiedoidaTestCase

class NiedoidaSmokeCaseMethodsDfhf(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dfhf")

    def test_energy(self):
        # PySCF density_fit(only_dfj=True), -76.0291808375 hartree; exact J
        # gives -76.0267720534, 0.066 eV higher
        self.assertAlmostEqual(self.data.scfenergies[0], -2068.85931481, 4)

if __name__ == '__main__':
    unittest.main()
