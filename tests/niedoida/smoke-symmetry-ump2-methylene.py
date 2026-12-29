import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (UHF, and MP2 from its integrals,
# with the same frozen and deleted orbitals and niedoida's cc-pVDZ basis set
# file), in hartree.
E_UHF = -38.926406415911
E_MP2 = -0.088000047457


# UHF-based MP2 of triplet methylene, by irrep and with all the integrals
class NiedoidaSmokeCaseSymmetryUmp2Methylene(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-ump2-methylene"
        cls.run_calculations(name)
        cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        cls.logs = [name + suffix + ".log" for suffix in ("", "-c1")]

    def test_irreps(self):
        log, c1 = self.logs
        self.assertEqual(self.read_section_values(log, "mp2")['symmetry'], 'C2v')
        self.assertNotIn('symmetry', self.read_section_values(c1, "mp2"))
        occupied = [int(n) for n in self.log_values(log, 'no_occupied')]
        self.assertEqual(len(occupied), 8)
        self.assertEqual(sum(occupied[:4]), 4)  # alpha
        self.assertEqual(sum(occupied[4:]), 2)  # beta

    def test_energies(self):
        for log in self.logs:
            self.assertAlmostEqual(
                float(self.log_value(log, 'mp2_energy_correction')), E_MP2, 8)
            self.assertAlmostEqual(
                float(self.log_value(log, 'total_mp2_energy')), E_UHF + E_MP2, 7)


if __name__ == '__main__':
    unittest.main()
