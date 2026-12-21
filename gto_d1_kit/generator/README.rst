The generator of gto_d1_kit
===========================

The sources in ``../src/*.ey.cpp`` are generated: every function in them is
the output of the yacas scripts in this directory.  Do not edit them: change
the scripts or the templates and regenerate them.

Regenerating
------------

::

    generator/generate.py [-j N] [--yacas YACAS] [TEMPLATE...]

runs ``yacas -pc --patchload`` on each template in ``templates/`` (all of
them, or the ones named, e.g. ``d_overlap``) and splits its output into one
file per function in ``src/`` with ``split.py``: the n-th function of
``NAME.ey`` goes to ``src/NAMEn.ey.cpp``, formatted with the repository's
``.clang-format``.  It warns about files missing from ``CMakeLists.txt`` and
about files no longer generated.

It needs yacas 1.8 and clang-format.  The large classes take long: with
yacas 1.8.0 ``d_ee_ddds_A`` takes 21 minutes, and the largest classes hours.
``--out DIR`` keeps the raw output of yacas; ``--from DIR`` splits such output
made elsewhere, e.g. by batch jobs, without running yacas.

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

Changes since 2016:

* ``CSE`` of ``cse.ys`` is ``D1'CSE``: yacas 1.8 has a protected ``CSE`` of
  its own.
* (ss|ss) gets no empty ``_ints`` function (the 2018 kit had it removed by
  hand), and ``Shells`` has h shells.
* The rows m = -1, 2 and 3 of the f block of ``CartesianToSphericalMatrix``
  were wrong, and with them the derivatives of the overlap and
  kinetic-energy integrals over f functions.
