import unittest
from niedoida_test_case import NiedoidaTestCase


# The polarizability of ammonia turned out of its standard frame, HF/6-31G*,
# with and without symmetry. Reference: the dense CPHF equations of PySCF at
# the same geometry.
class NiedoidaSmokeCaseSymmetryPolarizabilityNh3(NiedoidaTestCase):

    REFERENCE = [[8.438461, -1.574286, -0.311196],
                 [-1.574286, 6.337291, -0.581801],
                 [-0.311196, -0.581801, 9.165514]]

    @classmethod
    def setUpClass(cls):
        name = "smoke-symmetry-polarizability-nh3"
        cls.data = cls.run_calculations(name)
        cls.data_c1 = cls.run_variant(name, "c1", "symmetry: full", "symmetry: none")
        # the cation, UHF
        old = "theory: hf\n\nscf:\n  symmetry: full\n"
        new = "theory: hf\ncharge: 1\nmultiplicity: 2\n\nscf:\n  method: uhf\n  symmetry: %s\n"
        cls.data_uhf = cls.run_variant(name, "uhf", old, new % "full")
        cls.data_uhf_c1 = cls.run_variant(name, "uhf-c1", old, new % "none")

    @staticmethod
    def polarizability(log_fname):
        with open(log_fname) as f:
            lines = f.read().splitlines()
        i = next(i for i, line in enumerate(lines)
                 if line.startswith("polarizability (in inp-frame):"))
        return [[float(x) for x in line.split()[1:]] for line in lines[i + 2:i + 5]]

    def test_polarizability(self):
        for suffix in ("", "-c1"):
            alpha = self.polarizability(
                "smoke-symmetry-polarizability-nh3" + suffix + ".log")
            for row, expected in zip(alpha, self.REFERENCE):
                for x, y in zip(row, expected):
                    self.assertAlmostEqual(x, y, 4)

    def test_polarizability_uhf(self):
        alpha, alpha_c1 = [
            self.polarizability("smoke-symmetry-polarizability-nh3-uhf%s.log" % suffix)
            for suffix in ("", "-c1")]
        for row, row_c1 in zip(alpha, alpha_c1):
            for x, y in zip(row, row_c1):
                self.assertAlmostEqual(x, y, 4)

    def test_builds(self):
        # The equations of the three perturbations are solved together, and
        # the J and K of all the responses are built with Cs. The equations
        # of an irrep are smaller than those without symmetry, so that not
        # many more responses are needed.
        def builds(log_fname):
            with open(log_fname) as f:
                text = f.read()
            text = text[text.index("begin cphf linearResponse"):]
            values = [[line.split(":")[1].strip() for line in text.splitlines()
                       if line.startswith(key + ":")]
                      for key in ("solver - response densities", "symmetry")]
            return (text.count("begin cphf linearResponse"),
                    [int(x) for x in values[0]], set(values[1]))

        for suffix in ("", "-uhf"):
            name = "smoke-symmetry-polarizability-nh3" + suffix
            no_solvers, no_responses, groups = builds(name + ".log")
            no_solvers_c1, no_responses_c1, groups_c1 = builds(name + "-c1.log")
            self.assertEqual((no_solvers, no_solvers_c1), (1, 1))
            self.assertEqual((groups, groups_c1), ({"Cs"}, set()))
            self.assertLessEqual(no_responses[0], no_responses_c1[0] + 3)


if __name__ == '__main__':
    unittest.main()
