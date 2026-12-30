/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/blas_buffers.hpp"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef NIEDOIDA_HAS_OPENBLAS_BUFFERS
// From common.h of OpenBLAS, which is not installed.  The argument is not
// used.  Neither of them reports an error.
extern "C" {
void* blas_memory_alloc(int);
void blas_memory_free(void*);
}
#endif

namespace niedoida {
    namespace misc {
#ifdef NIEDOIDA_HAS_OPENBLAS_BUFFERS
        void reserve_blas_buffers(std::size_t no_threads)
        {
            // BUFFER_SIZE of OpenBLAS on x86-64 and arm64, the largest one
            // but for POWER, and a page, which it adds in one of its ways of
            // allocating a buffer
            const std::size_t buffer_size =
                (std::size_t(128) << 20) + (std::size_t(64) << 10);

            // NUM_BUFFERS of an OpenBLAS built without threads.  The buffers
            // above it are not kept for the next call.
            const std::size_t max_no_buffers = 50;

            const std::size_t n = std::min(no_threads, max_no_buffers);

            std::vector<void*> buffers;
            buffers.reserve(n);

            while (buffers.size() < n) {
                // volatile, or the compiler leaves malloc and free out
                void* volatile room = std::malloc(buffer_size);
                std::free(room);
                if (!room)
                    break;
                buffers.push_back(blas_memory_alloc(0));
            }

            for (void* buffer : buffers)
                blas_memory_free(buffer);

            if (buffers.size() < n)
                throw std::runtime_error(
                    "memory ran out: no address space for the buffers of "
                    "OpenBLAS, 128 MB for each of the " +
                    std::to_string(no_threads) + " threads");
        }
#else
        void reserve_blas_buffers(std::size_t) {}
#endif
    }
}
