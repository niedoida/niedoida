/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CPHF_HPP 
#define CPHF_HPP

#include<functional>
#include<memory>
#include<vector>

#include <cstddef>
#include <stdexcept>
#include <string>

#include <Eigen/Core>

#include<core_kit/system.hpp>
#include<core_kit/integral_engine.hpp>
#include<core_kit/pseudo_fock_matrix_generator.hpp>
#include<scf_kit/scf.hpp>

namespace niedoida {
  namespace cphf {

    //#################################################################################
    //####################   CPHF_linearResponse     ##################################     
    //#################################################################################
        
    /* Klasa CPHF_linearResponse to maszynka do liczenia
     * liniowej odpowiedzi stanu elektronowego metody HF na zaburzenie Hamiltonianu.
     *
     * Klase tworzy sie dla zadanego ukladu chemicznego;
     * przy czym konieczne jest podanie (w konstruktorze) stanu ukladu niezaburzonego.
     * [ktory to trzeba wyliczyc wczesniej innymi dostepnymi metodami, np. SCFem].
     * Przez stanu ukladu niezaburzonego rozumiemy tu stosowne macierze C oraz wektor epsilon.
     *
     * Raz utworzona klasa pozwala na obiczenie
     * odpowiedzi liniowej stanu elektronowego danego ukladu chemicznego
     * wielokrotnie.
     *
     * Wynik obliczen, tj. odpowiedz liniowa stanu elektronowego
     * reprezentowanej jest poprzez ,,macierze roatcji''.
     * tj. macierze Dkappa_alpha_over_Dx oraz Dkappa_beta_over_Dx.
     * obie te macierze to macierze Nocc x Nvirt [odpowiednio: alpha, beta]
     * (indeksy macierzowe to indeksy kappa)
     *
     * Dane do obliczen, tj. zaburzenie hamiltonianu
     * reprezentowane sa przez macierze
     * DDE_over_DxDkappa_alpha oraz DDE_over_DxDkappa_beta
     * obie te macierze to macierze Nocc x Nvirt [odpowiednio: alpha, beta]
     * (indeksy macierzowe to indeksy kappa)
     *
     * Pojedyczne obliczenia polega na wywolaniu metody solveCPHFequations_given_DDE(...)
     * oraz czytaniu wyniku za pomoca get_solution(Spin);
     */
    class CPHF_linearResponse{
    public:
      virtual ~CPHF_linearResponse();
      CPHF_linearResponse(const CPHF_linearResponse &) = delete;
      const CPHF_linearResponse & operator=(const CPHF_linearResponse &) = delete;

      void solveCPHFequations_given_DDE(
                const Eigen::MatrixXd & DDE_over_DxDkappa_alpha,
                const Eigen::MatrixXd & DDE_over_DxDkappa_beta);
      Eigen::MatrixXd get_solution(core::Spin) const;
      bool is_restricted() const;

      /* The irreps of the elements (i, a) of the matrices above, column by
       * column, those of the alpha spin first, then (unrestricted) those of
       * the beta spin: the irreps of the products of the MOs i and a under
       * the subgroup H of the symmetry of the SCF (System::scf_symmetry).
       * Empty without that symmetry, or if an MO has parts in several
       * irreps.
       */
      std::vector<std::size_t> irreps() const;

      /* The responses to many perturbations at a time. Each column of
       * perturbations has the elements of DDE_over_DxDkappa_alpha and
       * (unrestricted) DDE_over_DxDkappa_beta, in the order of irreps(), and
       * that of the result those of Dkappa_over_Dx.
       *
       * The response is linear in the perturbation. With the symmetry of the
       * SCF the perturbations are divided into their parts in the irreps of
       * H, and the equations are solved for the independent ones of each
       * irrep: the density of such a response belongs to the irrep too, and
       * its J and K need only the distinct shell quartets of H. The
       * equations of all the irreps are solved together, those of one irrep
       * in a common subspace (misc::SubspaceLinearSolver), so that one pass
       * over the integrals and the grid serves many of them.
       */
      Eigen::MatrixXd responses(const Eigen::MatrixXd & perturbations);

    protected:
      struct Equations;
      explicit CPHF_linearResponse(std::unique_ptr<Equations>);

    private:
      const std::unique_ptr<Equations> equations;
      Eigen::MatrixXd Dkappa_over_Dx[2];
    };


    /* What the first-order change of the Fock matrices has besides the
     * Coulomb matrix. With dP_s the change of the density matrix of the
     * spin s, and J and K the Coulomb and exchange matrices,
     *
     *   dF_s = J[dP_alpha + dP_beta] - exact_exchange K[dP_s] + dV_s[dP].
     *
     * The default is Hartree-Fock.
     */
    struct TwoElectronResponse {
      double exact_exchange = 1;

      // The changes of the exchange-correlation potentials with many changes
      // of the density matrices at a time, dP_s = C_o X_s C_v^T +
      // C_v X_s^T C_o^T with C_o and C_v the occupied and the virtual MOs of
      // the spin s: X[s] has a slice, X_s, for each, and the result its
      // C_o^T dV_s C_v. Both have the alpha spin only for a closed shell.
      // None for Hartree-Fock.
      std::function<std::vector<la::Tensor3>(
          const std::vector<la::Tensor3>& X)> xc;
    };


    /* Implementacja interfejsu CPHF_linearResponse dla wersji otwartopowlokowej:
     */
    class CPHF_linearResponse_UHF: public CPHF_linearResponse {
    public:
      CPHF_linearResponse_UHF(std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory, 
            const Eigen::MatrixXd& mo_coeffs_alpha,
            const Eigen::MatrixXd& mo_coeffs_beta,
            const Eigen::VectorXd& mo_energies_alpha,
            const Eigen::VectorXd& mo_energies_beta,
            const TwoElectronResponse& response = TwoElectronResponse());
    };


    /* Implementacja interfejsu CPHF_linearResponse dla wersji zamknietopowlokowej:
     */
    class CPHF_linearResponse_RHF: public CPHF_linearResponse {
    public:
      CPHF_linearResponse_RHF(std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory, 
            const Eigen::MatrixXd& mo_coeffs,
            const Eigen::VectorXd& mo_energies,
            const TwoElectronResponse& response = TwoElectronResponse());
      CPHF_linearResponse_RHF(std::shared_ptr<const core::System> system,
                 std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory, 
                 std::shared_ptr<const core::FockMatrixGeneratorFactory> fm_gen_factory,                                        
                 const Eigen::MatrixXd& mo_coeffs,
                 const Eigen::VectorXd& mo_energies );
    };


    /* Wyjatek jaki moze byc rzucony gdy nie uda sie rozwiazac rownan CPHFu:
     */
    class CPHF_linearResponse_solver_exception : public std::runtime_error {
    public:
      CPHF_linearResponse_solver_exception(const std::string& status,
                                           std::size_t iterations) :
        std::runtime_error("CPHF equations solver NOT converged! Status: " +
                           status + ". Iterations: " +
                           std::to_string(iterations) + ".") {
      }
    };


    /* Zwykle stanu ukladu niezaburzonego liczymy SCFem;
     * w tych sytuacjach klase implementujaca CPHF_linearResponse
     * mozna latwo utworzyc ponizsza funkcja:
     * (for a Kohn-Sham SCF, response has to be that of its functional)
     */
    std::shared_ptr<CPHF_linearResponse>
    make_CPHF_linearResponse(std::shared_ptr<const core::System> system,
                              const scf::SCF & free_scf,
                              std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory,
                              const TwoElectronResponse& response = TwoElectronResponse());


    /* funkcja pomocnicza,
     * zamienia macierz zaburzenia jednoelektronowego HperturbAO (macierz Nbasis x Nbasis) 
     * na pare macierzy DDE_over_DxDkappa_alpha oraz DDE_over_DxDkappa_beta (macierze Nocc x Nvirt).
     * Scislej, postulujemy zaburzenie H' = x * HperturbAO, gdzie x to liczba rzeczywista.
     * Do konwersji porzebna jest wiedza:
     *   jak wygladaja macierze matFreeC_alpha oraz matFreeC_beta, oraz
     *   jakie sa wartosci Nocc_alpha oraz Nocc_beta.
     */
    std::pair<Eigen::MatrixXd, Eigen::MatrixXd>
    transform_HperturbAO_to_DDE_over_DxDkappa(const Eigen::MatrixXd & HperturbAO,
                                              const Eigen::MatrixXd & matFreeC_alpha, const Eigen::MatrixXd & matFreeC_beta,
                                              unsigned Nocc_alpha, unsigned Nocc_beta);


    template<class RandomAccessBitIt>
    std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>
    transform_HperturbAO_to_DDE_over_DxDkappa(RandomAccessBitIt first, RandomAccessBitIt last,
					      const Eigen::MatrixXd & matFreeC_alpha, const Eigen::MatrixXd & matFreeC_beta,
					      unsigned Nocc_alpha, unsigned Nocc_beta){
      std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>> retult(last - first);
      using fn_t = std::pair<Eigen::MatrixXd, Eigen::MatrixXd> (*)(const Eigen::MatrixXd & HperturbAO,
						       const Eigen::MatrixXd & matFreeC_alpha, const Eigen::MatrixXd & matFreeC_beta,
						       unsigned Nocc_alpha, unsigned Nocc_beta);
      fn_t basic_function = transform_HperturbAO_to_DDE_over_DxDkappa;
      std::transform(first, last, retult.begin(), std::bind(basic_function, std::placeholders::_1, matFreeC_alpha, matFreeC_beta, Nocc_alpha, Nocc_beta));
      return retult;
    }

  }
}


#endif
