# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

"""Avogadro 2 plugin for niedoida.

Avogadro runs ``avogadro-niedoida <identifier> [--read] [--debug] --lang <xx>``
with the identifier of a feature declared in pyproject.toml.  The data come on
the standard input and the results go to the standard output, both as JSON.
"""

import argparse
import json
import sys


def main():
    parser = argparse.ArgumentParser(prog="avogadro-niedoida")
    parser.add_argument("feature", choices=["niedoida-input", "niedoida-log"])
    parser.add_argument("--read", action="store_true")
    parser.add_argument("--debug", action="store_true")
    parser.add_argument("--lang", nargs="?", default="en")
    args = parser.parse_args()

    # Avogadro writes and reads UTF-8 on every system.
    sys.stdin.reconfigure(encoding="utf-8")
    sys.stdout.reconfigure(encoding="utf-8")

    data = json.load(sys.stdin)

    if args.feature == "niedoida-input":
        from .generator import generate_input

        result = generate_input(data["options"], data.get("cjson") or {})
        if args.debug:
            result["files"].append(
                {"filename": "debug_info", "contents": json.dumps(data, indent=2)}
            )
    else:
        from .reader import LogError, read_log

        try:
            with open(data["filename"], encoding="utf-8", errors="replace") as log:
                result = read_log(log)
        except (OSError, LogError) as error:
            sys.exit(f"{data['filename']}: {error}")

    json.dump(result, sys.stdout, ensure_ascii=False)
