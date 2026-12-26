import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (RHF, MP2, CCSD and CCSD(T) with the
# same frozen and deleted orbitals and niedoida's 6-31G* basis set file), in
# hartree.
E_RHF = -56.183229797785
E_MP2 = -0.170677661611
E_CCSD = -0.186059447047
E_T = -0.002364937523


# Ammonia turned out of its standard frame, by irrep and
# with all the amplitudes
class NiedoidaSmokeCaseSymmetryCcsdtNh3(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-ccsdt-nh3"
        cls.run_calculations(name)
        cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        cls.cc, cls.cc_c1 = [
            cls.read_section_values(name + suffix + ".log", "coupled cluster")
            for suffix in ("", "-c1")]

    def test_irreps(self):
        self.assertEqual(self.cc['symmetry'], 'Cs')
        self.assertNotIn('symmetry', self.cc_c1)
        log_fname = "smoke-symmetry-ccsdt-nh3.log"
        self.assertEqual([int(n) for n in self.log_values(log_fname, 'no_occupied')],
                         [4, 1])
        self.assertEqual([int(n) for n in self.log_values(log_fname, 'no_virtual')],
                         [10, 5])

    def test_distinct_triples(self):
        # one orbital of the E level is enough for a triple
        for suffix, n in (("", 25), ("-c1", 35)):
            log_fname = "smoke-symmetry-ccsdt-nh3" + suffix + ".log"
            self.assertEqual(int(self.log_value(log_fname, 'no_triples')), 35)
            self.assertEqual(
                int(self.log_value(log_fname, 'no_distinct_triples')), n)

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
                        0.75 * float(self.cc_c1['integral_memory_mb']))


if __name__ == '__main__':
    unittest.main()
