/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CONFIG_HPP
#define NIEDOIDA_CONFIG_HPP

#include <filesystem>
#include <map>
#include <string>


namespace niedoida {

    struct ConfigData;
    
    class Config {
    public:
        Config(const std::filesystem::path& work_dir, const std::string& job_name);
        ~Config();

        std::string job_name() const;
        std::filesystem::path data_dir() const;
        std::filesystem::path scratch_dir() const;

        std::string basis_set_format(const std::string& id) const;
        std::filesystem::path basis_set_path(const std::string& id) const;

    private:
        void init(const std::filesystem::path& work_dir, const std::string& job_name);

        ConfigData* _data;
    };
}

#endif
