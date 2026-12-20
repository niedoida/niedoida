import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (RHF, frozen-core MP2, CCSD and
# CCSD(T) with niedoida's cc-pVDZ basis set file), in hartree.
E_RHF = -76.026772053394
E_MP2 = -0.201665979776
E_CCSD = -0.211232659357
E_T = -0.003036490788


class NiedoidaSmokeCaseMethodsCcsdt(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-ccsdt")
        cls.cc = cls.read_section_values("smoke-methods-ccsdt.log",
                                         "coupled cluster")

    def test_energy(self):
        # in eV, from E_RHF
        self.assertAlmostEqual(self.data.scfenergies[0], -2068.793768453483, 5)

    def test_active_space(self):
        self.assertEqual(self.cc['method'], 'ccsd(t)')
        self.assertEqual(int(self.cc['no_correlated_occupied']), 4)
        self.assertEqual(int(self.cc['no_correlated_virtual']), 19)

    def test_converged(self):
        self.assertEqual(self.cc['ccsd converged'], '1')

    def test_mp2_energy(self):
        self.assertAlmostEqual(float(self.cc['mp2_energy_correction']), E_MP2, 8)

    def test_ccsd_energy(self):
        self.assertAlmostEqual(float(self.cc['ccsd_energy_correction']), E_CCSD, 8)
        self.assertAlmostEqual(float(self.cc['total_ccsd_energy']),
                               E_RHF + E_CCSD, 7)

    def test_triples_energy(self):
        self.assertAlmostEqual(float(self.cc['triples_energy_correction']), E_T, 9)
        self.assertAlmostEqual(float(self.cc['total_ccsd(t)_energy']),
                               E_RHF + E_CCSD + E_T, 7)

if __name__ == '__main__':
    unittest.main()
