import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# A level shift helps the SCF to converge and must not change any result.  The
# energies of the virtual orbitals used to keep it, so everything calculated
# from them was wrong: MP2 gave -76.0847 hartree and the lowest singlet 23.10
# eV here.
class NiedoidaSmokeCaseSCFLevelShift(NiedoidaTestCase):

    FNAME = "smoke-scf-level-shift"

    @classmethod
    def setUpClass(cls):
        cls.shifted = cls.run_calculations(cls.FNAME)
        cls.plain = cls.run_variant(cls.FNAME, "none", "  shift_1: 0.5\n", "")

    def matrix(self, fname, key):
        """The 3x3 matrix KEY of the log of FNAME."""
        with open(fname + ".log") as f:
            lines = f.read().splitlines()
        i = next(i for i, line in enumerate(lines) if line.startswith(key + ":"))
        return [[float(x) for x in line.split()[1:]] for line in lines[i + 2:i + 5]]

    def test_shifted(self):
        # the shift was used: it makes the SCF slower
        self.assertGreater(
            len(self.log_values(self.FNAME + ".log", "i")),
            len(self.log_values(self.FNAME + "-none.log", "i")))

    def test_scf_energy(self):
        for data in (self.shifted, self.plain):
            self.assertAlmostEqual(
                data.scfenergies[0],
                utils.convertor(-75.98535918, "hartree", "eV"), 5)

    def test_orbital_energies(self):
        self.assertEqual(len(self.shifted.moenergies[0]), 13)
        for x, y in zip(self.shifted.moenergies[0], self.plain.moenergies[0]):
            self.assertAlmostEqual(x, y, 5)

    def test_mp2_energy(self):
        for data in (self.shifted, self.plain):
            self.assertAlmostEqual(
                data.mpenergies[0][0],
                utils.convertor(-76.11309005, "hartree", "eV"), 5)

    def test_coupled_cluster_energy(self):
        for fname in (self.FNAME, self.FNAME + "-none"):
            self.assertAlmostEqual(
                float(self.log_value(fname + ".log", "total_ccsd(t)_energy")),
                -76.120508800, 7)

    def test_polarizability(self):
        key = "polarizability (in inp-frame)"
        shifted = self.matrix(self.FNAME, key)
        plain = self.matrix(self.FNAME + "-none", key)
        self.assertAlmostEqual(plain[0][0], 1.413683, 5)
        for row_x, row_y in zip(shifted, plain):
            for x, y in zip(row_x, row_y):
                self.assertAlmostEqual(x, y, 5)

    def test_excitation_energies(self):
        shifted = self.excitation_energies_ev(self.shifted)
        plain = self.excitation_energies_ev(self.plain)
        self.assertEqual(self.shifted.etsyms, self.plain.etsyms)
        # three singlets and three triplets
        self.assertEqual(len(shifted), 6)
        for x, y in zip(shifted, plain):
            self.assertAlmostEqual(x, y, 5)
        singlets = [e for e, sym in zip(shifted, self.shifted.etsyms)
                    if sym.startswith("Singlet")]
        self.assertAlmostEqual(min(singlets), 9.49663, 4)

    def test_oscillator_strengths(self):
        for x, y in zip(self.shifted.etoscs, self.plain.etoscs):
            self.assertAlmostEqual(x, y, 5)


if __name__ == '__main__':
    unittest.main()
