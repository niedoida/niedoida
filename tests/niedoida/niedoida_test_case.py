import subprocess
import unittest
import logging
import math
import os
import shlex
from cclib.parser import ccopen, utils

class NiedoidaTestCase(unittest.TestCase):

    # the binary under test: run_tests.py sets it from its command line, and
    # CTest passes it in the NIEDOIDA environment variable
    NIEDOIDA = os.environ.get('NIEDOIDA', './niedoida')

    # what to start it with, e.g. "mpiexec -n 2" for two MPI processes
    LAUNCHER = shlex.split(os.environ.get('NIEDOIDA_LAUNCHER', ''))

    @classmethod
    def run_calculations(cls, fname, converges=True, reason=None):
        """Runs FNAME.inp and returns the parsed results. With CONVERGES
        False it is a geometry optimization that max_no_steps ends before it
        converges, e.g. after the one step whose gradient a test checks, or a
        single point whose SCF max_no_iterations ends: niedoida has to say so
        and fail. With REASON it is a calculation that has to fail for that
        reason."""

        inp_fname = fname + '.inp'
        log_fname = fname + '.log'

        print('setting up ' +  cls.__name__)

        command = cls.LAUNCHER + [cls.NIEDOIDA]
        if 'NUMBER_OF_PROCESSORS' in os.environ:
            command.append('--no-cores=' + os.environ['NUMBER_OF_PROCESSORS'])
        code = subprocess.call(command + [inp_fname])
        if reason is not None:
            cls.check_failed(log_fname, code, reason)
        elif not converges:
            cls.check_not_converged(log_fname, code)
        elif code != 0:
            raise subprocess.CalledProcessError(code, command + [inp_fname])

        log = ccopen(log_fname)
        log.logger.setLevel(logging.WARNING)
        return log.parse()

    @classmethod
    def check_not_converged(cls, log_fname, code):
        """Raises an error unless the geometry optimization or the single
        point with the log LOG_FNAME and the exit code CODE ended as one that
        did not converge has to."""
        if cls.log_value(log_fname, "run type") == "single point":
            cls.check_failed(
                log_fname, code,
                "SCF did not converge in %d iterations"
                % len(cls.log_values(log_fname, "i")),
                **{"scf converged": "0"})
        else:
            cls.check_failed(
                log_fname, code,
                "geometry optimization did not converge in "
                + cls.log_value(log_fname, "max_no_steps") + " steps",
                status="not converged: maximum number of steps reached")

    @classmethod
    def check_failed(cls, log_fname, code, reason, **expected):
        """Raises an error unless the calculation with the log LOG_FNAME and
        the exit code CODE failed for the reason REASON, and the log has the
        values EXPECTED."""
        expected.update(termination="abnormal", reason=reason)
        got = {key: cls.log_value(log_fname, key) for key in expected}
        if code == 0 or got != expected:
            raise AssertionError("%s: exit code %d, %s" % (log_fname, code, got))

    @classmethod
    def run_variant(cls, fname, suffix, old, new, converges=True, reason=None):
        """Runs the input of FNAME with the text OLD replaced by NEW, written
        next to it as FNAME-SUFFIX.inp, and returns the parsed results: the
        same calculation done another way, e.g. without symmetry."""
        with open(fname + '.inp') as f:
            text = f.read()
        if old not in text:
            raise ValueError(repr(old) + ' is not in ' + fname + '.inp')
        variant = fname + '-' + suffix
        with open(variant + '.inp', 'w') as f:
            f.write(text.replace(old, new))
        return cls.run_calculations(variant, converges, reason)

    @staticmethod
    def log_value(log_fname, key):
        """The value of the first "KEY: value" line of the niedoida log
        LOG_FNAME, in any section, or None."""
        with open(log_fname) as f:
            for line in f:
                if line.startswith(key + ':'):
                    return line.split(':', 1)[1].strip()
        return None

    @staticmethod
    def log_values(log_fname, key):
        """The values of all the "KEY: value" lines of the niedoida log
        LOG_FNAME, in order."""
        with open(log_fname) as f:
            return [line.split(':', 1)[1].strip() for line in f
                    if line.startswith(key + ':')]

    @staticmethod
    def last_log_vector(log_fname, key):
        """The elements of the last vector KEY of the niedoida log LOG_FNAME.
        A vector is written as "KEY: size, elements in a line", then lines
        with the numbers of the elements, each followed by one with their
        values."""
        with open(log_fname) as f:
            lines = f.read().splitlines()
        start = max(i for i, line in enumerate(lines)
                    if line.startswith(key + ':'))
        size = int(lines[start].split(':')[1].split(',')[0])
        values = []
        for line in lines[start + 2::2]:
            values += [float(x) for x in line.split()]
            if len(values) >= size:
                return values

    @staticmethod
    def excitation_energies_ev(data):
        """cclib's excitation energies (cm-1) in eV"""
        return [utils.convertor(x, 'wavenumber', 'eV')
                for x in data.etenergies]

    @staticmethod
    def irreps(data):
        """the irreps of cclib's excited-state labels ("3.011-A2" -> "A2")"""
        return [label.split('-', 1)[1] for label in data.etsyms]

    def check_spin_labels(self, expected_s2):
        """cclib labels each state of an unrestricted reference with
        sqrt(1 + 4<S^2>) to 3 decimals ("3.011-A2"); compare them with the
        <S^2> values EXPECTED_S2"""
        got = [float(label.split('-', 1)[0]) for label in self.data.etsyms]
        self.assertEqual(len(got), len(expected_s2))
        for x, s2 in zip(got, expected_s2):
            self.assertAlmostEqual(x, math.sqrt(1 + 4 * s2), delta=1e-3)

    @staticmethod
    def read_section_values(log_fname, section):
        """The "key: value" lines directly inside the top-level section
        SECTION of the niedoida log LOG_FNAME (not those of the sections
        nested in it), as a dict of strings, e.g. the coupled-cluster
        energies, which cclib does not read."""
        result, depth = {}, 0
        for line in open(log_fname).read().splitlines():
            is_begin = line.startswith('begin ') and ':' not in line
            is_end = line.startswith('end ') and ':' not in line
            if depth == 0:
                if line == 'begin ' + section:
                    depth = 1
            elif is_begin:
                depth += 1
            elif is_end:
                depth -= 1
                if depth == 0:
                    break
            elif depth == 1 and ':' in line:
                key, value = line.split(':', 1)
                result[key.strip()] = value.strip()
        return result

    @staticmethod
    def read_unrestricted_td_extras(log_fname):
        """What cclib does not read from the "excited states" section of the
        niedoida log LOG_FNAME (an unrestricted reference): a dict with the
        number 'ground state S^2' and, for td type rpa, the list
        'deexcitation weights' (|Y|^2 of each state)."""
        lines = open(log_fname).read().splitlines()
        result = {}
        inside = False
        for i, line in enumerate(lines):
            if line == 'begin excited states':
                inside = True
            elif line == 'end excited states':
                inside = False
            elif not inside:
                continue
            elif line.startswith('ground state S^2:'):
                result['ground state S^2'] = float(line.split(':')[1])
            elif line.startswith('deexcitation weights:'):
                # "key: n, columns", then rows of indices and of values
                n = int(line.split(':')[1].split(',')[0])
                values, j = [], i + 2
                while len(values) < n:
                    values += [float(x) for x in lines[j].split()]
                    j += 2
                result['deexcitation weights'] = values
        return result
