The generator of gto_d1_kit
===========================

The sources in ``../src/*.ey.cpp`` are generated: every function in them is
the output of the yacas scripts in this directory.

History
-------

* Ewa Czajkowska wrote the scripts for the derivatives in 2014 and 2015: the
  recurrences for the first derivatives of the overlap, kinetic-energy,
  nuclear-attraction and electron-repulsion integrals over Cartesian
  Gaussians (``*_gradient*.ys``, ``two_electrons_coulomb_gradient*.ys``) and
  the scripts that emit them as C++ (``emit_*.ys``).  They build on
  niedoida's shared yacas scripts, such as ``cpp_form.ys``, ``cse.ys``,
  ``overlap.ys``, ``kinetic.ys`` and ``ne_coulomb.ys``, copied here too.
* In 2016 Michał Glanowski adapted the scripts to write into plain arrays and
  to skip unused declarations (``look_for_variable_in_result.ys``), added
  the templates in ``templates/`` (one per class of integrals and
  differentiated centre, each with the hand-written function that maps the
  other orders of the shells onto the generated ones), and generated the kit
  with ``yacas -pc --patchload``.
* For the public release in 2018 the output was split into one function per
  file and formatted with clang-format.

The scripts and templates are here as they were in 2016.
