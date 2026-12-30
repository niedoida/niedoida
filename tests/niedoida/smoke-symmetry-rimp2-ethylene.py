import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (RHF, and MP2 and DCPT2 from its
# integrals, with the same frozen and deleted orbitals and niedoida's cc-pVDZ
# and cc-pVDZ-RI basis set files), in hartree.
E_RHF = -78.039716693351
E_MP2 = -0.265045942409
E_DCPT2 = -0.264936382616


# Density-fitted MP2 of ethylene, by irrep and with all the integrals
class NiedoidaSmokeCaseSymmetryRimp2Ethylene(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-rimp2-ethylene"
        cls.run_calculations(name)
        cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        cls.run_variant(name, "dc", "  order: 2",
                        "  order: 2\n  degeneracy_corrected: true")
        cls.logs = [name + suffix + ".log" for suffix in ("", "-c1", "-dc")]

    def test_irreps(self):
        log, c1, _ = self.logs
        self.assertEqual(self.read_section_values(log, "mp2")['symmetry'], 'D2h')
        self.assertNotIn('symmetry', self.read_section_values(c1, "mp2"))
        self.assertEqual([int(n) for n in self.log_values(log, 'no_occupied')],
                         [2, 1, 1, 1, 1, 0, 0, 0])

    def test_energies(self):
        for log, e in zip(self.logs, (E_MP2, E_MP2, E_DCPT2)):
            self.assertAlmostEqual(
                float(self.log_value(log, 'mp2_energy_correction')), e, 8)
            self.assertAlmostEqual(
                float(self.log_value(log, 'total_mp2_energy')), E_RHF + e, 7)


if __name__ == '__main__':
    unittest.main()
