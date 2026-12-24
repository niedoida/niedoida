import unittest
from niedoida_test_case import NiedoidaTestCase


# RI-MP2 in the single point that ends a geometry optimization (water,
# HF/cc-pVDZ, cc-pVDZ-RI), which works on a copy of the system: the copy
# used to be without the auxiliary basis sets, and this ended in a
# segmentation fault.  At niedoida's final geometry PySCF 2.15 gives
# -76.0270535127 hartree (RHF), with a gradient below 6e-6 hartree/bohr, and
# -76.2302408172 hartree (DF-MP2).
class NiedoidaSmokeCaseGradientOptRimp2(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-opt-rimp2")

    def test_converged(self):
        self.assertTrue(self.data.optdone)

    def test_mp2_energy(self):
        # cclib reads the steps of the optimization only
        energies = self.read_section_values("smoke-gradient-opt-rimp2.log",
                                            "Geometry optimization")
        self.assertAlmostEqual(float(energies["total_mp2_energy"]),
                               -76.23024082, 6)


if __name__ == '__main__':
    unittest.main()
