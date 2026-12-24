/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

namespace niedoida {
    void update_coords(core::System& system, const Eigen::VectorXd& coords)
    {
        const std::size_t no_atoms = system.atoms.size();

        for (std::size_t a = 0; a < no_atoms; ++a)
            system.atoms[a]->coords = coords.segment<3>(3 * a);

        // update_center_of_mass(system);
        if (dynamic_cast<const symmetry::NoneSymmetryInfo*>(
                system.symmetry_info.get()))
            set_input_frame_symmetry_info(system);
        else {
            // keep a symmetry lowered with symmetry_group; the copy made by
            // deep_copy() remembers it
            const auto* info = dynamic_cast<const symmetry::SymmetryInfo*>(
                system.symmetry_info.get());
            update_symmetry_info(system,
                                 1e-3,
                                 info ? info->requested_group() : nullptr,
                                 symmetry::SymmetryInfo::NEAREST_FRAME);
        }
    }
}
