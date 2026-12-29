import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (UHF, and MP2 from its integrals,
# with the same frozen orbitals and niedoida's cc-pVDZ basis set file), in
# hartree.
E_UHF = -39.563806767208
E_MP2 = -0.126598770979


# UHF-based MP2 of the methyl radical, with one orbital of the E' levels of
# both spins in each pair and with all of them
class NiedoidaSmokeCaseSymmetryUmp2Methyl(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-ump2-methyl"
        cls.run_calculations(name)
        cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        cls.logs = [name + suffix + ".log" for suffix in ("", "-c1")]

    def test_distinct(self):
        # Alpha has the levels a, a and e, beta a and e. Alpha pairs: 1 of a
        # and a, 2 of a and e, 1 of e; beta pairs: 1 of a and e, 1 of e; pairs
        # of both: 2 of a and a, 3 of a and e, 2 of e and e
        for log, n in zip(self.logs, (13, 21)):
            self.assertEqual(int(self.log_value(log, 'no_pairs')), 21)
            self.assertEqual(int(self.log_value(log, 'no_distinct_pairs')), n)

    def test_energies(self):
        for log in self.logs:
            self.assertAlmostEqual(
                float(self.log_value(log, 'mp2_energy_correction')), E_MP2, 8)
            self.assertAlmostEqual(
                float(self.log_value(log, 'total_mp2_energy')), E_UHF + E_MP2, 7)


if __name__ == '__main__':
    unittest.main()
