# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.

cmake_minimum_required (VERSION 3.21)

project (LIBGTO_D2_KIT VERSION 0.1 LANGUAGES CXX)

set (HDRS
    include/gto_d2_kit/d2_kinetic.hpp
    include/gto_d2_kit/d2_kinetic_matrix.hpp
    include/gto_d2_kit/d2_ne_dd_AA.hpp
    include/gto_d2_kit/d2_ne_dd_AB.hpp
    include/gto_d2_kit/d2_ne_dd_AC.hpp
    include/gto_d2_kit/d2_ne_dd_BB.hpp
    include/gto_d2_kit/d2_ne_dd_BC.hpp
    include/gto_d2_kit/d2_ne_dd_CC.hpp
    include/gto_d2_kit/d2_ne_dp_AA.hpp
    include/gto_d2_kit/d2_ne_dp_AB.hpp
    include/gto_d2_kit/d2_ne_dp_AC.hpp
    include/gto_d2_kit/d2_ne_dp_BB.hpp
    include/gto_d2_kit/d2_ne_dp_BC.hpp
    include/gto_d2_kit/d2_ne_dp_CC.hpp
    include/gto_d2_kit/d2_ne_ds_AA.hpp
    include/gto_d2_kit/d2_ne_ds_AB.hpp
    include/gto_d2_kit/d2_ne_ds_AC.hpp
    include/gto_d2_kit/d2_ne_ds_BB.hpp
    include/gto_d2_kit/d2_ne_ds_BC.hpp
    include/gto_d2_kit/d2_ne_ds_CC.hpp
    include/gto_d2_kit/d2_ne_matrix.hpp
    include/gto_d2_kit/d2_ne_pd_AA.hpp
    include/gto_d2_kit/d2_ne_pd_AB.hpp
    include/gto_d2_kit/d2_ne_pd_AC.hpp
    include/gto_d2_kit/d2_ne_pd_BB.hpp
    include/gto_d2_kit/d2_ne_pd_BC.hpp
    include/gto_d2_kit/d2_ne_pd_CC.hpp
    include/gto_d2_kit/d2_ne_pp_AA.hpp
    include/gto_d2_kit/d2_ne_pp_AB.hpp
    include/gto_d2_kit/d2_ne_pp_AC.hpp
    include/gto_d2_kit/d2_ne_pp_BB.hpp
    include/gto_d2_kit/d2_ne_pp_BC.hpp
    include/gto_d2_kit/d2_ne_pp_CC.hpp
    include/gto_d2_kit/d2_ne_ps_AA.hpp
    include/gto_d2_kit/d2_ne_ps_AB.hpp
    include/gto_d2_kit/d2_ne_ps_AC.hpp
    include/gto_d2_kit/d2_ne_ps_BB.hpp
    include/gto_d2_kit/d2_ne_ps_BC.hpp
    include/gto_d2_kit/d2_ne_ps_CC.hpp
    include/gto_d2_kit/d2_ne_sd_AA.hpp
    include/gto_d2_kit/d2_ne_sd_AB.hpp
    include/gto_d2_kit/d2_ne_sd_AC.hpp
    include/gto_d2_kit/d2_ne_sd_BB.hpp
    include/gto_d2_kit/d2_ne_sd_BC.hpp
    include/gto_d2_kit/d2_ne_sd_CC.hpp
    include/gto_d2_kit/d2_ne_sp_AA.hpp
    include/gto_d2_kit/d2_ne_sp_AB.hpp
    include/gto_d2_kit/d2_ne_sp_AC.hpp
    include/gto_d2_kit/d2_ne_sp_BB.hpp
    include/gto_d2_kit/d2_ne_sp_BC.hpp
    include/gto_d2_kit/d2_ne_sp_CC.hpp
    include/gto_d2_kit/d2_ne_ss_AA.hpp
    include/gto_d2_kit/d2_ne_ss_AB.hpp
    include/gto_d2_kit/d2_ne_ss_AC.hpp
    include/gto_d2_kit/d2_ne_ss_BB.hpp
    include/gto_d2_kit/d2_ne_ss_BC.hpp
    include/gto_d2_kit/d2_ne_ss_CC.hpp
    include/gto_d2_kit/d2_overlap.hpp
    include/gto_d2_kit/d2_overlap_matrix.hpp
    include/gto_d2_kit/eri_hessian.hpp)

set (SRCS
    src/d2_kinetic.ey.cpp
    src/d2_ne_dd_AA.ey.cpp
    src/d2_ne_dd_AB.ey.cpp
    src/d2_ne_dd_AC.ey.cpp
    src/d2_ne_dd_BA.cpp
    src/d2_ne_dd_BB.ey.cpp
    src/d2_ne_dd_BC.ey.cpp
    src/d2_ne_dd_CA.cpp
    src/d2_ne_dd_CB.cpp
    src/d2_ne_dd_CC.ey.cpp
    src/d2_ne_dp_AA.ey.cpp
    src/d2_ne_dp_AB.ey.cpp
    src/d2_ne_dp_AC.ey.cpp
    src/d2_ne_dp_BA.cpp
    src/d2_ne_dp_BB.ey.cpp
    src/d2_ne_dp_BC.ey.cpp
    src/d2_ne_dp_CA.cpp
    src/d2_ne_dp_CB.cpp
    src/d2_ne_dp_CC.ey.cpp
    src/d2_ne_ds_AA.ey.cpp
    src/d2_ne_ds_AB.ey.cpp
    src/d2_ne_ds_AC.ey.cpp
    src/d2_ne_ds_BA.cpp
    src/d2_ne_ds_BB.ey.cpp
    src/d2_ne_ds_BC.ey.cpp
    src/d2_ne_ds_CA.cpp
    src/d2_ne_ds_CB.cpp
    src/d2_ne_ds_CC.ey.cpp
    src/d2_ne_pd_AA.ey.cpp
    src/d2_ne_pd_AB.ey.cpp
    src/d2_ne_pd_AC.ey.cpp
    src/d2_ne_pd_BA.cpp
    src/d2_ne_pd_BB.ey.cpp
    src/d2_ne_pd_BC.ey.cpp
    src/d2_ne_pd_CA.cpp
    src/d2_ne_pd_CB.cpp
    src/d2_ne_pd_CC.ey.cpp
    src/d2_ne_pp_AA.ey.cpp
    src/d2_ne_pp_AB.ey.cpp
    src/d2_ne_pp_AC.ey.cpp
    src/d2_ne_pp_BA.cpp
    src/d2_ne_pp_BB.ey.cpp
    src/d2_ne_pp_BC.ey.cpp
    src/d2_ne_pp_CA.cpp
    src/d2_ne_pp_CB.cpp
    src/d2_ne_pp_CC.ey.cpp
    src/d2_ne_ps_AA.ey.cpp
    src/d2_ne_ps_AB.ey.cpp
    src/d2_ne_ps_AC.ey.cpp
    src/d2_ne_ps_BA.cpp
    src/d2_ne_ps_BB.ey.cpp
    src/d2_ne_ps_BC.ey.cpp
    src/d2_ne_ps_CA.cpp
    src/d2_ne_ps_CB.cpp
    src/d2_ne_ps_CC.ey.cpp
    src/d2_ne_sd_AA.ey.cpp
    src/d2_ne_sd_AB.ey.cpp
    src/d2_ne_sd_AC.ey.cpp
    src/d2_ne_sd_BA.cpp
    src/d2_ne_sd_BB.ey.cpp
    src/d2_ne_sd_BC.ey.cpp
    src/d2_ne_sd_CA.cpp
    src/d2_ne_sd_CB.cpp
    src/d2_ne_sd_CC.ey.cpp
    src/d2_ne_sp_AA.ey.cpp
    src/d2_ne_sp_AB.ey.cpp
    src/d2_ne_sp_AC.ey.cpp
    src/d2_ne_sp_BA.cpp
    src/d2_ne_sp_BB.ey.cpp
    src/d2_ne_sp_BC.ey.cpp
    src/d2_ne_sp_CA.cpp
    src/d2_ne_sp_CB.cpp
    src/d2_ne_sp_CC.ey.cpp
    src/d2_ne_ss_AA.ey.cpp
    src/d2_ne_ss_AB.ey.cpp
    src/d2_ne_ss_AC.ey.cpp
    src/d2_ne_ss_BA.cpp
    src/d2_ne_ss_BB.ey.cpp
    src/d2_ne_ss_BC.ey.cpp
    src/d2_ne_ss_CA.cpp
    src/d2_ne_ss_CB.cpp
    src/d2_ne_ss_CC.ey.cpp
    src/d2_overlap.ey.cpp
    src/eri_hessian.cpp
    src/eri_hessian_stages.hpp
    src/eri_hessian_unrolled.hpp)

# the stages of eri_hessian written out for some types of quartets
include (eri_hessian_unrolled.cmake)
list (APPEND SRCS ${ERI_HESSIAN_UNROLLED_SRCS})

add_library (gto_d2_kit ${SRCS} ${HDRS})
target_include_directories (gto_d2_kit PUBLIC include)
target_link_libraries (gto_d2_kit misc_kit)
enable_testing ()
add_subdirectory (test)
