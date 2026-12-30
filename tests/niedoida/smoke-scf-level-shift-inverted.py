import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase

# PySCF 2.x (RKS with level_shift, two electrons in the pi* orbital of B2g of
# D2h, and the Fock matrix without the shift), in hartree
E_SCF = -150.065520262
E_HOMO = -0.18641200
E_LUMO = -0.22828974


# Singlet O2 with two electrons in one of the pi* orbitals.  With a pure
# functional the empty one is below the occupied one, and the SCF converges only
# with a level shift, or when the occupied orbitals are held (scf: occupations).
# Without the shift the occupied orbital must stay the 8th and the empty one the
# 9th, although their energies are the other way around.
class NiedoidaSmokeCaseSCFLevelShiftInverted(NiedoidaTestCase):

    FNAME = "smoke-scf-level-shift-inverted"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.FNAME)
        cls.other = cls.run_variant(
            cls.FNAME, "other", "shift_1: 0.5", "shift_1: 0.8")
        cls.held = cls.run_variant(cls.FNAME, "none", "  shift_1: 0.5\n", "")

    def test_scf_energy(self):
        for data in (self.data, self.other, self.held):
            self.assertAlmostEqual(
                data.scfenergies[0], utils.convertor(E_SCF, "hartree", "eV"), 4)

    def test_orbital_energies(self):
        for data in (self.data, self.other, self.held):
            for i, e in ((7, E_HOMO), (8, E_LUMO)):
                self.assertAlmostEqual(
                    data.moenergies[0][i],
                    utils.convertor(e, "hartree", "eV"), 4)
        for other in (self.other, self.held):
            for x, y in zip(self.data.moenergies[0], other.moenergies[0]):
                self.assertAlmostEqual(x, y, 5)

    def test_excitation_energies(self):
        # the excitation to the empty pi* orbital has a negative energy
        data = self.excitation_energies_ev(self.data)
        self.assertEqual(len(data), 6)
        self.assertLess(min(data), 0)
        for other in (self.other, self.held):
            for x, y in zip(data, self.excitation_energies_ev(other)):
                self.assertAlmostEqual(x, y, 4)

    def test_ground_state_symmetry(self):
        # the two pi* orbitals do not count as a degenerate level
        self.assertEqual(
            self.log_value(self.FNAME + ".log", "ground state symmetry"), "A1g")


if __name__ == '__main__':
    unittest.main()
