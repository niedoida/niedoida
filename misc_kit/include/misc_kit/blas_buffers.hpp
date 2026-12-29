/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_BLAS_BUFFERS_HPP
#define NIEDOIDA_MISC_KIT_BLAS_BUFFERS_HPP

#include <cstddef>

namespace niedoida {
    namespace misc {
        /**
         * @brief Gives OpenBLAS the buffers for calls from no_threads
         * threads at the same time.
         *
         * Every BLAS call takes a buffer of 128 MB from a list that OpenBLAS
         * keeps, which allocates one more if all of them are in use. When
         * there is no memory for it, OpenBLAS 0.3.30 tries again for ever,
         * and the calculation hangs; 0.3.34 ends the program from inside of
         * the call. So the buffers are allocated here, before the first
         * call. They take address space only, until they are used.
         *
         * Throws std::runtime_error if there is too little memory. Does
         * nothing if the BLAS library does not let its buffers be allocated.
         */
        void reserve_blas_buffers(std::size_t no_threads);
    }
}

#endif
