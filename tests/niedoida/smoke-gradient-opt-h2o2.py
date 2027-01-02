import unittest
from niedoida_test_case import NiedoidaTestCase


# Hydrogen peroxide (HF/6-31G*) from a geometry in C1 to the minimum in C2.
# A step close to a symmetric geometry is done at that one, where the forces
# differ.  The smaller gradient_tolerance, the closer it has to be to gain
# symmetry: with a fixed distance the steps went in and out of C2, with forces
# larger than the tolerance, until they ran out.
# At niedoida's final geometry PySCF 2.7 gives -150.762305704 hartree with a
# gradient below 6e-7 hartree/bohr.
class NiedoidaSmokeCaseGradientOptH2o2(NiedoidaTestCase):

    LOG = "smoke-gradient-opt-h2o2.log"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-opt-h2o2")

    def test_converged(self):
        self.assertTrue(self.data.optdone)
        self.assertLess(max(abs(x) for row in self.data.grads[-1] for x in row),
                        1e-5)

    def test_symmetry(self):
        groups = self.log_values(self.LOG, "finite_group")
        self.assertEqual(groups[0], "C1")
        self.assertEqual(groups[-1], "C2")

    def test_energy(self):
        energy = float(self.log_value(self.LOG, "total_energy"))
        self.assertAlmostEqual(energy, -150.7623057, 7)


if __name__ == '__main__':
    unittest.main()
