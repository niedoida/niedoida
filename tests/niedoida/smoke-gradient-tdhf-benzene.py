import unittest
from math import cos, pi, sin

from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the S1 state of benzene, TDHF/6-31G, at step 0 of
# a geometry optimization (the standard frame, hartree/bohr). The Z-vector
# equations did not converge here: the residual stalled at the noise of the
# screened integrals, which grows with the square of the number of basis
# functions. The gradient agrees within 2e-7 hartree/bohr with central finite
# differences of the energy (steps of 0.005 and 0.01 angstrom extrapolated to
# zero, integral thresholds of 1e-14): -0.03000779 for carbon and 0.00907817
# for hydrogen, along the axis from the centre of the ring through the atom.
class NiedoidaSmokeCaseGradientTdhfBenzene(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-tdhf-benzene", converges=False)

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -230.39426564, 6)

    def test_gradient(self):
        angles = [k * pi / 3 for k in range(6)]
        expected = [[g * cos(a), g * sin(a), 0.0]
                    for g in (-0.0300078, 0.0090782) for a in angles]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)

    def test_z_vector_iterations(self):
        # 8 with integrals screened a hundred times more tightly, too
        n = self.log_value("smoke-gradient-tdhf-benzene.log", "no_iterations")
        self.assertLessEqual(int(n), 12)


if __name__ == '__main__':
    unittest.main()
