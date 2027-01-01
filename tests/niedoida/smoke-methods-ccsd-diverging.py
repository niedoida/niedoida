import unittest
from niedoida_test_case import NiedoidaTestCase


class NiedoidaSmokeCaseMethodsCcsdDiverging(NiedoidaTestCase):

    NAME = "smoke-methods-ccsd-diverging"

    @classmethod
    def setUpClass(cls):
        # The amplitudes grow until they overflow. It used to end with
        # "ccsd converged: 1", the energy nan and "termination: normal".
        cls.run_calculations(
            cls.NAME, reason="CCSD did not converge in 8 iterations "
                             "(max_no_iterations: 100)")
        cls.cc = cls.read_section_values(cls.NAME + ".log", "coupled cluster")

    def test_not_converged(self):
        self.assertEqual(self.cc['ccsd converged'], '0')

    def test_no_energy(self):
        self.assertNotIn('ccsd_energy_correction', self.cc)
        self.assertNotIn('total_ccsd_energy', self.cc)

if __name__ == '__main__':
    unittest.main()
