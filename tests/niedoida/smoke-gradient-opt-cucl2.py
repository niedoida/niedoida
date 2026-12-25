import unittest
from niedoida_test_case import NiedoidaTestCase


# The SCF of the first step has to find out that the occupied orbitals must be
# held; those of the next steps, which start from its density, hold them from
# the start.
class NiedoidaSmokeCaseGradientOptCuCl2(NiedoidaTestCase):

    NAME = "smoke-gradient-opt-cucl2"

    @classmethod
    def setUpClass(cls):
        cls.run_calculations(cls.NAME)

    def test_converged(self):
        log = self.NAME + ".log"
        self.assertEqual(self.log_value(log, "status"), "converged")
        self.assertAlmostEqual(float(self.log_value(log, "total_energy")),
                               -2547.7066331, 6)

    def test_iterations(self):
        # of each SCF: the steps, and the single point at the end
        numbers = []
        for i in self.log_values(self.NAME + ".log", "i"):
            if i == "0":
                numbers.append(0)
            numbers[-1] += 1
        steps = numbers[:-1]
        self.assertGreater(len(steps), 1)
        self.assertGreater(steps[0], 20)
        for n in steps[1:]:
            self.assertLess(n, 15)


if __name__ == '__main__':
    unittest.main()
