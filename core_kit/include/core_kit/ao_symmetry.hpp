#ifndef NIEDOIDA_CORE_KIT_AO_SYMMETRY_HPP
#define NIEDOIDA_CORE_KIT_AO_SYMMETRY_HPP

#include "core_kit/system.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace niedoida {
    namespace core {
        la::Tensor3 ao_rotations(const System&);
        la::Tensor3 ao_projections(const System&);
    }
}

#endif