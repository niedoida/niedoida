/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_FAILURE_HANDLER_HPP
#define NIEDOIDA_FAILURE_HANDLER_HPP

#include <atomic>
#include <exception>
#include <filesystem>
#include <iosfwd>
#include <memory>
#include <thread>

#include <boost/mpi/communicator.hpp>

namespace niedoida {

    /**
     * @brief Ends a calculation that failed, with the reason in the log, in
     * all the processes.
     *
     * While it exists, it also handles the exceptions that nobody catches,
     * in any thread. std::bad_alloc has to be one of them: a matrix of Eigen
     * 3.4 whose resize() runs out of memory keeps the pointer to the memory
     * it has freed, and frees it again in its destructor. std::terminate is
     * called where the exception was thrown, before any destructor. So
     * nothing between main and the calculation may catch std::bad_alloc, nor
     * std::exception or "...", unless it cannot come from a resize().
     */
    class FailureHandler {
    public:
        /// Called by all the processes of comm.
        explicit FailureHandler(const boost::mpi::communicator& comm);
        ~FailureHandler();

        FailureHandler(const FailureHandler&) = delete;
        FailureHandler& operator=(const FailureHandler&) = delete;

        /// The log of process 0: the stream there, a null pointer in the
        /// others, and the path of the file. Without it the log is the
        /// standard output.
        void set_log(std::ostream* log, const std::filesystem::path& path)
        {
            m_log = log;
            m_log_path = path;
        }

        /// Writes the reason to the log and closes it. Returns if all the
        /// processes fail, as they do with a wrong input. If some of them do
        /// not, they wait for this one somewhere in the calculation, and
        /// would do so for ever: then it ends them and does not return.
        ///
        /// Needs no memory to write the reason, of which the first 1000
        /// characters or so are written.
        void fail(const char* reason);

    private:
        [[noreturn]] static void on_terminate();
        bool all_failed();

        static FailureHandler* s_instance;

        // used for nothing else, so that nothing the other processes are
        // doing can be mistaken for their failure
        const boost::mpi::communicator m_comm;
        std::ostream* m_log;
        std::filesystem::path m_log_path;

        // Freed for what MPI allocates, one after the other: the threads
        // that go on with their work may take what is free.
        std::unique_ptr<char[]> m_reserve[2];

        const std::terminate_handler m_previous;
        std::atomic<std::thread::id> m_terminating;
    };
}

#endif
