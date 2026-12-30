import unittest
from niedoida_test_case import NiedoidaTestCase


# Pyrazine, CIS/6-31G*: each state requested is among those found whatever
# their number is. Reference: all the roots of the dense CIS matrix of PySCF
# at the same geometry.
class NiedoidaSmokeCaseSymmetryCisPyrazine(NiedoidaTestCase):

    SINGLETS = [5.222771, 6.178722, 6.852871]
    TRIPLETS = [3.499386, 4.132515, 4.281359]

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-cis-pyrazine")
        cls.data_3 = cls.run_variant(
            "smoke-symmetry-cis-pyrazine", "3", "no_states: 1", "no_states: 3")

    def check(self, data, n):
        expected = sorted(self.SINGLETS[:n] + self.TRIPLETS[:n])
        got = sorted(self.excitation_energies_ev(data))
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, 3)

    def test_one_state(self):
        self.check(self.data, 1)

    def test_three_states(self):
        self.check(self.data_3, 3)

    def test_groups(self):
        # one for the singlets and one for the triplets
        log = "smoke-symmetry-cis-pyrazine.log"
        self.assertEqual(self.log_values(log, "excitations by irrep of"),
                         ["D2h", "D2h"])


if __name__ == '__main__':
    unittest.main()
