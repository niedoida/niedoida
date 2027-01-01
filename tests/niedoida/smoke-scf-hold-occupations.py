import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# SCFs in which the aufbau rule keeps swapping orbitals, so that the occupied
# ones are held, and in which these can also mix with the empty ones at next to
# no cost in energy: a hole in a degenerate level, without symmetry.  The level
# shift that holds them was not part of the Fock matrices that DIIS combines.
# The density converged to 1e-5 or 1e-6, and then went away again by up to five
# times more in each iteration.  run_calculations checks that the SCFs converge.
class NiedoidaSmokeCaseScfHoldOccupations(NiedoidaTestCase):

    NAME = "smoke-scf-hold-occupations"
    OH = (" - O  0  0  0\n"
          " - H  0.2565709767  0.5131419534  0.7697129301\n")
    CH3O = (" - C  0  0  0\n"
            " - O  0  0  1.37\n"
            " - H  1.03  0  -0.36\n"
            " - H -0.515  0.8920061659  -0.36\n"
            " - H -0.515 -0.8920061659  -0.36\n")
    CUCL2 = (" - Cu  0  0  0\n"
             " - Cl  0.5478855462  1.0957710924  1.6436566386\n"
             " - Cl -0.5478855462 -1.0957710924 -1.6436566386\n")

    def check(self, name, delta):
        """Compares the energy of NAME with that with symmetry, which keeps
        the orbitals of the level from mixing."""
        energies = []
        for suffix, new in (("nosym", "use_input_coords: true\n"),
                            ("sym", "")):
            data = self.run_variant(
                name, suffix, "use_input_coords: true\n", new)
            self.assertIn(
                "held by a level shift",
                self.log_value("%s-%s.log" % (name, suffix), "occupations"))
            energies.append(
                utils.convertor(data.scfenergies[0], "eV", "hartree"))
        self.assertAlmostEqual(*energies, delta=delta)

    def variant(self, suffix, old, new):
        name = "%s-%s" % (self.NAME, suffix)
        with open(self.NAME + ".inp") as f:
            text = f.read()
        for o, n in zip(old, new):
            self.assertIn(o, text)
            text = text.replace(o, n)
        with open(name + ".inp", "w") as f:
            f.write(text)
        return name

    # the energies depend on the orientation only through the grid

    def test_rohf_linear(self):
        self.check(self.NAME, 2e-6)

    def test_rohf_nonlinear(self):
        self.check(self.variant("ch3o", [self.OH], [self.CH3O]), 2e-6)

    def test_uhf(self):
        self.check(
            self.variant("cucl2",
                         [self.OH, "method: rohf", "def2-svp"],
                         [self.CUCL2, "method: uhf", "3-21g"]),
            5e-6)


if __name__ == '__main__':
    unittest.main()
