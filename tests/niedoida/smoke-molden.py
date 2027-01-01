import unittest

import numpy as np
from cclib.parser import utils

from niedoida_test_case import NiedoidaTestCase


class Molden:
    """The basis functions and the orbitals of the Molden file FNAME."""

    # x^i y^j z^k in the functions of a shell, in the order of the format; the
    # radial part is normalized for x^l
    ANGULAR = {
        's': [{(0, 0, 0): 1}],
        'p': [{(1, 0, 0): 1}, {(0, 1, 0): 1}, {(0, 0, 1): 1}],
        'd': [{(0, 0, 2): 1, (2, 0, 0): -0.5, (0, 2, 0): -0.5},
              {(1, 0, 1): 3 ** 0.5},
              {(0, 1, 1): 3 ** 0.5},
              {(2, 0, 0): 0.75 ** 0.5, (0, 2, 0): -0.75 ** 0.5},
              {(1, 1, 0): 3 ** 0.5}],
    }

    def __init__(self, fname):
        sections = {}
        with open(fname) as f:
            for line in f:
                if line.startswith('['):
                    lines = sections.setdefault(line[1:line.index(']')], [])
                elif line.strip():
                    lines.append(line.split())

        with open(fname) as f:
            self.header = [next(f).rstrip('\n') for _ in range(2)]

        self.keywords = sections.keys()

        coords = [np.array(line[3:], float) for line in sections['Atoms']]

        self.functions = []
        lines = iter(sections['GTO'])
        for line in lines:
            if line[0].isdigit():
                center = coords[int(line[0]) - 1]
                continue
            shell, no_primitives = line[0], int(line[1])
            exps, coeffs = np.array(
                [next(lines) for _ in range(no_primitives)], float).T
            for angular in self.ANGULAR[shell]:
                self.functions.append((center, exps, coeffs, angular))

        self.energies = {'Alpha': [], 'Beta': []}
        self.occupations = {'Alpha': [], 'Beta': []}
        self.coefficients = {'Alpha': [], 'Beta': []}
        for line in sections['MO']:
            key, _, value = ' '.join(line).partition('= ')
            if key == 'Ene':
                energy = float(value)
            elif key == 'Spin':
                spin = value
                self.energies[spin].append(energy)
                self.coefficients[spin].append([])
            elif key == 'Occup':
                self.occupations[spin].append(float(value))
            elif key != 'Sym':  # the number of a function and its coefficient
                self.coefficients[spin][-1].append(float(line[1]))

    @staticmethod
    def overlap(f, g):
        (A, a, c, f_angular), (B, b, d, g_angular) = f, g
        a, b = a[:, None], b[None, :]
        p = a + b

        # normalization constants of x^l exp(-a r^2)
        def norm(a, angular):
            l = sum(next(iter(angular)))
            return ((2 * a / np.pi) ** 0.75 * (4 * a) ** (l / 2)
                    / [1, 1, 3 ** 0.5][l])

        # Gauss-Hermite quadrature, exact for these powers
        t, w = np.polynomial.hermite.hermgauss(4)

        def integral(x, i, j):
            r = (a * A[x] + b * B[x])[..., None] / p[..., None]
            r = r + t / np.sqrt(p)[..., None]
            return (np.exp(-a * b / p * (A[x] - B[x]) ** 2) / np.sqrt(p)
                    * ((r - A[x]) ** i * (r - B[x]) ** j @ w))

        primitives = sum(
            u * v * integral(0, i[0], j[0]) * integral(1, i[1], j[1])
            * integral(2, i[2], j[2])
            for i, u in f_angular.items() for j, v in g_angular.items())
        return c @ (norm(a, f_angular) * norm(b, g_angular) * primitives) @ d

    def overlap_matrix(self):
        return np.array([[self.overlap(f, g) for g in self.functions]
                         for f in self.functions])


# The Molden file of water. With cc-pVDZ, whose shells are generally
# contracted, it had no orbitals, and the basis set was written with shells
# that the format does not have.
class NiedoidaSmokeCaseMolden(NiedoidaTestCase):

    NAME = "smoke-molden"

    @classmethod
    def setUpClass(cls):
        cls.data = {"": cls.run_calculations(cls.NAME)}
        for suffix, old, new in (
                ("uhf", "method: rhf", "method: uhf\nmultiplicity: 3"),
                ("rohf", "method: rhf", "method: rohf\nmultiplicity: 3"),
                # contractions that are not normalized
                ("def2-svp", "cc-pvdz", "def2-svp"),
                # sp shells
                ("6-31gss", "cc-pvdz", "6-31g**")):
            cls.data["-" + suffix] = cls.run_variant(
                cls.NAME, suffix, old, new)
        cls.molden = {suffix: Molden(cls.NAME + suffix + ".molden")
                      for suffix in cls.data}

    def check_orbitals(self, suffix, spins):
        """Compares the orbitals with SPINS, the occupation numbers of the
        occupied ones by spin, and their energies with those of the log."""
        molden = self.molden[suffix]
        no_functions = 24
        self.assertEqual(len(molden.functions), no_functions)
        for spin in ('Alpha', 'Beta'):
            no_orbitals = no_functions if spin in spins else 0
            self.assertEqual(len(molden.energies[spin]), no_orbitals)
            self.assertEqual(
                [len(c) for c in molden.coefficients[spin]],
                [no_functions] * no_orbitals)
        for spin, energies_ev in zip(spins, self.data[suffix].moenergies):
            occupations = spins[spin]
            self.assertEqual(
                molden.occupations[spin],
                occupations + [0] * (no_functions - len(occupations)))
            np.testing.assert_allclose(
                molden.energies[spin],
                energies_ev / utils.convertor(1, 'hartree', 'eV'),
                rtol=0, atol=1e-5)

    def test_rhf(self):
        self.check_orbitals("", {'Alpha': [2] * 5})
        self.check_orbitals("-def2-svp", {'Alpha': [2] * 5})
        self.check_orbitals("-6-31gss", {'Alpha': [2] * 5})

    def test_uhf(self):
        self.check_orbitals("-uhf", {'Alpha': [1] * 6, 'Beta': [1] * 4})

    def test_rohf(self):
        self.check_orbitals("-rohf", {'Alpha': [2] * 4 + [1] * 2})

    # What Avogadro 2 needs: the unit in capitals, without which it takes
    # angstroms, [5D7F] and not [5D], with which it has 10 f functions, and no
    # primitives with the coefficient 0, since it takes the extent of a
    # contraction from the first one.
    def test_avogadro(self):
        for suffix, molden in self.molden.items():
            self.assertEqual(
                molden.header, ["[Molden Format]", "[Atoms] AU"], suffix)
            self.assertIn("5D7F", molden.keywords, suffix)
            for _, _, coeffs, _ in molden.functions:
                self.assertTrue(np.all(coeffs != 0), suffix)

    # The orbitals are orthonormal only if their coefficients match the basis
    # functions of the file, in the order and in the normalization.
    def test_orthonormal(self):
        for suffix, molden in self.molden.items():
            S = molden.overlap_matrix()
            np.testing.assert_allclose(
                S.diagonal(), 1, rtol=0, atol=1e-8, err_msg=suffix)
            for coefficients in filter(None, molden.coefficients.values()):
                C = np.array(coefficients).T
                np.testing.assert_allclose(
                    C.T @ S @ C, np.eye(C.shape[1]), rtol=0, atol=1e-6,
                    err_msg=suffix)


if __name__ == '__main__':
    unittest.main()
