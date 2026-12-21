/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_30(double ae,
                         double be,
                         double cc,
                         double xAB,
                         double yAB,
                         double zAB,
                         double* const gx,
                         double* const gy,
                         double* const gz,
                         std::size_t matrix_size,
                         std::size_t Ai,
                         std::size_t Bi)
{
    const double C20385 = ae + be;
    const double C20388 = Pi / C20385;
    const double C20389 = std::sqrt(C20388);
    const double C20393 = std::pow(C20385, 2);
    const double C20392 = be * xAB;
    const double C20396 = be * yAB;
    const double C20399 = be * zAB;
    const double C20408 = std::pow(C20399, 2);
    const double C20407 = std::pow(C20396, 2);
    const double C20406 = 2. * C20393;
    const double C20405 = 2. * C20385;
    const double C20404 = be * xAB;
    const double C20403 = Pi / C20385;
    const double C20402 = ae + be;
    const double C20413 = C20389 * C20408;
    const double C20412 = C20389 * C20407;
    const double C20411 = C20389 / C20405;
    const double C20410 = std::sqrt(C20403);
    const double C20409 = Pi / C20402;
    const double C20416 = C20413 / C20393;
    const double C20415 = C20412 / C20393;
    const double C20414 = std::sqrt(C20409);
    const double C20418 = C20416 + C20411;
    const double C20417 = C20415 + C20411;
    const double C20071 = -(C20410 * C20404) / C20385;
    const double C20073 =
        (C20389 * std::pow(C20404, 2)) / std::pow(C20385, 2) + C20411;
    const double C20074 = -(C20389 * be * yAB) / C20385;
    const double C20075 =
        (-2. * C20389 * C20392) / C20406 -
        (((C20389 * std::pow(C20392, 2)) / C20393 + C20411) * C20392) / C20385;
    const double C20076 = -(C20389 * be * zAB) / C20385;
    const double C20199 =
        (-2. * C20389 * C20396) / C20406 - (C20417 * C20396) / C20385;
    const double C20284 =
        (-2. * C20389 * C20399) / C20406 - (C20418 * C20399) / C20385;
    const double C20087 = ae * C20076;
    const double C20086 = ae * C20074;
    const double C20085 = be * zAB;
    const double C20084 = be * yAB;
    const double C20083 = std::pow(ae, 2);
    const double C20082 = be * C20071;
    const double C20081 = be * C20073;
    const double C20080 = be * xAB;
    const double C20079 = be * C20410;
    const double C20078 = ae + be;
    const double C20077 = ae * C20071;
    const double C20101 = 2 * C20087;
    const double C20100 = 2 * C20086;
    const double C20099 = std::pow(C20080, 2);
    const double C20098 = C20080 / C20078;
    const double C20097 = std::pow(C20078, 2);
    const double C20096 = C20085 / C20078;
    const double C20095 = Pi / C20078;
    const double C20094 = C20084 / C20078;
    const double C20093 = 2 * C20082;
    const double C20092 = 2 * C20081;
    const double C20091 = C20077 * C20080;
    const double C20090 = 2 * C20079;
    const double C20089 = 2. * C20078;
    const double C20088 = 2 * C20077;
    const double C20111 = 2. * C20097;
    const double C20110 = std::pow(C20098, 2);
    const double C20109 = std::pow(C20096, 2);
    const double C20108 = std::sqrt(C20095);
    const double C20107 = 1 / C20089;
    const double C20106 = std::pow(C20094, 2);
    const double C20105 = C20088 - C20093;
    const double C20104 = 2 * C20091;
    const double C20103 = -C20090;
    const double C20102 = be * C20088;
    const double C20121 = C20108 / C20089;
    const double C20120 = C20108 * C20099;
    const double C20119 = C20110 + C20107;
    const double C20118 = C20108 * C20080;
    const double C20117 = C20109 + C20107;
    const double C20116 = C20106 + C20107;
    const double C20115 = C20105 / C20089;
    const double C20114 = C20104 / C20078;
    const double C20113 = C20103 / C20089;
    const double C20112 = 4 * C20102;
    const double C20129 = -2. * C20118;
    const double C20128 = C20120 / C20097;
    const double C20127 = C20083 * C20119;
    const double C20126 = ae * C20118;
    const double C20125 = C20083 * C20117;
    const double C20124 = C20083 * C20116;
    const double C20123 = C20113 - C20114;
    const double C20122 = -C20112;
    const double C20140 = C20129 / C20078;
    const double C20139 = C20129 / C20111;
    const double C20138 = C20128 + C20121;
    const double C20137 = 2 * C20127;
    const double C20136 = -2 * C20126;
    const double C20135 = 2 * C20125;
    const double C20134 = 2 * C20124;
    const double C20133 = C20123 * C20080;
    const double C20132 = 2 * C20123;
    const double C20131 = ae * C20123;
    const double C20130 = C20122 / C20089;
    const double C20150 = C20138 * C20080;
    const double C20149 = ae * C20138;
    const double C20148 = ae - C20137;
    const double C20147 = be * C20136;
    const double C20146 = ae - C20135;
    const double C20145 = ae - C20134;
    const double C20144 = C20133 / C20078;
    const double C20143 = C20132 - C20092;
    const double C20142 = 2 * C20131;
    const double C20141 = C20131 * C20080;
    const double C20160 = C20150 / C20078;
    const double C20159 = 2 * C20149;
    const double C20158 = C20148 * C20108;
    const double C20157 = C20147 / C20097;
    const double C20156 = C20146 * C20108;
    const double C20155 = C20145 * C20108;
    const double C20154 = C20115 - C20144;
    const double C20153 = C20143 / C20089;
    const double C20152 = be * C20142;
    const double C20151 = 2 * C20141;
    const double C20167 = C20139 - C20160;
    const double C20166 = C20159 - C20108;
    const double C20165 = C20158 / C20089;
    const double C20164 = C20158 * C20080;
    const double C20163 = C20154 * C20080;
    const double C20162 = 6 * C20152;
    const double C20161 = C20151 / C20078;
    const double C20173 = ae * C20167;
    const double C20172 = C20166 * be;
    const double C20171 = C20164 / C20078;
    const double C20170 = C20163 / C20078;
    const double C20169 = -C20162;
    const double C20168 = C20130 - C20161;
    const double C20179 = 2 * C20173;
    const double C20178 = C20172 / C20078;
    const double C20177 = C20157 - C20171;
    const double C20176 = C20153 - C20170;
    const double C20175 = C20169 / C20089;
    const double C20174 = ae * C20168;
    const double C20183 = C20179 - C20140;
    const double C20182 = C20177 * C20080;
    const double C20181 = C20177 / C20078;
    const double C20180 = C20174 * C20080;
    const double C20186 = C20183 * be;
    const double C20185 = C20182 / C20078;
    const double C20184 = 2 * C20180;
    const double C20189 = C20186 / C20078;
    const double C20188 = C20165 - C20185;
    const double C20187 = C20184 / C20078;
    const double C20191 = C20188 + C20178;
    const double C20190 = C20175 - C20187;
    const double C20192 = C20191 * C20080;
    const double C20193 = C20192 / C20078;
    const double C20194 = C20181 - C20193;
    const double C20195 = C20194 + C20189;
    const double C20209 = be * C20100;
    const double C20208 = be * C20074;
    const double C20207 = be * C20417;
    const double C20206 = C20086 * C20084;
    const double C20205 = be * C20414;
    const double C20204 = std::pow(C20084, 2);
    const double C20203 = C20155 / C20089;
    const double C20202 = C20155 * C20084;
    const double C20201 = C20108 * C20084;
    const double C20218 = 4 * C20209;
    const double C20217 = 2 * C20208;
    const double C20216 = 2 * C20207;
    const double C20215 = 2 * C20206;
    const double C20214 = 2 * C20205;
    const double C20213 = -2. * C20201;
    const double C20212 = C20108 * C20204;
    const double C20211 = C20202 / C20078;
    const double C20210 = ae * C20201;
    const double C20226 = -C20218;
    const double C20225 = C20100 - C20217;
    const double C20224 = C20215 / C20078;
    const double C20223 = -C20214;
    const double C20222 = C20213 / C20078;
    const double C20221 = C20213 / C20111;
    const double C20220 = C20212 / C20097;
    const double C20219 = -2 * C20210;
    const double C20231 = C20226 / C20089;
    const double C20230 = C20225 / C20089;
    const double C20229 = C20223 / C20089;
    const double C20228 = C20220 + C20121;
    const double C20227 = be * C20219;
    const double C20235 = C20229 - C20224;
    const double C20234 = C20228 * C20084;
    const double C20233 = ae * C20228;
    const double C20232 = C20227 / C20097;
    const double C20241 = ae * C20235;
    const double C20240 = C20235 * C20084;
    const double C20239 = 2 * C20235;
    const double C20238 = C20234 / C20078;
    const double C20237 = 2 * C20233;
    const double C20236 = C20232 - C20211;
    const double C20249 = 2 * C20241;
    const double C20248 = C20241 * C20084;
    const double C20247 = C20240 / C20078;
    const double C20246 = C20239 - C20216;
    const double C20245 = C20221 - C20238;
    const double C20244 = C20237 - C20108;
    const double C20243 = C20236 * C20084;
    const double C20242 = C20236 / C20078;
    const double C20256 = be * C20249;
    const double C20255 = 2 * C20248;
    const double C20254 = C20230 - C20247;
    const double C20253 = C20246 / C20089;
    const double C20252 = ae * C20245;
    const double C20251 = C20244 * be;
    const double C20250 = C20243 / C20078;
    const double C20262 = 6 * C20256;
    const double C20261 = C20255 / C20078;
    const double C20260 = C20254 * C20084;
    const double C20259 = 2 * C20252;
    const double C20258 = C20251 / C20078;
    const double C20257 = C20203 - C20250;
    const double C20267 = -C20262;
    const double C20266 = C20231 - C20261;
    const double C20265 = C20260 / C20078;
    const double C20264 = C20259 - C20222;
    const double C20263 = C20257 + C20258;
    const double C20272 = C20267 / C20089;
    const double C20271 = ae * C20266;
    const double C20270 = C20253 - C20265;
    const double C20269 = C20264 * be;
    const double C20268 = C20263 * C20084;
    const double C20275 = C20271 * C20084;
    const double C20274 = C20269 / C20078;
    const double C20273 = C20268 / C20078;
    const double C20277 = 2 * C20275;
    const double C20276 = C20242 - C20273;
    const double C20279 = C20277 / C20078;
    const double C20278 = C20276 + C20274;
    const double C20280 = C20272 - C20279;
    const double C20294 = be * C20101;
    const double C20293 = be * C20076;
    const double C20292 = be * C20418;
    const double C20291 = C20087 * C20085;
    const double C20290 = be * C20414;
    const double C20289 = std::pow(C20085, 2);
    const double C20288 = C20156 / C20089;
    const double C20287 = C20156 * C20085;
    const double C20286 = C20108 * C20085;
    const double C20303 = 4 * C20294;
    const double C20302 = 2 * C20293;
    const double C20301 = 2 * C20292;
    const double C20300 = 2 * C20291;
    const double C20299 = 2 * C20290;
    const double C20298 = -2. * C20286;
    const double C20297 = C20108 * C20289;
    const double C20296 = C20287 / C20078;
    const double C20295 = ae * C20286;
    const double C20311 = -C20303;
    const double C20310 = C20101 - C20302;
    const double C20309 = C20300 / C20078;
    const double C20308 = -C20299;
    const double C20307 = C20298 / C20078;
    const double C20306 = C20298 / C20111;
    const double C20305 = C20297 / C20097;
    const double C20304 = -2 * C20295;
    const double C20316 = C20311 / C20089;
    const double C20315 = C20310 / C20089;
    const double C20314 = C20308 / C20089;
    const double C20313 = C20305 + C20121;
    const double C20312 = be * C20304;
    const double C20320 = C20314 - C20309;
    const double C20319 = C20313 * C20085;
    const double C20318 = ae * C20313;
    const double C20317 = C20312 / C20097;
    const double C20326 = ae * C20320;
    const double C20325 = C20320 * C20085;
    const double C20324 = 2 * C20320;
    const double C20323 = C20319 / C20078;
    const double C20322 = 2 * C20318;
    const double C20321 = C20317 - C20296;
    const double C20334 = 2 * C20326;
    const double C20333 = C20326 * C20085;
    const double C20332 = C20325 / C20078;
    const double C20331 = C20324 - C20301;
    const double C20330 = C20306 - C20323;
    const double C20329 = C20322 - C20108;
    const double C20328 = C20321 * C20085;
    const double C20327 = C20321 / C20078;
    const double C20341 = be * C20334;
    const double C20340 = 2 * C20333;
    const double C20339 = C20315 - C20332;
    const double C20338 = C20331 / C20089;
    const double C20337 = ae * C20330;
    const double C20336 = C20329 * be;
    const double C20335 = C20328 / C20078;
    const double C20347 = 6 * C20341;
    const double C20346 = C20340 / C20078;
    const double C20345 = C20339 * C20085;
    const double C20344 = 2 * C20337;
    const double C20343 = C20336 / C20078;
    const double C20342 = C20288 - C20335;
    const double C20352 = -C20347;
    const double C20351 = C20316 - C20346;
    const double C20350 = C20345 / C20078;
    const double C20349 = C20344 - C20307;
    const double C20348 = C20342 + C20343;
    const double C20357 = C20352 / C20089;
    const double C20356 = ae * C20351;
    const double C20355 = C20338 - C20350;
    const double C20354 = C20349 * be;
    const double C20353 = C20348 * C20085;
    const double C20360 = C20356 * C20085;
    const double C20359 = C20354 / C20078;
    const double C20358 = C20353 / C20078;
    const double C20362 = 2 * C20360;
    const double C20361 = C20327 - C20358;
    const double C20364 = C20362 / C20078;
    const double C20363 = C20361 + C20359;
    const double C20365 = C20357 - C20364;
    const double C20438 = C20187 - C20175;
    const double C20437 = C20364 - C20357;
    const double C20436 = -2 * C20356;
    const double C20435 = C20279 - C20272;
    const double C20434 = C20365 * C20085;
    const double C20433 = be * C20351;
    const double C20432 = 2 * C20356;
    const double C20431 = C20280 * C20084;
    const double C20430 = be * C20266;
    const double C20429 = 2 * C20271;
    const double C20428 = -2 * C20174;
    const double C20427 = C20229 - C20309;
    const double C20426 = -2 * C20271;
    const double C20425 = C20190 * C20080;
    const double C20424 = be * C20168;
    const double C20423 = 2 * C20174;
    const double C20445 = C20434 / C20078;
    const double C20444 = 6 * C20433;
    const double C20443 = C20431 / C20078;
    const double C20442 = 6 * C20430;
    const double C20441 = ae * C20427;
    const double C20440 = C20425 / C20078;
    const double C20439 = 6 * C20424;
    const double C20449 = C20432 - C20444;
    const double C20448 = C20429 - C20442;
    const double C20447 = C20441 * C20085;
    const double C20446 = C20423 - C20439;
    const double C20453 = C20449 / C20089;
    const double C20452 = C20448 / C20089;
    const double C20451 = 2 * C20447;
    const double C20450 = C20446 / C20089;
    const double C20457 = C20445 - C20453;
    const double C20456 = C20443 - C20452;
    const double C20455 = C20440 - C20450;
    const double C20454 = C20451 / C20078;
    const double C20458 = C20316 - C20454;
    const double C20459 = ae * C20458;
    const double C20460 = -2 * C20459;
    const double gx300000 =
        ((((C20450 - C20440) * C20080) / C20078 -
          (2 * C20190 - 6 * be *
                            ((C20142 - 4 * be * C20123) / C20089 -
                             (C20168 * C20080) / C20078)) /
              C20089) *
         std::pow(C20414, 2)) /
            2.0 +
        C20176 * C20155 * C20414 + C20176 * C20414 * C20156;
    const double gx030000 = (C20414 * C20199 * C20428) / 2.0 +
                            2 * C20077 * C20278 * C20414 +
                            2 * C20077 * C20199 * C20156;
    const double gx003000 = (C20284 * C20414 * C20428) / 2.0 +
                            2 * C20077 * C20155 * C20284 +
                            2 * C20077 * C20414 * C20363;
    const double gx210000 = (C20414 * C20074 * C20455) / 2.0 +
                            C20154 * C20236 * C20414 + C20154 * C20074 * C20156;
    const double gx201000 = (C20076 * C20414 * C20455) / 2.0 +
                            C20154 * C20155 * C20076 + C20154 * C20414 * C20321;
    const double gx021000 = (C20076 * C20417 * C20428) / 2.0 +
                            2 * C20077 * C20263 * C20076 +
                            2 * C20077 * C20417 * C20321;
    const double gx120000 = (C20414 * C20417 * C20438) / 2.0 +
                            C20123 * C20263 * C20414 + C20123 * C20417 * C20156;
    const double gx102000 = (C20418 * C20414 * C20438) / 2.0 +
                            C20123 * C20155 * C20418 + C20123 * C20414 * C20348;
    const double gx012000 = (C20418 * C20074 * C20428) / 2.0 +
                            2 * C20077 * C20236 * C20418 +
                            2 * C20077 * C20074 * C20348;
    const double gx111000 = (C20076 * C20074 * C20438) / 2.0 +
                            C20123 * C20236 * C20076 + C20123 * C20074 * C20321;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gx210000 - std::sqrt(5.0 / 8.0) * gx030000);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gx111000;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gx012000 - (std::sqrt(3.0 / 8.0) * gx210000 +
                                           std::sqrt(3.0 / 8.0) * gx030000));
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gx003000 - 1.5 * gx201000 - 1.5 * gx021000);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gx102000 - (std::sqrt(3.0 / 8.0) * gx120000 +
                                           std::sqrt(3.0 / 8.0) * gx300000));
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx201000 - std::sqrt(15.0 / 4.) * gx021000);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx300000 - std::sqrt(45.0 / 8.0) * gx120000);
    const double gy300000 = C20195 * C20100 * C20414 +
                            (C20414 * C20075 * C20426) / 2.0 +
                            C20075 * C20100 * C20156;
    const double gy030000 =
        C20158 * C20270 * C20414 +
        (C20414 * C20410 *
         (((C20452 - C20443) * C20084) / C20078 -
          (2 * C20280 - 6 * be *
                            ((C20249 - 4 * be * C20235) / C20089 -
                             (C20266 * C20084) / C20078)) /
              C20089)) /
            2.0 +
        C20410 * C20270 * C20156;
    const double gy003000 = C20158 * C20100 * C20284 +
                            (C20284 * C20410 * C20426) / 2.0 +
                            C20410 * C20100 * C20363;
    const double gy210000 = C20191 * C20235 * C20414 +
                            (C20414 * C20073 * C20435) / 2.0 +
                            C20073 * C20235 * C20156;
    const double gy201000 = C20191 * C20100 * C20076 +
                            (C20076 * C20073 * C20426) / 2.0 +
                            C20073 * C20100 * C20321;
    const double gy021000 = C20158 * C20254 * C20076 +
                            (C20076 * C20410 * C20456) / 2.0 +
                            C20410 * C20254 * C20321;
    const double gy120000 = C20177 * C20254 * C20414 +
                            (C20414 * C20071 * C20456) / 2.0 +
                            C20071 * C20254 * C20156;
    const double gy102000 = C20177 * C20100 * C20418 +
                            (C20418 * C20071 * C20426) / 2.0 +
                            C20071 * C20100 * C20348;
    const double gy012000 = C20158 * C20235 * C20418 +
                            (C20418 * C20410 * C20435) / 2.0 +
                            C20410 * C20235 * C20348;
    const double gy111000 = C20177 * C20235 * C20076 +
                            (C20076 * C20071 * C20435) / 2.0 +
                            C20071 * C20235 * C20321;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gy210000 - std::sqrt(5.0 / 8.0) * gy030000);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gy111000;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gy012000 - (std::sqrt(3.0 / 8.0) * gy210000 +
                                           std::sqrt(3.0 / 8.0) * gy030000));
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gy003000 - 1.5 * gy201000 - 1.5 * gy021000);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gy102000 - (std::sqrt(3.0 / 8.0) * gy120000 +
                                           std::sqrt(3.0 / 8.0) * gy300000));
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy201000 - std::sqrt(15.0 / 4.) * gy021000);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy300000 - std::sqrt(45.0 / 8.0) * gy120000);
    const double gz300000 = C20195 * C20414 * C20101 +
                            C20075 * C20155 * C20101 +
                            (C20075 * C20414 * C20460) / 2.0;
    const double gz030000 = C20158 * C20199 * C20101 +
                            C20410 * C20278 * C20101 +
                            (C20410 * C20199 * C20460) / 2.0;
    const double gz003000 =
        C20158 * C20414 * C20355 + C20410 * C20155 * C20355 +
        (C20410 * C20414 *
         (((C20453 - C20445) * C20085) / C20078 -
          (2 * C20365 - 6 * be *
                            ((C20334 - 4 * be * C20320) / C20089 -
                             (C20351 * C20085) / C20078)) /
              C20089)) /
            2.0;
    const double gz210000 = C20191 * C20074 * C20101 +
                            C20073 * C20236 * C20101 +
                            (C20073 * C20074 * C20436) / 2.0;
    const double gz201000 = C20191 * C20414 * C20320 +
                            C20073 * C20155 * C20320 +
                            (C20073 * C20414 * C20437) / 2.0;
    const double gz021000 = C20158 * C20417 * C20320 +
                            C20410 * C20263 * C20320 +
                            (C20410 * C20417 * C20437) / 2.0;
    const double gz120000 = C20177 * C20417 * C20101 +
                            C20071 * C20263 * C20101 +
                            (C20071 * C20417 * C20436) / 2.0;
    const double gz102000 = C20177 * C20414 * C20339 +
                            C20071 * C20155 * C20339 +
                            (C20071 * C20414 * C20457) / 2.0;
    const double gz012000 = C20158 * C20074 * C20339 +
                            C20410 * C20236 * C20339 +
                            (C20410 * C20074 * C20457) / 2.0;
    const double gz111000 = C20177 * C20074 * C20320 +
                            C20071 * C20236 * C20320 +
                            (C20071 * C20074 * C20437) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gz210000 - std::sqrt(5.0 / 8.0) * gz030000);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gz111000;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gz012000 - (std::sqrt(3.0 / 8.0) * gz210000 +
                                           std::sqrt(3.0 / 8.0) * gz030000));
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gz003000 - 1.5 * gz201000 - 1.5 * gz021000);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gz102000 - (std::sqrt(3.0 / 8.0) * gz120000 +
                                           std::sqrt(3.0 / 8.0) * gz300000));
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz201000 - std::sqrt(15.0 / 4.) * gz021000);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz300000 - std::sqrt(45.0 / 8.0) * gz120000);
}
