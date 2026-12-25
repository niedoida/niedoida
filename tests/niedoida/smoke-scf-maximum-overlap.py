import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# "occupations: maximum_overlap" ended in a segmentation fault before the
# first SCF iteration. The energies are those of PySCF 2.15 (HF/6-31G) with
# the same occupations: the orbitals that overlap most with the occupied ones
# of the first diagonalization, here that of the core Hamiltonian.
class NiedoidaSmokeCaseSCFMaximumOverlap(NiedoidaTestCase):

    NAME = "smoke-scf-maximum-overlap"

    GUESS = "initial_guess: fragments"
    CORE = "initial_guess: core_hamiltonian"

    def check_energy(self, name, expected, key="total_energy"):
        energy = float(self.log_value(name + ".log", key))
        self.assertAlmostEqual(energy, expected, delta=1e-7)

    # the ground state of water, which aufbau gives as well

    def test_rhf(self):
        self.run_calculations(self.NAME)
        self.check_energy(self.NAME, -75.98394850)

    def test_rhf_core_hamiltonian(self):
        self.run_variant(self.NAME, "core", self.GUESS, self.CORE)
        self.check_energy(self.NAME + "-core", -75.98394850)

    def test_uhf(self):
        self.run_variant(self.NAME, "uhf", "method: rhf", "method: uhf")
        self.check_energy(self.NAME + "-uhf", -75.98394850)

    def test_uhf_core_hamiltonian(self):
        self.run_variant(self.NAME, "uhf-core",
                         "method: rhf\n  " + self.GUESS,
                         "method: uhf\n  " + self.CORE)
        self.check_energy(self.NAME + "-uhf-core", -75.98394850)

    def test_geometry_optimization(self):
        self.run_variant(self.NAME, "opt", "single_point",
                         "geometry_optimization",
                         reason="wrong input")
        self.assertEqual(
            self.log_value(self.NAME + "-opt.log", "error"),
            "geometry optimization is not available with occupations "
            "maximum_overlap")

    # The bare nuclei order the orbitals of N2 in another way than the SCF
    # does, so that the state is far above the ground state (-108.86761837)
    # and has an occupied orbital above empty ones. MP2 takes the first
    # orbitals for the occupied ones, and so does the level shift.

    def run_n2(self, suffix, scf, more=""):
        name = self.NAME + "-" + suffix
        with open(self.NAME + ".inp") as f:
            text = f.read()
        for old, new in ((self.GUESS, self.CORE + scf),
                         ("units:", more + "units:"),
                         (text[text.index("atoms:"):],
                          "atoms:\n - N 0 0 0\n - N 0 0 1.1\n")):
            self.assertIn(old, text)
            text = text.replace(old, new)
        with open(name + ".inp", "w") as f:
            f.write(text)
        data = self.run_calculations(name)
        self.check_energy(name, -104.28651211)
        self.assertEqual(list(data.homos), [6])
        return [utils.convertor(e, "eV", "hartree")
                for e in data.moenergies[0][6:8]]

    def test_occupied_above_empty(self):
        homo, lumo = self.run_n2(
            "n2", "", "moller_plesset:\n  order: 2\n\n")
        self.assertAlmostEqual(homo, 1.192126, delta=1e-5)
        self.assertAlmostEqual(lumo, -0.383649, delta=1e-5)
        self.check_energy(self.NAME + "-n2", -0.08427731,
                          "mp2_energy_correction")

    # it raises the empty orbitals, and they keep it after the SCF
    def test_level_shift(self):
        homo, lumo = self.run_n2("n2-shift", "\n  shift_1: 0.01")
        self.assertAlmostEqual(homo, 1.192126, delta=1e-5)
        self.assertAlmostEqual(lumo, -0.383649 + 0.01, delta=1e-5)


if __name__ == '__main__':
    unittest.main()
