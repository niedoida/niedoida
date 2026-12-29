import unittest
from niedoida_test_case import NiedoidaTestCase


# Static polarizabilities with functionals, 6-31G*: ammonia turned out of its
# standard frame (RKS) and the NH2 radical (UKS). Reference: central
# differences of the dipole moments of PySCF in finite fields of 0.001 and
# 0.002 au, extrapolated to no field, at the same geometries.
class NiedoidaSmokeCasePolarizabilityDft(NiedoidaTestCase):

    NAME = "smoke-polarizability-dft"

    # xx, xy, xz, yy, yz, zz
    NH3 = {
        "svwn": [8.6898, -1.5459, -0.3056, 6.6266, -0.5713, 9.4038],
        "blyp": [8.7668, -1.5822, -0.3128, 6.6550, -0.5847, 9.4975],
        "b3lyp": [8.6309, -1.5686, -0.3101, 6.5373, -0.5797, 9.3553],
        "pbe0": [8.5410, -1.5157, -0.2996, 6.5180, -0.5601, 9.2410],
    }

    # xx, yy, zz
    NH2 = {
        "svwn": [9.9395, 7.3574, 4.5688],
        "pbe": [9.9120, 7.3535, 4.5339],
        "b3lyp": [9.8397, 7.1779, 4.4823],
    }

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.NAME)
        for theory in cls.NH3:
            if theory != "pbe0":
                cls.run_variant(cls.NAME, theory, "theory: pbe0", "theory: " + theory)

        with open(cls.NAME + ".inp") as f:
            text = f.read()
        molecule = text[text.index("theory: pbe0"):]
        cls.radical = (
            molecule[:molecule.index("atoms:")]
            .replace("multiplicity: 1", "multiplicity: 2")
            .replace("method: rhf", "method: uhf")
            + "atoms:\n - N 0.0 0.0 0.0\n - H 0.8036 0.6347 0.0\n - H -0.8036 0.6347 0.0\n")
        for theory in cls.NH2:
            cls.run_variant(cls.NAME, "nh2-" + theory, molecule,
                            cls.radical.replace("pbe0", theory))

    @classmethod
    def polarizability(cls, suffix=""):
        with open(cls.NAME + suffix + ".log") as f:
            lines = f.read().splitlines()
        i = next(i for i, line in enumerate(lines)
                 if line.startswith("polarizability (in inp-frame):"))
        return [[float(x) for x in line.split()[1:]] for line in lines[i + 2:i + 5]]

    def check(self, alpha, reference):
        for i in range(3):
            for j in range(3):
                self.assertAlmostEqual(alpha[i][j], reference[i][j], delta=5e-4)

    def test_closed_shell(self):
        for theory, (xx, xy, xz, yy, yz, zz) in self.NH3.items():
            with self.subTest(theory=theory):
                self.check(self.polarizability("" if theory == "pbe0" else "-" + theory),
                           [[xx, xy, xz], [xy, yy, yz], [xz, yz, zz]])

    def test_open_shell(self):
        for theory, (xx, yy, zz) in self.NH2.items():
            with self.subTest(theory=theory):
                self.check(self.polarizability("-nh2-" + theory),
                           [[xx, 0, 0], [0, yy, 0], [0, 0, zz]])

    def test_rohf(self):
        # the equations are not valid for it
        self.run_variant(self.NAME + "-nh2-pbe", "rohf", "method: uhf", "method: rohf",
                         reason="wrong input")


if __name__ == '__main__':
    unittest.main()
