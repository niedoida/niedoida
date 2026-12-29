import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# DIIS when combinations of basis functions are left out (scf:
# threshold_linear_independence).  Its error vectors contained the coupling of
# the orbitals with these combinations, which does not vanish, and none of
# these SCFs converged in 100 iterations.  run_calculations checks that they
# do in the 20 of the input.
class NiedoidaSmokeCaseScfDIISLinearDependence(NiedoidaTestCase):

    NAME = "smoke-scf-diis-linear-dependence"
    NO_ORBITALS = 12

    REFERENCE = "multiplicity: 1\n\nscf:\n  method: rhf\n"
    DIIS = "  convergence_accelerator: diis\n  max_no_iterations: 20\n"
    NO_DIIS = "  convergence_accelerator: none\n  max_no_iterations: 100\n"

    def check(self, method, multiplicity):
        energies = []
        for name, accelerator in (("diis", self.DIIS), ("none", self.NO_DIIS)):
            data = self.run_variant(
                self.NAME, "%s-%s" % (method, name),
                self.REFERENCE + self.DIIS,
                "multiplicity: %d\n\nscf:\n  method: %s\n%s"
                % (multiplicity, method, accelerator))
            self.assertEqual(len(data.moenergies[0]), self.NO_ORBITALS)
            energies.append(
                utils.convertor(data.scfenergies[0], "eV", "hartree"))
        self.assertAlmostEqual(*energies, delta=1e-7)

    def test_rhf(self):
        self.check("rhf", 1)

    def test_uhf(self):
        self.check("uhf", 3)

    def test_rohf(self):
        self.check("rohf", 3)


if __name__ == '__main__':
    unittest.main()
