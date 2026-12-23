import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Water, CAM-B3LYP/cc-pVDZ, with C2v: the long-range exchange too.
class NiedoidaSmokeCaseSymmetryCamb3lypWater(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-camb3lyp-water")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-camb3lyp-water", "c1", "symmetry: abelian", "symmetry: none")

    def test_subgroup(self):
        self.assertEqual(
            self.log_value("smoke-symmetry-camb3lyp-water.log", "abelian subgroup"), "C2v")
        self.assertIsNone(
            self.log_value("smoke-symmetry-camb3lyp-water-c1.log", "abelian subgroup"))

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
