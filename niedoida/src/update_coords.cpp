/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>

namespace niedoida {
    void update_coords(core::System& system,
                       const Eigen::VectorXd& coords,
                       double symmetry_tolerance)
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
                                 symmetry_tolerance,
                                 info ? info->requested_group() : nullptr,
                                 symmetry::SymmetryInfo::NEAREST_FRAME);
        }
    }

    void StepSymmetry::next(const core::System& system,
                            const Eigen::VectorXd& coords)
    {
        tolerance = keep;

        const auto* start = dynamic_cast<const symmetry::SymmetryInfo*>(
            system.symmetry_info.get());
        // the input frame, without symmetry, or nothing to decide
        if (!start || gain >= keep)
            return;

        const std::shared_ptr<core::System> moved = deep_copy(system);
        for (std::size_t a = 0; a < moved->atoms.size(); ++a)
            moved->atoms[a]->coords = coords.segment<3>(3 * a);

        // the largest tolerance with which no symmetry is gained; at gain and
        // below it may be
        for (;; tolerance = std::max(tolerance / 4, gain)) {
            const std::size_t found =
                detect_symmetry(
                    *moved,
                    symmetry::SymmetryTolerances::uniform(tolerance),
                    start->requested_group(),
                    symmetry::SymmetryInfo::NEAREST_FRAME)
                    .finite_symmetry_group()
                    .rank();
            if (found <= order || tolerance == gain) {
                order = found;
                return;
            }
        }
    }
}
