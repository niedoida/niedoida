import glob
import os
import unittest
import numpy
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The names of the files that output: mesh_london writes, for water in the yz
# plane (HF, 6-31G).  The x component of the dipole operator used to be in the
# .pz files, and the z component in the .px files.
class NiedoidaSmokeCaseMeshLondon(NiedoidaTestCase):

    NAME = "smoke-mesh-london"

    @classmethod
    def setUpClass(cls):
        cls.addClassCleanup(cls.remove_files)
        cls.data = cls.run_calculations(cls.NAME)

    @classmethod
    def remove_files(cls):
        for pattern in ("*.mo", "epsilon_*"):
            for fname in glob.glob(cls.NAME + "." + pattern):
                os.remove(fname)

    def operator(self, name, spin):
        """the occupied-virtual block of the matrix of the operator NAME"""
        with open("%s.%s.%s.mo" % (self.NAME, name, spin)) as f:
            next(f)
            shape = [int(n) for n in next(f).split()]
            return numpy.loadtxt(f, ndmin=2).reshape(shape)

    def test_dipole(self):
        # The dipole operator is the sum of those of the atoms, which are
        # relative to the nuclei, and of the atomic charges at the nuclei.
        # Their coordinates tell y from z; all of them have x = 0, so there the
        # atomic dipoles alone have to add up.
        coords = utils.convertor(1, "Angstrom", "bohr") * self.data.atomcoords[0]
        for spin in ("alpha", "beta"):
            charges = [self.operator("q_%d" % atom, spin) for atom in range(3)]
            for axis, name in enumerate(("px", "py", "pz")):
                expected = sum(
                    self.operator("%s_%d" % (name, atom), spin)
                    + coords[atom][axis] * charges[atom] for atom in range(3))
                self.assertGreater(abs(expected).max(), 0.1)
                self.assertLess(
                    abs(self.operator(name, spin) - expected).max(), 1e-5)

    def test_out_of_plane_homo(self):
        # The HOMO is the only occupied orbital that changes sign on
        # reflection in the plane of the molecule, and the virtual orbitals of
        # 6-31G include one more: with the others only operators odd in x
        # couple it, with that one only even ones.
        for name in ("px", "py", "pz", "px_0", "py_0", "pz_0",
                     "Qxx_0", "Qxy_0", "Qxz_0", "Qyy_0", "Qyz_0", "Qzz_0"):
            row = abs(self.operator(name, "alpha")[-1])
            no_nonzero = (row > 1e-5).sum()
            with self.subTest(operator=name):
                if name.count("x") == 1:
                    self.assertGreater(no_nonzero, 1)
                else:
                    self.assertLessEqual(no_nonzero, 1)


if __name__ == '__main__':
    unittest.main()
