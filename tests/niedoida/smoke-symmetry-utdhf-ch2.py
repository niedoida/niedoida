import unittest
from niedoida_test_case import NiedoidaTestCase


# Triplet methylene, unrestricted TDHF/6-31G* and CIS/6-31G*: the states with
# and without symmetry are the same.
class NiedoidaSmokeCaseSymmetryUtdhfCh2(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-utdhf-ch2"
        cls.data = cls.run_calculations(name)
        cls.data_c1 = cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        cls.data_cis = cls.run_variant(name, "cis", "type: rpa", "type: tda")
        with open(name + "-cis.inp") as f:
            text = f.read()
        with open(name + "-cis-c1.inp", "w") as f:
            f.write(text.replace("symmetry: full", "symmetry: none"))
        cls.data_cis_c1 = cls.run_calculations(name + "-cis-c1")

    def check(self, data, data_c1):
        energies = self.excitation_energies_ev(data)
        energies_c1 = self.excitation_energies_ev(data_c1)
        self.assertEqual(len(energies), 6)
        self.assertEqual(len(energies_c1), 6)
        for e, e_c1 in zip(energies, energies_c1):
            self.assertAlmostEqual(e, e_c1, 5)
        self.assertEqual(data.etsyms, data_c1.etsyms)

    def test_tdhf(self):
        self.check(self.data, self.data_c1)
        self.assertEqual(self.irreps(self.data),
                         ["A1", "A2", "B2", "B1", "B2", "A2"])

    def test_cis(self):
        self.check(self.data_cis, self.data_cis_c1)


if __name__ == '__main__':
    unittest.main()
