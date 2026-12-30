import unittest

import numpy as np
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The geometry optimization of the methane cation, UHF/6-31G, from Td. The
# hole is in one of the three t2 orbitals, so the density has the symmetry D2d
# only, and its gradient on one hydrogen atom must not be copied to the others
# with the operations of Td. The forces distort the molecule to D2d.
#
# The expected values are PySCF 2.15's (UHF, conv_tol 1e-13): the gradient at
# step 0, which agrees with finite differences of the energy to 1e-8 for the
# displacements that keep D2d, and the minimum of D2d. In Td, with
# symmetry_group, the gradient is averaged over the group.
class NiedoidaSmokeCaseGradientUhfDegenerate(NiedoidaTestCase):

    NAME = "smoke-gradient-uhf-degenerate"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.NAME)
        cls.kept = cls.run_variant(
            cls.NAME, "td", "multiplicity: 2\n",
            "multiplicity: 2\nsymmetry_group: Td\n")

    def energy(self, data, step):
        return utils.convertor(data.scfenergies[step], 'eV', 'hartree')

    def test_first_gradient(self):
        for data in (self.data, self.kept):
            self.assertAlmostEqual(self.energy(data, 0), -39.68176694, 7)

        x = np.sign(np.array(self.data.atomcoords[0])[1:])
        g = np.array(self.data.grads[0])
        self.assertLess(np.abs(g[0]).max(), 1e-6)
        # the hole is along any of the three axes
        got = (g[1:] * x)
        self.assertLess(np.abs(got - got[0]).max(), 1e-6)
        for a, b in zip(sorted(got[0]), (-0.03131788, -0.03131788, 0.03042667)):
            self.assertAlmostEqual(a, b, 6)

        g = np.array(self.kept.grads[0])
        self.assertLess(np.abs(g[0]).max(), 1e-6)
        self.assertLess(np.abs(g[1:] * x + 0.01073636).max(), 1e-6)

    def test_minimum(self):
        self.assertAlmostEqual(self.energy(self.data, -1), -39.73618629, 6)
        # higher in Td, where all the bonds stay the same
        self.assertAlmostEqual(self.energy(self.kept, -1), -39.68378668, 6)

    def test_warning(self):
        for name, text in ((self.NAME, "may distort the molecule"),
                           (self.NAME + "-td", "averaged over the group")):
            self.assertIn(text, self.log_value(name + ".log", "warning") or "")


if __name__ == '__main__':
    unittest.main()
