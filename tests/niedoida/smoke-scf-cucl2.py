import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# An SCF whose occupied orbitals the aufbau rule swaps in every iteration: it
# did not converge in 200 iterations, and does now that the occupied orbitals
# are held.  PySCF 2.7 with the maximum overlap method and the same basis set
# (grid level 4) gives the same solution, and its stability analysis shows
# that it is a minimum.
class NiedoidaSmokeCaseScfCuCl2(NiedoidaTestCase):

    NAME = "smoke-scf-cucl2"
    PYSCF_ENERGY = -2559.82871981
    PYSCF_BETA_HOMO = -0.247153
    PYSCF_BETA_LUMO = -0.248278

    @classmethod
    def setUpClass(cls):
        cls.data = {
            cls.NAME: cls.run_calculations(cls.NAME),
            # no symmetry: the two orbitals can also mix, i.e. the hole can
            # turn about the axis; the noise decides when the orbitals start
            # to be held, so this takes 30 to 50 iterations, sometimes more
            cls.NAME + "-nosym": cls.run_variant(
                cls.NAME, "nosym", "scf:\n",
                "scf:\n  symmetry: none\n  max_no_iterations: 100\n")}

    def test_energy(self):
        for name, data in self.data.items():
            with self.subTest(name):
                energy = utils.convertor(data.scfenergies[0], 'eV', 'hartree')
                self.assertAlmostEqual(energy, self.PYSCF_ENERGY, delta=1e-5)

    def test_orbital_energies(self):
        # the occupied orbitals come first, also where an empty one is lower,
        # and the energies are without the level shift that holds them
        for name, data in self.data.items():
            with self.subTest(name):
                homo, lumo = [
                    utils.convertor(e, 'eV', 'hartree')
                    for e in data.moenergies[1][30:32]]
                self.assertAlmostEqual(homo, self.PYSCF_BETA_HOMO, delta=2e-5)
                self.assertAlmostEqual(lumo, self.PYSCF_BETA_LUMO, delta=2e-5)

    def test_held(self):
        for name in self.data:
            with self.subTest(name):
                self.assertIn("held by a level shift",
                              self.log_value(name + ".log", "occupations"))


if __name__ == '__main__':
    unittest.main()
