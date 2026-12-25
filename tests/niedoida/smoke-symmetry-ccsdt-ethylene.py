import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (RHF, MP2, CCSD and CCSD(T) with the
# same frozen and deleted orbitals and niedoida's cc-pVDZ basis set file), in
# hartree.
E_RHF = -78.039716693351
E_MP2 = -0.265111439902
E_CCSD = -0.295147821975
E_T = -0.009064130305


# Ethylene with frozen and deleted orbitals, by irrep and
# with all the amplitudes
class NiedoidaSmokeCaseSymmetryCcsdtEthylene(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-ccsdt-ethylene"
        cls.run_calculations(name)
        cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        cls.cc, cls.cc_c1 = [
            cls.read_section_values(name + suffix + ".log", "coupled cluster")
            for suffix in ("", "-c1")]

    def test_irreps(self):
        self.assertEqual(self.cc['symmetry'], 'D2h')
        self.assertNotIn('symmetry', self.cc_c1)
        log_fname = "smoke-symmetry-ccsdt-ethylene.log"
        self.assertEqual([int(n) for n in self.log_values(log_fname, 'no_occupied')],
                         [2, 1, 1, 1, 1, 0, 0, 0])
        self.assertEqual([int(n) for n in self.log_values(log_fname, 'no_virtual')],
                         [8, 5, 8, 5, 3, 2, 4, 2])

    def test_energies(self):
        for cc in (self.cc, self.cc_c1):
            self.assertAlmostEqual(float(cc['mp2_energy_correction']), E_MP2, 8)
            self.assertAlmostEqual(float(cc['ccsd_energy_correction']), E_CCSD, 8)
            self.assertAlmostEqual(float(cc['triples_energy_correction']), E_T, 9)
            self.assertAlmostEqual(float(cc['total_ccsd(t)_energy']),
                                   E_RHF + E_CCSD + E_T, 7)

    def test_same_iterations(self):
        for key in ('no_correlated_occupied', 'no_correlated_virtual',
                    'no_ccsd_iterations'):
            self.assertEqual(self.cc[key], self.cc_c1[key])
        self.assertAlmostEqual(float(self.cc['t1_diagnostic']),
                               float(self.cc_c1['t1_diagnostic']), 7)

    def test_memory(self):
        self.assertLess(float(self.cc['integral_memory_mb']),
                        0.3 * float(self.cc_c1['integral_memory_mb']))


if __name__ == '__main__':
    unittest.main()
