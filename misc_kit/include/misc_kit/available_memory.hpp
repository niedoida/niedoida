/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_MISC_KIT_AVAILABLE_MEMORY_HPP
#define NIEDOIDA_MISC_KIT_AVAILABLE_MEMORY_HPP

#include <cstddef>
#include <filesystem>
#include <optional>

namespace niedoida {
    namespace misc {
        // The memory in bytes that this process can still take, if share, up
        // to 1, is its part of what it has in common with others.  It is the
        // least of what is known of
        //
        // * the memory of the machine that is free or easily freed,
        // * the limits of the process (ulimit) and of its control groups,
        //   that is of containers, systemd and some batch systems, less what
        //   is in use,
        // * the memory given to a slurm job on this node, less what is in
        //   use: slurm does not always set a limit the kernel knows of.
        //
        // None if nothing is known, as on systems other than Linux and
        // Windows.  On Windows it is only the free memory.
        std::optional<std::size_t> available_memory(double share);

        // What the control groups of the process, and those they are in,
        // leave of their limits, for versions 1 and 2; none without a limit.
        // The files are read below root, "/" except in tests.
        std::optional<std::size_t>
        memory_left_in_cgroups(const std::filesystem::path& root = "/");

        // Gives the memory that was freed back to the system, as far as the
        // C library can keep it (glibc does); does nothing elsewhere.
        void return_free_memory();

        // The part of this machine, or of what a batch system gives of it,
        // that falls to this process with no_threads threads: that of the
        // processors, and no more than an equal part for each process of MPI
        // here.  A program that runs on one of four processors leaves room
        // for three more.  All the processes have to call it.
        double share_of_machine(std::size_t no_threads);
    }
}

#endif
