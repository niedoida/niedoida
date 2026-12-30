# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""The symbols of the elements."""

SYMBOLS = (
    # the dummy atom of Avogadro has the atomic number 0
    "Xx "
    "H He "
    "Li Be B C N O F Ne "
    "Na Mg Al Si P S Cl Ar "
    "K Ca Sc Ti V Cr Mn Fe Co Ni Cu Zn Ga Ge As Se Br Kr "
    "Rb Sr Y Zr Nb Mo Tc Ru Rh Pd Ag Cd In Sn Sb Te I Xe "
    "Cs Ba La Ce Pr Nd Pm Sm Eu Gd Tb Dy Ho Er Tm Yb Lu "
    "Hf Ta W Re Os Ir Pt Au Hg Tl Pb Bi Po At Rn "
    "Fr Ra Ac Th Pa U Np Pu Am Cm Bk Cf Es Fm Md No Lr "
    "Rf Db Sg Bh Hs Mt Ds Rg Cn Nh Fl Mc Lv Ts Og"
).split()

ATOMIC_NUMBERS = {symbol.upper(): z for z, symbol in enumerate(SYMBOLS)}


def in_ranges(z, ranges):
    """Is the element z in ranges, such as "H, Li-Ca"?"""
    for part in ranges.split(","):
        first, _, last = part.strip().partition("-")
        if first and (
            ATOMIC_NUMBERS[first.upper()] <= z <= ATOMIC_NUMBERS[(last or first).upper()]
        ):
            return True
    return False
