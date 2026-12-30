# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""What the generator has to know about the methods and the basis sets.

The methods are those of xc_kit/src/xc_methods.cpp and the basis sets those of
docs/user/basis.rst.  The tests compare the tables below with these files.
"""

from dataclasses import dataclass


@dataclass(frozen=True)
class Method:
    """An option of the list "Theory"."""

    d3: bool = False  # has parameters of the D3 dispersion correction
    meta: bool = False  # depends on the kinetic energy density
    vv10: bool = False  # has the non-local correlation VV10
    mp2: bool = False  # a double hybrid
    # Hartree-Fock, and the section of the input that adds the correlation;
    # the theory of a functional is the name of the option in lower case
    hf: bool = False
    correlation: tuple | None = None


# in the order of the list
METHODS = {
    "HF": Method(hf=True, d3=True),
    "MP2": Method(hf=True, correlation=("moller_plesset", "order", 2)),
    "CCSD": Method(hf=True, correlation=("coupled_cluster", "method", "ccsd")),
    "CCSD(T)": Method(hf=True, correlation=("coupled_cluster", "method", "ccsd(t)")),
    "SVWN": Method(),
    "PBE": Method(d3=True),
    "BLYP": Method(d3=True),
    "BP86": Method(d3=True),
    "revPBE": Method(d3=True),
    "B97-D": Method(d3=True),
    "TPSS": Method(d3=True, meta=True),
    "r2SCAN": Method(meta=True),
    "M06-L": Method(d3=True, meta=True),
    "B97M-V": Method(meta=True, vv10=True),
    "B3LYP": Method(d3=True),
    "PBE0": Method(d3=True),
    "BHandHLYP": Method(d3=True),
    "PW6B95": Method(d3=True, meta=True),
    "M06": Method(d3=True, meta=True),
    "M06-2X": Method(d3=True, meta=True),
    "r2SCAN0": Method(meta=True),
    "CAM-B3LYP": Method(d3=True),
    "LC-BLYP": Method(),
    "HSE06": Method(d3=True),
    "wB97X": Method(),
    "wB97X-D3": Method(d3=True),
    "wB97X-V": Method(vv10=True),
    "wB97M-V": Method(meta=True, vv10=True),
    "B2PLYP": Method(d3=True, mp2=True),
    "B2GP-PLYP": Method(d3=True, mp2=True),
}

# The functionals fitted together with the D3 correction, which niedoida does
# not turn on by itself.
MADE_FOR_D3 = ("B97-D", "wB97X-D3")


@dataclass(frozen=True)
class BasisSet:
    """A basis set of niedoida.  Its name in the input is that of the option in
    lower case."""

    elements: str
    # those with f or higher functions, for which there are no forces
    f_functions: str = ""


# in the order of the option "Basis"
BASIS_SETS = {
    "def2-SVP": BasisSet("H-Kr", "Sc-Zn"),
    "def2-SVPD": BasisSet("H-Kr", "Sc-Zn"),
    "def2-TZVP": BasisSet("H-Kr", "B-Ne, Al-Ar, Sc-Kr"),
    "def2-TZVPD": BasisSet("H-Kr", "B-Ne, Al-Ar, Sc-Kr"),
    "def2-TZVPP": BasisSet("H-Kr", "B-Ne, Al-Ar, Sc-Kr"),
    "def2-TZVPPD": BasisSet("H-Kr", "B-Ne, Al-Ar, Sc-Kr"),
    "def2-QZVP": BasisSet("H-Kr", "H-Kr"),
    "def2-QZVPD": BasisSet("H-Kr", "H-Kr"),
    "def2-QZVPP": BasisSet("H-Kr", "H-Kr"),
    "def2-QZVPPD": BasisSet("H-Kr", "H-Kr"),
    "cc-pVDZ": BasisSet("H-Ar, Ca-Kr", "Sc-Zn"),
    "cc-pVTZ": BasisSet("H-Ar, Ca-Kr", "Li-Ar, Ca-Kr"),
    "cc-pVQZ": BasisSet("H-Ar, Ca, Ga-Kr", "H-Ar, Ca, Ga-Kr"),
    "aug-cc-pVDZ": BasisSet("H-Ar, Sc-Kr", "Sc-Zn"),
    "aug-cc-pVTZ": BasisSet("H-Ar, Sc-Kr", "Li-Ar, Sc-Kr"),
    "aug-cc-pVQZ": BasisSet("H-Ar, Ga-Kr", "H-Ar, Ga-Kr"),
    "STO-3G": BasisSet("H-I"),
    "3-21G": BasisSet("H-Cs"),
    "6-31G": BasisSet("H-Zn"),
    "6-31G*": BasisSet("H-Zn", "Sc-Zn"),
    "6-31G**": BasisSet("H-Zn", "Sc-Zn"),
    "6-31+G*": BasisSet("H-Ca"),
    "6-31++G**": BasisSet("H, Li-Ca"),
    "6-311G": BasisSet("H-Ca, Ga-Kr, I"),
    "6-311G*": BasisSet("H-Ca, Ga-Kr, I"),
    "6-311G**": BasisSet("H-Ca, Ga-Kr, I"),
    "6-311+G*": BasisSet("H-Ca"),
    "6-311++G**": BasisSet("H, Li-Ca"),
    "6-311++G(2d,2p)": BasisSet("H, Li-Ca"),
    "6-311++G(3df,3pd)": BasisSet("H, Li-Ar", "Li-Ar"),
}
