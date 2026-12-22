import unittest
import numpy
from niedoida_test_case import NiedoidaTestCase

class NiedoidaTestCase36(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("test36")

    def test_energy(self):
        # that of C2v
        self.assertAlmostEqual(self.data.scfenergies[0], -76.0257886085 * 27.21139613182, 4)

    def test_group(self):
        self.assertEqual(self.data.metadata["symmetry_detected"], "c2v")
        self.assertEqual(self.data.metadata["symmetry_used"], "cs")
        self.assertEqual(len(set(self.data.mosyms[0])), 2)

    def test_plane(self):
        # the plane of the molecule is the plane of Cs, xy
        z = numpy.array(self.data.atomcoords[-1])[:, 2]
        self.assertLess(numpy.abs(z).max(), 1e-6)

if __name__ == '__main__':
    unittest.main()
