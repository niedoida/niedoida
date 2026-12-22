import unittest
import numpy
from niedoida_test_case import NiedoidaTestCase

class NiedoidaTestCase37(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("test37")

    def test_energy(self):
        # the pyramidal minimum; the planar saddle point is 0.31 eV higher
        self.assertAlmostEqual(self.data.scfenergies[-1], -56.1957086543 * 27.21139613182, 3)

    def test_group(self):
        # the start is D3h, the last geometry only C3v
        self.assertEqual(self.data.metadata["symmetry_detected"], "c3v")
        self.assertEqual(self.data.metadata["symmetry_used"], "c3v")

    def test_pyramidal(self):
        c = numpy.array(self.data.atomcoords[-1])
        n = numpy.cross(c[2] - c[1], c[3] - c[1])
        n /= numpy.linalg.norm(n)
        self.assertGreater(abs(numpy.dot(c[0] - c[1], n)), 0.3)

if __name__ == '__main__':
    unittest.main()
