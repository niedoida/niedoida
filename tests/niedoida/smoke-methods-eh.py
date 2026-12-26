import glob
import os
import unittest
from niedoida_test_case import NiedoidaTestCase


# The occupation numbers in the molden files of extended Hueckel calculations.
# The basis set eht has only the valence functions, 6 for water and 8 for F2,
# so only the valence electrons may occupy the orbitals.  The core electrons
# used to be counted, too, which made 9 alpha electrons in the 8 orbitals of F2.
class NiedoidaSmokeCaseMethodsEh(NiedoidaTestCase):

    NAME = "smoke-methods-eh"

    WATER = """\
 - O 0.0000 0.0000 0.1141
 - H 0.0000 0.7803 -0.4563
 - H 0.0000 -0.7803 -0.4563
"""
    F2 = """\
 - F 0 0 0
 - F 0 0 1.41
"""
    NEUTRAL = "charge: 0\nmultiplicity: 1\n"

    @classmethod
    def setUpClass(cls):
        cls.addClassCleanup(cls.remove_files)
        cls.run_calculations(cls.NAME)
        cls.run_variant(cls.NAME, "f2", cls.WATER, cls.F2)

    @classmethod
    def remove_files(cls):
        for fname in glob.glob(cls.NAME + "*.molden"):
            os.remove(fname)

    def check_occupations(self, name, no_orbitals, no_alpha, no_beta):
        """the alpha orbitals of NAME.molden come first, then the beta ones,
        each in the order of their energies"""
        with open(name + ".molden") as f:
            lines = f.read().splitlines()
        spins = [line[5:] for line in lines if line.startswith("Spin=")]
        occupations = [
            float(line[6:]) for line in lines if line.startswith("Occup=")]
        self.assertEqual(
            spins, ["Alpha"] * no_orbitals + ["Beta"] * no_orbitals)
        self.assertEqual(
            occupations,
            [1] * no_alpha + [0] * (no_orbitals - no_alpha)
            + [1] * no_beta + [0] * (no_orbitals - no_beta))

    def test_water(self):
        self.check_occupations(self.NAME, 6, 4, 4)

    def test_f2(self):
        self.check_occupations(self.NAME + "-f2", 8, 7, 7)

    def test_open_shell(self):
        self.run_variant(self.NAME, "cation", self.NEUTRAL,
                         "charge: 1\nmultiplicity: 2\n")
        self.check_occupations(self.NAME + "-cation", 6, 4, 3)

    def test_too_many_electrons(self):
        # 8 alpha and 5 beta valence electrons
        self.run_variant(self.NAME, "anion", self.NEUTRAL,
                         "charge: -5\nmultiplicity: 4\n",
                         reason="8 alpha electrons do not fit in 6 orbitals")

    def test_too_few_electrons(self):
        # water has 10 electrons, but only 8 of them are valence electrons
        for suffix, charge, multiplicity, error in (
                ("charge", 9, 2, "wrong charge"),
                ("multiplicity", 0, 11, "wrong multiplicity/charge")):
            with self.subTest(error=error):
                self.run_variant(
                    self.NAME, suffix, self.NEUTRAL,
                    "charge: %d\nmultiplicity: %d\n" % (charge, multiplicity),
                    reason="wrong input")
                self.assertEqual(
                    self.log_value(self.NAME + "-" + suffix + ".log", "error"),
                    error)


if __name__ == '__main__':
    unittest.main()
