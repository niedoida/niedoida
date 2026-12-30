import re
import unittest
import numpy
from niedoida_test_case import NiedoidaTestCase


# The electric multipole moments with use_input_coords, for molecules turned
# and moved away from their standard frame: those "in std-frame" were in the
# frame of the input, and the dipole moment also lacked the nuclei.
class NiedoidaSmokeCaseMultipolesInputCoords(NiedoidaTestCase):

    NAME = "smoke-multipoles-input-coords"
    H3O = ("charge: 1\n"
           "atoms:\n"
           " - O  1.1000000000 -0.7000000000  0.4000000000\n"
           " - H  1.6428991518 -0.2382007426  1.0351393208\n"
           " - H  0.4916401412 -0.0635641862 -0.1126867826\n"
           " - H  1.6090841120 -1.2946108439 -0.2088278174\n")

    STD_DIPOLE = "dipoles (in std-frame) [total, electrons contribution]"
    INP_DIPOLE = "dipole (in inp-frame) [total]"
    TRANSFORMATION = ("rotation_to_std_frame", "translation_to_std_frame")

    @classmethod
    def setUpClass(cls):
        keep = "use_input_coords: true\n"
        with open(cls.NAME + ".inp") as f:
            text = f.read()
        water = text[text.index("charge: 0"):]

        cls.run_calculations(cls.NAME)
        cls.run_variant(cls.NAME, "std", keep, "")
        cls.run_variant(cls.NAME, "h3o", water, cls.H3O)
        cls.run_variant(cls.NAME + "-h3o", "std", keep, "")

        # charge, and the logs with and without use_input_coords
        cls.logs = [(0, cls.NAME, cls.NAME + "-std"),
                    (1, cls.NAME + "-h3o", cls.NAME + "-h3o-std")]

    @staticmethod
    def values(name, properties=True):
        """The numbers of each vector and matrix in the section el-stat-prop
        of the log of NAME, or before it."""
        with open(name + ".log") as f:
            before, section = f.read().split("begin el-stat-prop\n")
        result = {}
        text = section.split("end el-stat-prop\n")[0] if properties else before
        for line in text.splitlines():
            key, colon, _ = line.partition(": ")
            if colon:
                result[key] = numbers = []
            elif result:
                numbers += [float(x) for x in re.findall(r"-?\d+\.\d+\S*", line)]
        return {key: numpy.array(x) for key, x in result.items()}

    def check(self, got, expected, delta=2e-6):
        self.assertEqual(got.shape, expected.shape)
        self.assertGreater(got.size, 0)
        self.assertLess(abs(got - expected).max(), delta)

    # the same numbers in both frames, wherever the calculation is done
    def test_same_moments(self):
        for charge, name, std_name in self.logs:
            got, expected = self.values(name), self.values(std_name)
            self.assertEqual(len(expected), 18)
            for key in expected:
                with self.subTest(charge=charge, key=key):
                    self.check(got[key], expected[key])

    # The two dipole moments are of one molecule: the axes are turned, and
    # the origin is that of the input or the centre of the nuclear charge.
    # The transformation is the one of the calculation in the standard frame.
    def test_frames(self):
        for charge, name, std_name in self.logs:
            with self.subTest(charge=charge):
                got = self.values(name)
                job = self.values(std_name, properties=False)
                for key in self.TRANSFORMATION:
                    self.check(got[key], job[key], 1e-7)
                rotation = got["rotation_to_std_frame"].reshape(3, 3)
                shift = got["translation_to_std_frame"]
                self.assertGreater(abs(rotation - numpy.eye(3)).max(), 0.1)
                self.assertGreater(abs(shift).max(), 0.1)
                self.check(got[self.INP_DIPOLE],
                           rotation.T @ got[self.STD_DIPOLE] + charge * shift)

    # C2v: along the axis
    def test_water(self):
        x, y, z = self.values(self.NAME)[self.STD_DIPOLE]
        self.assertAlmostEqual(x, 0, delta=1e-6)
        self.assertAlmostEqual(y, 0, delta=1e-6)
        self.assertGreater(abs(z), 0.5)


if __name__ == '__main__':
    unittest.main()
