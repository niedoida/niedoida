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
     * The equations of all the perturbations are solved together, see
     * CPHF_linearResponse::responses.
     */
    class CPHF_Hessian{
    private:
      CPHF_linearResponse& cphf_linearResponse;
      std::vector< Eigen::MatrixXd > calculated_U_matrices; // used by calc_u_matrixes and get_U;
      // the perturbations as the columns that CPHF_linearResponse::responses takes
      Eigen::MatrixXd pack(const std::vector<std::pair<Eigen::MatrixXd,Eigen::MatrixXd>> & collectionOf_DDE_over_DxDkappa) const;
    public:
      CPHF_Hessian(CPHF_linearResponse& );
      Eigen::MatrixXd calculate_CPHF_Hessian_given_DDE(const std::vector<std::pair<Eigen::MatrixXd,Eigen::MatrixXd>> & collectionOf_DDE_over_DxDkappa);
      void calc_u_matrices(const std::vector<std::pair<Eigen::MatrixXd,Eigen::MatrixXd>> & collectionOf_DDE_over_DxDkappa);
      std::vector< Eigen::MatrixXd > get_U();
    };
  }
}

#endif
