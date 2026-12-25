import unittest

import numpy as np
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the first E state of ammonia (states 2 and 3),
# CIS/6-31G, at step 0 of a geometry optimization (hartree/bohr). The density
# of one component of the state does not have the symmetry of the molecule:
# its gradient on one hydrogen atom, copied to the others with the operations
# of C3v, gave forces that did not add up to zero, and -0.043 instead of
# -0.176 along the N-H stretch.
#
# With symmetry_group: C3v the gradient is averaged over the group, the same
# for both components. The expected values are PySCF 2.15's (TDA on RHF,
# td.nuc_grad_method()) averaged over C3v; along the totally symmetric N-H
# stretch they agree with finite differences of the energy to 1e-8.
class NiedoidaSmokeCaseGradientCisDegenerate(NiedoidaTestCase):

    NAME = "smoke-gradient-cis-degenerate"

    # the averaged gradient of a hydrogen atom: away from the axis, and
    # along it from the plane of the hydrogen atoms to the nitrogen atom
    RADIAL = -0.06946141
    AXIAL = -0.01427556

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.NAME, converges=False)
        cls.kept = [
            cls.run_variant(cls.NAME, "state-%d" % state,
                            "state_of_interest: 2",
                            "state_of_interest: %d\nsymmetry_group: C3v\n" % state,
                            converges=False)
            for state in (1, 2)]

    def frame(self, data):
        """The coordinates and the gradient of step 0, and the directions
        along the axis and, for each hydrogen atom, away from it."""
        x, g = np.array(data.atomcoords[0]), np.array(data.grads[0])
        axis = x[0] - x[1:].mean(axis=0)
        axis /= np.linalg.norm(axis)
        radial = x[1:] - x[1:].mean(axis=0)
        radial /= np.linalg.norm(radial, axis=1)[:, None]
        return g, axis, radial

    def test_energy(self):
        for data in [self.data] + self.kept:
            energy = utils.convertor(data.scfenergies[0], 'eV', 'hartree')
            self.assertAlmostEqual(energy, -55.76207387, 7)

    def test_averaged_gradient(self):
        for data in self.kept:
            g, axis, radial = self.frame(data)
            expected = np.vstack([-3 * self.AXIAL * axis,
                                  self.RADIAL * radial + self.AXIAL * axis])
            self.assertLess(np.abs(g - expected).max(), 1e-6)

    def test_gradient(self):
        # that of one component: no net force, and the same as above for the
        # displacements that keep the symmetry; the rest distorts the
        # molecule
        g, axis, radial = self.frame(self.data)
        self.assertLess(np.abs(g.sum(axis=0)).max(), 1e-6)
        self.assertAlmostEqual((g[1:] * radial).sum() / 3, self.RADIAL, 6)
        self.assertAlmostEqual((g[1:] @ axis).sum() / 3, self.AXIAL, 6)
        # its direction depends on the component, but not its length
        self.assertAlmostEqual(np.linalg.norm(g[0] - (g[0] @ axis) * axis),
                               0.11664481, 6)

    def test_warning(self):
        for name, text in ((self.NAME, "may distort the molecule"),
                           (self.NAME + "-state-1", "averaged over the group")):
            self.assertIn(text, self.log_value(name + ".log", "warning") or "")


if __name__ == '__main__':
    unittest.main()
