import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase

SCF = "scf:\n  method: %s\n  occupations: fermi\n  smear: %g\n"
SHIFTS = "  shift_1: 0.5\n  shift_2: 0.7\n"
CATION = "charge: 1\nmultiplicity: 2\n\n"

# the names of the occupation numbers in the log
ALPHA = "alpha_orbital_occupations"
BETA = "beta orbital occupations"

# in hartree, from SCF calculations with the integrals of PySCF 2.x and the
# Fermi level that niedoida uses, halfway between the HOMO and the LUMO
E_RHF = -75.91309238
E_RHF_LESS_SMEARED = -75.98534627
E_UHF_CATION = -75.53686478
E_ROHF_CATION = -75.54587051


# The occupation numbers follow the orbital energies without the level shift,
# so that it does not change the results.  They used to follow the energies
# with it, which smeared the electrons less: the first two energies were
# -75.97942567 and -75.98535917 hartree.
class NiedoidaSmokeCaseSCFLevelShiftFermi(NiedoidaTestCase):

    FNAME = "smoke-scf-level-shift-fermi"

    @staticmethod
    def occupations(log_fname, key):
        """The occupation numbers KEY of the log LOG_FNAME: "KEY: n, columns",
        then rows of indices and of values."""
        with open(log_fname) as f:
            lines = f.read().splitlines()
        i = next(i for i, line in enumerate(lines) if line.startswith(key + ":"))
        n = int(lines[i].split(":")[1].split(",")[0])
        values = []
        while len(values) < n:
            i += 2
            values += [float(x) for x in lines[i].split()]
        return values

    def check(self, fname, shifted, energy, keys=(ALPHA,)):
        """The results SHIFTED of FNAME.inp are those without the shifts, and
        the energy is ENERGY."""
        plain = self.run_variant(fname, "none", SHIFTS, "")
        for data in (shifted, plain):
            self.assertAlmostEqual(
                utils.convertor(data.scfenergies[0], "eV", "hartree"),
                energy, 7)

        self.assertEqual(len(shifted.moenergies), len(keys))
        for x, y in zip(shifted.moenergies, plain.moenergies):
            self.assertEqual(len(x), 13)
            for e_x, e_y in zip(x, y):
                self.assertAlmostEqual(e_x, e_y, 5)

        for key in keys:
            x, y = (self.occupations(name + ".log", key)
                    for name in (fname, fname + "-none"))
            self.assertEqual(len(x), 13)
            for n_x, n_y in zip(x, y):
                self.assertAlmostEqual(n_x, n_y, 6)

        # the shifts were used: they change the iterations after the first one
        x, y = (self.log_values(name + ".log", "E")
                for name in (fname, fname + "-none"))
        self.assertEqual(x[0], y[0])
        self.assertNotEqual(x[1], y[1])

    def check_variant(self, suffix, old, new, *args):
        self.check(self.FNAME + "-" + suffix,
                   self.run_variant(self.FNAME, suffix, old, new), *args)

    def test_rhf(self):
        self.check(self.FNAME, self.run_calculations(self.FNAME), E_RHF)

    def test_rhf_less_smeared(self):
        self.check_variant("less", "smear: 0.1", "smear: 0.03",
                           E_RHF_LESS_SMEARED)

    def test_uhf_cation(self):
        self.check_variant("uhf", SCF % ("rhf", 0.1),
                           CATION + SCF % ("uhf", 0.1),
                           E_UHF_CATION, (ALPHA, BETA))

    def test_rohf_cation(self):
        self.check_variant("rohf", SCF % ("rhf", 0.1),
                           CATION + SCF % ("rohf", 0.05), E_ROHF_CATION)


if __name__ == '__main__':
    unittest.main()
