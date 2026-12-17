import unittest
from niedoida_test_case import NiedoidaTestCase


def read_td_blocks(fname):
    """The de-excitation weights |Y|^2 and the leading NTO contribution of
    each state, per singlet/triplet block of the niedoida log FNAME; cclib
    reads neither."""
    blocks = {}
    lines = open(fname).read().splitlines()
    block, nto = None, False
    for i, line in enumerate(lines):
        if line in ('begin singlet states', 'begin triplet states'):
            block = blocks.setdefault(line.split()[1], {'nto': []})
        elif line in ('end singlet states', 'end triplet states'):
            block = None
        elif block is None:
            continue
        elif line == 'begin NTO':
            nto = True
        elif line == 'end NTO':
            nto = False
        elif nto and line.startswith('state:'):
            block['nto'].append(None)
        elif nto and line.startswith('contribution:') and block['nto'][-1] is None:
            block['nto'][-1] = float(line.split(':')[1])
        elif line.startswith('deexcitation weights:'):
            n = int(line.split(':')[1].split(',')[0])
            values, j = [], i + 2
            while len(values) < n:
                values += [float(x) for x in lines[j].split()]
                j += 2
            block['deexcitation weights'] = values
    return blocks


# TDHF.  The excitation energies, oscillator strengths, de-excitation weights
# and NTO contributions agree with PySCF 2.15 (TDHF) within 0.1 cm-1, 1e-6,
# 1e-8 and 1e-7.
class NiedoidaSmokeCaseMethodsRpahf(NiedoidaTestCase):

    @classmethod
    def setUpClass(cls):
        cls.data = cls.run_calculations("smoke-methods-rpahf")
        cls.blocks = read_td_blocks("smoke-methods-rpahf.log")

    def test_energy(self):
        self.assertAlmostEqual(self.data.scfenergies[0], -2067.514252572821, 3)

    def test_excitation_energies(self):
        expected = [64059.0,
                    72478.2,
                    76782.6,
                    81105.7,
                    87063.9,
                    88592.2,
                    93935.5,
                    104501.4,
                    109384.2,
                    117680.5]
        self.assertEqual(len(self.data.etenergies), len(expected))
        for x, y in zip(self.data.etenergies, expected):
            self.assertAlmostEqual(x, y, 0)

    def test_oscillator_strengths(self):
        expected = [0.0,
                    0.01211,
                    0.0,
                    0.0,
                    0.0,
                    0.0,
                    0.11963,
                    0.0,
                    0.05428,
                    0.50823]
        self.assertEqual(len(self.data.etoscs), len(expected))
        for x, y in zip(self.data.etoscs, expected):
            self.assertAlmostEqual(x, y, 4)

    def test_deexcitation_weights(self):
        # |Y|^2 of each state, with X^T X - Y^T Y = 1
        expected = {'singlet': [0.001840, 0.001849, 0.002283, 0.002717, 0.001293],
                    'triplet': [0.003564, 0.017096, 0.003212, 0.017835, 0.002908]}
        for multiplicity, values in expected.items():
            got = self.blocks[multiplicity]['deexcitation weights']
            self.assertEqual(len(got), len(values))
            for x, y in zip(got, values):
                self.assertAlmostEqual(x, y, 5)

    def test_nto_contributions(self):
        # the leading NTO pair of each singlet, from the transition density
        # X + Y normalized to 1
        expected = [0.999231, 0.998952, 0.960685, 0.899789, 0.885559]
        got = self.blocks['singlet']['nto']
        self.assertEqual(len(got), len(expected))
        for x, y in zip(got, expected):
            self.assertAlmostEqual(x, y, 5)


if __name__ == '__main__':
    unittest.main()
