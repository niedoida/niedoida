/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// Checks misc::available_memory and the limits of control groups it reads,
// the latter with files made here in place of those of the kernel.

#include <boost/test/unit_test.hpp>

#include "misc_kit/available_memory.hpp"

#include <boost/mpi/environment.hpp>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <optional>
#include <random>
#include <string>

#ifdef __linux__
#    include <sys/resource.h>
#    include <unistd.h>
#endif

using namespace niedoida;
namespace fs = std::filesystem;

namespace {
    // a directory with files, removed at the end
    class Files {
    public:
        Files() :
            m_root(fs::temp_directory_path() /
                   ("niedoida-available-memory-test-" +
                    std::to_string(std::random_device()())))
        {
            fs::create_directories(m_root);
        }

        ~Files()
        {
            std::error_code ignored;
            fs::remove_all(m_root, ignored);
        }

        void write(const fs::path& name, const std::string& content) const
        {
            fs::create_directories((m_root / name).parent_path());
            std::ofstream(m_root / name) << content;
        }

        std::optional<std::size_t> left() const
        {
            return misc::memory_left_in_cgroups(m_root);
        }

    private:
        const fs::path m_root;
    };
}

BOOST_AUTO_TEST_SUITE(available_memory_test)

BOOST_AUTO_TEST_CASE(cgroups_v2)
{
    const Files files;
    BOOST_CHECK(!files.left());

    files.write("proc/self/cgroup", "0::/slurm/job_1/step_0/task_0\n");
    BOOST_CHECK(!files.left());

    const fs::path job = "sys/fs/cgroup/slurm/job_1";
    files.write(job / "step_0/task_0/memory.max", "max\n");
    files.write(job / "step_0/task_0/memory.high", "max\n");
    files.write(job / "step_0/task_0/memory.current", "1000\n");
    BOOST_CHECK(!files.left());

    // the limit of a group above; the cached files do not count
    files.write(job / "memory.max", "10000\n");
    files.write(job / "memory.current", "4000\n");
    BOOST_CHECK_EQUAL(files.left().value(), 6000);
    files.write(job / "memory.stat",
                "anon 2500\nfile 1500\ninactive_file 700\nactive_file 800\n");
    BOOST_CHECK_EQUAL(files.left().value(), 7500);

    // the smallest of several
    files.write(job / "step_0/memory.high", "3000\n");
    files.write(job / "step_0/memory.current", "2000\n");
    BOOST_CHECK_EQUAL(files.left().value(), 1000);
    files.write(job / "step_0/memory.current", "3500\n");
    BOOST_CHECK_EQUAL(files.left().value(), 0);
}

BOOST_AUTO_TEST_CASE(cgroups_v1)
{
    const Files files;
    files.write("proc/self/cgroup",
                "12:cpuset:/other\n"
                "9:hugetlb,memory:/slurm/job_1\n"
                "0::/init.scope\n");
    files.write("sys/fs/cgroup/memory/memory.limit_in_bytes",
                "9223372036854771712\n");
    files.write("sys/fs/cgroup/memory/memory.usage_in_bytes", "5000\n");
    BOOST_CHECK_GT(files.left().value(), std::size_t(1) << 60);

    const fs::path job = "sys/fs/cgroup/memory/slurm/job_1";
    files.write(job / "memory.limit_in_bytes", "10000\n");
    files.write(job / "memory.usage_in_bytes", "4000\n");
    files.write(job / "memory.stat",
                "inactive_file 1\nactive_file 2\n"
                "total_inactive_file 300\ntotal_active_file 200\n");
    BOOST_CHECK_EQUAL(files.left().value(), 6500);
}

// The path of the group is that outside of the container.
BOOST_AUTO_TEST_CASE(cgroups_of_a_container)
{
    for (const bool v2 : {true, false}) {
        const Files files;
        files.write("proc/self/cgroup",
                    v2 ? "0::/docker/0123\n" : "5:memory:/docker/0123\n");
        const fs::path top =
            v2 ? "sys/fs/cgroup" : "sys/fs/cgroup/memory";
        files.write(top / (v2 ? "memory.max" : "memory.limit_in_bytes"),
                    "10000\n");
        files.write(top / (v2 ? "memory.current" : "memory.usage_in_bytes"),
                    "4000\n");
        BOOST_CHECK_EQUAL(files.left().value(), 6000);
    }
}

#if defined(__linux__) || defined(_WIN32)
BOOST_AUTO_TEST_CASE(this_machine)
{
    const std::size_t all = misc::available_memory(1).value();
    BOOST_TEST_MESSAGE(all << " bytes available");
    BOOST_CHECK_GT(all, 0);

    // other programs may take or free some in between
    const double half = double(misc::available_memory(0.5).value());
    BOOST_CHECK_LT(half, 0.9 * double(all));

    const boost::mpi::environment env;
    const double one = misc::share_of_machine(1);
    BOOST_TEST_MESSAGE(one << " of the machine for a thread");
    BOOST_CHECK_GT(one, 0);
    BOOST_CHECK_LE(one, 1);
    BOOST_CHECK_CLOSE(misc::share_of_machine(1000000), 1, 1e-12);
}
#endif

#ifdef __linux__
BOOST_AUTO_TEST_CASE(limits_of_the_process)
{
    const std::size_t mb = std::size_t(1) << 20;
    const std::size_t all = misc::available_memory(1).value();
    BOOST_REQUIRE_GT(all, 200 * mb);

    // of the job: 150 MB, some of them in use
    ::unsetenv("SLURM_MEM_PER_CPU");
    const char* const old = std::getenv("SLURM_MEM_PER_NODE");
    const std::string before = old ? old : "";
    ::setenv("SLURM_MEM_PER_NODE", "150", 1);
    const std::size_t left = misc::available_memory(1).value();
    BOOST_CHECK_LT(left, 150 * mb);
    BOOST_CHECK_GT(left, 0);
    BOOST_CHECK_LT(misc::available_memory(0.5).value(), 75 * mb);

    ::unsetenv("SLURM_MEM_PER_NODE");
    ::setenv("SLURM_MEM_PER_CPU", "50", 1);
    ::setenv("SLURM_CPUS_ON_NODE", "3", 1);
    BOOST_CHECK_LT(misc::available_memory(1).value(), 150 * mb);
    ::unsetenv("SLURM_MEM_PER_CPU");
    ::unsetenv("SLURM_CPUS_ON_NODE");
    if (old)
        ::setenv("SLURM_MEM_PER_NODE", before.c_str(), 1);

    // the address space
    std::size_t no_pages = 0;
    std::ifstream("/proc/self/statm") >> no_pages;
    rlimit limit;
    BOOST_REQUIRE_EQUAL(getrlimit(RLIMIT_AS, &limit), 0);
    rlimit more = limit;
    more.rlim_cur = no_pages * std::size_t(sysconf(_SC_PAGESIZE)) + 50 * mb;
    BOOST_REQUIRE_EQUAL(setrlimit(RLIMIT_AS, &more), 0);
    const std::optional<std::size_t> rest = misc::available_memory(1);
    BOOST_REQUIRE_EQUAL(setrlimit(RLIMIT_AS, &limit), 0);
    BOOST_CHECK_LE(rest.value(), 50 * mb);
    BOOST_CHECK_GT(rest.value(), 25 * mb);
}
#endif

BOOST_AUTO_TEST_SUITE_END()
