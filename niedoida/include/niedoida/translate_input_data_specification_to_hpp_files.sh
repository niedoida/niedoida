#!/bin/bash

# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

# Regenerates input_data.hpp and input_data_fill_functions.hpp from
# input_data_specification.yaml.  Run it after changing the specification and
# commit the regenerated headers; the build does not run it.
#
# Needs Python 3 with PyYAML (pip install pyyaml).

set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
project_root_dir="$(cd "${script_dir}/../../.." && pwd)"
code_generator="${project_root_dir}/tools/yaml_inputter_code_generator_python3/yaml_inputter_code_generator.py"

python="${PYTHON:-python3}"

if ! "${python}" -c 'import yaml' 2> /dev/null; then
    echo "error: ${python} cannot import yaml; install PyYAML (pip install pyyaml)" >&2
    exit 1
fi

cd "${script_dir}"

# don't leave __pycache__ directories behind in the source tree
PYTHONDONTWRITEBYTECODE=1 "${python}" "${code_generator}" 'input_data_specification.yaml' -n 'niedoida' \
    -i '<optional>' '<vector>' '<string>' '<Eigen/Dense>' '<core_kit/periodic_table.hpp>' '<io_kit/logger.hpp>' \
    '<niedoida/theory.hpp>' \
    -c 'input_data.hpp' \
    -j '<niedoida/input_data_yaml_conversions.hpp>' -f 'input_data_fill_functions.hpp'
