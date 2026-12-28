/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/failure_handler.hpp"

#include <chrono>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <new>

#ifndef _WIN32
#    include <unistd.h>
#endif

#include <mpi.h>

#include "io_kit/io_kit.hpp"

namespace niedoida {
    FailureHandler* FailureHandler::s_instance = nullptr;

    FailureHandler::FailureHandler(const boost::mpi::communicator& comm) :
        m_comm(comm, boost::mpi::comm_duplicate),
        m_reserve(new char[4 << 20]),
        m_previous(std::set_terminate(&FailureHandler::on_terminate)),
        m_terminating(std::thread::id())
    {
        s_instance = this;
    }

    FailureHandler::~FailureHandler()
    {
        std::set_terminate(m_previous);
        s_instance = nullptr;
    }

    void FailureHandler::fail(const std::string& reason)
    {
        // process 0 has the log, the others have a null logger
        io::Log::instance().write(io::Logger::TERSE, "termination", "abnormal");
        io::Log::instance().write(io::Logger::TERSE, "reason", reason);
        io::Log::reset(nullptr);

        if (m_comm.size() == 1 || all_failed())
            return;

        if (m_comm.rank() != 0) {
            const std::string message =
                "\ntermination: abnormal\nreason: process " +
                std::to_string(m_comm.rank()) + ": " + reason + "\n";

            if (m_log_path.empty())
                std::cout << message << std::flush;
            else {
                // Opened only if it is there: on this node the directory may
                // be another one.
                std::fstream log(m_log_path,
                                 std::ios::in | std::ios::out | std::ios::ate);
                if (log)
                    log << message << std::flush;
            }
            std::cerr << message << std::flush;
        }

        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Waits for the other processes for a few seconds.
    bool FailureHandler::all_failed()
    {
        MPI_Request request;
        MPI_Ibarrier(m_comm, &request);

        for (int i = 0; i < 500; ++i) {
            int done = 0;
            MPI_Test(&request, &done, MPI_STATUS_IGNORE);
            if (done)
                return true;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        return false;
    }

    // Runs in the thread that threw the exception.  The other threads go on
    // with their work.  If it is a thread of the pool, the main thread waits
    // for it, so this one may use the log and MPI.
    void FailureHandler::on_terminate()
    {
        FailureHandler& handler = *s_instance;

        std::thread::id first;
        if (!handler.m_terminating.compare_exchange_strong(
                first, std::this_thread::get_id())) {
            // something below failed
            if (first == std::this_thread::get_id())
                std::_Exit(1);

            // another thread ran out of memory, too, and ends the program
            for (;;)
                std::this_thread::sleep_for(std::chrono::seconds(1));
        }

#ifndef _WIN32
        // the program must end, even if something below waits for ever
        ::alarm(60);
#endif

        handler.m_reserve.reset();

        try {
            if (const std::exception_ptr e = std::current_exception())
                std::rethrow_exception(e);
            handler.fail("std::terminate was called");
        } catch (const std::bad_alloc& e) {
            handler.fail(std::string("memory ran out: ") + e.what());
        } catch (const std::exception& e) {
            handler.fail(e.what());
        } catch (...) {
            handler.fail("unknown");
        }

        std::_Exit(1);
    }
}
