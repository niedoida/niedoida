/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "io_kit/log.hpp"
#include "niedoida/niedoida.hpp"

namespace niedoida {
    void monitor(std::size_t step,
                 const Eigen::VectorXd& x,
                 double energy,
                 const Eigen::VectorXd& g,
                 double symmetry_tolerance,
                 const GeometryOptimizationMonitorContext& ctx)
    {
        io::Log::instance().write(
            io::Logger::NORMAL, "geometry step", static_cast<int>(step));
        io::Log::instance().write(io::Logger::NORMAL, "energy", energy);
        io::Log::instance().write(io::Logger::NORMAL, "gradient norm", g.norm());

        std::shared_ptr<core::System> system = deep_copy(*(ctx.system));
        update_coords(*system, x, symmetry_tolerance);

        Eigen::MatrixXd coords = Eigen::MatrixXd::Zero(system->atoms.size(), 3);

        for (std::size_t i = 0; i < system->atoms.size(); ++i)
            for (std::size_t j = 0; j < 3; ++j)
                coords(i, j) = system->atoms[i]->coords[j];

        io::Logger::MatrixFormatInfo fi = io::Logger::DEFAULT_MATRIX_FORMAT;

        fi.column_labels = std::vector<std::string>();
        fi.column_labels->push_back("x");
        fi.column_labels->push_back("y");
        fi.column_labels->push_back("z");

        fi.row_labels = std::vector<std::string>();
        for (std::size_t i = 0; i < system->atoms.size(); ++i)
            fi.row_labels->push_back(system->atoms[i]->label);
        io::Log::instance().write(
            niedoida::io::Logger::NORMAL, "coordinates", coords, fi);

        Eigen::MatrixXd gradient = Eigen::MatrixXd::Zero(system->atoms.size(), 3);

        for (std::size_t a = 0; a < system->atoms.size(); ++a)
            for (int k = 0; k < 3; ++k)
                gradient(a, k) = g(3 * a + k);

        Eigen::MatrixXd rtsf = Eigen::MatrixXd::Zero(3, 3);

        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                rtsf(i, j) =
                    system->symmetry_info->rotation_to_std_frame()(i, j);

        gradient = (rtsf * gradient.transpose()).transpose();

        io::Log::instance().write(
            niedoida::io::Logger::NORMAL, "gradient", gradient, fi);
    }
}
