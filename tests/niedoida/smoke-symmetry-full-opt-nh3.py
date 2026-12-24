import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# A geometry optimization of ammonia, HF/6-31G*, with J and K reduced with
# C3v at every step; the energies of the steps follow those without
# symmetry.
class NiedoidaSmokeCaseSymmetryFullOptNh3(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-symmetry-full-opt-nh3", converges=False)
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-full-opt-nh3", "c1", "symmetry: full", "symmetry: none",
            converges=False)

    def test_groups(self):
        log = "smoke-symmetry-full-opt-nh3.log"
        self.assertEqual(self.log_value(log, "reduction group"), "C3v")
        self.assertIn("C3v", self.log_values(log, "symmetry"))

    def test_same_as_without_symmetry(self):
        energies = [utils.convertor(e, 'eV', 'hartree')
                    for e in self.data.scfenergies]
        energies_c1 = [utils.convertor(e, 'eV', 'hartree')
                       for e in self.data_c1.scfenergies]
        self.assertEqual(len(energies), len(energies_c1))
        for e, e_c1 in zip(energies, energies_c1):
            self.assertAlmostEqual(e, e_c1, 7)


if __name__ == '__main__':
    unittest.main()
