import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# Geometry optimization of the S1 (n -> pi*) state of formaldehyde,
# CIS/6-31G, from a slightly pyramidal start: it converges to a planar
# structure in 14 steps. At niedoida's final geometry the PySCF 2.15 CIS
# gradient is below 2.5e-5 hartree/bohr, and the energies agree within
# 3e-8 hartree.
class NiedoidaSmokeCaseGradientOptCis(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-gradient-opt-cis")

    def test_converged(self):
        # cclib reads niedoida's "status: converged" since df04fc47 of its
        # niedoida branch
        self.assertTrue(self.data.optdone)
        self.assertTrue(self.data.optstatus[-1] & self.data.OPT_DONE)
        self.assertLess(self.data.geovalues[-1][0], self.data.geotargets[0])

    def test_energy(self):
        # cclib's scfenergies are the energies of the optimization steps,
        # here of the excited state
        energy = utils.convertor(self.data.scfenergies[-1], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.65769556, 6)

    def test_gradient(self):
        g = max(abs(x) for row in self.data.grads[-1] for x in row)
        self.assertLess(g, 4.5e-4)

    def test_planar(self):
        # the out-of-plane coordinate of the hydrogens (angstrom)
        for row in self.data.atomcoords[-1][2:]:
            self.assertLess(abs(row[0]), 0.005)


if __name__ == '__main__':
    unittest.main()
