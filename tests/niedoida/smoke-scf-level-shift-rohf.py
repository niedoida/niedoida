import unittest
from niedoida_test_case import NiedoidaTestCase


# As smoke-scf-level-shift, for ROHF: shift_1 raises the singly occupied
# orbitals, and shift_2 the virtual ones.
class NiedoidaSmokeCaseSCFLevelShiftRohf(NiedoidaTestCase):

    FNAME = "smoke-scf-level-shift-rohf"

    @classmethod
    def setUpClass(cls):
        cls.shifted = cls.run_calculations(cls.FNAME)
        cls.plain = cls.run_variant(
            cls.FNAME, "none", "  shift_1: 0.3\n  shift_2: 0.8\n", "")

    def test_scf_energy(self):
        self.assertAlmostEqual(
            self.shifted.scfenergies[0], self.plain.scfenergies[0], 6)

    def test_orbital_energies(self):
        self.assertEqual(len(self.shifted.moenergies[0]), 13)
        for x, y in zip(self.shifted.moenergies[0], self.plain.moenergies[0]):
            self.assertAlmostEqual(x, y, 5)


if __name__ == '__main__':
    unittest.main()
