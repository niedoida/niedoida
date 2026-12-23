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

3. Generate the code. The generated sources are kept in the repository, so that
   yacas is needed only here:

   ```bash
   cmake build/Release -DNIEDOIDA_GENERATE_XC_FUNCTIONALS=ON
   cmake --build build/Release --target xc_kit_update_sources
   ```

   This takes seconds per functional, and writes
   `xc_kit/src/<name>_functional.cpp`: the energy and its derivatives, up to
   the third for LDA and GGA and up to the second for meta-GGA.

4. Add it to a method in `xc_methods.cpp`, as above.

### Writing formulas

* Do not name a variable `gamma`: it is Euler's constant in yacas. The formulas
  use `sigma`.
* Prefer x2 = gamma/rho^(8/3) to its square root: the derivatives with respect
  to gamma are then finite where gamma is zero.
* Write 1 + c zeta as `XC'1pz(z, c)`, ln(1 + x) as `XC'Log1p(x)` and exp(x) - 1
  as `XC'Expm1(x)`. Formed by subtraction, they lose their digits at full
  polarization and at low densities.
* Write a quotient whose denominator is unbounded as `a * b^(-1)`: the third
  derivatives of `a/b` overflow.
* Write functions defined piecewise with `XC'Select(a, b, x, y)`, which is x
  where a >= b and y elsewhere.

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
* `check_full_polarization.cpp` checks that all of them are finite at any
  polarization, down to the lowest densities.

## What a functional can depend on

A new variable, such as the Laplacian of the density, is a member of
`XCVariables`, a set of derivatives in `xc_derivatives.def` and an argument in
`xc_generate.ys`. The code that integrates on the grid then has to supply it:
`gto_kit/src/xc_integral_engine.cpp` (energy, matrix and gradient),
`td_kit/src/xc_multi_kernel_generator.cpp` (kernel) and
`grid_kit/src/vxc0_adaptive_grid.cpp`.

Not available for meta-GGA functionals: the response of the
exchange-correlation matrix in the coupled-perturbed equations, and the
gradients of excited states, which need third derivatives. Both stop with an
error. Not available at all: range-separated exchange (CAM-B3LYP, HSE, the
omega-B97 family) and non-local correlation (VV10), which need integrals that
the program does not have.
