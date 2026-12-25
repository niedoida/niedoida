import unittest
from niedoida_test_case import NiedoidaTestCase


# The gradient of the first excited singlet of NaH, TDA-B3LYP/def2-SVPD, at
# step 0 of a geometry optimization.  Where the density is low, the excitation
# has the kernel limited by td::kernel_damping and td::kernel_variables, and
# the response of the ground state (the Z-vector equations) the exact
# derivative of the SCF potential.  Four-point differences of the energy with
# a step of 0.01 bohr give -0.015188 hartree/bohr for the hydrogen atom.  With
# the limits in both kernels the gradient is -0.0146, without them in either
# -0.0331.
class NiedoidaSmokeCaseGradientTdTail(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-td-tail", converges=False)

    def test_gradient(self):
        expected = [[0.0, 0.0, 0.015173],
                    [0.0, 0.0, -0.015173]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
