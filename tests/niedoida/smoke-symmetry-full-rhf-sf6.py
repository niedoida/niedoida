import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# SF6, RHF/6-31G*, with J and K of every iteration reduced with Oh (48
# elements) and the SCF in the blocks of D2h.
class NiedoidaSmokeCaseSymmetryFullRhfSf6(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-full-rhf-sf6")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-full-rhf-sf6", "c1", "symmetry: full", "symmetry: none")

    def test_groups(self):
        log = "smoke-symmetry-full-rhf-sf6.log"
        self.assertEqual(self.log_value(log, "abelian subgroup"), "D2h")
        self.assertEqual(self.log_value(log, "reduction group"), "Oh")
        self.assertEqual(set(self.log_values(log, "symmetry")), {"Oh"})
        self.assertIsNone(
            self.log_value("smoke-symmetry-full-rhf-sf6-c1.log", "reduction group"))

    def test_converged(self):
        for log in ("smoke-symmetry-full-rhf-sf6.log",
                    "smoke-symmetry-full-rhf-sf6-c1.log"):
            self.assertEqual(self.log_value(log, "scf converged"), "1", log)

    def test_same_as_without_symmetry(self):
        energies = [utils.convertor(e, 'eV', 'hartree')
                    for e in self.data.scfenergies]
        energies_c1 = [utils.convertor(e, 'eV', 'hartree')
                       for e in self.data_c1.scfenergies]
        self.assertEqual(len(energies), len(energies_c1))
        for e, e_c1 in zip(energies, energies_c1):
            self.assertAlmostEqual(e, e_c1, 8)


if __name__ == '__main__':
    unittest.main()
