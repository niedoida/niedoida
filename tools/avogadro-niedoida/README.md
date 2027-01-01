# niedoida in Avogadro 2

A plugin of [Avogadro 2](https://avogadro.cc) (2.1 or newer) for
[niedoida](https://www.niedoida.org). It adds

* **Input > niedoida...**, which makes a niedoida input of the molecule on the
  screen,
* a reader of niedoida logs, which **File > Open...** then uses: the geometry,
  all the steps of a geometry optimization, the energies, the atomic charges,
  the dipole moment and the spectrum of the excited states.

The orbitals are in the Molden file which niedoida writes next to the log;
Avogadro reads it without the plugin.

## Installation

The plugin needs Python 3.11 or newer, or [pixi](https://pixi.sh), which
Avogadro can use to get one, and nothing else. In Avogadro choose **Extensions >
Manage Plugins... > Install from Directory...** and select this directory. Keep
it: Avogadro links to it, and puts the plugin's Python environment into it.

The chapter *Avogadro* of niedoida's manual (`docs/user/avogadro.rst`) tells how
to use the plugin.

## Development

Avogadro runs `avogadro-niedoida <identifier>` with the identifiers of
`pyproject.toml`, and exchanges JSON with it, as its
[documentation](https://avogadro.cc/develop/plugins/) describes:

* `generator.py` makes the input of the options in `options.toml`. `methods.py`
  says what it has to know about the functionals and the basis sets of niedoida;
  a new one is added there and to `options.toml`.
* `reader.py` makes a [CJSON](https://github.com/OpenChemistry/chemicaljson)
  molecule of the log.

The tests need only Python. With the path to niedoida in the environment
variable `NIEDOIDA` they also run it on inputs of the generator and read its
logs; the tests of niedoida (`ctest`) do that.

    python -m unittest discover -s tests

To see what the plugin does:

    echo '{"operation": "read", "filename": "water.log"}' |
        PYTHONPATH=src python -c 'import avogadro_niedoida; avogadro_niedoida.main()' niedoida-log --read
