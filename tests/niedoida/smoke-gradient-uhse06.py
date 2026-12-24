import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the formyl radical (doublet) with a screened hybrid
# and an unrestricted reference, at step 0 of a geometry optimization (the
# input frame, hartree/bohr).  The exchange of HSE06 jumps where the reduced
# gradient of the density is 1, as in all programs, so its energy depends on the
# grid more than those of other functionals: PySCF 2.15 gives -113.72831768 with
# 100 radial shells and -113.72831849 with 300, and a gradient within 5e-5 of
# this one.
class NiedoidaSmokeCaseGradientUhse06(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-uhse06", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.72832415, 5)

    def test_gradient(self):
        expected = [[-0.01519838, 0.01774149, 0.00004724],
                    [-0.00031287, 0.00237949, 0.00006651],
                    [0.01551126, -0.02012097, -0.00011375]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 5)

    def test_forces_sum_to_zero(self):
        for k in range(3):
            self.assertAlmostEqual(sum(row[k] for row in self.data.grads[0]),
                                   0, 7)


if __name__ == '__main__':
    unittest.main()
