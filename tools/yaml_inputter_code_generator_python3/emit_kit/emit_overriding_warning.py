# -*- coding: utf-8 -*-

import time

def emit_overriding_warning(s  : 'file'):
    print("/* This Source Code Form is subject to the terms of the Mozilla Public", file=s)
    print(" * License, v. 2.0. If a copy of the MPL was not distributed with this", file=s)
    print(" * file, You can obtain one at http://mozilla.org/MPL/2.0/. */", file=s)
    print("", file=s)
    print("/* Header file generated automatically by yaml-inputter-tk-code-generator.", file=s)
    print(" * The header content is based on the provided input-data-specification file.", file=s)
    print(" * File generation date: " + time.ctime(time.time()), file=s)
    print(" * WARNING: Do not modify this file!", file=s)
    print(" * (Regenerate it with translate_input_data_specification_to_hpp_files.sh\n *  after changing input_data_specification.yaml.)", file=s)
    print(" */", file=s)
    print("", file=s)
