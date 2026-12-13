/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_CORE_KIT_ATOM_HPP
#define NIEDOIDA_CORE_KIT_ATOM_HPP

#include <string>

#include <Eigen/Dense>

#include "periodic_table.hpp"

namespace niedoida {
    namespace core {
        /**
         * @ingroup core_kit
         * 
         * @brief Atom.
         *
         * The class represents an atom.
         * 
         */
        class Atom {
        public:
            Atom(const Isotope& isotope, 
                 const Eigen::Vector3d&,
                 const std::string& label);

            const Isotope* isotope;
            Eigen::Vector3d coords;
            std::string label;
        };
    }
}

#endif
