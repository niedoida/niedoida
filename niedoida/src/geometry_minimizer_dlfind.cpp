/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

// geometry_minimizer::minimize() implemented with DL-FIND, through the C
// interface of libdlfind (https://github.com/digital-chemistry-laboratory/
// libdlfind).  DL-FIND is LGPL-3.0-or-later; niedoida links to it as a shared
// library.  This is the only file that knows DL-FIND.
//
// DL-FIND minimizes with L-BFGS and an energy-based trust radius, in
// Cartesian or internal coordinates.  It is driven through callbacks: it asks
// for its parameters, then for the energy and gradient at each point it
// visits, until it converges or reaches its limit of cycles.
//
// The callbacks below follow the Fortran interfaces in libdlfind's
// mod_api.f90, which pass some integers and reals by value; libdlfind.h
// declares them all as pointers.  So the callbacks are converted to the
// pointer types of libdlfind.h only to be handed to api_dl_find.

#include "niedoida/geometry_minimizer.hpp"

#include <algorithm>
#include <climits>
#include <cmath>
#include <csetjmp>
#include <exception>
#include <numeric>
#include <stdexcept>
#include <string>

#include "io_kit/log.hpp"

extern "C" {
#include <libdlfind.h>
}

namespace niedoida {
    namespace geometry_minimizer {
        namespace {

            // The coordinates DL-FIND works in, with its numbers for them
            // (icoord).
            enum CoordinateSystem {
                CARTESIAN = 0,
                // Delocalized internal coordinates.  DL-FIND always takes
                // 3N-6 of them.  A linear molecule needs 3N-5, and the one
                // left out can be a stretch: DL-FIND then neither sees the
                // force along it nor misses it when it tests convergence.
                DELOCALIZED_INTERNAL = 3,
                // Hybrid delocalized internal coordinates: made of the
                // internal and the Cartesian ones, 3N of them, so that
                // nothing is left out.
                HYBRID_INTERNAL = 1
            };

            // Whether the atoms lie on a line, or in a chain whose angles are
            // all above 150 degrees.  Delocalized internal coordinates are
            // too few from 175 degrees on, and a molecule which gets there
            // during the minimization can make DL-FIND fail, so they are left
            // well before that.
            bool nearly_linear(const Eigen::VectorXd& x)
            {
                const double min_cos = std::sqrt(0.75); // cos(180 - 150)

                const Eigen::Map<const Eigen::Matrix3Xd> atoms(
                    x.data(), 3, x.size() / 3);

                // the atoms in their order along the line from one end of
                // the molecule to the other
                Eigen::Index end, other_end;
                (atoms.colwise() - atoms.col(0))
                    .colwise()
                    .squaredNorm()
                    .maxCoeff(&end);
                (atoms.colwise() - atoms.col(end))
                    .colwise()
                    .squaredNorm()
                    .maxCoeff(&other_end);
                const Eigen::VectorXd position =
                    atoms.transpose() * (atoms.col(other_end) - atoms.col(end));
                std::vector<Eigen::Index> order(atoms.cols());
                std::iota(order.begin(), order.end(), 0);
                std::sort(order.begin(),
                          order.end(),
                          [&position](Eigen::Index a, Eigen::Index b) {
                              return position[a] < position[b];
                          });

                for (std::size_t i = 2; i < order.size(); ++i) {
                    const Eigen::Vector3d u =
                        atoms.col(order[i - 1]) - atoms.col(order[i - 2]);
                    const Eigen::Vector3d v =
                        atoms.col(order[i]) - atoms.col(order[i - 1]);
                    if (u.dot(v) < min_cos * u.norm() * v.norm())
                        return false;
                }
                return true;
            }

            // DL-FIND's callbacks get no pointer to user data, and DL-FIND
            // keeps its own state in Fortran module variables, so there is
            // only ever one run, reached through `run`.
            struct Run {
                const std::vector<unsigned>& atomic_numbers;
                const Eigen::VectorXd& start;
                const EnergyAndGradient& energy_and_gradient;
                const Options& options;
                CoordinateSystem coordinate_system;
                // the molecule is about to become linear at x, and DL-FIND
                // has to go on from there in other coordinates
                bool left = false;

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
                    const Eigen::Map<const Eigen::VectorXd> x(coords, nvar);

                    // No energy is needed when DL-FIND is to stop.  In the
                    // cycle past the limit (see max_cycles) any numbers will
                    // do.  A minimum makes it stop before: that is how it
                    // leaves the coordinates of a run.
                    if (run->evaluations == run->options.max_evaluations)
                        run->out_of_evaluations = true;
                    else if (!run->left &&
                             run->coordinate_system == DELOCALIZED_INTERNAL &&
                             nearly_linear(x)) {
                        run->left = true;
                        run->x = x;
                        run->g = Eigen::VectorXd::Zero(nvar);
                    } else if (!run->left) {
                        ++run->evaluations;
                        run->x = x;
                        run->g.resize(nvar);
                        run->energy = run->energy_and_gradient(run->x, run->g);
                        if (run->g.size() != nvar)
                            throw std::logic_error(
                                "geometry_minimizer: "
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
            // more than are left: a run that enters it has not converged.
            int max_cycles(const Run& run)
            {
                return int(std::min<std::size_t>(run.options.max_evaluations -
                                                     run.evaluations,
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
                // one set of internal coordinates), then the nuclear charges,
                // then per atom the microiterative region (unused here)
                for (int a = 0; a < nat; ++a) {
                    spec[a] = run->coordinate_system == CARTESIAN ? 0 : 1;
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

                *tatoms = 1; // the variables are atoms
                *icoord = run->coordinate_system;
                *iopt = 3; // L-BFGS
                *tolerance = run->options.gradient_tolerance;
                *maxcycle = max_cycles(*run);
                *maxene = max_cycles(*run); // the default is 100000
                *ntasks = 1;                // one task farm
                *printl = 0;                // no output
                *printf = 0;                // no files
                *dump = 0;                  // no checkpoints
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
            const CoordinateSystem first =
                options.coordinates == Coordinates::CARTESIAN || nat == 1
                    ? CARTESIAN
                : nearly_linear(x) ? HYBRID_INTERNAL
                                   : DELOCALIZED_INTERNAL;
            if (first == HYBRID_INTERNAL)
                io::Log::instance().write(
                    io::Logger::TERSE,
                    "note",
                    std::string("linear or nearly linear molecule, hybrid "
                                "internal coordinates"));

            Run r{atomic_numbers,
                  x,
                  energy_and_gradient,
                  options,
                  first,
                  false,
                  0,
                  {},
                  0,
                  {},
                  false,
                  {},
                  {}};

            while (true) {
                run = &r;
                const bool finished = call_dl_find(int(3 * nat), int(3 * nat));
                run = nullptr;

                if (!finished) {
                    unusable = true;
                    if (r.error)
                        std::rethrow_exception(r.error);
                    // a failure in the cycle past the limit does not matter
                    if (!r.out_of_evaluations)
                        throw std::runtime_error(
                            "DL-FIND failed: see its message on the standard "
                            "output");
                }

                x = r.x;

                if (r.out_of_evaluations ||
                    r.coordinate_system != DELOCALIZED_INTERNAL)
                    break;

                if (!r.left) {
                    // DL-FIND tests the gradient in its own coordinates,
                    // which need not show every force.  Those they show are
                    // a little above the tolerance at times, as the units
                    // differ.
                    if (r.g.cwiseAbs().maxCoeff() <=
                        5 * options.gradient_tolerance)
                        break;

                    if (r.evaluations == options.max_evaluations) {
                        r.out_of_evaluations = true;
                        break;
                    }
                }

                // go on from here
                io::Log::instance().write(
                    io::Logger::TERSE,
                    "note",
                    std::string(r.left
                                    ? "nearly linear molecule"
                                    : "forces left in cartesian coordinates") +
                        ", continued in hybrid internal coordinates");
                r.coordinate_system = HYBRID_INTERNAL;
                r.left = false;
            }

            return {!r.out_of_evaluations, r.evaluations};
        }
    }
}
