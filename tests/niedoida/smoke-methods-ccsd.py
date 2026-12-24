import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (RHF, and MP2 and CCSD without
# the three highest virtual orbitals, with niedoida's 6-31G** basis set
# file), in hartree.
E_RHF = -56.195098218040
E_MP2 = -0.176334562448
E_CCSD = -0.191575932402


class NiedoidaSmokeCaseMethodsCcsd(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-ccsd")
        cls.cc = cls.read_section_values("smoke-methods-ccsd.log",
                                         "coupled cluster")
        # it used to end with "termination: normal"
        cls.run_variant(
            "smoke-methods-ccsd", "short", "no_deleted: 3",
            "no_deleted: 3\n  max_no_iterations: 3",
            reason="CCSD did not converge in 3 iterations "
                   "(max_no_iterations: 3)")

    def test_energy(self):
        # in eV, from E_RHF
        self.assertAlmostEqual(self.data.scfenergies[0], -1529.1464555336554, 5)

    def test_active_space(self):
        self.assertEqual(self.cc['method'], 'ccsd')
        self.assertEqual(int(self.cc['no_correlated_occupied']), 5)
        self.assertEqual(int(self.cc['no_correlated_virtual']), 21)

    def test_converged(self):
        self.assertEqual(self.cc['ccsd converged'], '1')

    def test_not_converged(self):
        cc = self.read_section_values("smoke-methods-ccsd-short.log",
                                      "coupled cluster")
        self.assertEqual(cc['ccsd converged'], '0')
        self.assertEqual(int(cc['no_ccsd_iterations']), 3)
        self.assertNotIn('ccsd_energy_correction', cc)
        self.assertNotIn('total_ccsd_energy', cc)

    def test_mp2_energy(self):
        self.assertAlmostEqual(float(self.cc['mp2_energy_correction']), E_MP2, 8)

    def test_ccsd_energy(self):
        self.assertAlmostEqual(float(self.cc['ccsd_energy_correction']), E_CCSD, 8)
        self.assertAlmostEqual(float(self.cc['total_ccsd_energy']),
                               E_RHF + E_CCSD, 7)

    def test_no_triples(self):
        self.assertNotIn('triples_energy_correction', self.cc)

if __name__ == '__main__':
    unittest.main()
