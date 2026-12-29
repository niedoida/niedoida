import unittest
import numpy as np
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# What follows an SCF with fewer orbitals than basis functions (scf:
# threshold_linear_independence).  The virtual orbitals used to be counted as
# if none were left out: excited states and three of the types of MP2 read
# past the end of the orbitals, and there were 12 states instead of 10.
#
# The reference values are from a separate program, for s functions only, that
# solves the SCF in the 7 combinations of functions left and diagonalizes the
# full matrices of the excited states.
class NiedoidaSmokeCaseScfLinearDependence(NiedoidaTestCase):

    NAME = "smoke-scf-linear-dependence"
    NO_ORBITALS = 7

    ENERGY = -2.10110895
    MP2_ENERGY = -2.14356500
    CIS_SINGLETS = [0.21060263, 0.55577134, 0.98537656, 0.99163928, 1.00416515,
                    1.19898152, 1.24374651, 1.25158010, 1.30378341, 1.54605237]
    CIS_TRIPLETS = [0.10979058, 0.36625967, 0.76764461, 0.81804511, 0.87080228,
                    0.96213215, 1.19139622, 1.23554473, 1.23663433, 1.45261602]
    RPA_SINGLETS = [0.20533005, 0.54574226, 0.97052187, 0.98122379, 1.00224611,
                    1.19313391, 1.24247648, 1.25008885, 1.30128525, 1.54001966]

    TD = """\
td:
  type: tda
  multiplicity: 3
  no_states: 10
"""

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(cls.NAME)

    def check_energies(self, got_ev, expected):
        got = [utils.convertor(e, 'eV', 'hartree') for e in got_ev]
        np.testing.assert_allclose(got, expected, rtol=0, atol=2e-6)

    def test_scf(self):
        self.check_energies(self.data.scfenergies[:1], [self.ENERGY])
        self.assertEqual(len(self.data.moenergies[0]), self.NO_ORBITALS)

    def test_cis(self):
        # all the states there are
        self.check_energies(sorted(self.excitation_energies_ev(self.data)),
                            sorted(self.CIS_SINGLETS + self.CIS_TRIPLETS))

    def test_rpa(self):
        data = self.run_variant(
            self.NAME, "rpa", "type: tda\n  multiplicity: 3",
            "type: rpa\n  multiplicity: 1")
        self.check_energies(self.excitation_energies_ev(data),
                            self.RPA_SINGLETS)

    def test_too_many_states(self):
        self.run_variant(
            self.NAME, "too-many", "no_states: 10", "no_states: 11",
            reason="too many excited states requested, max allowed is 10")

    def test_mp2(self):
        for name in ("conventional", "imp", "minmem", "sec_imp"):
            with self.subTest(type=name):
                data = self.run_variant(
                    self.NAME, "mp2-" + name, self.TD,
                    "moller_plesset:\n  order: 2\n  type: %s\n" % name)
                self.check_energies(data.mpenergies[0], [self.MP2_ENERGY])


if __name__ == '__main__':
    unittest.main()
