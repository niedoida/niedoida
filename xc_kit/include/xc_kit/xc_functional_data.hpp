/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_XC_KIT_XC_FUNCTIONAL_DATA_HPP
#define NIEDOIDA_XC_KIT_XC_FUNCTIONAL_DATA_HPP

namespace niedoida {
    namespace xc {
        struct XCFunctionalData {
            XCFunctionalData():
                e(0), 
                de_dra(0), de_drb(0), 
                de_dgaa(0), de_dgab(0), de_dgbb(0),
                d2e_drara(0), d2e_drarb(0), d2e_drbrb(0),
                d2e_dragaa(0), d2e_dragab(0), d2e_dragbb(0),
                d2e_drbgaa(0), d2e_drbgab(0), d2e_drbgbb(0),
                d2e_dgaagaa(0),  d2e_dgaagab(0), d2e_dgaagbb(0),
                d2e_dgbbgab(0),  d2e_dgbbgbb(0),
                d2e_dgabgab(0),
                d3e_drarara(0),
                d3e_drararb(0),
                d3e_drarbrb(0),
                d3e_drbrbrb(0),
                d3e_draragaa(0),
                d3e_draragab(0),
                d3e_draragbb(0),
                d3e_drarbgaa(0),
                d3e_drarbgab(0),
                d3e_drarbgbb(0),
                d3e_drbrbgaa(0),
                d3e_drbrbgab(0),
                d3e_drbrbgbb(0),
                d3e_dragaagaa(0),
                d3e_dragaagab(0),
                d3e_dragaagbb(0),
                d3e_dragabgab(0),
                d3e_dragabgbb(0),
                d3e_dragbbgbb(0),
                d3e_drbgaagaa(0),
                d3e_drbgaagab(0),
                d3e_drbgaagbb(0),
                d3e_drbgabgab(0),
                d3e_drbgabgbb(0),
                d3e_drbgbbgbb(0),
                d3e_dgaagaagaa(0),
                d3e_dgaagaagab(0),
                d3e_dgaagaagbb(0),
                d3e_dgaagabgab(0),
                d3e_dgaagabgbb(0),
                d3e_dgaagbbgbb(0),
                d3e_dgabgabgab(0),
                d3e_dgabgabgbb(0),
                d3e_dgabgbbgbb(0),
                d3e_dgbbgbbgbb(0) {}

            double e;
            double de_dra;
            double de_drb;
            double de_dgaa;
            double de_dgab;
            double de_dgbb;
            double d2e_drara;
            double d2e_drarb;
            double d2e_drbrb;
            double d2e_dragaa;
            double d2e_dragab;
            double d2e_dragbb;
            double d2e_drbgaa;
            double d2e_drbgab;
            double d2e_drbgbb;
            double d2e_dgaagaa;
            double d2e_dgaagab;
            double d2e_dgaagbb;
            double d2e_dgbbgab;
            double d2e_dgbbgbb;
            double d2e_dgabgab;
            double d3e_drarara;
            double d3e_drararb;
            double d3e_drarbrb;
            double d3e_drbrbrb;
            double d3e_draragaa;
            double d3e_draragab;
            double d3e_draragbb;
            double d3e_drarbgaa;
            double d3e_drarbgab;
            double d3e_drarbgbb;
            double d3e_drbrbgaa;
            double d3e_drbrbgab;
            double d3e_drbrbgbb;
            double d3e_dragaagaa;
            double d3e_dragaagab;
            double d3e_dragaagbb;
            double d3e_dragabgab;
            double d3e_dragabgbb;
            double d3e_dragbbgbb;
            double d3e_drbgaagaa;
            double d3e_drbgaagab;
            double d3e_drbgaagbb;
            double d3e_drbgabgab;
            double d3e_drbgabgbb;
            double d3e_drbgbbgbb;
            double d3e_dgaagaagaa;
            double d3e_dgaagaagab;
            double d3e_dgaagaagbb;
            double d3e_dgaagabgab;
            double d3e_dgaagabgbb;
            double d3e_dgaagbbgbb;
            double d3e_dgabgabgab;
            double d3e_dgabgabgbb;
            double d3e_dgabgbbgbb;
            double d3e_dgbbgbbgbb;
        };

        inline
        XCFunctionalData operator * (double a, const XCFunctionalData& d)
        {
            XCFunctionalData r(d);

            r.e *= a;
            r.de_dra *= a;
            r.de_drb *= a;
            r.de_dgaa *= a;
            r.de_dgab *= a;
            r.de_dgbb *= a;
            r.d2e_drara *= a;
            r.d2e_drarb *= a;
            r.d2e_drbrb *= a;
            r.d2e_dragaa *= a; 
            r.d2e_dragab *= a; 
            r.d2e_dragbb *= a; 
            r.d2e_drbgaa *= a; 
            r.d2e_drbgab *= a; 
            r.d2e_drbgbb *= a; 
            r.d2e_dgaagaa *= a;
            r.d2e_dgaagab *= a;
            r.d2e_dgaagbb *= a;
            r.d2e_dgbbgab *= a;
            r.d2e_dgbbgbb *= a;
            r.d2e_dgabgab *= a;
            r.d3e_drarara *= a;
            r.d3e_drararb *= a;
            r.d3e_drarbrb *= a;
            r.d3e_drbrbrb *= a;
            r.d3e_draragaa *= a;
            r.d3e_draragab *= a;
            r.d3e_draragbb *= a;
            r.d3e_drarbgaa *= a;
            r.d3e_drarbgab *= a;
            r.d3e_drarbgbb *= a;
            r.d3e_drbrbgaa *= a;
            r.d3e_drbrbgab *= a;
            r.d3e_drbrbgbb *= a;
            r.d3e_dragaagaa *= a;
            r.d3e_dragaagab *= a;
            r.d3e_dragaagbb *= a;
            r.d3e_dragabgab *= a;
            r.d3e_dragabgbb *= a;
            r.d3e_dragbbgbb *= a;
            r.d3e_drbgaagaa *= a;
            r.d3e_drbgaagab *= a;
            r.d3e_drbgaagbb *= a;
            r.d3e_drbgabgab *= a;
            r.d3e_drbgabgbb *= a;
            r.d3e_drbgbbgbb *= a;
            r.d3e_dgaagaagaa *= a;
            r.d3e_dgaagaagab *= a;
            r.d3e_dgaagaagbb *= a;
            r.d3e_dgaagabgab *= a;
            r.d3e_dgaagabgbb *= a;
            r.d3e_dgaagbbgbb *= a;
            r.d3e_dgabgabgab *= a;
            r.d3e_dgabgabgbb *= a;
            r.d3e_dgabgbbgbb *= a;
            r.d3e_dgbbgbbgbb *= a;

            return r;
        }

        inline
        XCFunctionalData operator + (const XCFunctionalData& a, const XCFunctionalData& b)
        {
            XCFunctionalData r(a);

            r.e += b.e;
            r.de_dra += b.de_dra;
            r.de_drb += b.de_drb;
            r.de_dgaa += b.de_dgaa;
            r.de_dgab += b.de_dgab;
            r.de_dgbb += b.de_dgbb;
            r.d2e_drara += b.d2e_drara;
            r.d2e_drarb += b.d2e_drarb;
            r.d2e_drbrb += b.d2e_drbrb;
            r.d2e_dragaa  += b.d2e_dragaa; 
            r.d2e_dragab  += b.d2e_dragab; 
            r.d2e_dragbb  += b.d2e_dragbb; 
            r.d2e_drbgaa  += b.d2e_drbgaa; 
            r.d2e_drbgab  += b.d2e_drbgab; 
            r.d2e_drbgbb  += b.d2e_drbgbb; 
            r.d2e_dgaagaa += b.d2e_dgaagaa;
            r.d2e_dgaagab += b.d2e_dgaagab;
            r.d2e_dgaagbb += b.d2e_dgaagbb;
            r.d2e_dgbbgab += b.d2e_dgbbgab;
            r.d2e_dgbbgbb += b.d2e_dgbbgbb;
            r.d2e_dgabgab += b.d2e_dgabgab;
            r.d3e_drarara += b.d3e_drarara;
            r.d3e_drararb += b.d3e_drararb;
            r.d3e_drarbrb += b.d3e_drarbrb;
            r.d3e_drbrbrb += b.d3e_drbrbrb;
            r.d3e_draragaa += b.d3e_draragaa;
            r.d3e_draragab += b.d3e_draragab;
            r.d3e_draragbb += b.d3e_draragbb;
            r.d3e_drarbgaa += b.d3e_drarbgaa;
            r.d3e_drarbgab += b.d3e_drarbgab;
            r.d3e_drarbgbb += b.d3e_drarbgbb;
            r.d3e_drbrbgaa += b.d3e_drbrbgaa;
            r.d3e_drbrbgab += b.d3e_drbrbgab;
            r.d3e_drbrbgbb += b.d3e_drbrbgbb;
            r.d3e_dragaagaa += b.d3e_dragaagaa;
            r.d3e_dragaagab += b.d3e_dragaagab;
            r.d3e_dragaagbb += b.d3e_dragaagbb;
            r.d3e_dragabgab += b.d3e_dragabgab;
            r.d3e_dragabgbb += b.d3e_dragabgbb;
            r.d3e_dragbbgbb += b.d3e_dragbbgbb;
            r.d3e_drbgaagaa += b.d3e_drbgaagaa;
            r.d3e_drbgaagab += b.d3e_drbgaagab;
            r.d3e_drbgaagbb += b.d3e_drbgaagbb;
            r.d3e_drbgabgab += b.d3e_drbgabgab;
            r.d3e_drbgabgbb += b.d3e_drbgabgbb;
            r.d3e_drbgbbgbb += b.d3e_drbgbbgbb;
            r.d3e_dgaagaagaa += b.d3e_dgaagaagaa;
            r.d3e_dgaagaagab += b.d3e_dgaagaagab;
            r.d3e_dgaagaagbb += b.d3e_dgaagaagbb;
            r.d3e_dgaagabgab += b.d3e_dgaagabgab;
            r.d3e_dgaagabgbb += b.d3e_dgaagabgbb;
            r.d3e_dgaagbbgbb += b.d3e_dgaagbbgbb;
            r.d3e_dgabgabgab += b.d3e_dgabgabgab;
            r.d3e_dgabgabgbb += b.d3e_dgabgabgbb;
            r.d3e_dgabgbbgbb += b.d3e_dgabgbbgbb;
            r.d3e_dgbbgbbgbb += b.d3e_dgbbgbbgbb;

            return r;
        }
    }
}

#endif
