/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "misc_kit/available_memory.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include <boost/mpi.hpp>
#include <boost/serialization/string.hpp>

#ifdef _WIN32
#    include <windows.h>
#elif defined(__linux__)
#    include <sched.h>
#    include <sys/resource.h>
#endif

#ifdef __GLIBC__
#    include <malloc.h>
#endif

namespace fs = std::filesystem;

namespace {
    // the least of the amounts of memory seen, in bytes
    class Least {
    public:
        void add(std::optional<std::uint64_t> n)
        {
            if (n)
                m_least = std::min(m_least.value_or(*n), *n);
        }

        // what is left of limit when used is taken
        void add(std::optional<std::uint64_t> limit,
                 std::optional<std::uint64_t> used)
        {
            if (limit && used)
                add(*limit - std::min(*limit, *used));
        }

        std::optional<std::size_t> get() const
        {
            if (!m_least)
                return std::nullopt;
            return std::size_t(std::min<std::uint64_t>(
                *m_least, std::numeric_limits<std::size_t>::max()));
        }

    private:
        std::optional<std::uint64_t> m_least;
    };

    // the number a file begins with; none if it is a word, such as "max"
    std::optional<std::uint64_t> number_in(const fs::path& file)
    {
        std::ifstream is(file);
        std::uint64_t n;
        if (is >> n)
            return n;
        return std::nullopt;
    }

    // the number after key, with which a line of the file begins
    std::optional<std::uint64_t> number_after(const fs::path& file,
                                              const std::string& key)
    {
        std::ifstream is(file);
        for (std::string line; std::getline(is, line);)
            if (line.starts_with(key)) {
                std::istringstream rest(line.substr(key.size()));
                std::uint64_t n;
                if (rest >> n)
                    return n;
            }
        return std::nullopt;
    }

#ifdef __linux__
    // a line of a file of /proc in kB
    std::optional<std::uint64_t> kilobytes_after(const fs::path& file,
                                                 const std::string& key)
    {
        const std::optional<std::uint64_t> n = number_after(file, key);
        return n ? std::optional(*n * 1024) : std::nullopt;
    }

    std::optional<std::uint64_t> resource_limit(int resource)
    {
        rlimit limit;
        if (getrlimit(resource, &limit) != 0 ||
            limit.rlim_cur == RLIM_INFINITY)
            return std::nullopt;
        return limit.rlim_cur;
    }

    // the memory given to the slurm job on this node; 0 stands for all of it
    std::optional<std::uint64_t> slurm_memory()
    {
        auto number = [](const char* name) -> std::uint64_t {
            const char* const value = std::getenv(name);
            return value ? std::strtoull(value, nullptr, 10) : 0;
        };

        std::uint64_t mb = number("SLURM_MEM_PER_NODE");
        if (!mb)
            mb = number("SLURM_MEM_PER_CPU") * number("SLURM_CPUS_ON_NODE");
        return mb ? std::optional(mb << 20) : std::nullopt;
    }
#endif

    // those this process may use, at least 1
    std::size_t no_processors()
    {
#ifdef __linux__
        cpu_set_t processors;
        if (sched_getaffinity(0, sizeof(processors), &processors) == 0)
            return std::size_t(CPU_COUNT(&processors));
#endif
        return std::max(std::thread::hardware_concurrency(), 1u);
    }
}

namespace niedoida {
    namespace misc {
        std::optional<std::size_t>
        memory_left_in_cgroups(const std::filesystem::path& root)
        {
            Least least;

            // number:controllers:path, without controllers for version 2
            std::ifstream groups(root / "proc/self/cgroup");
            for (std::string line; std::getline(groups, line);) {
                std::istringstream is(line);
                std::string number, controllers, path;
                std::getline(is, number, ':');
                std::getline(is, controllers, ':');
                std::getline(is, path);

                const bool v2 = controllers.empty();
                if (!v2 && (',' + controllers + ',').find(",memory,") ==
                               std::string::npos)
                    continue;

                const fs::path mount =
                    root / (v2 ? "sys/fs/cgroup" : "sys/fs/cgroup/memory");
                const std::string stat_prefix = v2 ? "" : "total_";

                // A group is limited by those it is in too.  In a container
                // the path may be that outside of it; its limit is then at
                // the top.
                for (fs::path p = fs::path(path).relative_path();;
                     p = p.parent_path()) {
                    const fs::path group = mount / p;
                    const std::optional<std::uint64_t> used = number_in(
                        group / (v2 ? "memory.current"
                                    : "memory.usage_in_bytes"));
                    if (used) {
                        // the kernel frees the cached files when it has to
                        std::uint64_t cached = 0;
                        for (const char* files :
                             {"inactive_file ", "active_file "})
                            cached += number_after(group / "memory.stat",
                                                   stat_prefix + files)
                                          .value_or(0);
                        const std::uint64_t held =
                            *used - std::min(*used, cached);

                        if (v2) {
                            least.add(number_in(group / "memory.max"), held);
                            least.add(number_in(group / "memory.high"), held);
                        } else
                            least.add(
                                number_in(group / "memory.limit_in_bytes"),
                                held);
                    }

                    if (p.empty())
                        break;
                }
            }

            return least.get();
        }

        std::optional<std::size_t> available_memory(double share)
        {
            Least least;

#ifdef __linux__
            auto part = [share](std::optional<std::uint64_t> all) {
                return all ? std::optional(std::uint64_t(share * double(*all)))
                           : std::nullopt;
            };

            const fs::path status = "/proc/self/status";
            const std::optional<std::uint64_t> resident =
                kilobytes_after(status, "VmRSS:");

            least.add(part(kilobytes_after("/proc/meminfo", "MemAvailable:")));
            least.add(part(memory_left_in_cgroups()));

            // Slurm sets the limit of the resident memory, which Linux does
            // not enforce, to the memory of the job.
            least.add(part(slurm_memory()), resident);
            least.add(part(resource_limit(RLIMIT_RSS)), resident);

            least.add(resource_limit(RLIMIT_AS),
                      kilobytes_after(status, "VmSize:"));
            least.add(resource_limit(RLIMIT_DATA),
                      kilobytes_after(status, "VmData:"));
#elif defined(_WIN32)
            MEMORYSTATUSEX status;
            status.dwLength = sizeof(status);
            if (GlobalMemoryStatusEx(&status)) {
                // the second is the memory and the paging files together
                for (const DWORDLONG all :
                     {status.ullAvailPhys, status.ullAvailPageFile})
                    least.add(std::uint64_t(share * double(all)));
            }
#else
            (void)share;
#endif

            return least.get();
        }

        void return_free_memory()
        {
#ifdef __GLIBC__
            malloc_trim(0);
#endif
        }

        double share_of_machine(std::size_t no_threads)
        {
            const boost::mpi::communicator comm;
            const std::string name =
                boost::mpi::environment::processor_name();

            std::vector<std::string> names;
            boost::mpi::all_gather(comm, name, names);

            const double no_processes =
                double(std::count(names.begin(), names.end(), name));

            return std::min(1 / no_processes,
                            double(no_threads) / double(no_processors()));
        }
    }
}
