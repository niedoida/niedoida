import subprocess
import sys
import unittest
from niedoida_test_case import NiedoidaTestCase


# How a calculation ends whose memory runs out (water, B3LYP/cc-pVDZ), at limits
# from less than the program needs to start its threads to more than the whole
# calculation takes.  It used to hang in OpenBLAS, which tried again and again
# to allocate a buffer, or when a thread could not be started, and to end
# without a reason in the log when an allocation failed in a thread.
#
# With two MPI processes only the second one has the limit.  The first one, which
# writes the log, used to wait for it for ever.
@unittest.skipUnless(sys.platform == "linux",
                     "needs an enforced limit on the address space")
class NiedoidaSmokeCaseMemoryRunsOut(NiedoidaTestCase):

    NAME = "smoke-memory-runs-out"

    # MB; the buffers of OpenBLAS take 128 MB for each of the threads
    NO_THREADS = 2 if NiedoidaTestCase.LAUNCHER else 4
    LIMITS = ([500, 550, 600, 650, 1300] if NiedoidaTestCase.LAUNCHER
              else range(500, 1500, 50))

    # the rank as Open MPI and MPICH give it
    LIMITED = ('test "${OMPI_COMM_WORLD_RANK:-${PMI_RANK:-1}}" = 1 && '
               'ulimit -v %d; exec "$@"')

    @classmethod
    def run_limited(cls, limit):
        """Runs the calculation with an address space of LIMIT MB and returns
        its exit code, "termination" and "reason"."""
        name = "%s-%d" % (cls.NAME, limit)
        with open(cls.NAME + ".inp") as f:
            text = f.read()
        with open(name + ".inp", "w") as f:
            f.write(text)

        # raises TimeoutExpired if it hangs
        code = subprocess.run(
            cls.LAUNCHER + ["sh", "-c", cls.LIMITED % (limit * 1024), "sh",
                            cls.NIEDOIDA, "--no-cores=%d" % cls.NO_THREADS,
                            name + ".inp"],
            timeout=120, stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL).returncode
        return (code, cls.log_value(name + ".log", "termination"),
                cls.log_value(name + ".log", "reason"))

    def test_ends_with_a_reason(self):
        results = {limit: self.run_limited(limit) for limit in self.LIMITS}
        for limit, (code, termination, reason) in results.items():
            with self.subTest(limit=limit):
                if code == 0:
                    self.assertEqual(termination, "normal")
                else:
                    self.assertEqual((code, termination), (1, "abnormal"))
                    self.assertRegex(reason, "memory")

        # the limits have to include some that are too small, or this tests
        # nothing, and some that are not
        codes = [code for code, _, _ in results.values()]
        self.assertEqual((codes[0], codes[-1]), (1, 0))


if __name__ == '__main__':
    unittest.main()
