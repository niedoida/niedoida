/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/failure_handler.hpp"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <fstream>
#include <iostream>
#include <new>

#ifndef _WIN32
#    include <fcntl.h>
#    include <unistd.h>
#endif

#include <mpi.h>

#include "io_kit/io_kit.hpp"

namespace niedoida {
    namespace {
        // Appends the text to the file if it is there: on this node the
        // directory may be another one.  Needs no memory.
        void append(const std::filesystem::path& path, const char* text)
        {
#ifdef _WIN32
            std::fstream file(path, std::ios::in | std::ios::out | std::ios::ate);
            if (file)
                file << text;
#else
            const int file = ::open(path.c_str(), O_WRONLY | O_APPEND);
            if (file == -1)
                return;
            if (::write(file, text, std::strlen(text)) == -1)
                std::perror("the log");
            ::close(file);
#endif
        }
    }

    FailureHandler* FailureHandler::s_instance = nullptr;

    FailureHandler::FailureHandler(const boost::mpi::communicator& comm) :
        m_comm(comm, boost::mpi::comm_duplicate),
        m_log(comm.rank() == 0 ? &std::cout : nullptr),
        m_previous(std::set_terminate(&FailureHandler::on_terminate)),
        m_terminating(std::thread::id())
    {
        for (std::unique_ptr<char[]>& r : m_reserve)
            r.reset(new char[4 << 20]);
        s_instance = this;
    }

    FailureHandler::~FailureHandler()
    {
        std::set_terminate(m_previous);
        s_instance = nullptr;
    }

    void FailureHandler::fail(const char* reason)
    {
        // not with Log::write, which needs memory
        if (m_log)
            *m_log << "termination: abnormal\nreason: " << reason << std::endl;
        io::Log::reset(nullptr);

        m_reserve[0].reset();

        if (m_comm.size() == 1 || all_failed())
            return;

        if (m_comm.rank() != 0) {
            char message[1100];
            std::snprintf(message,
                          sizeof(message),
                          "\ntermination: abnormal\nreason: process %d: %.1000s\n",
                          m_comm.rank(),
                          reason);

            if (m_log_path.empty())
                std::cout << message << std::flush;
            else
                append(m_log_path, message);
            std::cerr << message << std::flush;
        }

        m_reserve[1].reset();

        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Waits for the other processes for a few seconds.
    bool FailureHandler::all_failed()
    {
        MPI_Request request = MPI_REQUEST_NULL;
        if (MPI_Ibarrier(m_comm, &request) != MPI_SUCCESS)
            return false;

        for (int i = 0; i < 500; ++i) {
            int done = 0;
            if (MPI_Test(&request, &done, MPI_STATUS_IGNORE) != MPI_SUCCESS)
                return false;
            if (done)
                return true;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        return false;
    }

    // Runs in the thread that threw the exception.  The other threads go on
    // with their work, and may take all the memory that gets free.  If it is
    // a thread of the pool, the main thread waits for it, so this one may use
    // the log and MPI.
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

        try {
            if (const std::exception_ptr e = std::current_exception())
                std::rethrow_exception(e);
            handler.fail("std::terminate was called");
        } catch (const std::bad_alloc& e) {
            char reason[200];
            std::snprintf(
                reason, sizeof(reason), "memory ran out: %s", e.what());
            handler.fail(reason);
        } catch (const std::exception& e) {
            handler.fail(e.what());
        } catch (...) {
            handler.fail("unknown");
        }

        std::_Exit(1);
    }
}
