/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include "io_kit/log.hpp"
#include "symmetry_kit/symmetry_operation_info.hpp"

namespace {
    using namespace niedoida;

    void write_symmetry_info(const core::System& system)
    {
        const symmetry::SymmetryGroup& sg =
            system.symmetry_info->symmetry_group();

        // a lower symmetry requested with symmetry_group
        if (const auto* info = dynamic_cast<const symmetry::SymmetryInfo*>(
                system.symmetry_info.get());
            info && &info->detected_symmetry_group() != &sg)
            io::Log::instance().write(io::Logger::TERSE,
                                      "detected_group",
                                      info->detected_symmetry_group().name());

        if (!sg.is_finite()) {
            io::Log::instance().write(io::Logger::TERSE, "group", sg.name());
            io::Log::instance().write(
                io::Logger::TERSE, "rank", std::string("inf"));
        }

        const symmetry::FiniteSymmetryGroup& fsg =
            system.symmetry_info->finite_symmetry_group();
        io::Log::instance().write(
            io::Logger::TERSE, "finite_group", fsg.name());
        io::Log::instance().write(
            io::Logger::TERSE, "rank", static_cast<int>(fsg.rank()));

        std::vector<std::string> op_labels;

        for (unsigned cc = 0; cc < fsg.conjugacy_classes().size(); ++cc) {
            const Eigen::MatrixXd op = fsg.elements()[fsg.conjugacy_classes()[cc].front()];
            const symmetry::SymmetryOperationInfo e(op);

            std::string s;
            if (fsg.conjugacy_classes()[cc].size() != 1)
                s += std::to_string(fsg.conjugacy_classes()[cc].size());
            s += e.label();

            op_labels.push_back(s);
        }

        io::Logger::MatrixFormatInfo fi = io::Logger::DEFAULT_MATRIX_FORMAT;
        fi.row_labels = fsg.real_character_labels();
        fi.column_labels = op_labels;
        io::Log::instance().write(io::Logger::TERSE,
                                  "character table",
                                  fsg.real_character_table(),
                                  fi);

        const symmetry::FiniteSymmetryGroup& asg =
            largest_abelian_subgroup(fsg);
        io::Log::instance().write(
            io::Logger::TERSE, "largest_abelian_subgroup", asg.name());
        io::Log::instance().write(
            io::Logger::TERSE, "rank", static_cast<int>(asg.rank()));
    }
}

namespace niedoida {
    symmetry::SymmetryInfo
    detect_symmetry(const core::System& system,
                    const symmetry::SymmetryTolerances& tol,
                    const symmetry::SymmetryGroup* requested,
                    symmetry::SymmetryInfo::FrameChoice frame)
    {
        const std::size_t n = system.atoms.size();

        Eigen::MatrixXd coords = Eigen::MatrixXd::Zero(3, n);
        std::vector<unsigned> q(n);

        for (unsigned i = 0; i < n; ++i) {
            coords.col(i) = system.atoms[i]->coords;
            q[i] = system.atoms[i]->isotope->element->atomic_number;
        }

        return symmetry::SymmetryInfo(coords, q, tol, requested, frame);
    }

    void update_symmetry_info(core::System& system,
                              double eps,
                              const symmetry::SymmetryGroup* requested,
                              symmetry::SymmetryInfo::FrameChoice frame)
    {
        update_symmetry_info(
            system, symmetry::SymmetryTolerances::uniform(eps), requested, frame);
    }

    void update_symmetry_info(core::System& system,
                              const symmetry::SymmetryTolerances& tol,
                              const symmetry::SymmetryGroup* requested,
                              symmetry::SymmetryInfo::FrameChoice frame)
    {
        io::Log::Section s("symmetry");

        system.symmetry_info.reset(new symmetry::SymmetryInfo(
            detect_symmetry(system, tol, requested, frame)));

        write_symmetry_info(system);

        for (unsigned i = 0; i < system.atoms.size(); ++i)
            for (unsigned j = 0; j < 3; ++j)
                system.atoms[i]->coords[j] =
                    system.symmetry_info->symmetrized_coords()(i, j);
    }

    void set_input_frame_symmetry_info(core::System& system)
    {
        io::Log::Section s("symmetry");

        const std::size_t n = system.atoms.size();

        Eigen::MatrixXd coords = Eigen::MatrixXd::Zero(3, n);

        for (unsigned i = 0; i < n; ++i)
            coords.col(i) = system.atoms[i]->coords;

        system.symmetry_info.reset(new symmetry::NoneSymmetryInfo(coords));

        write_symmetry_info(system);
    }
}
