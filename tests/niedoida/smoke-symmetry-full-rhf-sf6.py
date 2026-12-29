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

    def test_orbital_labels(self):
        # the core orbitals, 4a1g 3t1u 2eg made of the 2s orbitals of F, and
        # the well-known 5a1g 4t1u 1t2g 3eg 1t2u 5t1u 1t1g
        levels = [("A1g", 1), ("T1u", 3), ("Eg", 2), ("A1g", 1), ("A1g", 1),
                  ("T1u", 3), ("A1g", 1), ("T1u", 3), ("Eg", 2), ("A1g", 1),
                  ("T1u", 3), ("T2g", 3), ("Eg", 2), ("T2u", 3), ("T1u", 3),
                  ("T1g", 3)]
        occupied = [label for label, n in levels for _ in range(n)]
        self.assertEqual(len(occupied), 35)
        self.assertEqual(self.data.mosyms[0][:35], occupied)
        self.assertEqual(
            self.log_value("smoke-symmetry-full-rhf-sf6.log",
                           "ground state symmetry"), "A1g")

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
