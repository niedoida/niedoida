import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# SCFs without symmetry whose density can turn as a whole at no cost in
# energy: a hole in the pi orbitals of a linear molecule, or in the p orbitals
# of an atom.  The torque of the integration grid kept it turning, so the
# density did not converge: OH took 41 iterations, CuCl2 160, and F was not
# converged after 150.  They take 8 to 13 now that the torque is left out.
class NiedoidaSmokeCaseScfFreeRotation(NiedoidaTestCase):

    NAME = "smoke-scf-free-rotation"
    ATOMS = (" - O  0  0  0\n"
             " - H  0.2592434042  0.5184868084  0.7777302126\n")
    CUCL2 = " - Cu  0  0  0\n - Cl  0  0  2.05\n - Cl  0  0 -2.05\n"
    # r2SCAN with symmetry, which keeps the hole in one of the two orbitals
    CUCL2_ENERGY = -2560.390852

    @classmethod
    def setUpClass(cls):
        no_symmetry = "use_input_coords: true\n"
        cls.oh = cls.run_calculations(cls.NAME)
        cls.oh_sym = cls.run_variant(cls.NAME, "sym", no_symmetry, "")
        cls.f = cls.run_variant(cls.NAME, "f", cls.ATOMS, " - F  0  0  0\n")
        cls.f_sym = cls.run_variant(cls.NAME + "-f", "sym", no_symmetry, "")
        cls.run_variant(cls.NAME, "r2scan", "theory: pbe", "theory: r2scan")
        cls.cucl2 = cls.run_variant(
            cls.NAME + "-r2scan", "cucl2", cls.ATOMS, cls.CUCL2)

    @staticmethod
    def energy(data):
        return utils.convertor(data.scfenergies[0], 'eV', 'hartree')

    # The runs converged (run_calculations checks it) in 25 iterations.  The
    # energy depends on the angle only through the grid.
    def test_energy(self):
        self.assertAlmostEqual(
            self.energy(self.oh), self.energy(self.oh_sym), delta=1e-6)
        self.assertAlmostEqual(
            self.energy(self.f), self.energy(self.f_sym), delta=1e-6)
        self.assertAlmostEqual(
            self.energy(self.cucl2), self.CUCL2_ENERGY, delta=2e-6)

    def test_orbital_energies(self):
        for data, sym in ((self.oh, self.oh_sym), (self.f, self.f_sym)):
            for spin in range(2):
                for e, e_sym in zip(data.moenergies[spin],
                                    sym.moenergies[spin]):
                    self.assertAlmostEqual(e, e_sym, delta=1e-3)


if __name__ == '__main__':
    unittest.main()
