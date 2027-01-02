import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The D3 correction in the energy and the gradient of a geometry optimization:
# step 0 for a distorted water dimer (HF/6-31G*, the input frame,
# hartree/bohr).  The expected values are the sums of those of PySCF 2.7
# (-152.027157913 hartree) and of the dftd3 package (-0.001350838, and up to
# 3.4e-4 in the gradient).
class NiedoidaSmokeCaseGradientD3(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-d3", converges=False)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -152.028508751, 7)

    def test_dispersion_energy(self):
        energy = self.log_value("smoke-gradient-d3.log", "dispersion_energy")
        self.assertAlmostEqual(float(energy), -0.001350838, 7)

    def test_gradient(self):
        expected = [[-0.00852286, -0.01456705, 0.00115405],
                    [-0.00293820, 0.01077610, -0.00044972],
                    [0.01257588, 0.00414619, -0.00097578],
                    [-0.00943028, 0.00985195, -0.00241357],
                    [0.00329080, -0.00465906, -0.01006269],
                    [0.00502465, -0.00554814, 0.01274772]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 6)


if __name__ == '__main__':
    unittest.main()
