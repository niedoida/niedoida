import unittest
from cclib.parser import utils
from niedoida_test_case import NiedoidaTestCase


# The analytic gradient of the second state of stretched formaldehyde,
# TDHF/6-31G, with two doubly excited configurations, one of them with two
# different occupied orbitals (and so two singlets), whose energies are sums
# of excitation energies, with dress_subtraction, at step 0 of a geometry
# optimization (the standard frame, hartree/bohr). It agrees with finite
# differences of the energy within 7e-7 along two random directions.
class NiedoidaSmokeCaseGradientDressedRpa(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations(
            "smoke-gradient-dressedrpa", converges=False)

    def test_state(self):
        log = "smoke-gradient-dressedrpa.log"
        self.assertEqual(self.log_value(log, "excited state"), "2")
        # the last one is that of the gradient
        weight = float(self.log_values(
            log, "weight of the double excitation")[-1])
        self.assertAlmostEqual(weight, 0.31543103, 5)

    def test_energy(self):
        # the energy of the excited state at step 0: cclib's
        # scfenergies are the energies of the optimization steps
        energy = utils.convertor(self.data.scfenergies[0], 'eV', 'hartree')
        self.assertAlmostEqual(energy, -113.57291164, 6)

    def test_gradient(self):
        expected = [[-0.00520795, 0.02034476, 0.13449568],
                    [-0.00074004, 0.00089324, -0.10210267],
                    [0.00228329, -0.00076134, -0.00925549],
                    [0.00366470, -0.02047666, -0.02313753]]
        got = self.data.grads[0]
        self.assertEqual(len(got), len(expected))
        for row, ref in zip(got, expected):
            for x, y in zip(row, ref):
                self.assertAlmostEqual(x, y, 5)


if __name__ == '__main__':
    unittest.main()
