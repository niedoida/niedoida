import unittest
from niedoida_test_case import NiedoidaTestCase


# The log of an extended Hueckel calculation has the orbital energies, the same
# for both spins, but no total energy, which is the sum of those of the valence
# electrons, 4 alpha and 2 beta ones in the triplet.
#
# The references are the solutions of H C = S C E computed apart from niedoida,
# as in test-methods-eh.  The energy of Gaussian09, in the input, is 0.039
# hartree lower.
class NiedoidaTestCaseMethodsueh(NiedoidaTestCase):

    NAME = "test-methods-ueh"
    ORBITAL_ENERGIES = [
        -0.870973, -0.552852, -0.460137, -0.418942, 0.093959, 0.581997]
    ENERGY = -3.726729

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
        energy = sum(self.orbital_energies[:4]) + sum(self.orbital_energies[:2])
        self.assertAlmostEqual(energy, self.ENERGY, delta=2e-5)

if __name__ == '__main__':
    unittest.main()
