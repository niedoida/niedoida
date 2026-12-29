import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Benzene, RHF/6-31++G**, with symmetry: full. With the diffuse functions the
# asymmetry of the density that rounding leaves, about 1e-10, reaches the
# limit of the test for the group that J and K are built with; every build
# must still use D6h. The energy is PySCF's (RHF, conv_tol 1e-12) at the
# same geometry.
class NiedoidaSmokeCaseSymmetryFullRhfBenzeneDiffuse(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-symmetry-full-rhf-benzene-diffuse")

    def test_groups(self):
        log = "smoke-symmetry-full-rhf-benzene-diffuse.log"
        self.assertEqual(self.log_value(log, "abelian subgroup"), "D2h")
        self.assertEqual(self.log_value(log, "reduction group"), "D6h")
        self.assertEqual(set(self.log_values(log, "symmetry")), {"D6h"})

    def test_energy(self):
        self.assertEqual(
            self.log_value("smoke-symmetry-full-rhf-benzene-diffuse.log", "scf converged"), "1")
        energy = utils.convertor(self.data.scfenergies[-1], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -230.7215741307, 6)


if __name__ == '__main__':
    unittest.main()
