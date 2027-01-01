import glob
import os
import unittest
import numpy
from niedoida_test_case import NiedoidaTestCase


# The orbitals in the molden files of extended Hueckel calculations.
#
# The basis set eht has only the valence functions, 6 for water and 8 for F2,
# so only the valence electrons may occupy the orbitals.  The core electrons
# used to be counted, too, which made 9 alpha electrons in the 8 orbitals of F2.
#
# The functions overlap, so the orbitals are the solutions of H C = S C E.
# They used to be those of H C = C E.  The reference energies were computed
# apart from niedoida, with overlap integrals of the functions of eht coded for
# the purpose and scipy.linalg.eigh(H, S).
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
        for pattern in ("*.molden", "*_matrix"):
            for fname in glob.glob(cls.NAME + pattern):
                os.remove(fname)

    @staticmethod
    def read_orbitals(name):
        """the spins, energies, occupation numbers and coefficients (one
        column for each orbital) of the orbitals in NAME.molden"""
        with open(name + ".molden") as f:
            orbitals = f.read().split("[MO]\n")[1].split(" Sym= A\n")[1:]
        spins, energies, occupations, coefficients = [], [], [], []
        for orbital in orbitals:
            energy, spin, occupation, *rows = orbital.splitlines()
            energies.append(float(energy.removeprefix(" Ene= ")))
            spins.append(spin.removeprefix(" Spin= "))
            occupations.append(float(occupation.removeprefix(" Occup= ")))
            coefficients.append([float(row.split()[1]) for row in rows])
        return spins, energies, occupations, numpy.transpose(coefficients)

    def check_occupations(self, name, no_orbitals, no_alpha, no_beta):
        """the alpha orbitals of NAME.molden come first, then the beta ones,
        each in the order of their energies"""
        spins, energies, occupations, coefficients = self.read_orbitals(name)
        self.assertEqual(
            spins, ["Alpha"] * no_orbitals + ["Beta"] * no_orbitals)
        self.assertEqual(
            occupations,
            [1] * no_alpha + [0] * (no_orbitals - no_alpha)
            + [1] * no_beta + [0] * (no_orbitals - no_beta))

    def check_orthonormal(self, name):
        S = numpy.loadtxt(name + ".overlap_matrix", skiprows=2)
        spins, energies, occupations, coefficients = self.read_orbitals(name)
        no_orbitals = len(spins) // 2
        for C in (coefficients[:, :no_orbitals], coefficients[:, no_orbitals:]):
            self.assertLess(
                abs(C.T @ S @ C - numpy.identity(no_orbitals)).max(), 1e-5)

    def check_energies(self, name, expected):
        spins, energies, occupations, coefficients = self.read_orbitals(name)
        self.assertEqual(len(energies), 2 * len(expected))
        for energy, reference in zip(energies, expected + expected):
            self.assertAlmostEqual(energy, reference, delta=1e-5)

    def test_water(self):
        self.check_occupations(self.NAME, 6, 4, 4)
        self.check_orthonormal(self.NAME)
        self.check_energies(self.NAME, [
            -1.222682, -0.629315, -0.565962, -0.543890, 0.015669, 0.356083])

    def test_f2(self):
        self.check_occupations(self.NAME + "-f2", 8, 7, 7)
        self.check_orthonormal(self.NAME + "-f2")
        self.check_energies(self.NAME + "-f2", [
            -1.587966, -1.335448, -0.716068, -0.690595, -0.690595, -0.636843,
            -0.636843, -0.466471])

    def test_left_out_function(self):
        # The lowest eigenvalues of the overlap matrix are 0.370 and 0.422, so
        # there are 5 orbitals of the 6 functions.
        name = self.NAME + "-dependent"
        self.run_variant(
            self.NAME, "dependent", "  method: uhf\n",
            "  method: uhf\n  threshold_linear_independence: 0.4\n")
        self.check_occupations(name, 5, 4, 4)
        self.check_orthonormal(name)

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
