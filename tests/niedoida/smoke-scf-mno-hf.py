import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# An SCF that does not converge in 150 iterations of DIIS, and in about 50 now
# that it goes on with ADIIS.  PySCF 2.7 gives the energy from three initial
# guesses with DIIS, ADIIS and second-order SCF, and its stability analysis
# shows that this solution is a minimum.
class NiedoidaSmokeCaseScfMnOHF(NiedoidaTestCase):

    NAME = "smoke-scf-mno-hf"
    PYSCF_ENERGY = -1224.43404488

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.NAME)

    def test_energy(self):
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, self.PYSCF_ENERGY, delta=2e-6)

    def test_adiis(self):
        self.assertIn("ADIIS", self.log_value(self.NAME + ".log",
                                              "convergence accelerator"))


if __name__ == '__main__':
    unittest.main()
