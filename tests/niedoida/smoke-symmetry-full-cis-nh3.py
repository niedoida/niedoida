import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# CIS of ammonia, 6-31G*, after an SCF reduced with C3v; the excitation
# energies equal those without symmetry.
class NiedoidaSmokeCaseSymmetryFullCisNh3(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-full-cis-nh3")
        cls.data_c1 = cls.run_variant(
            "smoke-symmetry-full-cis-nh3", "c1", "symmetry: full", "symmetry: none")

    def test_groups(self):
        log = "smoke-symmetry-full-cis-nh3.log"
        self.assertEqual(self.log_value(log, "reduction group"), "C3v")
        self.assertIn("C3v", self.log_values(log, "symmetry"))

    def test_same_as_without_symmetry(self):
        energy = utils.convertor(self.data.scfenergies[-1], 'eV', 'hartree')
        energy_c1 = utils.convertor(self.data_c1.scfenergies[-1], 'eV', 'hartree')
        self.assertAlmostEqual(energy, energy_c1, 8)
        energies = self.excitation_energies_ev(self.data)
        energies_c1 = self.excitation_energies_ev(self.data_c1)
        self.assertEqual(len(energies), len(energies_c1))
        for e, e_c1 in zip(energies, energies_c1):
            self.assertAlmostEqual(e, e_c1, 5)

    def test_symmetries(self):
        # also of the components of the E states, which the dominant
        # configuration does not tell
        for data in (self.data, self.data_c1):
            self.assertEqual(self.irreps(data), ["A1", "E", "E", "E", "E", "A2"])


if __name__ == '__main__':
    unittest.main()
