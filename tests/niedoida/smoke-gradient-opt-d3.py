import math
import unittest
from niedoida_test_case import NiedoidaTestCase


# A geometry optimization with the D3 correction, to the end: ammonia borane,
# HF/6-31G*, in the standard frame, which is not that of the input.  At
# niedoida's final geometry PySCF 2.7 and the dftd3 package give
# -82.612821165 hartree, with a gradient below 4e-5 hartree/bohr; that of HF
# alone is 7e-4 there, above the tolerance of the optimization.
class NiedoidaSmokeCaseGradientOptD3(NiedoidaTestCase):

    LOG = "smoke-gradient-opt-d3.log"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-opt-d3")

    def test_converged(self):
        self.assertTrue(self.data.optdone)

    def test_energy(self):
        # the last step and the single point at the end
        for key in ("energy", "total_energy"):
            energy = float(self.log_values(self.LOG, key)[-1])
            self.assertAlmostEqual(energy, -82.6128212, 6)

    def test_bond(self):
        # B-N, 3.193 bohr without the correction
        n, b = self.data.atomcoords[-1][:2]
        self.assertAlmostEqual(math.dist(n, b) / 0.529177210, 3.2003, delta=0.002)


if __name__ == '__main__':
    unittest.main()
