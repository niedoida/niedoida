/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CPHF_HESSIAN_HPP 
#define CPHF_HESSIAN_HPP

#include<utility>
#include<vector>
#include <Eigen/Core>
#include<cphf_kit/cphf_linear_response.hpp>

namespace niedoida {
  namespace cphf {

    //#################################################################################
    //####################   CPHF_Hessian            ##################################     
    //#################################################################################

    /* majac liniowa odpowiedz stanu elektronowego ukladu
     * mozna bardzo szybko policzyc Hessian energii
     * Hessian energi ma dwa skladniki:
     * (1) skladnik zwiazany z druga pochodna (po zaburzeniu) Hamiltonianu oraz
     * (2) skladnik zwiazany ze zmiana stanu elektronowego.
     * Klasa CPHF_Hessian pozwala policzyc skladnik (2). 
     *
     * klasa CPHF_Hessian dostaje w konstruktorze
     * maszynke do znajdowania liniowej odpowiedzi stanu elektronowego
     * [ zaimplementowej w klasie CPHF_linearResponse ]
     *
     * Hessian znajduje sie wywolujac funkcje calculate_CPHF_Hessian_given_DDE(...)
     *
     * The response is linear in the perturbation. With the symmetry of the SCF
     * the perturbations are divided into their parts in the irreps of the
     * subgroup H, and the equations are solved for the independent ones of each
     * irrep: the density of such a response belongs to the irrep too, and its J
     * and K need only the distinct shell quartets of H. The three components of
     * the dipole moment in any frame become x, y and z of the standard frame,
     * so that there are no more equations than perturbations.
     */
    class CPHF_Hessian{
    private:
      CPHF_linearResponse& cphf_linearResponse;
      std::vector< Eigen::MatrixXd > calculated_U_matrices; // used by calc_u_matrixes and get_U;
      // Dkappa_over_Dx of each of the perturbations; the second matrices are
      // empty in the restricted case
      std::vector<std::pair<Eigen::MatrixXd,Eigen::MatrixXd>> responses(const std::vector<std::pair<Eigen::MatrixXd,Eigen::MatrixXd>> & collectionOf_DDE_over_DxDkappa);
      std::pair<Eigen::MatrixXd,Eigen::MatrixXd> response(const Eigen::MatrixXd & DDE_over_DxDkappa_alpha, const Eigen::MatrixXd & DDE_over_DxDkappa_beta);
    public:
      CPHF_Hessian(CPHF_linearResponse& );
      Eigen::MatrixXd calculate_CPHF_Hessian_given_DDE(const std::vector<std::pair<Eigen::MatrixXd,Eigen::MatrixXd>> & collectionOf_DDE_over_DxDkappa);
      void calc_u_matrices(const std::vector<std::pair<Eigen::MatrixXd,Eigen::MatrixXd>> & collectionOf_DDE_over_DxDkappa);
      std::vector< Eigen::MatrixXd > get_U();
    };
  }
}

#endif
