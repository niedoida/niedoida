# Exchange-correlation functionals

A functional the user can choose is a line in a list, and so is each of the
pieces it is made of:

* `xc_kit/include/xc_kit/xc_functionals.def` lists the **functionals** the
  program evaluates (`pbe_x`, `lyp_c`, `m06_2x_x`, ...): the family, the name,
  the yacas formula and the libxc functional equal to it. The header, the
  build, the libxc back end and the tests all read this list.
* `xc_kit/src/xc_methods.cpp` lists the **methods**, the values of `theory` in
  the input: a linear combination of functionals, the fractions of exact
  exchange and of MP2 correlation, and the D3 parameters.

The rest of the program gets an `xc::XCFunctional` and asks it only
`needs_gradient()` and `needs_tau()`. Nothing outside `xc_kit` depends on which
functional it is.

## Adding a method made of existing functionals

Add a line to the list in `xc_methods.cpp`:

```cpp
// name, name in the output, functional, fraction of the exact exchange,
// fraction of the MP2 correlation, D3 {rs6, s8, s6, rs8}
{"tpssh", "TPSSh", 0.90 * tpss_x + tpss_c, 0.10, 0, D3{1.223, 1.219}},
```

It is then a value of `theory`, whatever the case and the punctuation it is
written with. Leave D3 out when no parameters with zero damping have been
published for the functional: asking for the correction is then an error.

A range-separated hybrid has two more numbers at the end of its line, the
fraction of the exact exchange it adds at long range, and omega:

```cpp
// 19% of the exact exchange at short range and 19% + 46% at long range
{"cam-b3lyp", "CAM-B3LYP",
 0.35 * becke88_x + 0.46 * becke88_sr033_x + 0.19 * vwn_c + 0.81 * lyp_c,
 0.19, 0, D3{1.378, 1.217}, {0.46, 0.33}},
```

Its exact exchange is that of electrons that repel each other with
(0.19 + 0.46 erf(omega r)) / r. The program makes a `core::TwoElectronOperator`
of the three numbers, which the generators of the exchange matrices, the
gradients and the TDA and RPA equations take. A screened hybrid such as HSE06
has a negative fraction at long range, which takes away that at short range.

A method with the non-local correlation VV10 has its parameters b and C after
these; one without range separation has `{}` in place of the two numbers:

```cpp
{"b97m-v", "B97M-V", b97m_v_xc, 0, 0, std::nullopt, {}, VV10Parameters{6.0, 0.01}},
```

VV10 is not a functional of the list below: it is a double integral over the
grid, which `gto_kit/src/vv10_integral_engine.cpp` evaluates (see the last
section).

Describe the method in `docs/user/keywords.rst`, and add a reference value for
the test (below).

## Adding a functional

1. Write its energy density, per volume, in a file of `xc_kit/functionals/`,
   and name the file in `xc_kit/xc.ys` if it is new. The arguments are

   | family | arguments |
   | ------ | --------- |
   | `LDA`  | `rhoa, rhob` |
   | `GGA`  | `rhoa, rhob, gammaaa, gammaab, gammabb` |
   | `MGGA` | `rhoa, rhob, gammaaa, gammaab, gammabb, taua, taub` |

   with tau the kinetic energy density with the factor 1/2. For most exchange
   functionals only the enhancement factor has to be written:

   ```
   XC'XOPTX'F(x2) := 1.05151 + N(1.43169 / (3/2 * (3 / (4 * Pi))^(1/3))) * XC'u(0.006, x2)^2;

   XC'XOPTX(rhoa, rhob, gammaaa, gammaab, gammabb) :=
       XC'X'GGA("XC'XOPTX'F", rhoa, rhob, gammaaa, gammabb);
   ```

   `functionals/common.ys` has the common parts: the exchange of a
   spin-polarized density, PW92 correlation and its spin-resolved parts, power
   series, functions defined piecewise.

2. Add the line to `xc_functionals.def`:

   ```cpp
   XC_FUNCTIONAL(GGA, optx_x, "XC'XOPTX", XC_GGA_X_OPTX)
   ```

   The line of a functional with short-range exchange ends with its omega, which
   the formula takes as its first argument, before `rhoa`:

   ```cpp
   XC_SHORT_RANGE_FUNCTIONAL(GGA, becke88_sr033_x, "XC'XBecke88'SR", XC_GGA_X_ITYH, 0.33)
   ```

   `functionals/short_range.ys` has the formulas. Another omega is another line,
   so it takes no new formula.

3. Generate the code. The generated sources are kept in the repository, so that
   yacas is needed only here:

   ```bash
   cmake build/Release -DNIEDOIDA_GENERATE_XC_FUNCTIONALS=ON
   cmake --build build/Release --target xc_kit_update_sources
   ```

   This takes seconds per functional, and writes
   `xc_kit/src/<name>_functional.cpp`: the energy and its derivatives, up to
   the third for LDA and GGA and up to the second for meta-GGA. It needs yacas
   26.12 or later, whose expression graphs, code writer and `CppForm` the scripts
   use (see "Code generation" in the reference manual of yacas).

4. Add it to a method in `xc_methods.cpp`, as above.

### Writing formulas

* Prefer x2 = gamma/rho^(8/3) to its square root: the derivatives with respect
  to gamma are then finite where gamma is zero.
* Write 1 + c zeta as `XC'1pz(z, c)`, ln(1 + x) as `XC'Log1p(x)` and exp(x) - 1
  as `XC'Expm1(x)`. Formed by subtraction, they lose their digits at full
  polarization and at low densities.
* Write a quotient whose denominator is unbounded as `a * b^(-1)`: the third
  derivatives of `a/b` overflow.
* Write a quotient that approaches a constant where a variable grows with that
  variable in the denominator only: (t0 - t)/(t0 + t) as
  `2 * t0 * (t0 + t)^(-1) - 1`. Its derivatives are otherwise differences of
  terms that nearly cancel. Where no such form exists, leave the function
  unevaluated and give yacas its derivatives, as `XC'B97M'wab` does.
* Write functions defined piecewise with `XC'Select(a, b, x, y)`, which is x
  where a >= b and y elsewhere: the `Conditional` of yacas, differentiated branch
  by branch.
* Write `Sqrt(x)`, not `x^(1./2.)`: yacas joins a power of a power into one, and
  the C++ code then calls `std::pow`, which is much slower than `std::sqrt`.
* Write constants with as many digits as are known. The scripts work with 20
  digits, so those computed from them are right to the last bit of a double.
* A function that yacas cannot write without cancellation can be left to C++:
  declare it in `src/xc_special_functions.hpp`, give yacas its derivative (a rule
  of `Deriv`, as in `functionals/short_range.ys`) and its name in C++ (a rule of
  `CppForm` in `xc_generate.ys`). The derivatives of the attenuation of the
  uniform electron gas, and of the moments of the exchange hole of omega-PBEh, are
  these functions again, of a higher order.

`xc_kit` is compiled without `-ffast-math`, on which these depend.

## Tests

`xc_kit_test` goes through the lists, so a new functional is tested without a
new test:

* `check_reference.cpp` compares the energy densities with those of libxc, kept
  in `reference_data.inc`. It fails for a functional that has no reference
  value. The methods compared are those in the table of
  `generate_reference.cpp`, which names the functionals of libxc each is the
  sum of; add the new one there, unless libxc does not have it. To make the
  values, configure a build with `-DNIEDOIDA_USE_LIBXC=ON` and run

  ```bash
  cmake --build build/libxc --target xc_kit_generate_reference
  build/libxc/xc_kit/test/xc_kit_generate_reference > xc_kit/test/src/reference_data.inc
  ```
* `check_derivatives.cpp` compares the derivatives with finite differences.
* `check_special_functions.cpp` compares the functions of
  `xc_special_functions.cpp` with values computed with 60 digits.
* `check_full_polarization.cpp` checks that all of them are finite at any
  polarization, down to the lowest densities.

## What a functional can depend on

A new variable, such as the Laplacian of the density, is a member of
`XCVariables`, a set of derivatives in `xc_derivatives.def` and an argument in
`xc_generate.ys`. The code that integrates on the grid then has to supply it:
`gto_kit/src/xc_integral_engine.cpp` (energy, matrix and gradient),
`td_kit/src/xc_multi_kernel_generator.cpp` (kernel) and
`grid_kit/src/vxc0_adaptive_grid.cpp`.

The coupled-perturbed equations of the polarizabilities (`cphf_kit`) take the
fraction of the exact exchange and the kernel from
`niedoida/src/do_el_stat_prop.cpp`, as a `cphf::TwoElectronResponse`. The kernel
is that of `td_kit`, with the perturbation `GROUND_STATE` or
`GROUND_STATE_SPIN_RESOLVED`: the derivative of the potential of the SCF, without
the changes for low densities that the excitation energies need.

Not available for meta-GGA functionals: these polarizabilities, and the
gradients of excited states, which need third derivatives. Both stop with an
error. The coupled-perturbed equations have no range-separated exchange either,
and `check_input.cpp` refuses polarizabilities with these hybrids.

## Non-local correlation

`grid::VV10` (`grid_kit/src/vv10.cpp`) takes the density and |grad rho|^2 at the
points of a grid and gives, for every point, the energy density and the
derivatives of the energy with respect to rho, |grad rho|^2, the weight and the
coordinates of the point. `gto::VV10IntegralEngine` is an `XCIntegralEngine`
that uses these in place of the derivatives of a functional: first it computes
the density at all points, then the sums over the pairs of points, and then the
matrix or the gradient as with a GGA. It has its own, coarser, grid, and
is a part of the engine of the functional, which adds its energy, matrix and
gradient to its own.

* VV10 depends on the density of all electrons, so the closed-shell code serves
  open shells as well, with the mean of the two density matrices.
* The time of the sums grows with the square of the number of points. The points
  with a density below 1e-8 are left out; the others are divided between the
  threads and the MPI processes. With symmetry the outer sum takes only the
  unique points of the grid (see [scf-symmetry.md](scf-symmetry.md#vv10)).
* The gradient has, besides the terms of a GGA, one of the kernel: the distances
  between the points change when the points move with their atoms. The
  derivative of the energy with respect to a weight is rho (beta + F), not the
  energy density rho (beta + F / 2), as each point is in both sums.
* The second derivatives are not there: the TDA and RPA equations leave the
  kernel of VV10 out, as PySCF does by default, and `check_input.cpp` warns about it.
  It refuses what would need the derivative of the matrix or of these equations:
  geometry optimization of excited states and polarizabilities.

`core_kit/test/src/vv10_test.cpp` compares the kernel with that of PySCF and
that of unique points with that of all of them, and
`xc_gradient_test.cpp` the matrix and the gradient with finite differences.
