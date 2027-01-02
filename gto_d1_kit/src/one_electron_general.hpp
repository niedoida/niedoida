/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef GTO_D1_KIT_ONE_ELECTRON_GENERAL_HPP
#define GTO_D1_KIT_ONE_ELECTRON_GENERAL_HPP

#include <cstddef>

// The derivatives of gto_d1_kit.hpp, with the same arguments, for shells of
// any angular momentum up to general_max_l: loops over the McMurchie-Davidson
// scheme instead of generated code.  The functions of gto_d1_kit.hpp use them
// for the shells that have no generated kernels.
namespace niedoida::gto_d1 {
    void general_overlap_gradient(unsigned la, unsigned lb,
                                  double ae, double be, double cc,
                                  double xAB, double yAB, double zAB,
                                  double* gx, double* gy, double* gz,
                                  std::size_t matrix_size, std::size_t Ai, std::size_t Bi);

    void general_kinetic_gradient(unsigned la, unsigned lb,
                                  double ae, double be, double cc,
                                  double xAB, double yAB, double zAB,
                                  double* gx, double* gy, double* gz,
                                  std::size_t matrix_size, std::size_t Ai, std::size_t Bi);

    // centre: 0 to 2 for A to C, C being the nucleus
    void general_vne_gradient(unsigned centre, unsigned la, unsigned lb,
                              double ae, double be,
                              const double* A, const double* B, const double* C,
                              const double* bs,
                              double* gx, double* gy, double* gz,
                              std::size_t matrix_size, std::size_t Ai, std::size_t Bi);
}

#endif
