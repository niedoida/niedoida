/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "niedoida/niedoida.hpp"

#include "core_kit/orthonormal_basis.hpp"
#include "core_kit/symmetry_data.hpp"
#include "io_kit/log.hpp"

namespace niedoida {
    Eigen::MatrixXd orthonormalize_basis(const Eigen::MatrixXd& S, double threshold)
    {
        return core::orthonormal_basis(S, threshold).vectors;
    }

    void prepare_scf_basis(core::System& system,
                           double threshold_linear_independence,
                           InputData::SCFParams::SymmetryLevel level)
    {
        system.scf_symmetry.reset();

        if (level != InputData::SCFParams::SYMMETRY_LEVEL_NONE) {
            io::Log::Section section("SCF symmetry");
            std::string why_not;
            system.scf_symmetry = core::SymmetryData::create(
                system,
                level == InputData::SCFParams::SYMMETRY_LEVEL_FULL
                    ? core::SymmetryData::Level::full
                    : core::SymmetryData::Level::abelian,
                &why_not);
            if (system.scf_symmetry) {
                const core::SymmetryData& sd = *system.scf_symmetry;
                io::Log::instance().write(
                    io::Logger::TERSE, "point group", sd.full_group_name());
                io::Log::instance().write(
                    io::Logger::TERSE, "abelian subgroup", sd.group_name());
                if (sd.full_group())
                    io::Log::instance().write(
                        io::Logger::TERSE, "reduction group", sd.full_group()->name());
                else if (!sd.why_no_full_group().empty())
                    io::Log::instance().write(
                        io::Logger::TERSE, "point group not used", sd.why_no_full_group());
            } else
                io::Log::instance().write(
                    io::Logger::TERSE, "not used", why_not);
        }

        core::OrthonormalBasis basis =
            core::orthonormal_basis(*system.basis_set.overlap_matrix,
                                    threshold_linear_independence,
                                    system.scf_symmetry.get());

        if (system.scf_symmetry) {
            std::string blocks;
            for (std::size_t b = 0; b < basis.block_sizes.size(); ++b) {
                if (b)
                    blocks += ", ";
                blocks += basis.block_labels[b] + ": " +
                          std::to_string(basis.block_sizes[b]);
            }
            io::Log::instance().write(io::Logger::TERSE, "blocks", blocks);
        }

        system.basis_set.the_basis.reset(new Eigen::MatrixXd(std::move(basis.vectors)));
        system.basis_set.the_basis_blocks = std::move(basis.block_sizes);
        system.basis_set.the_basis_block_labels = std::move(basis.block_labels);
    }

    std::array<Eigen::MatrixXd, 2> initial_density_matrices(
        const core::System& system, const core::InitialGuess& guess)
    {
        std::array<Eigen::MatrixXd, 2> P = {
            guess.density_matrix(core::SPIN_ALPHA),
            guess.density_matrix(core::SPIN_BETA)};
        // the average over G if the SCF uses it, over H otherwise, so that
        // the first J and K builds can use the group
        if (system.scf_symmetry) {
            const core::SymmetryData& sd = *system.scf_symmetry;
            for (Eigen::MatrixXd& p : P)
                p = sd.full_group() ? sd.full_group()->symmetrize(p) : sd.symmetrize(p);
        }
        return P;
    }
}
