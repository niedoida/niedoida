/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_IO_KIT_SIMPLE_LOGGER_HPP
#define NIEDOIDA_IO_KIT_SIMPLE_LOGGER_HPP

#include <iostream>

#include <boost/timer/timer.hpp>

#include "logger.hpp"

namespace niedoida {
    namespace io {
        class SimpleLogger: public Logger {
        public:
            SimpleLogger(const SimpleLogger&) = delete;
            SimpleLogger& operator=(const SimpleLogger&) = delete;
            SimpleLogger(std::ostream&, const std::string&);
            ~SimpleLogger();
            
            std::unique_ptr<Logger> sublogger(const std::string& name) override;
            
            VerbosityLevel set_verbosity(VerbosityLevel) override;
            
            void write(VerbosityLevel,
                       const std::string&,
                       bool
                ) override;

            void write(VerbosityLevel,
                       const std::string&,
                       int,
                       const std::string& format = DEFAULT_INT_FORMAT
                ) override;

            void write(VerbosityLevel,
                       const std::string&,
                       std::size_t,
                       const std::string& format = DEFAULT_INT_FORMAT
                ) override;

            void write(VerbosityLevel,
                       const std::string&,
                       double,
                       const std::string& format = DEFAULT_DOUBLE_FORMAT
                ) override;

            void write(VerbosityLevel,
                       const std::string&,
                       const std::string&,
                       const std::string& format = DEFAULT_STRING_FORMAT
                ) override;

            using Logger::write;

        protected:
            void write_vector(VerbosityLevel,
                              const std::string&,
                              const Eigen::VectorXd&,
                              const VectorFormatInfo&) override;

            void write_matrix(VerbosityLevel,
                              const std::string&,
                              const Eigen::MatrixXd&,
                              const MatrixFormatInfo&) override;

        private:
            VerbosityLevel _vl;
            std::ostream& _os;
            std::string _s;
            boost::timer::cpu_timer _t;
        };
    }
}

#endif
