import unittest
from niedoida_test_case import NiedoidaTestCase


# Formaldehyde, TDHF/6-31G* and CIS/6-31G*, two states. Reference: all the
# roots of the dense matrices of PySCF at the same geometry.
class NiedoidaSmokeCaseSymmetryTdhfFormaldehyde(NiedoidaTestCase):

    # singlets and triplets
    TDHF = [4.470108, 9.635417, 1.693837, 3.543152]
    CIS = [4.640232, 9.880458, 3.832476, 4.825589]

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-tdhf-formaldehyde")
        cls.data_cis = cls.run_variant(
            "smoke-symmetry-tdhf-formaldehyde", "cis", "type: rpa", "type: tda")

    def check(self, data, expected):
        got = sorted(self.excitation_energies_ev(data))
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, sorted(expected)):
            self.assertAlmostEqual(x, y, 3)

    def test_tdhf(self):
        self.check(self.data, self.TDHF)

    def test_cis(self):
        self.check(self.data_cis, self.CIS)

    def test_symmetries(self):
        self.assertEqual(sorted(self.irreps(self.data)), ["A1", "A2", "A2", "B2"])


if __name__ == '__main__':
    unittest.main()
