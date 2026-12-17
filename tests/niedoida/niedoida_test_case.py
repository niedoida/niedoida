import subprocess
import unittest
import logging
import os
from cclib.parser import ccopen

class NiedoidaTestCase(unittest.TestCase):

    # the binary under test: run_tests.py sets it from its command line, and
    # CTest passes it in the NIEDOIDA environment variable
    NIEDOIDA = os.environ.get('NIEDOIDA', './niedoida')

    @classmethod
    def run_calculations(cls, fname):

        inp_fname = fname + '.inp'
        log_fname = fname + '.log'

        print('setting up ' +  cls.__name__)

        if 'NUMBER_OF_PROCESSORS' in os.environ:
            subprocess.check_call([cls.NIEDOIDA, '--no-cores=' + os.environ['NUMBER_OF_PROCESSORS'], inp_fname])
        else:
            subprocess.check_call([cls.NIEDOIDA, inp_fname])

        log = ccopen(log_fname)
        log.logger.setLevel(logging.WARNING)
        return log.parse()

    @staticmethod
    def read_excited_states(log_fname):
        """The excited states of an unrestricted reference (the "excited
        states" section of the niedoida log LOG_FNAME), which cclib does not
        read: a dict with the lists 'energies (eV)', 'S^2',
        'oscillator_strength', 'deexcitation weights' (td type rpa only)
        and 'symmetry' (one irrep label per state), and the number
        'ground state S^2'."""
        lines = open(log_fname).read().splitlines()
        result = {'symmetry': []}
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
            elif line.startswith('symmetry:'):
                result['symmetry'].append(line.split(':')[1].strip())
            else:
                key = line.split(':')[0]
                if key in ('energies (eV)', 'S^2', 'oscillator_strength',
                           'deexcitation weights'):
                    # "key: n, columns", then rows of indices and of values
                    n = int(line.split(':')[1].split(',')[0])
                    values, j = [], i + 2
                    while len(values) < n:
                        values += [float(x) for x in lines[j].split()]
                        j += 2
                    result[key] = values
        return result

    @staticmethod
    def read_geometry_steps(log_fname):
        """The steps of a geometry optimization in the niedoida log
        LOG_FNAME: a list of dicts with the 'energy' and the 'coordinates'
        and 'gradient' (lists of [x, y, z] rows, one per atom, in bohr and
        hartree/bohr, in the standard frame) of each step."""
        lines = open(log_fname).read().splitlines()

        def matrix(i):
            rows, j = [], i + 2
            while j < len(lines) and lines[j].strip():
                rows.append([float(x) for x in lines[j].split()[1:]])
                j += 1
            return rows

        steps = []
        for i, line in enumerate(lines):
            if line.startswith('geometry step:'):
                steps.append({})
            elif not steps:
                continue
            elif line.startswith('energy:') and 'energy' not in steps[-1]:
                steps[-1]['energy'] = float(line.split(':')[1])
            elif line.startswith('coordinates:') and \
                    'coordinates' not in steps[-1]:
                steps[-1]['coordinates'] = matrix(i)
            elif line.startswith('gradient:') and 'gradient' not in steps[-1]:
                steps[-1]['gradient'] = matrix(i)
        return steps
