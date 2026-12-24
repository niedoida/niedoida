import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase

class NiedoidaSmokeCaseSCFIncrementalSF6(NiedoidaTestCase):

    FNAME = "smoke-scf-incremental-sf6"

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.FNAME)
        # the same SCF with full builds only
        cls.full = cls.run_variant(
            cls.FNAME, "full", "incremental: true", "incremental: false")

    @staticmethod
    def no_iterations(log_fname):
        """The number of SCF iterations in the niedoida log LOG_FNAME."""
        n = 0
        in_scf = False
        with open(log_fname) as f:
            for line in f:
                line = line.rstrip('\n')
                if line == 'begin scf':
                    in_scf = True
                elif line == 'end scf':
                    in_scf = False
                elif in_scf and line.startswith('i:'):
                    n += 1
        return n

    def test_converged(self):
        self.assertEqual(self.log_value(self.FNAME + ".log", "scf converged"), "1")

    def test_iterations(self):
        # 12 with full builds near convergence and with full builds only;
        # 21 to 45, or no convergence in 50, when the incremental builds
        # went on to the end
        self.assertLessEqual(self.no_iterations(self.FNAME + ".log"), 16)

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[-1],
                               self.full.scfenergies[-1], 6)
        self.assertAlmostEqual(
            self.data.scfenergies[-1],
            utils.convertor(-993.98082757, "hartree", "eV"), 4)

if __name__ == '__main__':
    unittest.main()
