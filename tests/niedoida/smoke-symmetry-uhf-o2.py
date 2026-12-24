import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Triplet O2, UHF/cc-pVDZ, with the subgroup D2h of D*h: its singly occupied
# pi* orbitals belong to two irreps. The energy is PySCF's (UHF, conv_tol
# 1e-12) at the same geometry.
class NiedoidaSmokeCaseSymmetryUhfO2(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-uhf-o2")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-uhf-o2", "c1", "symmetry: abelian", "symmetry: none")
        cls.data_full = cls.run_variant(
            "smoke-symmetry-uhf-o2", "full", "symmetry: abelian", "symmetry: full")

    def test_subgroup(self):
        self.assertEqual(
            self.log_value("smoke-symmetry-uhf-o2.log", "abelian subgroup"), "D2h")
        self.assertIsNone(
            self.log_value("smoke-symmetry-uhf-o2-c1.log", "abelian subgroup"))

    def test_same_as_without_symmetry(self):
        energies = [utils.convertor(e, 'eV', 'hartree')
                    for e in self.data.scfenergies]
        energies_c1 = [utils.convertor(e, 'eV', 'hartree')
                       for e in self.data_c1.scfenergies]
        self.assertEqual(len(energies), len(energies_c1))
        for e, e_c1 in zip(energies, energies_c1):
            self.assertAlmostEqual(e, e_c1, 8)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[-1], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -149.6276689907, 6)

    # With symmetry: full, both spin densities are invariant under D4h (the
    # two pi* orbitals are equally occupied), and every iteration uses it.
    def test_full_group(self):
        log = "smoke-symmetry-uhf-o2-full.log"
        self.assertEqual(self.log_value(log, "reduction group"), "D4h")
        self.assertEqual(set(self.log_values(log, "symmetry")), {"D4h"})
        energies = [utils.convertor(e, 'eV', 'hartree')
                    for e in self.data_full.scfenergies]
        energies_c1 = [utils.convertor(e, 'eV', 'hartree')
                       for e in self.data_c1.scfenergies]
        self.assertEqual(len(energies), len(energies_c1))
        for e, e_c1 in zip(energies, energies_c1):
            self.assertAlmostEqual(e, e_c1, 8)


if __name__ == '__main__':
    unittest.main()
