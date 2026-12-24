import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the formyl radical (doublet) with a screened hybrid
# and an unrestricted reference, at step 0 of a geometry optimization (the
# input frame, hartree/bohr).  The exchange of HSE06 jumps where the reduced
# gradient of the density is 1, as in all programs, so its energy depends on the
# grid more than those of other functionals: PySCF 2.15 gives -113.72831768 with
# 100 radial shells and -113.72831849 with 300.  The gradient is within 1.7e-5
# of that with 200 radial shells of 974 points.
class NiedoidaSmokeCaseGradientUhse06(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-uhse06", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.72831582, 5)

    def test_gradient(self):
        expected = [[-0.01524757, 0.01773057, 0.00004613],
                    [-0.00025439, 0.00237724, 0.00006795],
                    [0.01550195, -0.02010782, -0.00011408]]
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
