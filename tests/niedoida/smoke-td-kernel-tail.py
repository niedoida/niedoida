import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# TDA-B3LYP of LiH with diffuse functions, on a grid with a few points close
# to extrema of the density far from the molecule, where it is 1e-10.  The
# second derivatives of B88 exchange are nearly singular there: without the
# limits of td::kernel_damping and td::kernel_variables these points take
# 0.008 eV off the first three states and 0.18 eV off the fourth (3.2589,
# 4.2786 and 4.8049 eV).  With them, this grid gives the energies of grids of
# 250 and 300 radial shells of 590 and 974 points within 0.002 eV, and those
# agree within 0.0015 eV with every mapping: 3.267, 4.287, 4.287, 4.982 eV.
class NiedoidaSmokeCaseTdKernelTail(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-td-kernel-tail")

    def test_excitation_energies(self):
        energies = [utils.convertor(e, 'wavenumber', 'eV')
                    for e in self.data.etenergies]
        expected = [3.267, 4.287, 4.287, 4.982]
        self.assertEqual(len(energies), len(expected))
        for x, y in zip(energies, expected):
            self.assertAlmostEqual(x, y, delta=0.004)


if __name__ == '__main__':
    unittest.main()
