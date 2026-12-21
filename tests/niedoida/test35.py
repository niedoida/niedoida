import unittest
import numpy
from niedoida_test_case import NiedoidaTestCase

class NiedoidaTestCase35(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("test35")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[-1], -76.0270533994 * 27.21139613182, 2)

    def test_input_frame(self):
        # the molecule is neither moved to the origin nor rotated: the
        # oxygen stays near its input position
        first, last = self.data.atomcoords[0], self.data.atomcoords[-1]
        self.assertLess(numpy.linalg.norm(first[0] - [1.5, -0.7, 2.0]), 1e-6)
        self.assertLess(numpy.linalg.norm(last[0] - first[0]), 0.05)

if __name__ == '__main__':
    unittest.main()
