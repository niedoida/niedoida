/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_THEORY_HPP
#define NIEDOIDA_THEORY_HPP

#include "xc_kit/xc_methods.hpp"

#include <optional>
#include <string>

namespace niedoida {
    // The theory of a calculation: one of the methods of xc_methods.hpp,
    // Hartree-Fock among them, or the extended Hueckel theory.
    class Theory {
    public:
        // Hartree-Fock
        Theory() : _method(&xc::xc_methods().front()) {}

        // the theory of that name in the input, "eh" or that of a method
        static std::optional<Theory> from_name(const std::string& name)
        {
            const xc::XCMethod* const method =
                name == "eh" ? nullptr : xc::find_xc_method(name);
            if (!method && name != "eh")
                return std::nullopt;
            return Theory(method);
        }

        bool is_extended_hueckel() const { return !_method; }

        bool is_hf() const { return _method && !_method->functional; }

        // not for the extended Hueckel theory; valid until the program ends
        const xc::XCMethod& method() const { return *_method; }

        // in the output
        std::string display_name() const
        {
            return _method ? _method->display_name : "Extended Hueckel";
        }

    private:
        explicit Theory(const xc::XCMethod* method) : _method(method) {}

        const xc::XCMethod* _method;
    };
}

#endif
