import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the third state of FOOH, TDA-PBE/6-31G, mixed
# almost equally with the configuration HOMO,HOMO -> LUMO,LUMO (dress_method
# linear, the energy of the configuration from the orbital energies), at step
# 0 of a geometry optimization (the standard frame, hartree/bohr). It agrees
# with finite differences of the energy within 2.3e-6, and with a fixed grid
# (type simple, 75 x 302) within 1e-8, along two random directions.
class NiedoidaSmokeCaseGradientDressedTda(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-dressedtda", converges=False)

    def test_state(self):
        log = "smoke-gradient-dressedtda.log"
        self.assertEqual(self.log_value(log, "excited state"), "3")
        # the last one is that of the gradient
        weight = float(self.log_values(
            log, "weight of the double excitation")[-1])
        self.assertAlmostEqual(weight, 0.44905456, 5)

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -250.11678118, 6)

    def test_gradient(self):
        expected = [[-0.19936873, 0.33255248, 0.03852784],
                    [-0.17669427, -0.03367169, 0.00045987],
                    [0.36132179, -0.22199581, -0.02649202],
                    [0.01474120, -0.07688498, -0.01249569]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 5)


if __name__ == '__main__':
    unittest.main()
