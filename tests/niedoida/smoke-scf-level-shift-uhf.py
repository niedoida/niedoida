import unittest
from niedoida_test_case import NiedoidaTestCase


# As smoke-scf-level-shift, for UHF: shift_1 raises the virtual orbitals of
# spin alpha, and shift_2 those of spin beta.
class NiedoidaSmokeCaseSCFLevelShiftUhf(NiedoidaTestCase):

    FNAME = "smoke-scf-level-shift-uhf"

    @classmethod
    def setUpClass(cls):
        cls.shifted = cls.run_calculations(cls.FNAME)
        cls.plain = cls.run_variant(
            cls.FNAME, "none", "  shift_1: 0.5\n  shift_2: 0.3\n", "")

    def test_scf_energy(self):
        self.assertAlmostEqual(
            self.shifted.scfenergies[0], self.plain.scfenergies[0], 6)

    def test_orbital_energies(self):
        self.assertEqual(len(self.shifted.moenergies), 2)
        for spin in range(2):
            self.assertEqual(len(self.shifted.moenergies[spin]), 13)
            for x, y in zip(self.shifted.moenergies[spin],
                            self.plain.moenergies[spin]):
                self.assertAlmostEqual(x, y, 5)

    def test_mp2_energy(self):
        self.assertAlmostEqual(
            self.shifted.mpenergies[0][0], self.plain.mpenergies[0][0], 6)

    def test_excitation_energies(self):
        shifted = self.excitation_energies_ev(self.shifted)
        plain = self.excitation_energies_ev(self.plain)
        self.assertEqual(self.shifted.etsyms, self.plain.etsyms)
        self.assertEqual(len(shifted), 3)
        for x, y in zip(shifted, plain):
            self.assertAlmostEqual(x, y, 5)


if __name__ == '__main__':
    unittest.main()
