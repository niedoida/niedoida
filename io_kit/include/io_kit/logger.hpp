/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef NIEDOIDA_IO_KIT_LOGGER_HPP
#define NIEDOIDA_IO_KIT_LOGGER_HPP

#include <optional>
#include <memory>
#include <string>
#include <vector>

#include <Eigen/Core>

namespace niedoida {
    namespace io {
        class Logger {
        public:
            virtual ~Logger()  = default;

            virtual std::unique_ptr<Logger> sublogger(const std::string& name) = 0;

            enum VerbosityLevel {
                TERSE,
                NORMAL,
                VERBOSE,
                DEBUG
            };

            virtual VerbosityLevel set_verbosity(VerbosityLevel) = 0;
            
            struct VectorFormatInfo {
                std::string element_format;
                std::optional<std::vector<std::string> > labels;
            };

            struct MatrixFormatInfo {
                std::string element_format;
                std::optional<std::vector<std::string> > row_labels;
                std::optional<std::vector<std::string> > column_labels;
            };

            static const std::string DEFAULT_STRING_FORMAT;
            static const std::string DEFAULT_INT_FORMAT;
            static const std::string DEFAULT_DOUBLE_FORMAT;
            static const VectorFormatInfo DEFAULT_VECTOR_FORMAT;
            static const MatrixFormatInfo DEFAULT_MATRIX_FORMAT;

            
            virtual void write(VerbosityLevel,
                               const std::string& element_name,
                               bool
                ) = 0;

            virtual void write(VerbosityLevel,
                               const std::string& element_name,
                               int,
                               const std::string& format = DEFAULT_INT_FORMAT
                ) = 0;

            virtual void write(VerbosityLevel,
                               const std::string& element_name,
                               std::size_t,
                               const std::string& format = DEFAULT_INT_FORMAT
                ) = 0;

            void write(VerbosityLevel vl,
                       const std::string& element_name,
                       unsigned v,
                       const std::string& format = DEFAULT_INT_FORMAT
                )
            {
                write(vl, element_name, std::size_t(v), format);
            }
            
            virtual void write(VerbosityLevel,
                               const std::string& element_name,
                               double,
                               const std::string& format = DEFAULT_DOUBLE_FORMAT
                ) = 0;

            virtual void write(VerbosityLevel,
                               const std::string& element_name,
                               const std::string&,
                               const std::string& format = DEFAULT_STRING_FORMAT
                ) = 0;

            void write(VerbosityLevel vl,
                       const std::string& element_name,
                       const char* s,
                       const std::string& format = DEFAULT_STRING_FORMAT)
            {
                write(vl, element_name, std::string(s), format);
            }
            
            /**
             * Writes a vector or a matrix.  Any Eigen expression is accepted;
             * column vectors (compile-time single column) are printed as
             * vectors, everything else as matrices.
             */
            template <typename Derived>
            void write(VerbosityLevel vl,
                       const std::string& element_name,
                       const Eigen::MatrixBase<Derived>& x)
            {
                if constexpr (Derived::ColsAtCompileTime == 1)
                    write_vector(vl, element_name, x, DEFAULT_VECTOR_FORMAT);
                else
                    write_matrix(vl, element_name, x, DEFAULT_MATRIX_FORMAT);
            }

            template <typename Derived>
            void write(VerbosityLevel vl,
                       const std::string& element_name,
                       const Eigen::MatrixBase<Derived>& x,
                       const VectorFormatInfo& format)
            {
                write_vector(vl, element_name, x, format);
            }

            template <typename Derived>
            void write(VerbosityLevel vl,
                       const std::string& element_name,
                       const Eigen::MatrixBase<Derived>& x,
                       const MatrixFormatInfo& format)
            {
                write_matrix(vl, element_name, x, format);
            }

        protected:
            virtual void write_vector(VerbosityLevel,
                                      const std::string& element_name,
                                      const Eigen::VectorXd&,
                                      const VectorFormatInfo&) = 0;

            virtual void write_matrix(VerbosityLevel,
                                      const std::string& element_name,
                                      const Eigen::MatrixXd&,
                                      const MatrixFormatInfo&) = 0;
        };

        

    }
}

#endif

