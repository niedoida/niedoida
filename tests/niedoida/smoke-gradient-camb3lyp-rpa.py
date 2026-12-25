import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the S2 state of water, TDDFT-CAM-B3LYP/6-31G, at
# step 0 of a geometry optimization (the standard frame, hartree/bohr).  It
# has the third derivatives of the short-range exchange functional and the
# derivatives of the attenuated integrals.  PySCF 2.15 (200 radial shells) gives
# the energy -75.99720157.  The gradient is within 8e-6 of that with 200 radial
# shells of 974 points.
class NiedoidaSmokeCaseGradientCamb3lypRpa(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-camb3lyp-rpa", converges=False)

    def test_energy(self):
        # the energy of the excited state at step 0
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -75.99720139, 6)

    def test_gradient(self):
        expected = [[0.0, 0.0, 0.01866253],
                    [0.0, -0.10161100, -0.00933126],
                    [0.0, 0.10161100, -0.00933126]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
