import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase

# PySCF 2.x (RHF with one electron in each pi* orbital, half of either spin),
# in hartree
E_SCF = -149.21168850


# The level shift raises one of two degenerate orbitals over the other one.
# With degeneracy_threshold they are still degenerate: both are half filled, as
# without the shift.  They used to get two electrons and none.
class NiedoidaSmokeCaseSCFLevelShiftDegeneracy(NiedoidaTestCase):

    FNAME = "smoke-scf-level-shift-degeneracy"

    @classmethod
    def setUpClass(cls):
        cls.shifted = cls.run_calculations(cls.FNAME)
        cls.plain = cls.run_variant(cls.FNAME, "none", "  shift_1: 0.5\n", "")

    def test_scf_energy(self):
        for data in (self.shifted, self.plain):
            self.assertAlmostEqual(
                utils.convertor(data.scfenergies[0], "eV", "hartree"), E_SCF, 7)

    def test_orbital_energies(self):
        for data in (self.shifted, self.plain):
            self.assertAlmostEqual(
                data.moenergies[0][7], data.moenergies[0][8], 5)
        self.assertEqual(len(self.shifted.moenergies[0]), 18)
        for x, y in zip(self.shifted.moenergies[0], self.plain.moenergies[0]):
            self.assertAlmostEqual(x, y, 5)


if __name__ == '__main__':
    unittest.main()
