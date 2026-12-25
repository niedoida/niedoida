import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic UB3LYP gradient of the formyl radical (doublet), cc-pVDZ, at
# step 0 of a geometry optimization (the input frame, hartree/bohr): the
# Coulomb term of the total density, the Fock exchange of each spin and the
# spin-polarized exchange-correlation term with the grid response. On a
# grid whose angular grids do not change with the geometry (grid: type:
# simple) it agrees with central differences of the energy (steps of 5e-4
# and 1e-3 angstrom, Richardson-extrapolated) within 3e-10. It agrees with
# PySCF 2.7 (UKS, B3LYPG, grid level 9 with grid response) within the
# difference of the grids: with max_no_radial_points 150 and accuracy 1e-10
# the energy agrees within 5e-8 and the gradient within 1.3e-6. On the default
# grid, as here, they are 2e-7 and 1.4e-5 off those with 200 radial shells of
# 974 points.
class NiedoidaSmokeCaseGradientUb3lyp(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-ub3lyp", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.85896852, 6)

    def test_gradient(self):
        expected = [[-0.01450300, 0.02395582, 0.00027191],
                    [-0.00453918, 0.00225971, -0.00008315],
                    [0.01904217, -0.02621553, -0.00018876]]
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
