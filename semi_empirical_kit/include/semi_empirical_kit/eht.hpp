/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_SEMI_EMPIRICAL_KIT_EHT_HPP
#define NIEDOIDA_SEMI_EMPIRICAL_KIT_EHT_HPP

#include "core_kit/system.hpp"

namespace niedoida {
    namespace semi_empirical {
        double eht_alpha(unsigned atomic_number, unsigned l);

        // the electrons of an atom that the method leaves out: its basis set
        // has only the functions of the valence shell
        unsigned eht_no_core_electrons(unsigned atomic_number);

        const double eht_magic_K = 1.75;

        // in the basis functions of the system, which overlap: its orbitals
        // are the solutions of H C = S C E
        Eigen::MatrixXd eht_hamiltonian(std::shared_ptr<const core::System>);
    }
}

#endif
