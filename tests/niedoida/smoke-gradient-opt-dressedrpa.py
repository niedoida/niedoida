import math
import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Geometry optimization of the S1 (n -> pi*) state of formaldehyde, TDHF/6-31G,
# with the configurations n,n -> pi*,pi* and n,pi -> pi*,pi* (dress_method
# linear), from a pyramidal start. It converges to a planar structure in 14
# steps. See smoke-gradient-dressedrpa for the check of the gradient.
class NiedoidaSmokeCaseGradientOptDressedRpa(NiedoidaTestCase):

    log = "smoke-gradient-opt-dressedrpa.log"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-opt-dressedrpa")

    def test_converged(self):
        self.assertTrue(self.data.optdone)
        self.assertLess(self.data.geovalues[-1][0], self.data.geotargets[0])

    def test_energy(self):
        # cclib's scfenergies are the energies of the optimization steps,
        # here of the excited state
        energy = utils.convertor(self.data.scfenergies[-1], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.68099424, 6)

    def test_geometry(self):
        c, o, h1, h2 = self.data.atomcoords[-1]
        self.assertAlmostEqual(math.dist(c, o), 1.3171, 3)
        self.assertAlmostEqual(math.dist(c, h1), math.dist(c, h2), 4)
        # planar, up to the convergence of the optimization
        self.assertLess(abs(c[0] - h1[0]), 0.005)

    def test_final_states(self):
        # the optimized state is among those calculated at the final geometry
        state = int(self.log_values(self.log, "excited state")[-1])
        self.assertEqual(state, 1)
        omega = float(self.log_values(self.log, "excitation energy")[-1])
        self.assertAlmostEqual(omega, 0.11146069, 5)
        final = self.last_log_vector(self.log, "energies")
        self.assertAlmostEqual(final[state - 1], omega, 5)


if __name__ == '__main__':
    unittest.main()
