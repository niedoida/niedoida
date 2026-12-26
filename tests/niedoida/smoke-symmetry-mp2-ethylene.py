import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (RHF and MP2 with the same frozen
# and deleted orbitals and niedoida's cc-pVDZ basis set file, DCPT2 from its
# integrals), in hartree.
E_RHF = -78.039716693351
E_MP2 = -0.265111439942
E_DCPT2 = -0.265001856718


# MP2 of ethylene by irrep, in one pass and in several, and with all the
# integrals
class NiedoidaSmokeCaseSymmetryMp2Ethylene(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-mp2-ethylene"
        cls.run_calculations(name)
        cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        cls.run_variant(name, "passes", "memory_pool: 100", "memory_pool: 15")
        # less than the pairs of one orbital take
        cls.run_variant(name, "split", "memory_pool: 100", "memory_pool: 5")
        cls.run_variant(name, "dc", "  order: 2",
                        "  order: 2\n  degeneracy_corrected: true")
        cls.logs = [name + suffix + ".log"
                    for suffix in ("", "-c1", "-passes", "-split", "-dc")]

    def test_irreps(self):
        log, c1 = self.logs[:2]
        self.assertEqual(self.read_section_values(log, "mp2")['symmetry'], 'D2h')
        self.assertNotIn('symmetry', self.read_section_values(c1, "mp2"))
        self.assertEqual([int(n) for n in self.log_values(log, 'no_occupied')],
                         [2, 1, 1, 1, 1, 0, 0, 0])
        self.assertEqual([int(n) for n in self.log_values(log, 'no_virtual')],
                         [8, 5, 8, 5, 3, 2, 4, 2])

    def test_passes(self):
        # the integrals that are zero by symmetry take no memory
        passes = [int(self.log_value(log, 'no_passes')) for log in self.logs]
        self.assertEqual(passes[0], 1)
        self.assertGreater(passes[1], 1)
        self.assertGreater(passes[2], 1)
        self.assertGreater(passes[3], 6)  # there are 6 orbitals

    def test_energies(self):
        for log, e in zip(self.logs, (E_MP2, E_MP2, E_MP2, E_MP2, E_DCPT2)):
            self.assertAlmostEqual(
                float(self.log_value(log, 'mp2_energy_correction')), e, 8)
            self.assertAlmostEqual(
                float(self.log_value(log, 'total_mp2_energy')), E_RHF + e, 7)


if __name__ == '__main__':
    unittest.main()
