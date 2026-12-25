import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the density-fitted energy of formaldehyde (PBE,
# cc-pVDZ, the Coulomb matrix fitted in df-weigend, which has g functions) at
# step 0 of a geometry optimization (the input frame, hartree/bohr).  Without
# exact exchange no four-centre integrals are needed.  It agrees with central
# differences of the PySCF energy (density_fit(only_dfj=True), grid level 9)
# within the difference of the grids: with max_no_radial_points 150 and accuracy
# 1e-10 the energy agrees within 6e-8 and the gradient within 1.2e-6.  On the
# default grid, as here, they are 5e-7 and 1.2e-5 off those with 200 radial
# shells of 974 points.
class NiedoidaSmokeCaseGradientDfpbe(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-dfpbe", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -114.37313542, 6)

    def test_gradient(self):
        expected = [[-0.00514271, 0.02960831, -0.01214519],
                    [0.00154698, -0.01056402, -0.00853127],
                    [0.00095761, -0.01666915, 0.00957741],
                    [0.00263812, -0.00237514, 0.01109905]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)

    def test_forces_sum_to_zero(self):
        for k in range(3):
            self.assertAlmostEqual(sum(row[k] for row in self.data.grads[0]),
                                   0, 7)


if __name__ == '__main__':
    unittest.main()
