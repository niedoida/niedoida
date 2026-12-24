import unittest
from niedoida_test_case import NiedoidaTestCase


# Dressed TDDFT, dress_method: linear, with HOMO,HOMO -> LUMO,LUMO at twice the
# energy of the first state, 6.1210 eV without dressing.
# Reference: A of PySCF 2.15 with one more row and column, as in
# smoke-methods-dressedtdalinear, and B without them, solved directly.
class NiedoidaSmokeCaseMethodsDressedrpalinear(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-dressedrpalinear")

    def test_double_excitation_energy(self):
        # hartree
        self.assertAlmostEqual(
            float(self.log_value("smoke-methods-dressedrpalinear.log",
                                 "energy of the double excitation")),
            0.449888, delta=2e-5)

    def test_excitation_energies(self):
        expected = [5.6905,
                    6.1210,
                    7.4224,
                    8.1049,
                    8.4566]
        energies = self.excitation_energies_ev(self.data)
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=3e-4)

    def test_symmetry(self):
        # Bu, Ag, Au, Au, Bg without dressing
        self.assertEqual(self.irreps(self.data),
                         ['Ag', 'Bu', 'Au', 'Au', 'Bg'])

    def test_oscillator_strengths(self):
        expected = [0.0, 0.666346, 0.000359, 0.0, 0.0]
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, delta=2e-4)


if __name__ == '__main__':
    unittest.main()
