/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_GTO_KIT_DEFAULT_INTEGRAL_ENGINES_HPP
#define NIEDOIDA_GTO_KIT_DEFAULT_INTEGRAL_ENGINES_HPP

/* The integral engines the program uses, chosen when niedoida is
   configured: with NIEDOIDA_USE_LIBINT=ON libint computes the one-electron
   integrals, the four-centre ERIs and the two- and three-centre ERIs of
   density fitting; otherwise the built-in OS1 engines do.

   Integrals libint does not provide, or that the libint backend does not
   cover yet, always come from the built-in engines: Poisson-basis
   integrals, multipole integrals (and with them the uniform electric
   field potential), and all integral derivatives (gradients, Hessians,
   CPHF).  Both engines follow the same conventions, so the results can be
   combined freely.  */

#include "gto_kit/integral_engine_config.hpp"
#include "gto_kit/os1_efield.hpp"
#include "gto_kit/os1_integral_engine_factory.hpp"

#ifdef NIEDOIDA_USE_LIBINT
#    include "gto_kit/libint_integral_engine_factory.hpp"
#endif

namespace niedoida {
    namespace gto {
#ifdef NIEDOIDA_USE_LIBINT
        constexpr const char* default_integral_engine_name = "libint";

        using DefaultOneElectronIntegralEngineFactory =
            LibintOneElectronIntegralEngineFactory;
        using DefaultTwoElectronIntegralEngineFactory =
            LibintTwoElectronIntegralEngineFactory;
        using DefaultQuasiTwoElectronIntegralEngineFactory =
            LibintQuasiTwoElectronIntegralEngineFactory;
        using DefaultPostHFQuasiTwoElectronIntegralEngineFactory =
            PostHFLibintQuasiTwoElectronIntegralEngineFactory;
        using DefaultNucPotentialFactory = LibintNucPotentialFactory;
        using DefaultExtChrgsPotentialFactory = LibintExtChrgsPotentialFactory;
#else
        constexpr const char* default_integral_engine_name = "OS1";

        using DefaultOneElectronIntegralEngineFactory =
            OS1OneElectronIntegralEngineFactory;
        using DefaultTwoElectronIntegralEngineFactory =
            OS1TwoElectronIntegralEngineFactory;
        using DefaultQuasiTwoElectronIntegralEngineFactory =
            OS1QuasiTwoElectronIntegralEngineFactory;
        using DefaultPostHFQuasiTwoElectronIntegralEngineFactory =
            PostHFOS1QuasiTwoElectronIntegralEngineFactory;
        using DefaultNucPotentialFactory = OS1NucPotentialFactory;
        using DefaultExtChrgsPotentialFactory = OS1ExtChrgsPotentialFactory;
#endif
        // no libint counterparts (yet)
        using DefaultPoissonTwoElectronIntegralEngineFactory =
            OS1PoissonTwoElectronIntegralEngineFactory;
        using DefaultUEFPotentialFactory = OS1UEFPotentialFactory;
    }
}

#endif
