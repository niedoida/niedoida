import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The gradient of the density-fitted energy of triplet methylene (UHF,
# cc-pVDZ, the Coulomb matrix fitted in cc-pVDZ-RI) at step 0 of a geometry
# optimization (the input frame, hartree/bohr).  The expected energy and
# gradient are PySCF's, 2.15 with density_fit(only_dfj=True), the gradient from central
# differences of the energy, which reproduce PySCF's analytic gradient
# without density fitting within 3e-8.  That one, of smoke-gradient-uhf,
# differs from this one by up to 8e-5.
class NiedoidaSmokeCaseGradientDfuhf(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-dfuhf", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -38.90952579, 6)

    def test_gradient(self):
        expected = [[-0.00157270, -0.04351521, -0.00225296],
                    [0.03326145, 0.02097566, 0.00051832],
                    [-0.03168874, 0.02253955, 0.00173465]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
