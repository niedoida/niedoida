/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef CPHF_HPP 
#define CPHF_HPP

#include<array>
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
      virtual ~CPHF_linearResponse() = default;
      virtual void solveCPHFequations_given_DDE(
                const Eigen::MatrixXd & DDE_over_DxDkappa_alpha,
		const Eigen::MatrixXd & DDE_over_DxDkappa_beta) = 0;
      virtual Eigen::MatrixXd get_solution(core::Spin) const = 0;
      virtual bool is_restricted() const = 0;

      /* The irreps of the elements (i, a) of the matrices above, column by
       * column, those of the alpha spin first, then (unrestricted) those of
       * the beta spin: the irreps of the products of the MOs i and a under
       * the subgroup H of the symmetry of the SCF (System::scf_symmetry).
       * Empty without that symmetry, or if an MO has parts in several
       * irreps.
       */
      virtual std::vector<std::size_t> irreps() const = 0;
    };


    /* What the first-order change of the Fock matrices has besides the
     * Coulomb matrix. With dP_s the change of the density matrix of the
     * spin s, and J and K the Coulomb and exchange matrices,
     *
     *   dF_s = J[dP_alpha + dP_beta] - exact_exchange K[dP_s] + xc_s[dP].
     *
     * The default is Hartree-Fock.
     */
    struct TwoElectronResponse {
      double exact_exchange = 1;

      // The changes of the exchange-correlation potentials of both spins
      // with dP_alpha and dP_beta (symmetric); none for Hartree-Fock.
      std::function<std::array<Eigen::MatrixXd, 2>(
          const Eigen::MatrixXd& dP_alpha,
          const Eigen::MatrixXd& dP_beta)> xc;
    };


    /* Implementacja interfejsu CPHF_linearResponse dla wersji otwartopowlokowej:
     */
    class CPHF_linearResponse_UHF: public CPHF_linearResponse {
    private:
      const unsigned N;
      const unsigned Nocc_alpha;
      const unsigned Nocc_beta;
      const unsigned Nvirt_alpha;
      const unsigned Nvirt_beta;
      const Eigen::MatrixXd matS;
      const Eigen::MatrixXd matFreeC_alpha;
      const Eigen::MatrixXd matFreeC_beta;
      const Eigen::VectorXd vecFreeEorb_alpha;
      const Eigen::VectorXd vecFreeEorb_beta;
      const std::shared_ptr<const core::System> system;
      Eigen::MatrixXd Dkappa_over_Dx[2];
      void * ctx_ptr;
    public:
      CPHF_linearResponse_UHF(std::shared_ptr<const core::System> system,
            std::shared_ptr<const core::TwoElectronIntegralEngineFactory> ie_factory, 
            const Eigen::MatrixXd& mo_coeffs_alpha,
            const Eigen::MatrixXd& mo_coeffs_beta,
            const Eigen::VectorXd& mo_energies_alpha,
            const Eigen::VectorXd& mo_energies_beta,
            const TwoElectronResponse& response = TwoElectronResponse());
      CPHF_linearResponse_UHF(const CPHF_linearResponse_UHF &) = delete;
      const CPHF_linearResponse_UHF & operator=(const CPHF_linearResponse_UHF &) = delete;
      ~ CPHF_linearResponse_UHF(); 
      void solveCPHFequations_given_DDE(
                const Eigen::MatrixXd & DDE_over_DxDkappa_alpha,
                const Eigen::MatrixXd & DDE_over_DxDkappa_beta) override;
      Eigen::MatrixXd get_solution(core::Spin) const override;
      bool is_restricted() const override;
      std::vector<std::size_t> irreps() const override;
    };


    /* Implementacja interfejsu CPHF_linearResponse dla wersji zamknietopowlokowej:
     */
    class CPHF_linearResponse_RHF: public CPHF_linearResponse {
    private:
      const unsigned N;
      const unsigned Nocc;
      const unsigned Nvirt;
      const Eigen::MatrixXd matS;
      const Eigen::MatrixXd matFreeC;
      const Eigen::VectorXd vecFreeEorb;
      const std::shared_ptr<const core::System> system;
      Eigen::MatrixXd Dkappa_over_Dx;
      void * ctx_ptr;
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
      CPHF_linearResponse_RHF(const CPHF_linearResponse_RHF &) = delete;
      const CPHF_linearResponse_RHF & operator=(const CPHF_linearResponse_RHF &) = delete;
      ~ CPHF_linearResponse_RHF();
      void solveCPHFequations_given_DDE(
		const Eigen::MatrixXd & DDE_over_DxDkappa_alpha,
                const Eigen::MatrixXd & DDE_over_DxDkappa_beta) override;
      Eigen::MatrixXd get_solution(core::Spin) const override;
      bool is_restricted() const override;
      std::vector<std::size_t> irreps() const override;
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
