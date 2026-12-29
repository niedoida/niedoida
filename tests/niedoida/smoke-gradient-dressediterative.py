import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the state of FOOH on which the iterations of the
# dressing converge, TDA-PBE/6-31G, at step 0 of a geometry optimization (the
# standard frame, hartree/bohr). It agrees with finite differences of the
# energy within 2.5e-6 along two random directions.
#
# The state to dress is the second one that interacts with a configuration.
# Among the states with the configuration, those of dress_method linear, it
# is the one the iterations find, not the one most similar to the undressed
# state.
class NiedoidaSmokeCaseGradientDressedIterative(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-dressediterative", converges=False)

    def test_state(self):
        log = "smoke-gradient-dressediterative.log"
        self.assertEqual(self.log_value(log, "excited state"), "2")
        # the last one is that of the gradient
        weight = float(self.log_values(
            log, "weight of the double excitation")[-1])
        self.assertAlmostEqual(weight, 0.18939515, 5)

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -250.14902875, 6)

    def test_gradient(self):
        expected = [[0.57164277, 0.14410976, -0.04155427],
                    [-0.28452809, -0.24800457, 0.12954994],
                    [-0.24283338, 0.15198496, -0.00220926],
                    [-0.04428130, -0.04809015, -0.08578640]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 5)


if __name__ == '__main__':
    unittest.main()
