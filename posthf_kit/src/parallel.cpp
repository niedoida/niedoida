/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "parallel.hpp"

#include <functional>
#include <stdexcept>

#include <boost/mpi/collectives.hpp>

namespace niedoida {
    namespace posthf {

        void require_in_all(const boost::mpi::communicator& comm,
                            bool ok,
                            const char* message)
        {
            if (!boost::mpi::all_reduce(comm, ok, std::logical_and<bool>()))
                throw std::runtime_error(message);
        }
    }
}
