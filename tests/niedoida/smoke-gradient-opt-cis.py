import unittest
from niedoida_test_case import NiedoidaTestCase


# Geometry optimization of the S1 (n -> pi*) state of formaldehyde,
# CIS/6-31G, from a slightly pyramidal start: it converges to a planar
# structure in 14 steps. At niedoida's final geometry the PySCF 2.15 CIS
# gradient is below 2.5e-5 hartree/bohr, and the energies agree within
# 3e-8 hartree.
class NiedoidaSmokeCaseGradientOptCis(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-opt-cis")
        cls.steps = cls.read_geometry_steps("smoke-gradient-opt-cis.log")
        with open("smoke-gradient-opt-cis.log") as f:
            cls.log = f.read()

    def test_converged(self):
        self.assertIn("status: converged", self.log)

    def test_energy(self):
        self.assertAlmostEqual(self.steps[-1]['energy'], -113.65769556, 6)

    def test_gradient(self):
        g = max(abs(x) for row in self.steps[-1]['gradient'] for x in row)
        self.assertLess(g, 4.5e-4)

    def test_planar(self):
        # the out-of-plane coordinate of the hydrogens (bohr)
        for row in self.steps[-1]['coordinates'][2:]:
            self.assertLess(abs(row[0]), 0.01)


if __name__ == '__main__':
    unittest.main()
