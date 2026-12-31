import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Ammonia, B3LYP/cc-pVDZ, with Cs, the subgroup of C3v used: the
# exchange-correlation potential comes from the points of the grid unique
# under Cs, averaged over Cs or C3v.
class NiedoidaSmokeCaseSymmetryB3lypNh3(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-b3lyp-nh3")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-b3lyp-nh3", "c1", "symmetry: abelian", "symmetry: none")
        cls.data_full = cls.run_variant(
            "smoke-symmetry-b3lyp-nh3", "full", "symmetry: abelian", "symmetry: full")

    def test_subgroup(self):
        self.assertEqual(
            self.log_value("smoke-symmetry-b3lyp-nh3.log", "abelian subgroup"), "Cs")
        self.assertIsNone(
            self.log_value("smoke-symmetry-b3lyp-nh3-c1.log", "abelian subgroup"))

    def test_same_as_without_symmetry(self):
        energies = [utils.convertor(e, 'eV', 'hartree')
                    for e in self.data.scfenergies]
        energies_c1 = [utils.convertor(e, 'eV', 'hartree')
                       for e in self.data_c1.scfenergies]
        self.assertEqual(len(energies), len(energies_c1))
        for e, e_c1 in zip(energies, energies_c1):
            self.assertAlmostEqual(e, e_c1, 8)

    # With symmetry: full, V_xc is averaged over C3v, so that every
    # iteration can use C3v.
    def test_full_group(self):
        log = "smoke-symmetry-b3lyp-nh3-full.log"
        self.assertEqual(self.log_value(log, "reduction group"), "C3v")
        self.assertEqual(set(self.log_values(log, "symmetry")), {"C3v"})
        energies = [utils.convertor(e, 'eV', 'hartree')
                    for e in self.data_full.scfenergies]
        energies_c1 = [utils.convertor(e, 'eV', 'hartree')
                       for e in self.data_c1.scfenergies]
        self.assertEqual(len(energies), len(energies_c1))
        for e, e_c1 in zip(energies, energies_c1):
            self.assertAlmostEqual(e, e_c1, 8)


if __name__ == '__main__':
    unittest.main()
