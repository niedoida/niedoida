import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Triplet methylene, ROHF/cc-pVDZ, with C2v. niedoida's ROHF is not PySCF's
# (an averaged Fock matrix with level shifts, 0.017 hartree higher here), so
# only the energy without symmetry is the reference.
class NiedoidaSmokeCaseSymmetryRohfCh2(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-rohf-ch2")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-rohf-ch2", "c1", "symmetry: abelian", "symmetry: none")

    def test_subgroup(self):
        self.assertEqual(
            self.log_value("smoke-symmetry-rohf-ch2.log", "abelian subgroup"), "C2v")
        self.assertIsNone(
            self.log_value("smoke-symmetry-rohf-ch2-c1.log", "abelian subgroup"))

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
