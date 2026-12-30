/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// geometry_minimizer::minimize() implemented with DL-FIND, through the C
// interface of libdlfind (https://github.com/digital-chemistry-laboratory/
// libdlfind).  DL-FIND is LGPL-3.0-or-later; niedoida links to it as a shared
// library.  This is the only file that knows DL-FIND.
//
// DL-FIND minimizes with L-BFGS and an energy-based trust radius, in
// Cartesian or delocalized internal coordinates.  It is driven through
// callbacks: it asks for its parameters, then for the energy and gradient at
// each point it visits, until it converges or reaches its limit of cycles.
//
// The callbacks below follow the Fortran interfaces in libdlfind's
// mod_api.f90, which pass some integers and reals by value; libdlfind.h
// declares them all as pointers.  So the callbacks are converted to the
// pointer types of libdlfind.h only to be handed to api_dl_find.

#include "niedoida/geometry_minimizer.hpp"

#include <algorithm>
#include <climits>
#include <csetjmp>
#include <exception>
#include <stdexcept>
#include <string>

extern "C" {
#include <libdlfind.h>
}

namespace niedoida {
    namespace geometry_minimizer {
        namespace {

            // DL-FIND's callbacks get no pointer to user data, and DL-FIND
            // keeps its own state in Fortran module variables, so there is
            // only ever one run, reached through `run`.
            struct Run {
                const std::vector<unsigned>& atomic_numbers;
                const Eigen::VectorXd& start;
                const EnergyAndGradient& energy_and_gradient;
                const Options& options;
                bool internal;

                std::size_t evaluations = 0;
                // the last geometry evaluated, its energy and gradient
                Eigen::VectorXd x;
                double energy = 0;
                Eigen::VectorXd g;
                // DL-FIND asked for one evaluation more than allowed
                bool out_of_evaluations = false;
                // what energy_and_gradient threw, if it did
                std::exception_ptr error;
                // where dlf_error_callback returns to
                std::jmp_buf on_failure;
            };

            Run* run = nullptr;

            // Set once DL-FIND has been left through dlf_error_callback.
            // Its Fortran state was not cleaned up then, so it must not be
            // run again in this process.
            bool unusable = false;

            // DL-FIND reports any failure, a failed energy evaluation
            // included, by calling dlf_error, which calls this and then
            // stops the program ("error stop").  Return to call_dl_find
            // instead.  Only Fortran frames lie between the two, so no C++
            // destructor is skipped.
            extern "C" void dlf_error_callback()
            {
                std::longjmp(run->on_failure, 1);
            }

            extern "C" void dlf_get_gradient_callback(int nvar,
                                                      const double* coords,
                                                      double* energy,
                                                      double* gradient,
                                                      int /* iimage */,
                                                      int /* kiter */,
                                                      int* status)
            {
                try {
                    if (run->evaluations == run->options.max_evaluations)
                        // the cycle past the limit (see max_cycles): any
                        // numbers will do, DL-FIND stops after it
                        run->out_of_evaluations = true;
                    else {
                        ++run->evaluations;
                        run->x = Eigen::Map<const Eigen::VectorXd>(coords, nvar);
                        run->g.resize(nvar);
                        run->energy = run->energy_and_gradient(run->x, run->g);
                        if (run->g.size() != nvar)
                            throw std::logic_error("geometry_minimizer: "
                                                   "gradient of the wrong size");
                    }
                    *energy = run->energy;
                    Eigen::Map<Eigen::VectorXd>(gradient, nvar) = run->g;
                    *status = 0;
                    // An exception must not unwind through Fortran.  The
                    // others, std::bad_alloc above all, end the program
                    // where they are thrown, see FailureHandler.
                } catch (const std::runtime_error&) {
                    run->error = std::current_exception();
                    *status = 1;
                } catch (const std::logic_error&) {
                    run->error = std::current_exception();
                    *status = 1;
                }
            }

            // Not asked for by an L-BFGS minimization; fail if they are.
            extern "C" void dlf_get_hessian_callback(const int*,
                                                     const double*,
                                                     double*,
                                                     int* status)
            {
                *status = 1;
            }

            extern "C" void dlf_get_multistate_gradients_callback(int,
                                                                  const double*,
                                                                  double*,
                                                                  double*,
                                                                  double*,
                                                                  int,
                                                                  int,
                                                                  int* status)
            {
                *status = 1;
            }

            // DL-FIND's limit of cycles, each of which evaluates the energy
            // once.  DL-FIND does not say whether it stopped because it
            // converged or because it reached the limit, so it gets one cycle
            // more than allowed: a run that enters it has not converged.
            int max_cycles(const Options& options)
            {
                return int(std::min<std::size_t>(options.max_evaluations,
                                                 INT_MAX - 1)) +
                    1;
            }

            // DL-FIND has set most parameters to "use the default" before
            // calling this, and only those that matter here are changed;
            // but it leaves some counts uninitialised, so every count of
            // optional input (constraints, frames, masses, ...) is set too.
            extern "C" void
            dlf_get_params_callback(int nvar,
                                    int /* nvar2 */,
                                    int /* nspec */,
                                    double* coords,
                                    double* /* coords2 */,
                                    int* spec,
                                    int* ierr,
                                    double* tolerance,
                                    int* printl,
                                    int* maxcycle,
                                    int* maxene,
                                    int* tatoms,
                                    int* icoord,
                                    int* iopt,
                                    int* /* iline */,
                                    double* /* maxstep */,
                                    double* /* scalestep */,
                                    int* /* lbfgs_mem */,
                                    int* /* nimage */,
                                    double* /* nebk */,
                                    int* dump,
                                    int* restart,
                                    int* nz,
                                    int* ncons,
                                    int* nconn,
                                    int* /* update */,
                                    int* /* maxupd */,
                                    double* /* delta */,
                                    double* /* soft */,
                                    int* /* inithessian */,
                                    int* /* carthessian */,
                                    int* tsrel,
                                    int* /* maxrot */,
                                    double* /* tolrot */,
                                    int* nframe,
                                    int* nmass,
                                    int* nweight,
                                    double* /* timestep */,
                                    double* /* fric0 */,
                                    double* /* fricfac */,
                                    double* /* fricp */,
                                    int* /* imultistate */,
                                    int* /* state_i */,
                                    int* /* state_j */,
                                    double* /* pf_c1 */,
                                    double* /* pf_c2 */,
                                    double* /* gp_c3 */,
                                    double* /* gp_c4 */,
                                    double* /* ln_t1 */,
                                    double* /* ln_t2 */,
                                    int* printf,
                                    double* /* tolerance_e */,
                                    double* /* distort */,
                                    int* /* massweight */,
                                    double* /* minstep */,
                                    int* /* maxdump */,
                                    int* /* task */,
                                    double* /* temperature */,
                                    int* /* po_pop_size */,
                                    double* /* po_radius */,
                                    double* /* po_contraction */,
                                    double* /* po_tolerance_r */,
                                    double* /* po_tolerance_g */,
                                    int* /* po_distribution */,
                                    int* /* po_maxcycle */,
                                    int* /* po_init_pop_size */,
                                    int* /* po_reset */,
                                    double* /* po_mutation_rate */,
                                    double* /* po_death_rate */,
                                    double* /* po_scalefac */,
                                    int* /* po_nsave */,
                                    int* ntasks,
                                    int* /* tdlf_farm */,
                                    int* /* n_po_scaling */,
                                    double* /* neb_climb_test */,
                                    double* /* neb_freeze_test */,
                                    int* /* nzero */,
                                    int* /* coupled_states */,
                                    int* /* qtsflag */,
                                    int* imicroiter,
                                    int* /* maxmicrocycle */,
                                    int* /* micro_esp_fit */)
            {
                const int nat = int(run->atomic_numbers.size());

                Eigen::Map<Eigen::VectorXd>(coords, nvar) = run->start;

                // spec: per atom, the residue (0: Cartesian; 1: all atoms in
                // one set of delocalized internal coordinates), then the
                // nuclear charges, then per atom the microiterative region
                // (unused here)
                for (int a = 0; a < nat; ++a) {
                    spec[a] = run->internal ? 1 : 0;
                    spec[nat + a] = int(run->atomic_numbers[a]);
                    spec[2 * nat + a] = 0;
                }
                *nz = nat;
                *ncons = 0;
                *nconn = 0;
                *nframe = 0;
                *nmass = 0;
                *nweight = 0;
                *tsrel = 0;
                *imicroiter = 0;

                *tatoms = 1;                     // the variables are atoms
                *icoord = run->internal ? 3 : 0; // DLC or Cartesian
                *iopt = 3;                       // L-BFGS
                *tolerance = run->options.gradient_tolerance;
                *maxcycle = max_cycles(run->options);
                *maxene = max_cycles(run->options); // the default is 100000
                *ntasks = 1; // one task farm
                *printl = 0; // no output
                *printf = 0; // no files
                *dump = 0;   // no checkpoints
                *restart = 0;
                *ierr = 0;
            }

            extern "C" void
            dlf_put_coords_callback(int, int, double, const double*, int)
            {
            }

            extern "C" void dlf_update_callback() {}

            // a callback as the type libdlfind.h gives its parameter
            template <typename T, typename F> T as(F* f)
            {
                return reinterpret_cast<T>(reinterpret_cast<void (*)()>(f));
            }

            // Runs DL-FIND; false if it failed and left through
            // dlf_error_callback.  Nothing here may need destruction when
            // longjmp returns to the setjmp.
            bool call_dl_find(int nvar, int nspec)
            {
                if (setjmp(run->on_failure) != 0)
                    return false;

                // libdlfind.h also gives the gradient callback the type of
                // dlf_error; Fortran converts each back to its interface
                api_dl_find(nvar,
                            0,
                            nspec,
                            1,
                            dlf_error_callback,
                            as<c_dlf_error>(dlf_get_gradient_callback),
                            as<c_dlf_get_hessian>(dlf_get_hessian_callback),
                            as<c_dlf_get_multistate_gradients>(
                                dlf_get_multistate_gradients_callback),
                            as<c_dlf_get_params>(dlf_get_params_callback),
                            as<c_dlf_put_coords>(dlf_put_coords_callback),
                            dlf_update_callback);
                return true;
            }
        }

        Result minimize(const std::vector<unsigned>& atomic_numbers,
                        Eigen::VectorXd& x,
                        const EnergyAndGradient& energy_and_gradient,
                        const Options& options)
        {
            if (unusable)
                throw std::runtime_error(
                    "DL-FIND cannot run again after a failed geometry "
                    "optimization in the same process");
            if (run)
                throw std::logic_error("DL-FIND is already running");

            const std::size_t nat = atomic_numbers.size();
            if (nat == 0 || x.size() != Eigen::Index(3 * nat))
                throw std::invalid_argument(
                    "geometry_minimizer: coordinates do not match the atoms");
            if (options.max_evaluations == 0)
                throw std::invalid_argument(
                    "geometry_minimizer: no evaluations allowed");

            // a single atom has no internal coordinates
            const bool internal =
                options.coordinates == Coordinates::DELOCALIZED_INTERNAL &&
                nat > 1;

            Run r{atomic_numbers,
                  x,
                  energy_and_gradient,
                  options,
                  internal,
                  0,
                  {},
                  0,
                  {},
                  false,
                  {},
                  {}};
            run = &r;
            const bool finished = call_dl_find(int(3 * nat), int(3 * nat));
            run = nullptr;

            if (!finished) {
                unusable = true;
                if (r.error)
                    std::rethrow_exception(r.error);
                // a failure in the cycle past the limit does not matter
                if (!r.out_of_evaluations)
                    throw std::runtime_error("DL-FIND failed: see its message "
                                             "on the standard output");
            }

            x = r.x;

            return {!r.out_of_evaluations, r.evaluations};
        }
    }
}
