# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Runs the plugin as Avogadro does."""

import json
import os
import subprocess
import sys
import tomllib
from pathlib import Path

PLUGIN = Path(__file__).resolve().parents[1]
NIEDOIDA_ROOT = PLUGIN.parents[1]

sys.path.insert(0, str(PLUGIN / "src"))

WATER = {
    "atoms": {
        "elements": {"number": [8, 1, 1]},
        "coords": {"3d": [0, 0, 0.1068, 0, 0.7852, -0.4273, 0, -0.7852, -0.4273]},
    }
}


def run_plugin(data, *arguments):
    """The answer of the plugin to DATA, or None and the message if it fails."""
    process = subprocess.run(
        [sys.executable, "-c", "import avogadro_niedoida as p; p.main()", *arguments],
        input=json.dumps(data), capture_output=True, encoding="utf-8",
        env=os.environ | {"PYTHONPATH": str(PLUGIN / "src")})
    if process.returncode:
        return None, process.stderr
    return json.loads(process.stdout), process.stderr


def default_options(whole=False):
    """The defaults of the options, or with WHOLE their complete descriptions."""
    with open(PLUGIN / "src/avogadro_niedoida/options.toml", "rb") as file:
        options = {
            name: option for name, option in tomllib.load(file).items()
            if isinstance(option, dict)}
    if whole:
        return options
    return {
        name: option["values"][option["default"]] if "values" in option
        else option["default"]
        for name, option in options.items()}


def generate(cjson, **options):
    """The input for the molecule CJSON with the default options but OPTIONS,
    and the warnings."""
    from avogadro_niedoida.generator import generate_input

    result = generate_input(default_options() | options, cjson)
    return result["files"][0]["contents"], result["warnings"]


def read_log(path):
    result, message = run_plugin(
        {"operation": "read", "filename": str(path)},
        "niedoida-log", "--read", "--lang", "en")
    if result is None:
        raise ValueError(message)
    return result
