import unittest
from niedoida_test_case import NiedoidaTestCase

# The reference values are PySCF 2.15.1's (RHF, MP2, CCSD and CCSD(T) with
# niedoida's 6-31G* basis set file), in hartree.
E_RHF = -40.194810955375
E_MP2 = -0.138651129243
E_CCSD = -0.159159097439
E_T = -0.002701856571


# MP2 and (T) of methane with one orbital of the T2 level in each pair and
# triple, with the abelian subgroup alone and with all the integrals
class NiedoidaSmokeCaseSymmetryMp2Methane(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-mp2-methane"
        cls.data = cls.run_calculations(name)
        cls.data_abelian = cls.run_variant(
            name, "abelian", "symmetry: full", "symmetry: abelian")
        cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        cls.logs = [name + suffix + ".log" for suffix in ("", "-abelian", "-c1")]

    def test_orbital_labels(self):
        # those of Td, also with the abelian subgroup alone
        for data in (self.data, self.data_abelian):
            self.assertEqual(data.mosyms[0][:5], ["A1", "A1", "T2", "T2", "T2"])
        for log in self.logs[:2]:
            self.assertEqual(self.log_value(log, "ground state symmetry"), "A1")

    def test_distinct(self):
        # the levels 1a1, 2a1 and t2 have 3 pairs without t2, 2 with one
        # orbital of it and 3 of t2 alone, and in the same way 4 + 3 + 2 * 3
        # + 6 triples
        for key, n, n_all in (('pairs', 8, 15), ('triples', 19, 35)):
            for log, expected in zip(self.logs, (n, n_all, n_all)):
                self.assertEqual(int(self.log_value(log, 'no_' + key)), n_all)
                self.assertEqual(
                    int(self.log_value(log, 'no_distinct_' + key)), expected)

    def test_energies(self):
        for log in self.logs:
            # that of MP2 and that of the coupled-cluster calculation
            mp2 = [float(e) for e in self.log_values(log, 'mp2_energy_correction')]
            self.assertEqual(len(mp2), 2)
            for e in mp2:
                self.assertAlmostEqual(e, E_MP2, 8)
            cc = self.read_section_values(log, "coupled cluster")
            self.assertAlmostEqual(float(cc['ccsd_energy_correction']), E_CCSD, 8)
            self.assertAlmostEqual(float(cc['triples_energy_correction']), E_T, 9)
            self.assertAlmostEqual(float(cc['total_ccsd(t)_energy']),
                                   E_RHF + E_CCSD + E_T, 7)


if __name__ == '__main__':
    unittest.main()
