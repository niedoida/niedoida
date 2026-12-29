import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDA in the linear form with the double excitation 8,8 -> 9,10 of
# stretched formaldehyde, which is not totally symmetric: it is of the irrep of
# the excitation 9 -> 10. The calculation uses the point group, so the
# configuration has to be in the right block of the matrix. The undressed
# states are at 2.2968, 6.6091, 7.2904, 7.5114, 7.9294, 8.6480 and 9.5966 eV,
# and the double excitation mixes with the second and the last one.
# Reference: PySCF orbitals and matrix A, couplings from the integrals (their
# formulas were checked against the elements of the full CI matrix),
# diagonalization of the whole bordered matrix with numpy.
class NiedoidaSmokeCaseMethodsDressedtdaopendouble(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-methods-dressedtdaopendouble")

    def test_double_excitation(self):
        log = "smoke-methods-dressedtdaopendouble.log"
        self.assertEqual(self.log_value(log, "dressed with double excitation"),
                         "8->9,8->10")
        # hartree
        self.assertAlmostEqual(
            float(self.log_value(log, "energy of the double excitation")),
            0.324926, delta=2e-5)

    def test_excitation_energies(self):
        expected = [2.2968,
                    6.6031,
                    7.2904,
                    7.5114,
                    7.9294,
                    8.6216,
                    8.6480]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_oscillator_strengths(self):
        # the weight of the double excitation in the sixth state is 0.8274
        expected = [0.000000, 0.004895, 0.034976, 0.070703, 0.000000,
                    0.000943, 0.006456]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=2e-5)


if __name__ == '__main__':
    unittest.main()
