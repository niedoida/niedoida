import unittest
from niedoida_test_case import NiedoidaTestCase


# These ended with "termination: normal" and wrong results.
class NiedoidaSmokeCaseInputUnsupported(NiedoidaTestCase):

    NAME = "smoke-input-unsupported"

    MP2 = "moller_plesset:\n  order: 2\n\n"

    def run_input(self, suffix, changes, **kwargs):
        """Runs the input with the CHANGES, pairs of an old and a new text."""
        name = self.NAME + "-" + suffix
        with open(self.NAME + ".inp") as f:
            text = f.read()
        for old, new in changes:
            self.assertIn(old, text)
            text = text.replace(old, new)
        with open(name + ".inp", "w") as f:
            f.write(text)
        self.run_calculations(name, **kwargs)
        return name + ".log"

    def check_rejected(self, suffix, changes, error):
        log = self.run_input(suffix, changes, reason="wrong input")
        self.assertEqual(self.log_value(log, "error"), error)
        self.assertIsNone(self.log_value(log, "total_energy"))

    # the unpaired electrons were counted as pairs

    ROHF = ("mp2 and double hybrids of open shells need a uhf reference, "
            "not rohf")

    def test_mp2_rohf(self):
        self.check_rejected("mp2", [("method: uhf", "method: rohf"),
                                    ("units:", self.MP2 + "units:")],
                            self.ROHF)

    def test_double_hybrid_rohf(self):
        self.check_rejected("b2plyp", [("method: uhf", "method: rohf"),
                                       ("theory: hf", "theory: b2plyp")],
                            self.ROHF)

    # without unpaired electrons rohf is rhf
    def test_mp2_rohf_closed_shell(self):
        closed = [("charge: 1", "charge: 0"),
                  ("multiplicity: 2", "multiplicity: 1"),
                  ("units:", self.MP2 + "units:")]
        energies = [
            float(self.log_value(
                self.run_input(method, closed + [("method: uhf",
                                                  "method: " + method)]),
                "total_mp2_energy"))
            for method in ("rhf", "rohf")]
        self.assertAlmostEqual(energies[0], energies[1], delta=1e-6)

    # the molecule was optimized without the field and the charges

    FIELD = ("geometry optimization is not available with external_charges "
             "or external_electric_field")
    OPTIMIZATION = ("single_point", "geometry_optimization")

    def test_optimization_electric_field(self):
        self.check_rejected("field", [
            self.OPTIMIZATION,
            ("units:", "external_electric_field: [0.0, 0.0, 0.004]\n\nunits:")],
            self.FIELD)

    def test_optimization_charges(self):
        self.check_rejected("charges", [
            self.OPTIMIZATION,
            ("units:", "external_charges:\n  - 0.0 0.0 -3.0 0.5\n\nunits:")],
            self.FIELD)

    # a field of zero, the default, is none
    def test_optimization_no_field(self):
        self.run_input("no-field", [
            self.OPTIMIZATION,
            ("units:", "external_electric_field: [0.0, 0.0, 0.0]\n\nunits:")])


if __name__ == '__main__':
    unittest.main()
