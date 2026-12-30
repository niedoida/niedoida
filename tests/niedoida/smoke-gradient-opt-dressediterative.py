import math
import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Geometry optimization of the state of BH on which the iterations of the
# dressing converge at the starting geometry, PBE0/6-31G. The states at the
# final geometry are those of dress_method linear with the configuration which
# has been followed, 3,3 -> 4,4: there the iterations could find another state.
# Orbitals 4 and 5 are the degenerate pi pair of BH, so 3,3 -> 5,5 is the same
# configuration turned about the axis, and rounding decides which of the two is
# found, in every step anew.
class NiedoidaSmokeCaseGradientOptDressedIterative(NiedoidaTestCase):

    log = "smoke-gradient-opt-dressediterative.log"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-opt-dressediterative")

    def test_converged(self):
        self.assertTrue(self.data.optdone)
        self.assertLess(self.data.geovalues[-1][0], self.data.geotargets[0])

    def test_energy(self):
        # cclib's scfenergies are the energies of the optimization steps,
        # here of the excited state
        energy = utils.convertor(self.data.scfenergies[-1], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -24.86226280, 6)

    def test_geometry(self):
        b, h = self.data.atomcoords[-1]
        self.assertAlmostEqual(math.dist(b, h), 1.5964, 3)

    def test_configuration(self):
        found = self.log_values(self.log, "dressed with double excitation")
        self.assertTrue(found)
        self.assertLessEqual(set(found), {"3->4,3->4", "3->5,3->5"})

    def test_final_states(self):
        # the optimized state is among those calculated at the final geometry
        state = int(self.log_values(self.log, "excited state")[-1])
        self.assertEqual(state, 4)
        omega = float(self.log_values(self.log, "excitation energy")[-1])
        self.assertAlmostEqual(omega, 0.34761920, 5)
        final = self.last_log_vector(self.log, "energies")
        self.assertAlmostEqual(final[state - 1], omega, 5)


if __name__ == '__main__':
    unittest.main()
