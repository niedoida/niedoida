import unittest
from niedoida_test_case import NiedoidaTestCase


# The first ones ended with "termination: normal" and wrong results, those
# from density fitting on crashed.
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

    # MP2 with density fitting has the code for a closed shell only

    AUX = ("theory:", "posthf_aux_basis_set: cc-pvdz-ri\ntheory:")
    CLOSED = [("charge: 1", "charge: 0"),
              ("multiplicity: 2", "multiplicity: 1")]
    DENSITY_FITTING = ("mp2 and double hybrids with density fitting "
                       "(posthf_aux_basis_set) need a closed-shell rhf "
                       "reference")

    def test_rimp2_open_shell(self):
        for method in ("uhf", "rohf"):
            with self.subTest(method=method):
                self.check_rejected("rimp2-" + method, [
                    self.AUX, ("method: uhf", "method: " + method),
                    ("units:", self.MP2 + "units:")], self.DENSITY_FITTING)

    def test_rimp2_uhf_closed_shell(self):
        self.check_rejected("rimp2-closed", self.CLOSED + [
            self.AUX, ("units:", self.MP2 + "units:")], self.DENSITY_FITTING)

    def test_double_hybrid_density_fitting_uhf(self):
        self.check_rejected("rib2plyp", [
            ("theory: hf", "theory: b2plyp"), self.AUX], self.DENSITY_FITTING)

    # without MP2 the auxiliary basis set is not used
    def test_density_fitting_no_mp2(self):
        self.run_input("no-mp2", [self.AUX])

    # no code makes the calculations of the Laplace types

    LAPLACE = ("laplace-transformed mp2 is not available, use another type "
               "of moller_plesset")

    def test_laplace_mp2(self):
        for mp2_type in ("laplace_mo", "laplace_ao", "laplace_ao_ls",
                         "laplace_cholesky_df"):
            with self.subTest(type=mp2_type):
                self.check_rejected(mp2_type, self.CLOSED + [
                    ("method: uhf", "method: rhf"),
                    ("units:", "moller_plesset:\n  order: 2\n  type: "
                               + mp2_type + "\n\nunits:")], self.LAPLACE)

    def test_laplace_double_hybrid(self):
        self.check_rejected("laplace-b2plyp", self.CLOSED + [
            ("theory: hf", "theory: b2plyp"), ("method: uhf", "method: rhf"),
            ("units:", "moller_plesset:\n  type: laplace_mo\n\nunits:")],
            self.LAPLACE)

    # with density fitting and with uhf the type is ignored
    def test_laplace_ignored(self):
        variants = {
            "df": self.CLOSED + [self.AUX, ("method: uhf", "method: rhf")],
            "uhf": []}
        for name, changes in variants.items():
            with self.subTest(variant=name):
                energies = [
                    float(self.log_value(
                        self.run_input(name + "-" + mp2_type, changes + [
                            ("units:", "moller_plesset:\n  order: 2\n  type: "
                                       + mp2_type + "\n\nunits:")]),
                        "total_mp2_energy"))
                    for mp2_type in ("sec_imp", "laplace_mo")]
                self.assertAlmostEqual(energies[0], energies[1], delta=1e-7)

    # the atoms of the fragments had no coordinates

    def test_fragments(self):
        self.check_rejected("fragments", [
            ("units:", "fragments:\n  - label: a\n    atoms:\n"
                       "      - He 0.0 0.0 5.0\n\nunits:")],
            "the section fragments is not available, give all the atoms in "
            "the section atoms")


if __name__ == '__main__':
    unittest.main()
