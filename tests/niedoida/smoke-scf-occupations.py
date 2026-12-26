import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# SCFs with as many orbitals as electrons of a spin, or fewer.  The occupation
# numbers of the electrons without an orbital used to be written past the end
# of an array, and the calculation went on.
class NiedoidaSmokeCaseScfOccupations(NiedoidaTestCase):

    NAME = "smoke-scf-occupations"

    BLOCK = """\
basis_set: %s
charge: %d
multiplicity: %d

scf:
  method: uhf
  occupations: %s

atoms:
%s"""
    H = " - H 0 0 0\n"
    H2 = " - H 0 0 0\n - H 0 0 0.74\n"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.NAME)

    def run_block(self, suffix, *values, reason=None):
        return self.run_variant(
            self.NAME, suffix, self.BLOCK % ("sto-3g", 0, 2, "aufbau", self.H),
            self.BLOCK % values, reason=reason)

    def check_energy(self, data):
        self.assertAlmostEqual(
            utils.convertor(data.scfenergies[0], "eV", "hartree"),
            -0.466582, delta=1e-5)

    def test_all_orbitals_occupied(self):
        # one alpha electron in the only orbital, and no beta electron: there
        # is no HOMO or no LUMO to put the Fermi level between
        self.check_energy(self.data)
        self.check_energy(
            self.run_block("fermi", "sto-3g", 0, 2, "fermi", self.H))

    def test_too_many_electrons(self):
        for occupations in ("aufbau", "fermi"):
            with self.subTest(occupations=occupations):
                self.run_block(
                    "dianion-" + occupations, "sto-3g", -2, 2, occupations,
                    self.H, reason="2 alpha electrons do not fit in 1 orbital")

    def test_left_out_function(self):
        # the 2 functions of H2 make 2 orbitals, but the overlap matrix has
        # the eigenvalues 0.34 and 1.66
        self.run_block("h2-anion", "sto-3g", -1, 2, "aufbau", self.H2)
        self.run_block(
            "h2-anion-dependent", "sto-3g", -1, 2,
            "aufbau\n  threshold_linear_independence: 0.5", self.H2,
            reason="2 alpha electrons do not fit in 1 orbital")

    def test_basis_set_without_core(self):
        # eht is only for theory eh: the initial guess is made of atoms with
        # all their electrons
        self.run_block(
            "eht", "eht", 0, 2, "aufbau", " - F 0 0 0\n",
            reason="the electrons of an atom occupy 5 orbitals, but it has "
                   "only 4 basis functions")


if __name__ == '__main__':
    unittest.main()
