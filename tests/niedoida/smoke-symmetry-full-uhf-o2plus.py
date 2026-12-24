import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# O2+, UHF/cc-pVDZ, with symmetry: full. The guess is invariant under D4h,
# the finite group used for D*h, but the occupied pi* orbital is not: from
# the second iteration on, J and K reduce with D2h only.
class NiedoidaSmokeCaseSymmetryFullUhfO2plus(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-full-uhf-o2plus")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-full-uhf-o2plus", "c1", "symmetry: full", "symmetry: none")

    def test_groups(self):
        log = "smoke-symmetry-full-uhf-o2plus.log"
        self.assertEqual(self.log_value(log, "reduction group"), "D4h")
        groups = self.log_values(log, "symmetry")
        self.assertTrue(set(groups) <= {"D4h", "D2h"})
        self.assertEqual(groups[-1], "D2h")

    def test_same_as_without_symmetry(self):
        energy = utils.convertor(self.data.scfenergies[-1], 'eV', 'hartree')
        energy_c1 = utils.convertor(self.data_c1.scfenergies[-1], 'eV', 'hartree')
        self.assertAlmostEqual(energy, energy_c1, 7)


if __name__ == '__main__':
    unittest.main()
