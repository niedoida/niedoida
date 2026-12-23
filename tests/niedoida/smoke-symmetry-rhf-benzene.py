import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Benzene, RHF/6-31G, with the abelian subgroup D2h of D6h. The energy is
# PySCF's (RHF, conv_tol 1e-12) at the same geometry.
class NiedoidaSmokeCaseSymmetryRhfBenzene(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-rhf-benzene")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-rhf-benzene", "c1", "symmetry: abelian", "symmetry: none")

    def test_subgroup(self):
        self.assertEqual(
            self.log_value("smoke-symmetry-rhf-benzene.log", "abelian subgroup"), "D2h")
        self.assertIsNone(
            self.log_value("smoke-symmetry-rhf-benzene-c1.log", "abelian subgroup"))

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
        self.assertAlmostEqual(energy, -230.6242159040, 6)


if __name__ == '__main__':
    unittest.main()
