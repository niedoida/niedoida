import unittest
from niedoida_test_case import NiedoidaTestCase


# The log of an extended Hueckel calculation has the orbital energies, but no
# total energy, which is the sum of those of the 8 valence electrons.
#
# The references are the solutions of H C = S C E computed apart from niedoida,
# with overlap integrals of the functions of eht coded for the purpose and
# scipy.linalg.eigh(H, S).  The energy of Gaussian09, in the input, is 0.049
# hartree lower.  The weighted Wolfsberg-Helmholz formula, which niedoida does
# not use, comes within 1e-4 hartree of it.
class NiedoidaTestCaseMethodseh(NiedoidaTestCase):

    NAME = "test-methods-eh"
    ORBITAL_ENERGIES = [
        -1.222682, -0.629315, -0.565962, -0.543890, 0.015669, 0.356083]
    ENERGY = -5.923698

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.NAME)
        cls.orbital_energies = cls.last_log_vector(
            cls.NAME + ".log", "mo_energies")

    def test_orbital_energies(self):
        self.assertEqual(
            len(self.orbital_energies), len(self.ORBITAL_ENERGIES))
        for energy, reference in zip(
                self.orbital_energies, self.ORBITAL_ENERGIES):
            self.assertAlmostEqual(energy, reference, delta=1e-5)

    def test_energy(self):
        energy = 2 * sum(self.orbital_energies[:4])
        self.assertAlmostEqual(energy, self.ENERGY, delta=2e-5)

if __name__ == '__main__':
    unittest.main()
