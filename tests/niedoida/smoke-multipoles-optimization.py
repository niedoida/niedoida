import re
import unittest
import numpy
from niedoida_test_case import NiedoidaTestCase


# The properties "in inp-frame" after a geometry optimization: they were in the
# standard frame of the geometry that the optimization starts from.
class NiedoidaSmokeCaseMultipolesOptimization(NiedoidaTestCase):

    NAME = "smoke-multipoles-optimization"

    @classmethod
    def setUpClass(cls):
        cls.run_calculations(cls.NAME)

        # the optimization in the frame of the input
        cls.run_variant(cls.NAME, "input", "theory: hf\n",
                        "theory: hf\nuse_input_coords: true\n")

    @classmethod
    def transformation(cls):
        """The rotation and the translation from the frame of the input to
        the standard frame of the optimized geometry."""
        log = cls.values(cls.NAME, "Geometry optimization")
        return (log["rotation_to_std_frame"].reshape(3, 3),
                log["translation_to_std_frame"])

    @staticmethod
    def values(name, section):
        """The numbers of the last vector or matrix of each name directly in
        the section SECTION of the log of NAME."""
        result = {}
        sections = []
        numbers = []
        with open(name + ".log") as f:
            for line in f:
                key, colon, _ = line.partition(": ")
                if line.startswith("begin "):
                    sections.append(line[6:].strip())
                elif line.startswith("end "):
                    sections.pop()
                elif sections[-1:] != [section]:
                    continue
                elif colon:
                    result[key.strip()] = numbers = []
                else:
                    numbers += [float(x) for x in
                                re.findall(r"-?\d+\.\d+\S*", line)]
        return {key: numpy.array(x) for key, x in result.items()}

    def check(self, name, delta):
        got = self.values(self.NAME, "el-stat-prop")
        expected = self.values(name, "el-stat-prop")
        keys = [key for key in expected if "in inp-frame" in key]
        self.assertEqual(len(keys), 15)
        for key in keys:
            with self.subTest(key=key):
                self.assertGreater(expected[key].size, 0)
                self.assertEqual(got[key].shape, expected[key].shape)
                self.assertLess(abs(got[key] - expected[key]).max(), delta)

    # a single point at the optimized geometry in the frame of the input
    def test_single_point(self):
        rotation, shift = self.transformation()
        coords = self.values(self.NAME, "Geometry optimization")[
            "optimized coordinates"].reshape(-1, 3)
        with open(self.NAME + ".inp") as f:
            text = f.read()
        text = text[:text.index("atoms:\n")] + "atoms:\n"
        text = text.replace("geometry_optimization", "single_point")
        text = text.replace("length: angstrom", "length: bohr")
        for label, r in zip("OHH", coords @ rotation + shift):
            text += " - %s %.10f %.10f %.10f\n" % (label, *r)
        with open(self.NAME + "-single.inp", "w") as f:
            f.write(text)
        self.run_calculations(self.NAME + "-single")
        self.check(self.NAME + "-single", 1e-5)

    # the same geometry, but for the convergence of the two optimizations
    def test_optimization_in_input_frame(self):
        self.check(self.NAME + "-input", 1e-3)

    # The dipole moment of a neutral molecule does not depend on the origin:
    # that in the standard frame, along z, is turned.
    def test_dipole(self):
        rotation, _ = self.transformation()
        log = self.values(self.NAME, "el-stat-prop")
        std = log["dipoles (in std-frame) [total, electrons contribution]"]
        inp = log["dipole (in inp-frame) [total]"]
        self.assertLess(abs(std[:2]).max(), 1e-6)
        self.assertGreater(abs(std[2]), 0.5)
        self.assertGreater(abs(inp - std).max(), 0.1)
        self.assertLess(abs(inp - rotation.T @ std).max(), 2e-6)


if __name__ == '__main__':
    unittest.main()
