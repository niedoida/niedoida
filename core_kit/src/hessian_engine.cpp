/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_kit/hessian_engine.hpp"

#include <numbers>
#include <cmath>


namespace niedoida {
    namespace core {
        OneElectronD2IntegralEngine::OneElectronD2IntegralEngine(
            std::shared_ptr<const System> system) :
            _no_atoms(system->atoms.size()),
            _xAB(Eigen::MatrixXd::Zero(system->atoms.size(), system->atoms.size())),
            _yAB(Eigen::MatrixXd::Zero(system->atoms.size(), system->atoms.size())),
            _zAB(Eigen::MatrixXd::Zero(system->atoms.size(), system->atoms.size())),
            _r(Eigen::MatrixXd::Zero(system->atoms.size(), 3)),
            _no_contractions(system->basis_set.real_size()),
            _charge(std::vector<unsigned int>(system->atoms.size()))
        {
            using namespace std::numbers;

            for (std::size_t C = 0; C < _no_atoms; ++C) {
                const Eigen::VectorXd coords = system->atoms[C]->coords;
                _r(C, 0) = coords[0];
                _r(C, 1) = coords[1];
                _r(C, 2) = coords[2];
                const unsigned int no_electrons =
                    system->atoms[C]->isotope->element->atomic_number;
                _charge[C] = no_electrons;
            }

            for (std::size_t A = 0; A < _no_atoms; ++A) {
                for (std::size_t B = 0; B < _no_atoms; ++B) {
                    _xAB(A, B) = _r(A, 0) - _r(B, 0);
                    _yAB(A, B) = _r(A, 1) - _r(B, 1);
                    _zAB(A, B) = _r(A, 2) - _r(B, 2);
                }
            }

            for (std::size_t A = 0, first_Ai = 0; A < _no_atoms;
                 first_Ai +=
                 system->basis_set.atomic_basis_sets()[A++]->real_size())
                _first_contraction_on_atom.push_back(first_Ai);

            for (std::size_t A = 0, first_shell = 0; A < _no_atoms; ++A) {

                const AtomicBasisSet& Abs =
                    *system->basis_set.atomic_basis_sets()[A];

                _first_shell_on_atom.push_back(first_shell);
                _no_shells_on_atom.push_back(Abs.valence_shells().size());

                first_shell += Abs.valence_shells().size();

                for (std::size_t Asi = 0; Asi < Abs.valence_shells().size();
                     ++Asi) {

                    Shell As = {
                        Abs.valence_shells()[Asi]->l(),
                        Abs.valence_shells()[Asi]->primitive_exps(),
                        Abs.valence_shells()[Asi]->contraction_coeffs()};

                    for (unsigned p = 0; p < As.coeffs.rows(); ++p) {
                        const unsigned l = As.l[p];

                        for (unsigned q = 0; q < As.coeffs.cols(); ++q)
                            As.coeffs(p, q) *=
                                std::sqrt(2 / std::tgamma(1.5 + l)) *
                                std::pow(2 * As.exps[q], 0.75 + l / 2.0) *
                                std::sqrt((2 * l + 1) / (4 * pi));
                    }

                    _shells.push_back(As);
                }
            }
        }

        void OneElectronD2IntegralEngine::clear_overlap_kinetic_matrices(
            Eigen::MatrixXd& d2sxx,
            Eigen::MatrixXd& d2sxy,
            Eigen::MatrixXd& d2sxz,
            Eigen::MatrixXd& d2syy,
            Eigen::MatrixXd& d2syz,
            Eigen::MatrixXd& d2szz) const
        {
            if (d2sxx.rows() == _no_contractions &&
                d2sxx.cols() == _no_contractions)
                d2sxx.setZero();
            else
                d2sxx =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2sxy.rows() == _no_contractions &&
                d2sxy.cols() == _no_contractions)
                d2sxy.setZero();
            else
                d2sxy =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2sxz.rows() == _no_contractions &&
                d2sxz.cols() == _no_contractions)
                d2sxz.setZero();
            else
                d2sxz =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2syy.rows() == _no_contractions &&
                d2syy.cols() == _no_contractions)
                d2syy.setZero();
            else
                d2syy =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2syz.rows() == _no_contractions &&
                d2syz.cols() == _no_contractions)
                d2syz.setZero();
            else
                d2syz =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2szz.rows() == _no_contractions &&
                d2szz.cols() == _no_contractions)
                d2szz.setZero();
            else
                d2szz =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);
        }

        void OneElectronD2IntegralEngine::clear_coulomb_matrices(
            Eigen::MatrixXd& d2sxx,
            Eigen::MatrixXd& d2sxy,
            Eigen::MatrixXd& d2sxz,
            Eigen::MatrixXd& d2syx,
            Eigen::MatrixXd& d2syy,
            Eigen::MatrixXd& d2syz,
            Eigen::MatrixXd& d2szx,
            Eigen::MatrixXd& d2szy,
            Eigen::MatrixXd& d2szz) const
        {
            if (d2sxx.rows() == _no_contractions &&
                d2sxx.cols() == _no_contractions)
                d2sxx.setZero();
            else
                d2sxx =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2sxy.rows() == _no_contractions &&
                d2sxy.cols() == _no_contractions)
                d2sxy.setZero();
            else
                d2sxy =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2sxz.rows() == _no_contractions &&
                d2sxz.cols() == _no_contractions)
                d2sxz.setZero();
            else
                d2sxz =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2syx.rows() == _no_contractions &&
                d2syx.cols() == _no_contractions)
                d2syx.setZero();
            else
                d2syx =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2syy.rows() == _no_contractions &&
                d2syy.cols() == _no_contractions)
                d2syy.setZero();
            else
                d2syy =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2syz.rows() == _no_contractions &&
                d2syz.cols() == _no_contractions)
                d2syz.setZero();
            else
                d2syz =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2szx.rows() == _no_contractions &&
                d2szx.cols() == _no_contractions)
                d2szx.setZero();
            else
                d2szx =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2szy.rows() == _no_contractions &&
                d2szy.cols() == _no_contractions)
                d2szy.setZero();
            else
                d2szy =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);

            if (d2szz.rows() == _no_contractions &&
                d2szz.cols() == _no_contractions)
                d2szz.setZero();
            else
                d2szz =
                    Eigen::MatrixXd::Zero(_no_contractions, _no_contractions);
        }
    }
}
