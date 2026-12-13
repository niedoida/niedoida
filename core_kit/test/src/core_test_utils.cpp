/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "core_test_utils.hpp"
#include "compat_kit/g94_basis_set_builder.hpp"
#include "compat_kit/molcas_basis_set_builder.hpp"
#include "misc_kit/linear_algebra.hpp"

namespace la = niedoida::la;

std::unique_ptr<niedoida::core::BasisSetBuilder> create_bs_builder(
    std::string format,
    std::istream& is )
{
    std::unique_ptr<niedoida::core::BasisSetBuilder> basis_set_builder;

    if( format == "g94" )
        basis_set_builder.reset( new niedoida::compat::G94BasisSetBuilder( is ) );
    else if( format == "molcas" )
        basis_set_builder.reset( new niedoida::compat::MolcasBasisSetBuilder( is ) );
    else {
        throw std::runtime_error( std::string( "unsupported basis set format: " ) + format );
    }

    return basis_set_builder;
}

Eigen::MatrixXd orthonormalize_basis( const Eigen::MatrixXd& S, double threshold )
{
    const std::size_t n = S.rows();
    Eigen::VectorXd lambda;
    Eigen::MatrixXd beta;
    la::eig_sym( lambda, beta, S );

    std::size_t m = 0;
    while( lambda( m ) < threshold && m < n - 1 )
        m++;

    beta = beta.middleCols(m, (n - 1) - m + 1).eval();

    for( std::size_t i=0; i < n - m; ++i )
        beta.col( i ) /= std::sqrt( lambda( i + m ) );

    return beta;
}