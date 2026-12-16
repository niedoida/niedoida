import unittest
from niedoida_test_case import NiedoidaTestCase

class NiedoidaSmokeCaseMethodsDfuhf(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dfuhf")

    def test_energy(self):
        # PySCF density_fit(only_dfj=True), -38.9076446385 hartree; exact J
        # gives -38.9060786591, 0.043 eV higher
        self.assertAlmostEqual(self.data.scfenergies[0], -1058.73089965, 4)

if __name__ == '__main__':
    unittest.main()
