import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (RHF, and MP2 and DCPT2 from its
# integrals, with the same frozen orbital and niedoida's cc-pVDZ and
# cc-pVDZ-RI basis set files), in hartree.
E_RHF = -40.198672615409
E_MP2 = -0.161038593743
E_DCPT2 = -0.161028534136


# Density-fitted MP2 of methane with one orbital of the T2 level in each pair
# and with all of them. DCPT2 needs them all, and depends on the choice of the
# orbitals.
class NiedoidaSmokeCaseSymmetryRimp2Methane(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-rimp2-methane"
        cls.run_calculations(name)
        cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        # one of the three orbitals of the level is frozen
        cls.run_variant(name, "split", "no_frozen: 1", "no_frozen: 3")
        cls.run_variant(name, "dc", "  order: 2",
                        "  order: 2\n  degeneracy_corrected: true")
        cls.logs = [name + suffix + ".log"
                    for suffix in ("", "-c1", "-split", "-dc")]

    def test_distinct(self):
        for log, n_all, n in zip(self.logs, (10, 10, 3, 10), (5, 10, 3, 10)):
            self.assertEqual(int(self.log_value(log, 'no_pairs')), n_all)
            self.assertEqual(int(self.log_value(log, 'no_distinct_pairs')), n)

    def test_energies(self):
        for log in self.logs[:2]:
            self.assertAlmostEqual(
                float(self.log_value(log, 'mp2_energy_correction')), E_MP2, 8)
            self.assertAlmostEqual(
                float(self.log_value(log, 'total_mp2_energy')), E_RHF + E_MP2, 7)
        self.assertAlmostEqual(
            float(self.log_value(self.logs[3], 'mp2_energy_correction')), E_DCPT2, 4)


if __name__ == '__main__':
    unittest.main()
