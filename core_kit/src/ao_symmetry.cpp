#include "core_kit/ao_symmetry.hpp"

#include "core_kit/basis_set_info.hpp"

#include "symmetry_kit/wigner_matrices.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

namespace niedoida {
    namespace core {
        Eigen::MatrixXd atomic_ao_rotation(const AtomicBasisSet& abs,
                                           const Eigen::MatrixXd& op)
        {
            Eigen::MatrixXd ar = Eigen::MatrixXd::Zero(abs.real_size(), abs.real_size());

            unsigned c = 0;
            for (unsigned s = 0; s < abs.valence_shells().size(); ++s) {
                const Shell& shell = *abs.valence_shells()[s];
                const std::vector<Eigen::MatrixXd> D = symmetry::wigner_matrices(shell.l_max(), op);
                for (unsigned l : shell.l()) {
                    const Eigen::MatrixXd& d = D[l];
                    ar.block(c, c, d.rows(), d.cols()) = d;
                    c += 2 * l + 1;
                }
            }

            return ar;
        }

        Eigen::MatrixXd ao_rotation(const System& system, const Eigen::MatrixXd& op)
        {
            const BasisSetInfo bsi(system.basis_set);

            Eigen::MatrixXd D =
                Eigen::MatrixXd::Zero(bsi.m_no_contractions, bsi.m_no_contractions);
            for (std::size_t a = 0; a < system.atoms.size(); ++a) {
                const Eigen::MatrixXd d = atomic_ao_rotation(
                    *system.basis_set.atomic_basis_sets()[a], op);
                const std::size_t first = bsi.m_first_contraction_in_atom[a];
                D.block(first, first, d.rows(), d.cols()) = d;
            }

            return D;
        }

        la::Tensor3 ao_rotations(const System& system)
        {
            const symmetry::FiniteSymmetryGroup& fsg =
                system.symmetry_info->finite_symmetry_group();
            BasisSetInfo bsi(system.basis_set);

            const unsigned n = fsg.elements().size();

            la::Tensor3 R = la::zeros(bsi.m_no_contractions, bsi.m_no_contractions, n);

            for (unsigned o = 0; o < n; ++o) {

                const Eigen::MatrixXd& op = fsg.elements()[o];

                for (unsigned a = 0; a < system.atoms.size(); ++a) {
                    const Eigen::MatrixXd ar = atomic_ao_rotation(
                        *system.basis_set.atomic_basis_sets()[a], op);

                    const unsigned ac = bsi.m_first_contraction_in_atom[a];
                    const unsigned b = system.symmetry_info->perm_rep()[o][a];
                    const unsigned bc = bsi.m_first_contraction_in_atom[b];

                    la::slice(R, o).block(bc, ac, (bc + ar.rows() - 1) - bc + 1, (ac + ar.cols() - 1) - ac + 1) = ar;
                }
            }

            return R;
        }

        la::Tensor3 ao_projections(const System& system)
        {
            const unsigned bs = system.basis_set.real_size();
            const niedoida::symmetry::FiniteSymmetryGroup& fsg =
                system.symmetry_info->finite_symmetry_group();
            const Eigen::MatrixXd Chi = fsg.real_character_table();
            const la::Tensor3 R = ao_rotations(system);
            la::Tensor3 P = la::zeros(bs, bs, Chi.rows());

            for (unsigned nu = 0; nu < Chi.rows(); ++nu) {
                double s = 0;
                for (unsigned cc = 0; cc < fsg.conjugacy_classes().size(); ++cc)
                    for (unsigned op : fsg.conjugacy_classes()[cc]) {
                        la::slice(P, nu) += Chi(nu, cc) * la::slice(R, op);
                        s += Chi(nu, cc) * Chi(nu, cc);
                    }

                la::slice(P, nu) /= fsg.rank();

                if (std::abs(s - fsg.rank()) < 1e-5)
                    la::slice(P, nu) *= Chi(nu, 0);
            }

            return P;
        }
    }
}
