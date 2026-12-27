/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <io_kit/log.hpp>
#include <sstream>
#include <stdexcept>
#include <yaml-cpp/yaml.h>

#include <niedoida/input_data_fill_functions.hpp>
#include <niedoida/parse_input.hpp>
#include <yaml_inputter/templated_filler.hpp>

namespace {
    // td: dress_davidson_threshold used to set the threshold of the Davidson
    // diagonalization; it is now spelled diagonalization_threshold, and the
    // old spelling keeps working
    void rename_deprecated_td_keys(YAML::Node& root)
    {
        if (!root.IsMap() || !root["td"] || !root["td"].IsMap())
            return;

        YAML::Node td = root["td"];

        if (!td["dress_davidson_threshold"])
            return;

        if (td["diagonalization_threshold"])
            throw std::runtime_error(
                "td: give either diagonalization_threshold or its deprecated "
                "spelling dress_davidson_threshold, not both");

        td["diagonalization_threshold"] =
            YAML::Clone(td["dress_davidson_threshold"]);
        td.remove("dress_davidson_threshold");

        niedoida::io::Log::instance().write(
            niedoida::io::Logger::TERSE,
            "warning",
            "td: dress_davidson_threshold is deprecated, use "
            "diagonalization_threshold");
    }

    // td: dress_double is a list of double excitations, but one of them can
    // be given alone, without the outer brackets
    void complete_dress_double(YAML::Node& root)
    {
        if (!root.IsMap() || !root["td"] || !root["td"].IsMap())
            return;

        YAML::Node td = root["td"];
        const YAML::Node d = td["dress_double"];

        if (!d || !d.IsSequence() || d.size() == 0 || !d[0].IsScalar())
            return;

        YAML::Node list(YAML::NodeType::Sequence);
        list.push_back(YAML::Clone(d));
        td["dress_double"] = list;
    }
}

namespace niedoida {

    InputData parse_input(std::istream& is)
    {

        io::Log::Section section("input");

        std::ostringstream filler_log_stream;
        YAML::Node root = YAML::Load(is);
        rename_deprecated_td_keys(root);
        complete_dress_double(root);
        yaml_inputter::Filler filler(root, filler_log_stream);

        InputData id;
        niedoida::fill(id, filler);

        if (!id.scf_params.shift_2)
            id.scf_params.shift_2 = id.scf_params.shift_1;

        if (id.td_params.no_roots < id.td_params.no_states)
            id.td_params.no_roots = 2 * id.td_params.no_states;

        if (id.td_params.dress_no_iterations > 0 &&
            id.td_params.dress_no_davidson_iterations < 1)
            id.td_params.dress_no_davidson_iterations =
                id.td_params.no_iterations;

        return id;

    } // end of InputData parse_input(std::istream& is)

} // end of namespace niedoida
