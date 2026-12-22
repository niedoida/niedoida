/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_23(double ae,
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
    const double C13252 = ae + be;
    const double C13255 = Pi / C13252;
    const double C13256 = std::sqrt(C13255);
    const double C13259 = std::pow(C13252, 2);
    const double C13258 = be * xAB;
    const double C13265 = C13256 * C13258;
    const double C13264 = ae * xAB;
    const double C13263 = 2. * C13252;
    const double C13262 = std::pow(C13258, 2);
    const double C13267 = C13256 / C13263;
    const double C13266 = C13256 * C13262;
    const double C13268 = C13266 / C13259;
    const double C13269 = C13268 + C13267;
    const double C13277 = C13264 * C13265;
    const double C13276 = 2. * C13259;
    const double C13275 = -2. * C13265;
    const double C13274 = C13269 * C13264;
    const double C13280 = C13277 / C13259;
    const double C13279 = C13275 / C13276;
    const double C13278 = C13274 / C13252;
    const double C13282 = C13267 - C13280;
    const double C13281 = C13278 + C13279;
    const double C13285 = ae * yAB;
    const double C13289 = ae * zAB;
    const double C13297 = be * yAB;
    const double C13299 = C13256 * C13297;
    const double C13298 = std::pow(C13297, 2);
    const double C13302 = C13285 * C13299;
    const double C13301 = -2. * C13299;
    const double C13300 = C13256 * C13298;
    const double C13305 = C13302 / C13259;
    const double C13304 = C13301 / C13276;
    const double C13303 = C13300 / C13259;
    const double C13307 = C13267 - C13305;
    const double C13306 = C13303 + C13267;
    const double C13308 = C13306 * C13285;
    const double C13309 = C13308 / C13252;
    const double C13310 = C13309 + C13304;
    const double C13316 = be * zAB;
    const double C13318 = C13256 * C13316;
    const double C13317 = std::pow(C13316, 2);
    const double C13321 = C13289 * C13318;
    const double C13320 = -2. * C13318;
    const double C13319 = C13256 * C13317;
    const double C13324 = C13321 / C13259;
    const double C13323 = C13320 / C13276;
    const double C13322 = C13319 / C13259;
    const double C13326 = C13267 - C13324;
    const double C13325 = C13322 + C13267;
    const double C13327 = C13325 * C13289;
    const double C13328 = C13327 / C13252;
    const double C13329 = C13328 + C13323;
    const double C13364 = C13318 / C13252;
    const double C13363 = C13326 * C13289;
    const double C13362 = 2 * C13326;
    const double C13361 = C13329 * C13289;
    const double C13360 = C13299 / C13252;
    const double C13359 = C13307 * C13285;
    const double C13358 = 2 * C13307;
    const double C13357 = C13310 * C13285;
    const double C13356 = std::pow(C13264, 2);
    const double C13355 = C13256 * C13289;
    const double C13354 = std::pow(C13289, 2);
    const double C13353 = C13256 * C13285;
    const double C13352 = std::pow(C13285, 2);
    const double C13351 = be * zAB;
    const double C13350 = C13265 / C13252;
    const double C13349 = C13256 * C13264;
    const double C13348 = C13282 * C13264;
    const double C13347 = 2 * C13282;
    const double C13346 = be * yAB;
    const double C13345 = 2. * C13259;
    const double C13344 = C13256 * C13258;
    const double C13343 = ae * xAB;
    const double C13342 = 2. * C13252;
    const double C13341 = be * xAB;
    const double C13340 = Pi / C13252;
    const double C13379 = C13363 / C13252;
    const double C13378 = C13362 + C13325;
    const double C13377 = C13361 / C13252;
    const double C13376 = C13359 / C13252;
    const double C13375 = C13358 + C13306;
    const double C13374 = C13357 / C13252;
    const double C13373 = C13256 * C13356;
    const double C13372 = C13355 / C13252;
    const double C13371 = C13256 * C13354;
    const double C13370 = C13353 / C13252;
    const double C13369 = C13256 * C13352;
    const double C13368 = C13349 / C13252;
    const double C13367 = C13348 / C13252;
    const double C13366 = C13256 / C13342;
    const double C13365 = std::sqrt(C13340);
    const double C13387 = C13372 - C13364;
    const double C13386 = C13378 / C13263;
    const double C13385 = C13370 - C13360;
    const double C13384 = C13375 / C13263;
    const double C13383 = C13373 / C13259;
    const double C13382 = C13371 / C13259;
    const double C13381 = C13369 / C13259;
    const double C13380 = C13368 - C13350;
    const double C13395 = C13387 / C13263;
    const double C13394 = C13377 + C13386;
    const double C13393 = C13385 / C13263;
    const double C13392 = C13374 + C13384;
    const double C13391 = C13383 + C13267;
    const double C13390 = C13382 + C13267;
    const double C13389 = C13381 + C13267;
    const double C13388 = C13380 / C13263;
    const double C13398 = C13379 + C13395;
    const double C13397 = C13376 + C13393;
    const double C13396 = C13367 + C13388;
    const double C12114 = -(C13365 * C13341) / C13252;
    const double C12116 =
        (C13256 * std::pow(C13341, 2)) / std::pow(C13252, 2) + C13366;
    const double C12117 =
        (((C13256 * std::pow(C13258, 2)) / C13259 + C13366) * C13343) / C13252 +
        (-2. * C13344) / C13345;
    const double C12118 = C13366 - (C13343 * C13344) / C13259;
    const double C12119 =
        (((C13269 * C13264) / C13252 + (-2. * C13265) / C13345) * C13264) /
            C13252 +
        (2 * (C13267 - (C13264 * C13265) / C13259) + C13269) / C13263;
    const double C12122 = -(C13256 * C13346) / C13252;
    const double C12123 =
        (((C13281 * C13264) / C13252 + (C13347 + C13269) / C13263) * C13264) /
            C13252 +
        (2 * C13396 + 2 * C13281) / C13263;
    const double C12124 = -(C13256 * C13351) / C13252;
    const double C12399 = (C13389 * C13285) / C13252 + (2. * C13353) / C13276;
    const double C12496 = (C13390 * C13289) / C13252 + (2. * C13355) / C13276;
    const double C12609 = (C13256 * std::pow(C13346, 2)) / C13259 + C13267;
    const double C12610 = (C13391 * C13264) / C13252 + (2. * C13349) / C13276;
    const double C12697 =
        (C13392 * C13285) / C13252 + (2 * C13397 + 2 * C13310) / C13263;
    const double C12888 = (C13256 * std::pow(C13351, 2)) / C13259 + C13267;
    const double C12922 =
        (C13394 * C13289) / C13252 + (2 * C13398 + 2 * C13329) / C13263;
    const double C13112 =
        (C13396 * C13264) / C13252 + (C13391 + C13347) / C13263;
    const double C13140 =
        (C13397 * C13285) / C13252 + (C13389 + C13358) / C13263;
    const double C13189 =
        (C13398 * C13289) / C13252 + (C13390 + C13362) / C13263;
    const double C12140 = ae * C12124;
    const double C12139 = ae * C12122;
    const double C12138 = be * zAB;
    const double C12137 = be * yAB;
    const double C12136 = std::pow(ae, 2);
    const double C12135 = ae * C12119;
    const double C12134 = ae * C12118;
    const double C12133 = ae * C13365;
    const double C12132 = ae * C12117;
    const double C12131 = ae * C12116;
    const double C12130 = ae * xAB;
    const double C12129 = be * xAB;
    const double C12128 = be * C13365;
    const double C12127 = ae + be;
    const double C12126 = be * C12114;
    const double C12125 = ae * C12114;
    const double C12160 = 2 * C12140;
    const double C12159 = 2 * C12139;
    const double C12158 = std::pow(C12129, 2);
    const double C12157 = std::pow(C12127, 2);
    const double C12156 = C12129 / C12127;
    const double C12155 = C12138 / C12127;
    const double C12154 = Pi / C12127;
    const double C12153 = C12137 / C12127;
    const double C12152 = 2 * C12135;
    const double C12151 = 2 * C12134;
    const double C12150 = 2. * C12133;
    const double C12149 = C12125 * C12130;
    const double C12148 = 2 * C12132;
    const double C12147 = 4. * C12125;
    const double C12146 = 2 * C12131;
    const double C12145 = C12125 * C12129;
    const double C12144 = 2 * C12128;
    const double C12143 = 2. * C12127;
    const double C12142 = 2 * C12126;
    const double C12141 = 2 * C12125;
    const double C12173 = 2. * C12157;
    const double C12172 = std::pow(C12156, 2);
    const double C12171 = std::pow(C12155, 2);
    const double C12170 = be * C12141;
    const double C12169 = std::sqrt(C12154);
    const double C12168 = 1 / C12143;
    const double C12167 = std::pow(C12153, 2);
    const double C12166 = C12150 / C12143;
    const double C12165 = 2 * C12149;
    const double C12164 = C12147 / C12143;
    const double C12163 = 2 * C12145;
    const double C12162 = -C12144;
    const double C12161 = C12141 - C12142;
    const double C12185 = C12169 * C12130;
    const double C12184 = C12169 / C12143;
    const double C12183 = C12169 * C12158;
    const double C12182 = C12169 * C12129;
    const double C12181 = C12172 + C12168;
    const double C12180 = C12171 + C12168;
    const double C12179 = 4 * C12170;
    const double C12178 = C12167 + C12168;
    const double C12177 = C12165 / C12127;
    const double C12176 = C12163 / C12127;
    const double C12175 = C12162 / C12143;
    const double C12174 = C12161 / C12143;
    const double C12198 = C12182 / C12127;
    const double C12197 = C12185 / C12127;
    const double C12196 = be * C12185;
    const double C12195 = C12130 * C12182;
    const double C12194 = -2. * C12182;
    const double C12193 = C12183 / C12157;
    const double C12192 = ae * C12182;
    const double C12191 = C12136 * C12181;
    const double C12190 = C12136 * C12180;
    const double C12189 = -C12179;
    const double C12188 = C12136 * C12178;
    const double C12187 = C12177 + C12166;
    const double C12186 = C12175 - C12176;
    const double C12214 = C12197 - C12198;
    const double C12213 = 2 * C12196;
    const double C12212 = C12195 / C12157;
    const double C12211 = C12194 / C12173;
    const double C12210 = C12193 + C12184;
    const double C12209 = -2 * C12192;
    const double C12208 = 2 * C12191;
    const double C12207 = 2 * C12190;
    const double C12206 = be * C12186;
    const double C12205 = ae * C12186;
    const double C12204 = C12189 / C12143;
    const double C12203 = 2 * C12188;
    const double C12202 = C12187 + C12186;
    const double C12201 = C12186 * C12130;
    const double C12200 = 2 * C12186;
    const double C12199 = C12186 * C12129;
    const double C12231 = C12214 / C12143;
    const double C12230 = ae * C12213;
    const double C12229 = C12184 - C12212;
    const double C12228 = C12210 * C12130;
    const double C12227 = ae * C12210;
    const double C12226 = be * C12209;
    const double C12225 = ae - C12208;
    const double C12224 = ae - C12207;
    const double C12223 = 6. * C12205;
    const double C12222 = 4 * C12206;
    const double C12221 = 2 * C12205;
    const double C12220 = C12205 * C12129;
    const double C12219 = ae - C12203;
    const double C12218 = C12202 + C12151;
    const double C12217 = C12201 / C12127;
    const double C12216 = C12200 + C12146;
    const double C12215 = C12199 / C12127;
    const double C12249 = C12229 * C12130;
    const double C12248 = C12230 / C12157;
    const double C12247 = 2 * C12229;
    const double C12246 = be * C12229;
    const double C12245 = C12228 / C12127;
    const double C12244 = 2 * C12227;
    const double C12243 = C12226 / C12157;
    const double C12242 = C12225 * C12169;
    const double C12241 = C12224 * C12169;
    const double C12240 = C12223 / C12143;
    const double C12239 = C12221 - C12222;
    const double C12238 = be * C12221;
    const double C12237 = 2 * C12220;
    const double C12236 = C12219 * C12169;
    const double C12235 = C12218 / C12143;
    const double C12234 = C12217 + C12164;
    const double C12233 = C12216 / C12143;
    const double C12232 = C12174 - C12215;
    const double C12264 = C12249 / C12127;
    const double C12263 = C12242 * C12130;
    const double C12262 = C12247 + C12210;
    const double C12261 = C12246 * ae;
    const double C12260 = C12245 + C12211;
    const double C12259 = C12244 - C12169;
    const double C12258 = C12242 * C12129;
    const double C12257 = C12242 / C12143;
    const double C12256 = ae * C12232;
    const double C12255 = C12239 / C12143;
    const double C12254 = 6 * C12238;
    const double C12253 = C12237 / C12127;
    const double C12252 = C12234 * C12130;
    const double C12251 = 2 * C12234;
    const double C12250 = C12232 * C12130;
    const double C12279 = 2 * C12260;
    const double C12278 = C12264 + C12231;
    const double C12277 = C12263 / C12127;
    const double C12276 = C12262 / C12143;
    const double C12275 = C12260 * C12130;
    const double C12274 = 2 * C12261;
    const double C12273 = be * C12260;
    const double C12272 = C12259 * be;
    const double C12271 = C12258 / C12127;
    const double C12270 = 4 * C12256;
    const double C12269 = -C12254;
    const double C12268 = C12204 - C12253;
    const double C12267 = C12252 / C12127;
    const double C12266 = C12251 + C12232;
    const double C12265 = C12250 / C12127;
    const double C12296 = 2 * C12278;
    const double C12295 = be * C12278;
    const double C12294 = C12277 + C12248;
    const double C12293 = C12275 / C12127;
    const double C12292 = C12274 / C12127;
    const double C12291 = C12273 * ae;
    const double C12290 = C12272 / C12127;
    const double C12289 = C12243 - C12271;
    const double C12288 = C12268 * C12130;
    const double C12287 = 2 * C12268;
    const double C12286 = C12268 * C12129;
    const double C12285 = C12269 / C12143;
    const double C12284 = be * C12268;
    const double C12283 = ae * C12268;
    const double C12282 = C12267 + C12235;
    const double C12281 = C12266 + C12148;
    const double C12280 = C12265 + C12233;
    const double C12314 = C12296 + C12279;
    const double C12313 = 2 * C12295;
    const double C12312 = C12294 + C12289;
    const double C12311 = C12293 + C12276;
    const double C12310 = C12289 * C12130;
    const double C12309 = 2 * C12291;
    const double C12308 = C12289 * C12129;
    const double C12307 = C12288 / C12127;
    const double C12306 = C12287 + C12270;
    const double C12305 = 8. * C12283;
    const double C12304 = C12286 / C12127;
    const double C12303 = C12283 * C12129;
    const double C12302 = 6 * C12284;
    const double C12301 = 2 * C12283;
    const double C12300 = 2 * C12280;
    const double C12299 = 2 * C12282;
    const double C12298 = C12281 / C12143;
    const double C12297 = C12280 * C12130;
    const double C12329 = C12314 / C12143;
    const double C12328 = C12311 * C12130;
    const double C12327 = C12313 + C12198;
    const double C12326 = C12312 / C12143;
    const double C12325 = be * C12311;
    const double C12324 = C12310 / C12127;
    const double C12323 = C12308 / C12127;
    const double C12322 = C12307 + C12240;
    const double C12321 = C12306 / C12143;
    const double C12320 = C12305 / C12143;
    const double C12319 = C12255 - C12304;
    const double C12318 = 2 * C12303;
    const double C12317 = C12301 - C12302;
    const double C12316 = C12299 + C12300;
    const double C12315 = C12297 / C12127;
    const double C12340 = C12328 / C12127;
    const double C12339 = C12327 * ae;
    const double C12338 = 2 * C12325;
    const double C12337 = C12324 + C12257;
    const double C12336 = C12257 - C12323;
    const double C12335 = C12319 * C12130;
    const double C12334 = ae * C12319;
    const double C12333 = C12318 / C12127;
    const double C12332 = C12317 / C12143;
    const double C12331 = C12316 + C12152;
    const double C12330 = C12315 + C12298;
    const double C12350 = C12340 + C12329;
    const double C12349 = C12339 / C12127;
    const double C12348 = C12338 - C12210;
    const double C12347 = C12337 + C12292;
    const double C12346 = C12336 + C12290;
    const double C12345 = C12335 / C12127;
    const double C12344 = 6 * C12334;
    const double C12343 = C12285 - C12333;
    const double C12342 = C12331 / C12143;
    const double C12341 = C12330 * C12130;
    const double C12360 = be * C12350;
    const double C12359 = C12347 * C12130;
    const double C12358 = C12348 * ae;
    const double C12357 = 2 * C12347;
    const double C12356 = C12346 * C12130;
    const double C12355 = C12345 + C12321;
    const double C12354 = C12343 * C12130;
    const double C12353 = 2 * C12343;
    const double C12352 = C12343 * C12129;
    const double C12351 = C12341 / C12127;
    const double C12369 = 2 * C12360;
    const double C12368 = C12359 / C12127;
    const double C12367 = C12358 / C12127;
    const double C12366 = C12357 + C12346;
    const double C12365 = C12356 + C12289;
    const double C12364 = C12354 / C12127;
    const double C12363 = C12353 + C12344;
    const double C12362 = C12352 / C12127;
    const double C12361 = C12351 + C12342;
    const double C12376 = C12369 - C12279;
    const double C12375 = C12368 + C12326;
    const double C12374 = C12366 / C12143;
    const double C12373 = C12365 + C12309;
    const double C12372 = C12364 + C12320;
    const double C12371 = C12363 / C12143;
    const double C12370 = C12332 - C12362;
    const double C12381 = C12376 * ae;
    const double C12380 = 2 * C12373;
    const double C12379 = C12375 + C12349;
    const double C12378 = C12130 * C12373;
    const double C12377 = C12370 * C12130;
    const double C12386 = C12381 / C12127;
    const double C12385 = C12380 / C12127;
    const double C12384 = 2 * C12379;
    const double C12383 = C12378 / C12157;
    const double C12382 = C12377 / C12127;
    const double C12389 = C12384 + C12385;
    const double C12388 = C12383 + C12374;
    const double C12387 = C12382 + C12371;
    const double C12391 = C12389 / C12143;
    const double C12390 = C12388 + C12367;
    const double C12392 = C12390 * C12130;
    const double C12393 = C12392 / C12127;
    const double C12394 = C12393 + C12391;
    const double C12395 = C12394 + C12386;
    const double C12410 = ae * C12159;
    const double C12409 = C12139 * C12137;
    const double C12408 = be * C13256;
    const double C12407 = be * C12159;
    const double C12406 = ae * C13389;
    const double C12405 = ae * C13370;
    const double C12404 = ae * C13256;
    const double C12403 = C12236 / C12143;
    const double C12402 = ae * yAB;
    const double C12421 = 4. * C12410;
    const double C12420 = 2 * C12409;
    const double C12419 = 2 * C12408;
    const double C12418 = 4 * C12407;
    const double C12417 = 2 * C12406;
    const double C12416 = 2 * C12405;
    const double C12415 = 2. * C12404;
    const double C12414 = C12139 * C12402;
    const double C12413 = std::pow(C12402, 2);
    const double C12412 = C12169 * C12402;
    const double C12411 = C12236 * C12402;
    const double C12432 = C12421 / C12143;
    const double C12431 = C12420 / C12127;
    const double C12430 = -C12419;
    const double C12429 = -C12418;
    const double C12428 = C12159 + C12416;
    const double C12427 = C12415 / C12143;
    const double C12426 = 2 * C12414;
    const double C12425 = 2. * C12412;
    const double C12424 = C12169 * C12413;
    const double C12423 = be * C12412;
    const double C12422 = C12411 / C12127;
    const double C12440 = C12430 / C12143;
    const double C12439 = C12429 / C12143;
    const double C12438 = C12428 / C12143;
    const double C12437 = C12426 / C12127;
    const double C12436 = C12425 / C12127;
    const double C12435 = C12425 / C12173;
    const double C12434 = C12424 / C12157;
    const double C12433 = 2 * C12423;
    const double C12444 = C12440 - C12431;
    const double C12443 = C12437 + C12427;
    const double C12442 = C12434 + C12184;
    const double C12441 = ae * C12433;
    const double C12450 = ae * C12444;
    const double C12449 = 2 * C12443;
    const double C12448 = C12443 * C12402;
    const double C12447 = C12442 * C12402;
    const double C12446 = be * C12442;
    const double C12445 = C12441 / C12157;
    const double C12458 = C12450 * C12402;
    const double C12457 = 2 * C12450;
    const double C12456 = C12450 * C12137;
    const double C12455 = C12449 + C12417;
    const double C12454 = C12448 / C12127;
    const double C12453 = C12447 / C12127;
    const double C12452 = 2 * C12446;
    const double C12451 = C12422 + C12445;
    const double C12466 = 2 * C12458;
    const double C12465 = ae * C12457;
    const double C12464 = 2 * C12456;
    const double C12463 = C12455 / C12143;
    const double C12462 = C12454 + C12438;
    const double C12461 = C12453 + C12435;
    const double C12460 = C12452 - C12169;
    const double C12459 = C12451 * C12402;
    const double C12473 = C12466 / C12127;
    const double C12472 = 6. * C12465;
    const double C12471 = C12464 / C12127;
    const double C12470 = C12462 * C12402;
    const double C12469 = be * C12461;
    const double C12468 = C12460 * ae;
    const double C12467 = C12459 / C12127;
    const double C12480 = C12473 + C12432;
    const double C12479 = C12472 / C12143;
    const double C12478 = C12439 - C12471;
    const double C12477 = C12470 / C12127;
    const double C12476 = 2 * C12469;
    const double C12475 = C12468 / C12127;
    const double C12474 = C12467 + C12403;
    const double C12484 = ae * C12478;
    const double C12483 = C12477 + C12463;
    const double C12482 = C12476 - C12436;
    const double C12481 = C12474 + C12475;
    const double C12487 = C12484 * C12402;
    const double C12486 = C12482 * ae;
    const double C12485 = C12481 * C12402;
    const double C12489 = 2 * C12487;
    const double C12488 = C12485 + C12451;
    const double C12491 = C12489 / C12127;
    const double C12490 = C12488 + C12486;
    const double C12492 = C12491 + C12479;
    const double C12507 = ae * C12160;
    const double C12506 = C12140 * C12138;
    const double C12505 = be * C13256;
    const double C12504 = be * C12160;
    const double C12503 = ae * C13390;
    const double C12502 = ae * C13372;
    const double C12501 = ae * C13256;
    const double C12500 = C12241 / C12143;
    const double C12499 = ae * zAB;
    const double C12518 = 4. * C12507;
    const double C12517 = 2 * C12506;
    const double C12516 = 2 * C12505;
    const double C12515 = 4 * C12504;
    const double C12514 = 2 * C12503;
    const double C12513 = 2 * C12502;
    const double C12512 = 2. * C12501;
    const double C12511 = C12140 * C12499;
    const double C12510 = std::pow(C12499, 2);
    const double C12509 = C12169 * C12499;
    const double C12508 = C12241 * C12499;
    const double C12529 = C12518 / C12143;
    const double C12528 = C12517 / C12127;
    const double C12527 = -C12516;
    const double C12526 = -C12515;
    const double C12525 = C12160 + C12513;
    const double C12524 = C12512 / C12143;
    const double C12523 = 2 * C12511;
    const double C12522 = 2. * C12509;
    const double C12521 = C12169 * C12510;
    const double C12520 = be * C12509;
    const double C12519 = C12508 / C12127;
    const double C12537 = C12527 / C12143;
    const double C12536 = C12526 / C12143;
    const double C12535 = C12525 / C12143;
    const double C12534 = C12523 / C12127;
    const double C12533 = C12522 / C12127;
    const double C12532 = C12522 / C12173;
    const double C12531 = C12521 / C12157;
    const double C12530 = 2 * C12520;
    const double C12541 = C12537 - C12528;
    const double C12540 = C12534 + C12524;
    const double C12539 = C12531 + C12184;
    const double C12538 = ae * C12530;
    const double C12547 = ae * C12541;
    const double C12546 = 2 * C12540;
    const double C12545 = C12540 * C12499;
    const double C12544 = C12539 * C12499;
    const double C12543 = be * C12539;
    const double C12542 = C12538 / C12157;
    const double C12555 = C12547 * C12499;
    const double C12554 = 2 * C12547;
    const double C12553 = C12547 * C12138;
    const double C12552 = C12546 + C12514;
    const double C12551 = C12545 / C12127;
    const double C12550 = C12544 / C12127;
    const double C12549 = 2 * C12543;
    const double C12548 = C12519 + C12542;
    const double C12563 = 2 * C12555;
    const double C12562 = ae * C12554;
    const double C12561 = 2 * C12553;
    const double C12560 = C12552 / C12143;
    const double C12559 = C12551 + C12535;
    const double C12558 = C12550 + C12532;
    const double C12557 = C12549 - C12169;
    const double C12556 = C12548 * C12499;
    const double C12570 = C12563 / C12127;
    const double C12569 = 6. * C12562;
    const double C12568 = C12561 / C12127;
    const double C12567 = C12559 * C12499;
    const double C12566 = be * C12558;
    const double C12565 = C12557 * ae;
    const double C12564 = C12556 / C12127;
    const double C12577 = C12570 + C12529;
    const double C12576 = C12569 / C12143;
    const double C12575 = C12536 - C12568;
    const double C12574 = C12567 / C12127;
    const double C12573 = 2 * C12566;
    const double C12572 = C12565 / C12127;
    const double C12571 = C12564 + C12500;
    const double C12581 = ae * C12575;
    const double C12580 = C12574 + C12560;
    const double C12579 = C12573 - C12533;
    const double C12578 = C12571 + C12572;
    const double C12584 = C12581 * C12499;
    const double C12583 = C12579 * ae;
    const double C12582 = C12578 * C12499;
    const double C12586 = 2 * C12584;
    const double C12585 = C12582 + C12548;
    const double C12588 = C12586 / C12127;
    const double C12587 = C12585 + C12583;
    const double C12589 = C12588 + C12576;
    const double C12626 = 2. * C12185;
    const double C12625 = std::pow(C12130, 2);
    const double C12624 = C12294 * C12130;
    const double C12623 = C12444 * C12137;
    const double C12622 = be * C12122;
    const double C12621 = ae * C12141;
    const double C12620 = C12205 * C12130;
    const double C12619 = ae * C12221;
    const double C12618 = C12283 * C12130;
    const double C12617 = std::pow(C12137, 2);
    const double C12616 = C12236 * C12137;
    const double C12615 = C12169 * C12137;
    const double C12614 = ae * C13391;
    const double C12613 = 2 * C12187;
    const double C12612 = ae * C13368;
    const double C12611 = C12187 * C12130;
    const double C12642 = C12626 / C12127;
    const double C12641 = C12626 / C12173;
    const double C12640 = C12169 * C12625;
    const double C12639 = C12624 / C12127;
    const double C12638 = C12623 / C12127;
    const double C12637 = 2 * C12622;
    const double C12636 = 4. * C12621;
    const double C12635 = 2 * C12620;
    const double C12634 = 6. * C12619;
    const double C12633 = 2 * C12618;
    const double C12632 = C12169 * C12617;
    const double C12631 = C12616 / C12127;
    const double C12630 = ae * C12615;
    const double C12629 = 2 * C12614;
    const double C12628 = 2 * C12612;
    const double C12627 = C12611 / C12127;
    const double C12653 = C12640 / C12157;
    const double C12652 = C12639 + C12257;
    const double C12651 = C12159 - C12637;
    const double C12650 = C12636 / C12143;
    const double C12649 = C12635 / C12127;
    const double C12648 = C12634 / C12143;
    const double C12647 = C12633 / C12127;
    const double C12646 = C12632 / C12157;
    const double C12645 = -2 * C12630;
    const double C12644 = C12613 + C12629;
    const double C12643 = C12141 + C12628;
    const double C12661 = C12653 + C12184;
    const double C12660 = C12651 / C12143;
    const double C12659 = C12649 + C12650;
    const double C12658 = C12647 + C12648;
    const double C12657 = C12646 + C12184;
    const double C12656 = be * C12645;
    const double C12655 = C12644 / C12143;
    const double C12654 = C12643 / C12143;
    const double C12667 = C12661 * C12130;
    const double C12666 = be * C12661;
    const double C12665 = C12660 - C12638;
    const double C12664 = ae * C12657;
    const double C12663 = C12656 / C12157;
    const double C12662 = C12627 + C12654;
    const double C12672 = C12667 / C12127;
    const double C12671 = 2 * C12666;
    const double C12670 = 2 * C12664;
    const double C12669 = C12663 - C12631;
    const double C12668 = C12662 * C12130;
    const double C12677 = C12672 + C12641;
    const double C12676 = C12671 - C12169;
    const double C12675 = C12670 - C12169;
    const double C12674 = C12669 * C12137;
    const double C12673 = C12668 / C12127;
    const double C12682 = be * C12677;
    const double C12681 = C12676 * ae;
    const double C12680 = C12675 * be;
    const double C12679 = C12674 / C12127;
    const double C12678 = C12673 + C12655;
    const double C12686 = 2 * C12682;
    const double C12685 = C12681 / C12127;
    const double C12684 = C12680 / C12127;
    const double C12683 = C12403 - C12679;
    const double C12689 = C12686 - C12642;
    const double C12688 = C12652 + C12685;
    const double C12687 = C12683 + C12684;
    const double C12691 = C12689 * ae;
    const double C12690 = C12688 * C12130;
    const double C12692 = C12690 + C12294;
    const double C12693 = C12692 + C12691;
    const double C12728 = 6. * C12450;
    const double C12727 = C12478 * C12402;
    const double C12726 = ae * C12665;
    const double C12725 = 2 * C12478;
    const double C12724 = 8. * C12484;
    const double C12723 = C12478 * C12137;
    const double C12722 = be * C12444;
    const double C12721 = C12484 * C12137;
    const double C12720 = be * C12457;
    const double C12719 = be * C12478;
    const double C12718 = 2 * C12484;
    const double C12717 = ae * C13392;
    const double C12716 = ae * C13307;
    const double C12715 = C12443 + C12444;
    const double C12714 = ae * C13310;
    const double C12713 = 4. * C12139;
    const double C12712 = C12444 * C12402;
    const double C12711 = ae * C12609;
    const double C12710 = 2 * C12444;
    const double C12709 = C12665 * C12402;
    const double C12708 = C12615 / C12127;
    const double C12707 = C12412 / C12127;
    const double C12706 = C12451 + C12669;
    const double C12705 = C12402 * C12615;
    const double C12704 = C12669 * C12402;
    const double C12703 = -2. * C12615;
    const double C12702 = C12657 * C12402;
    const double C12701 = C12687 * C12402;
    const double C12751 = C12728 / C12143;
    const double C12750 = C12727 / C12127;
    const double C12749 = 4 * C12726;
    const double C12748 = C12724 / C12143;
    const double C12747 = C12723 / C12127;
    const double C12746 = 4 * C12722;
    const double C12745 = 2 * C12721;
    const double C12744 = 6 * C12720;
    const double C12743 = 6 * C12719;
    const double C12742 = 2 * C12717;
    const double C12741 = 2 * C12716;
    const double C12740 = 2 * C12714;
    const double C12739 = C12713 / C12143;
    const double C12738 = C12712 / C12127;
    const double C12737 = 2 * C12711;
    const double C12736 = C12709 / C12127;
    const double C12735 = C12707 - C12708;
    const double C12734 = C12706 / C12143;
    const double C12733 = C12705 / C12157;
    const double C12732 = C12704 / C12127;
    const double C12731 = C12703 / C12173;
    const double C12730 = C12702 / C12127;
    const double C12729 = C12701 + C12669;
    const double C12764 = C12750 + C12751;
    const double C12763 = C12725 + C12749;
    const double C12762 = C12457 - C12746;
    const double C12761 = C12745 / C12127;
    const double C12760 = -C12744;
    const double C12759 = C12718 - C12743;
    const double C12758 = C12715 + C12741;
    const double C12757 = C12738 + C12739;
    const double C12756 = C12710 + C12737;
    const double C12755 = C12735 / C12143;
    const double C12754 = C12184 - C12733;
    const double C12753 = C12732 + C12403;
    const double C12752 = C12730 + C12731;
    const double C12778 = C12763 / C12143;
    const double C12777 = C12762 / C12143;
    const double C12776 = C12760 / C12143;
    const double C12775 = C12759 / C12143;
    const double C12774 = C12758 / C12143;
    const double C12773 = C12757 * C12402;
    const double C12772 = 2 * C12757;
    const double C12771 = C12756 / C12143;
    const double C12770 = 2 * C12752;
    const double C12769 = C12754 * C12402;
    const double C12768 = 2 * C12754;
    const double C12767 = C12752 * C12402;
    const double C12766 = be * C12754;
    const double C12765 = be * C12752;
    const double C12788 = C12777 - C12747;
    const double C12787 = C12776 - C12761;
    const double C12786 = C12773 / C12127;
    const double C12785 = C12772 + C12665;
    const double C12784 = C12736 + C12771;
    const double C12783 = C12769 / C12127;
    const double C12782 = C12768 + C12657;
    const double C12781 = C12767 / C12127;
    const double C12780 = C12766 * ae;
    const double C12779 = C12765 * ae;
    const double C12801 = C12788 * C12402;
    const double C12800 = C12787 * C12402;
    const double C12799 = ae * C12788;
    const double C12798 = 2 * C12787;
    const double C12797 = C12787 * C12137;
    const double C12796 = 2 * C12784;
    const double C12795 = C12786 + C12774;
    const double C12794 = C12785 + C12740;
    const double C12793 = C12784 * C12402;
    const double C12792 = C12783 + C12755;
    const double C12791 = C12782 / C12143;
    const double C12790 = 2 * C12780;
    const double C12789 = 2 * C12779;
    const double C12813 = C12801 / C12127;
    const double C12812 = C12800 / C12127;
    const double C12811 = 6 * C12799;
    const double C12810 = C12797 / C12127;
    const double C12809 = 2 * C12795;
    const double C12808 = C12794 / C12143;
    const double C12807 = C12793 / C12127;
    const double C12806 = 2 * C12792;
    const double C12805 = be * C12792;
    const double C12804 = C12781 + C12791;
    const double C12803 = C12790 / C12127;
    const double C12802 = C12729 + C12789;
    const double C12826 = C12813 + C12778;
    const double C12825 = C12812 + C12748;
    const double C12824 = C12798 + C12811;
    const double C12823 = C12775 - C12810;
    const double C12822 = C12809 + C12796;
    const double C12821 = C12807 + C12808;
    const double C12820 = C12806 + C12770;
    const double C12819 = C12804 * C12402;
    const double C12818 = 2 * C12802;
    const double C12817 = 2 * C12805;
    const double C12816 = be * C12804;
    const double C12815 = C12753 + C12803;
    const double C12814 = C12402 * C12802;
    const double C12838 = C12824 / C12143;
    const double C12837 = C12823 * C12402;
    const double C12836 = C12822 + C12742;
    const double C12835 = C12821 * C12402;
    const double C12834 = C12820 / C12143;
    const double C12833 = C12819 / C12127;
    const double C12832 = C12818 / C12127;
    const double C12831 = C12817 + C12708;
    const double C12830 = C12815 * C12402;
    const double C12829 = 2 * C12816;
    const double C12828 = 2 * C12815;
    const double C12827 = C12814 / C12157;
    const double C12846 = C12837 / C12127;
    const double C12845 = C12836 / C12143;
    const double C12844 = C12835 / C12127;
    const double C12843 = C12833 + C12834;
    const double C12842 = C12831 * ae;
    const double C12841 = C12830 / C12127;
    const double C12840 = C12829 - C12657;
    const double C12839 = C12828 + C12687;
    const double C12853 = C12846 + C12838;
    const double C12852 = C12844 + C12845;
    const double C12851 = be * C12843;
    const double C12850 = C12842 / C12127;
    const double C12849 = C12841 + C12734;
    const double C12848 = C12840 * ae;
    const double C12847 = C12839 / C12143;
    const double C12857 = 2 * C12851;
    const double C12856 = C12849 + C12850;
    const double C12855 = C12848 / C12127;
    const double C12854 = C12827 + C12847;
    const double C12860 = C12857 - C12770;
    const double C12859 = 2 * C12856;
    const double C12858 = C12854 + C12855;
    const double C12863 = C12860 * ae;
    const double C12862 = C12859 + C12832;
    const double C12861 = C12858 * C12402;
    const double C12866 = C12863 / C12127;
    const double C12865 = C12862 / C12143;
    const double C12864 = C12861 / C12127;
    const double C12867 = C12864 + C12865;
    const double C12868 = C12867 + C12866;
    const double C12893 = C12541 * C12138;
    const double C12892 = be * C12124;
    const double C12891 = std::pow(C12138, 2);
    const double C12890 = C12241 * C12138;
    const double C12889 = C12169 * C12138;
    const double C12898 = C12893 / C12127;
    const double C12897 = 2 * C12892;
    const double C12896 = C12169 * C12891;
    const double C12895 = C12890 / C12127;
    const double C12894 = ae * C12889;
    const double C12901 = C12160 - C12897;
    const double C12900 = C12896 / C12157;
    const double C12899 = -2 * C12894;
    const double C12904 = C12901 / C12143;
    const double C12903 = C12900 + C12184;
    const double C12902 = be * C12899;
    const double C12907 = C12904 - C12898;
    const double C12906 = ae * C12903;
    const double C12905 = C12902 / C12157;
    const double C12909 = 2 * C12906;
    const double C12908 = C12905 - C12895;
    const double C12911 = C12909 - C12169;
    const double C12910 = C12908 * C12138;
    const double C12913 = C12911 * be;
    const double C12912 = C12910 / C12127;
    const double C12915 = C12913 / C12127;
    const double C12914 = C12500 - C12912;
    const double C12916 = C12914 + C12915;
    const double C12953 = 6. * C12547;
    const double C12952 = C12575 * C12499;
    const double C12951 = ae * C12907;
    const double C12950 = 2 * C12575;
    const double C12949 = 8. * C12581;
    const double C12948 = C12575 * C12138;
    const double C12947 = be * C12541;
    const double C12946 = C12581 * C12138;
    const double C12945 = be * C12554;
    const double C12944 = be * C12575;
    const double C12943 = 2 * C12581;
    const double C12942 = ae * C13394;
    const double C12941 = ae * C13326;
    const double C12940 = C12540 + C12541;
    const double C12939 = ae * C13329;
    const double C12938 = 4. * C12140;
    const double C12937 = C12541 * C12499;
    const double C12936 = ae * C12888;
    const double C12935 = 2 * C12541;
    const double C12934 = C12907 * C12499;
    const double C12933 = C12889 / C12127;
    const double C12932 = C12509 / C12127;
    const double C12931 = C12548 + C12908;
    const double C12930 = C12499 * C12889;
    const double C12929 = C12908 * C12499;
    const double C12928 = -2. * C12889;
    const double C12927 = C12903 * C12499;
    const double C12926 = C12916 * C12499;
    const double C12976 = C12953 / C12143;
    const double C12975 = C12952 / C12127;
    const double C12974 = 4 * C12951;
    const double C12973 = C12949 / C12143;
    const double C12972 = C12948 / C12127;
    const double C12971 = 4 * C12947;
    const double C12970 = 2 * C12946;
    const double C12969 = 6 * C12945;
    const double C12968 = 6 * C12944;
    const double C12967 = 2 * C12942;
    const double C12966 = 2 * C12941;
    const double C12965 = 2 * C12939;
    const double C12964 = C12938 / C12143;
    const double C12963 = C12937 / C12127;
    const double C12962 = 2 * C12936;
    const double C12961 = C12934 / C12127;
    const double C12960 = C12932 - C12933;
    const double C12959 = C12931 / C12143;
    const double C12958 = C12930 / C12157;
    const double C12957 = C12929 / C12127;
    const double C12956 = C12928 / C12173;
    const double C12955 = C12927 / C12127;
    const double C12954 = C12926 + C12908;
    const double C12989 = C12975 + C12976;
    const double C12988 = C12950 + C12974;
    const double C12987 = C12554 - C12971;
    const double C12986 = C12970 / C12127;
    const double C12985 = -C12969;
    const double C12984 = C12943 - C12968;
    const double C12983 = C12940 + C12966;
    const double C12982 = C12963 + C12964;
    const double C12981 = C12935 + C12962;
    const double C12980 = C12960 / C12143;
    const double C12979 = C12184 - C12958;
    const double C12978 = C12957 + C12500;
    const double C12977 = C12955 + C12956;
    const double C13003 = C12988 / C12143;
    const double C13002 = C12987 / C12143;
    const double C13001 = C12985 / C12143;
    const double C13000 = C12984 / C12143;
    const double C12999 = C12983 / C12143;
    const double C12998 = C12982 * C12499;
    const double C12997 = 2 * C12982;
    const double C12996 = C12981 / C12143;
    const double C12995 = 2 * C12977;
    const double C12994 = C12979 * C12499;
    const double C12993 = 2 * C12979;
    const double C12992 = C12977 * C12499;
    const double C12991 = be * C12979;
    const double C12990 = be * C12977;
    const double C13013 = C13002 - C12972;
    const double C13012 = C13001 - C12986;
    const double C13011 = C12998 / C12127;
    const double C13010 = C12997 + C12907;
    const double C13009 = C12961 + C12996;
    const double C13008 = C12994 / C12127;
    const double C13007 = C12993 + C12903;
    const double C13006 = C12992 / C12127;
    const double C13005 = C12991 * ae;
    const double C13004 = C12990 * ae;
    const double C13026 = C13013 * C12499;
    const double C13025 = C13012 * C12499;
    const double C13024 = ae * C13013;
    const double C13023 = 2 * C13012;
    const double C13022 = C13012 * C12138;
    const double C13021 = 2 * C13009;
    const double C13020 = C13011 + C12999;
    const double C13019 = C13010 + C12965;
    const double C13018 = C13009 * C12499;
    const double C13017 = C13008 + C12980;
    const double C13016 = C13007 / C12143;
    const double C13015 = 2 * C13005;
    const double C13014 = 2 * C13004;
    const double C13038 = C13026 / C12127;
    const double C13037 = C13025 / C12127;
    const double C13036 = 6 * C13024;
    const double C13035 = C13022 / C12127;
    const double C13034 = 2 * C13020;
    const double C13033 = C13019 / C12143;
    const double C13032 = C13018 / C12127;
    const double C13031 = 2 * C13017;
    const double C13030 = be * C13017;
    const double C13029 = C13006 + C13016;
    const double C13028 = C13015 / C12127;
    const double C13027 = C12954 + C13014;
    const double C13051 = C13038 + C13003;
    const double C13050 = C13037 + C12973;
    const double C13049 = C13023 + C13036;
    const double C13048 = C13000 - C13035;
    const double C13047 = C13034 + C13021;
    const double C13046 = C13032 + C13033;
    const double C13045 = C13031 + C12995;
    const double C13044 = C13029 * C12499;
    const double C13043 = 2 * C13027;
    const double C13042 = 2 * C13030;
    const double C13041 = be * C13029;
    const double C13040 = C12978 + C13028;
    const double C13039 = C12499 * C13027;
    const double C13063 = C13049 / C12143;
    const double C13062 = C13048 * C12499;
    const double C13061 = C13047 + C12967;
    const double C13060 = C13046 * C12499;
    const double C13059 = C13045 / C12143;
    const double C13058 = C13044 / C12127;
    const double C13057 = C13043 / C12127;
    const double C13056 = C13042 + C12933;
    const double C13055 = C13040 * C12499;
    const double C13054 = 2 * C13041;
    const double C13053 = 2 * C13040;
    const double C13052 = C13039 / C12157;
    const double C13071 = C13062 / C12127;
    const double C13070 = C13061 / C12143;
    const double C13069 = C13060 / C12127;
    const double C13068 = C13058 + C13059;
    const double C13067 = C13056 * ae;
    const double C13066 = C13055 / C12127;
    const double C13065 = C13054 - C12903;
    const double C13064 = C13053 + C12916;
    const double C13078 = C13071 + C13063;
    const double C13077 = C13069 + C13070;
    const double C13076 = be * C13068;
    const double C13075 = C13067 / C12127;
    const double C13074 = C13066 + C12959;
    const double C13073 = C13065 * ae;
    const double C13072 = C13064 / C12143;
    const double C13082 = 2 * C13076;
    const double C13081 = C13074 + C13075;
    const double C13080 = C13073 / C12127;
    const double C13079 = C13052 + C13072;
    const double C13085 = C13082 - C12995;
    const double C13084 = 2 * C13081;
    const double C13083 = C13079 + C13080;
    const double C13088 = C13085 * ae;
    const double C13087 = C13084 + C13057;
    const double C13086 = C13083 * C12499;
    const double C13091 = C13088 / C12127;
    const double C13090 = C13087 / C12143;
    const double C13089 = C13086 / C12127;
    const double C13092 = C13089 + C13090;
    const double C13093 = C13092 + C13091;
    const double C13119 = C12661 + C12247;
    const double C13118 = C12278 * C12130;
    const double C13117 = C12688 + C12357;
    const double C13116 = C12379 * C12130;
    const double C13115 = ae * C13396;
    const double C13114 = C12662 + C12251;
    const double C13113 = C12282 * C12130;
    const double C13125 = C13119 / C12143;
    const double C13124 = C13118 / C12127;
    const double C13123 = C13117 / C12143;
    const double C13122 = C13116 / C12127;
    const double C13121 = 2 * C13115;
    const double C13120 = C13113 / C12127;
    const double C13128 = C13124 + C13125;
    const double C13127 = C13122 + C13123;
    const double C13126 = C13114 + C13121;
    const double C13130 = be * C13128;
    const double C13129 = C13126 / C12143;
    const double C13132 = 2 * C13130;
    const double C13131 = C13120 + C13129;
    const double C13133 = C13132 - C12247;
    const double C13134 = C13133 * ae;
    const double C13135 = C13134 / C12127;
    const double C13136 = C13127 + C13135;
    const double C13148 = ae * C13397;
    const double C13147 = C12462 + C12772;
    const double C13146 = C12795 * C12402;
    const double C13145 = C12442 + C12768;
    const double C13144 = C12792 * C12402;
    const double C13143 = C12481 + C12828;
    const double C13142 = C12856 * C12402;
    const double C13154 = 2 * C13148;
    const double C13153 = C13146 / C12127;
    const double C13152 = C13145 / C12143;
    const double C13151 = C13144 / C12127;
    const double C13150 = C13143 / C12143;
    const double C13149 = C13142 / C12127;
    const double C13157 = C13147 + C13154;
    const double C13156 = C13151 + C13152;
    const double C13155 = C13149 + C13150;
    const double C13159 = C13157 / C12143;
    const double C13158 = be * C13156;
    const double C13161 = C13153 + C13159;
    const double C13160 = 2 * C13158;
    const double C13162 = C13160 - C12768;
    const double C13163 = C13162 * ae;
    const double C13164 = C13163 / C12127;
    const double C13165 = C13155 + C13164;
    const double C13197 = ae * C13398;
    const double C13196 = C12559 + C12997;
    const double C13195 = C13020 * C12499;
    const double C13194 = C12539 + C12993;
    const double C13193 = C13017 * C12499;
    const double C13192 = C12578 + C13053;
    const double C13191 = C13081 * C12499;
    const double C13203 = 2 * C13197;
    const double C13202 = C13195 / C12127;
    const double C13201 = C13194 / C12143;
    const double C13200 = C13193 / C12127;
    const double C13199 = C13192 / C12143;
    const double C13198 = C13191 / C12127;
    const double C13206 = C13196 + C13203;
    const double C13205 = C13200 + C13201;
    const double C13204 = C13198 + C13199;
    const double C13208 = C13206 / C12143;
    const double C13207 = be * C13205;
    const double C13210 = C13202 + C13208;
    const double C13209 = 2 * C13207;
    const double C13211 = C13209 - C12993;
    const double C13212 = C13211 * ae;
    const double C13213 = C13212 / C12127;
    const double C13214 = C13204 + C13213;
    const double C13454 = ae * C12982;
    const double C13453 = C12577 + C12575;
    const double C13452 = C12989 * C12499;
    const double C13451 = C12986 - C13001;
    const double C13450 = ae * C12757;
    const double C13449 = C12480 + C12478;
    const double C13448 = C12764 * C12402;
    const double C13447 = C12333 - C12285;
    const double C13446 = C12761 - C12776;
    const double C13445 = ae * C12234;
    const double C13444 = C12659 + C12268;
    const double C13443 = C12322 * C12130;
    const double C13442 = ae * C12989;
    const double C13441 = C12589 + C13012;
    const double C13440 = C13050 * C12499;
    const double C13439 = ae * C13051;
    const double C13438 = 2 * C13050;
    const double C13437 = C13078 * C12499;
    const double C13436 = C13035 - C13000;
    const double C13435 = ae * C12764;
    const double C13434 = C12492 + C12787;
    const double C13433 = C12825 * C12402;
    const double C13432 = ae * C12826;
    const double C13431 = 2 * C12825;
    const double C13430 = C12853 * C12402;
    const double C13429 = -2 * C12283;
    const double C13428 = C12810 - C12775;
    const double C13427 = ae * C12187;
    const double C13426 = C12659 * C12130;
    const double C13425 = 2 * C12658;
    const double C13424 = ae * C12659;
    const double C13423 = C12658 * C12130;
    const double C13422 = -2 * C12581;
    const double C13421 = ae * C12540;
    const double C13420 = C12577 * C12499;
    const double C13419 = 2 * C12589;
    const double C13418 = ae * C12577;
    const double C13417 = C12589 * C12499;
    const double C13416 = ae * C12443;
    const double C13415 = C12480 * C12402;
    const double C13414 = 2 * C12492;
    const double C13413 = ae * C12480;
    const double C13412 = C12492 * C12402;
    const double C13411 = C12362 - C12332;
    const double C13410 = C12440 - C12528;
    const double C13409 = -2 * C12484;
    const double C13408 = ae * C12322;
    const double C13407 = C12658 + C12343;
    const double C13406 = C12372 * C12130;
    const double C13405 = ae * C12355;
    const double C13404 = 2 * C12372;
    const double C13403 = C12387 * C12130;
    const double C13488 = 4 * C13454;
    const double C13487 = C13452 / C12127;
    const double C13486 = 4 * C13450;
    const double C13485 = C13448 / C12127;
    const double C13484 = 4 * C13445;
    const double C13483 = C13443 / C12127;
    const double C13482 = 6 * C13442;
    const double C13481 = C13440 / C12127;
    const double C13480 = 6 * C13439;
    const double C13479 = C13438 + C13048;
    const double C13478 = C13437 / C12127;
    const double C13477 = 6 * C13435;
    const double C13476 = C13433 / C12127;
    const double C13475 = 6 * C13432;
    const double C13474 = C13431 + C12823;
    const double C13473 = C13430 / C12127;
    const double C13472 = 4 * C13427;
    const double C13471 = C13426 / C12127;
    const double C13470 = 6 * C13424;
    const double C13469 = C13423 / C12127;
    const double C13468 = 4 * C13421;
    const double C13467 = C13420 / C12127;
    const double C13466 = 6 * C13418;
    const double C13465 = C13417 / C12127;
    const double C13464 = 4 * C13416;
    const double C13463 = C13415 / C12127;
    const double C13462 = 6 * C13413;
    const double C13461 = C13412 / C12127;
    const double C13460 = ae * C13410;
    const double C13459 = 6 * C13408;
    const double C13458 = C13406 / C12127;
    const double C13457 = 6 * C13405;
    const double C13456 = C13404 + C12370;
    const double C13455 = C13403 / C12127;
    const double C13504 = C13453 + C13488;
    const double C13503 = C13449 + C13486;
    const double C13502 = C13444 + C13484;
    const double C13501 = C13441 + C13482;
    const double C13500 = C13479 + C13480;
    const double C13499 = C13434 + C13477;
    const double C13498 = C13474 + C13475;
    const double C13497 = C12221 + C13472;
    const double C13496 = C12301 + C13470;
    const double C13495 = C12554 + C13468;
    const double C13494 = C12943 + C13466;
    const double C13493 = C12457 + C13464;
    const double C13492 = C12718 + C13462;
    const double C13491 = C13460 * C12138;
    const double C13490 = C13407 + C13459;
    const double C13489 = C13456 + C13457;
    const double C13520 = C13504 / C12143;
    const double C13519 = C13503 / C12143;
    const double C13518 = C13502 / C12143;
    const double C13517 = C13501 / C12143;
    const double C13516 = C13500 / C12143;
    const double C13515 = C13499 / C12143;
    const double C13514 = C13498 / C12143;
    const double C13513 = C13497 / C12143;
    const double C13512 = C13496 / C12143;
    const double C13511 = C13495 / C12143;
    const double C13510 = C13494 / C12143;
    const double C13509 = C13493 / C12143;
    const double C13508 = C13492 / C12143;
    const double C13507 = 2 * C13491;
    const double C13506 = C13490 / C12143;
    const double C13505 = C13489 / C12143;
    const double C13536 = C13487 + C13520;
    const double C13535 = C13485 + C13519;
    const double C13534 = C13483 + C13518;
    const double C13533 = C13481 + C13517;
    const double C13532 = C13478 + C13516;
    const double C13531 = C13476 + C13515;
    const double C13530 = C13473 + C13514;
    const double C13529 = C13471 + C13513;
    const double C13528 = C13469 + C13512;
    const double C13527 = C13467 + C13511;
    const double C13526 = C13465 + C13510;
    const double C13525 = C13463 + C13509;
    const double C13524 = C13461 + C13508;
    const double C13523 = C13507 / C12127;
    const double C13522 = C13458 + C13506;
    const double C13521 = C13455 + C13505;
    const double C13552 = ae * C13536;
    const double C13551 = C13526 + C13438;
    const double C13550 = C13533 * C12499;
    const double C13549 = ae * C13535;
    const double C13548 = C13524 + C13431;
    const double C13547 = C13531 * C12402;
    const double C13546 = ae * C13534;
    const double C13545 = C13528 + C13404;
    const double C13544 = C13522 * C12130;
    const double C13543 = ae * C13529;
    const double C13542 = C13528 * C12130;
    const double C13541 = ae * C13527;
    const double C13540 = C13526 * C12499;
    const double C13539 = ae * C13525;
    const double C13538 = C13524 * C12402;
    const double C13537 = C12536 - C13523;
    const double C13565 = 6 * C13552;
    const double C13564 = C13550 / C12127;
    const double C13563 = 6 * C13549;
    const double C13562 = C13547 / C12127;
    const double C13561 = 6 * C13546;
    const double C13560 = C13544 / C12127;
    const double C13559 = 6 * C13543;
    const double C13558 = C13542 / C12127;
    const double C13557 = 6 * C13541;
    const double C13556 = C13540 / C12127;
    const double C13555 = 6 * C13539;
    const double C13554 = C13538 / C12127;
    const double C13553 = ae * C13537;
    const double C13572 = C13551 + C13565;
    const double C13571 = C13548 + C13563;
    const double C13570 = C13545 + C13561;
    const double C13569 = C13425 + C13559;
    const double C13568 = C13419 + C13557;
    const double C13567 = C13414 + C13555;
    const double C13566 = -2 * C13553;
    const double C13578 = C13572 / C12143;
    const double C13577 = C13571 / C12143;
    const double C13576 = C13570 / C12143;
    const double C13575 = C13569 / C12143;
    const double C13574 = C13568 / C12143;
    const double C13573 = C13567 / C12143;
    const double C13584 = C13564 + C13578;
    const double C13583 = C13562 + C13577;
    const double C13582 = C13560 + C13576;
    const double C13581 = C13558 + C13575;
    const double C13580 = C13556 + C13574;
    const double C13579 = C13554 + C13573;
    const double gx200300 =
        C12361 * C12236 * C13256 -
        (((C13521 * C12130) / C12127 +
          (2 * C13522 + 2 * C12387 +
           6 * ae *
               ((C12355 * C12130) / C12127 +
                (2 * C12322 + C12319 + 4 * ae * C12280) / C12143)) /
              C12143) *
         std::pow(C13256, 2)) /
            2.0 +
        C12361 * C13256 * C12241;
    const double gx200030 = (C13256 * C12399 * C13411) / 2.0 +
                            (C13256 * C12232 * C12490) / C12127 +
                            C12232 * C12399 * C12241;
    const double gx200003 = (C12496 * C13256 * C13411) / 2.0 +
                            C12232 * C12236 * C12496 +
                            (C12232 * C13256 * C12587) / C12127;
    const double gx200210 = C12330 * C12451 * C13256 -
                            (C13256 * C13370 * C13521) / 2.0 +
                            C12330 * C13370 * C12241;
    const double gx200201 = C12330 * C12236 * C13372 -
                            (C13372 * C13256 * C13521) / 2.0 +
                            C12330 * C13256 * C12548;
    const double gx200021 = (C13372 * C13389 * C13411) / 2.0 +
                            C12232 * C12481 * C13372 + C12232 * C13389 * C12548;
    const double gx200120 = C12280 * C12481 * C13256 -
                            (C13256 * C13389 * C12387) / 2.0 +
                            C12280 * C13389 * C12241;
    const double gx200102 = C12280 * C12236 * C13390 -
                            (C13390 * C13256 * C12387) / 2.0 +
                            C12280 * C13256 * C12578;
    const double gx200012 = (C13390 * C13370 * C13411) / 2.0 +
                            C12232 * C12451 * C13390 + C12232 * C13370 * C12578;
    const double gx200111 = C12280 * C12451 * C13372 -
                            (C13372 * C13370 * C12387) / 2.0 +
                            C12280 * C13370 * C12548;
    const double gx020300 = C12678 * C12687 * C13256 -
                            (C13256 * C12609 * C13581) / 2.0 +
                            C12678 * C12609 * C12241;
    const double gx020030 = (C13256 * C12697 * C13429) / 2.0 +
                            2 * C12125 * C12868 * C13256 +
                            2 * C12125 * C12697 * C12241;
    const double gx020003 = (C12496 * C12609 * C13429) / 2.0 +
                            2 * C12125 * C12687 * C12496 +
                            (2 * C12125 * C12609 * C12587) / C12127;
    const double gx020210 = (C13256 * C12662 * C12802) / C12127 -
                            (C13256 * C13310 * C13528) / 2.0 +
                            C12662 * C13310 * C12241;
    const double gx020201 = C12662 * C12687 * C13372 -
                            (C13372 * C12609 * C13528) / 2.0 +
                            C12662 * C12609 * C12548;
    const double gx020021 = (C13372 * C13392 * C13429) / 2.0 +
                            2 * C12125 * C12858 * C13372 +
                            2 * C12125 * C13392 * C12548;
    const double gx020120 = C12187 * C12858 * C13256 -
                            (C13256 * C13392 * C12658) / 2.0 +
                            C12187 * C13392 * C12241;
    const double gx020102 = C12187 * C12687 * C13390 -
                            (C13390 * C12609 * C12658) / 2.0 +
                            C12187 * C12609 * C12578;
    const double gx020012 = (C13390 * C13310 * C13429) / 2.0 +
                            (C13390 * 2 * C12125 * C12802) / C12127 +
                            2 * C12125 * C13310 * C12578;
    const double gx020111 = (C13372 * C12187 * C12802) / C12127 -
                            (C13372 * C13310 * C12658) / 2.0 +
                            C12187 * C13310 * C12548;
    const double gx002300 = C12678 * C12236 * C12888 -
                            (C12888 * C13256 * C13581) / 2.0 +
                            C12678 * C13256 * C12916;
    const double gx002030 = (C12888 * C12399 * C13429) / 2.0 +
                            (C12888 * 2 * C12125 * C12490) / C12127 +
                            2 * C12125 * C12399 * C12916;
    const double gx002003 = (C12922 * C13256 * C13429) / 2.0 +
                            2 * C12125 * C12236 * C12922 +
                            2 * C12125 * C13256 * C13093;
    const double gx002210 = C12662 * C12451 * C12888 -
                            (C12888 * C13370 * C13528) / 2.0 +
                            C12662 * C13370 * C12916;
    const double gx002201 = C12662 * C12236 * C13329 -
                            (C13329 * C13256 * C13528) / 2.0 +
                            (C12662 * C13256 * C13027) / C12127;
    const double gx002021 = (C13329 * C13389 * C13429) / 2.0 +
                            2 * C12125 * C12481 * C13329 +
                            (2 * C12125 * C13389 * C13027) / C12127;
    const double gx002120 = C12187 * C12481 * C12888 -
                            (C12888 * C13389 * C12658) / 2.0 +
                            C12187 * C13389 * C12916;
    const double gx002102 = C12187 * C12236 * C13394 -
                            (C13394 * C13256 * C12658) / 2.0 +
                            C12187 * C13256 * C13083;
    const double gx002012 = (C13394 * C13370 * C13429) / 2.0 +
                            2 * C12125 * C12451 * C13394 +
                            2 * C12125 * C13370 * C13083;
    const double gx002111 = C12187 * C12451 * C13329 -
                            (C13329 * C13370 * C12658) / 2.0 +
                            (C12187 * C13370 * C13027) / C12127;
    const double gx110300 = C13131 * C12669 * C13256 -
                            (C13256 * C12122 * C13582) / 2.0 +
                            C13131 * C12122 * C12241;
    const double gx110030 = (C13256 * C13140 * C13447) / 2.0 +
                            C12186 * C13165 * C13256 + C12186 * C13140 * C12241;
    const double gx110003 = (C12496 * C12122 * C13447) / 2.0 +
                            C12186 * C12669 * C12496 +
                            (C12186 * C12122 * C12587) / C12127;
    const double gx110210 = C12282 * C12815 * C13256 -
                            (C13256 * C13307 * C13522) / 2.0 +
                            C12282 * C13307 * C12241;
    const double gx110201 = C12282 * C12669 * C13372 -
                            (C13372 * C12122 * C13522) / 2.0 +
                            C12282 * C12122 * C12548;
    const double gx110021 = (C13372 * C13397 * C13447) / 2.0 +
                            C12186 * C12856 * C13372 + C12186 * C13397 * C12548;
    const double gx110120 = C12234 * C12856 * C13256 -
                            (C13256 * C13397 * C12372) / 2.0 +
                            C12234 * C13397 * C12241;
    const double gx110102 = C12234 * C12669 * C13390 -
                            (C13390 * C12122 * C12372) / 2.0 +
                            C12234 * C12122 * C12578;
    const double gx110012 = (C13390 * C13307 * C13447) / 2.0 +
                            C12186 * C12815 * C13390 + C12186 * C13307 * C12578;
    const double gx110111 = C12234 * C12815 * C13372 -
                            (C13372 * C13307 * C12372) / 2.0 +
                            C12234 * C13307 * C12548;
    const double gx101300 = C13131 * C12236 * C12124 -
                            (C12124 * C13256 * C13582) / 2.0 +
                            C13131 * C13256 * C12908;
    const double gx101030 = (C12124 * C12399 * C13447) / 2.0 +
                            (C12124 * C12186 * C12490) / C12127 +
                            C12186 * C12399 * C12908;
    const double gx101003 = (C13189 * C13256 * C13447) / 2.0 +
                            C12186 * C12236 * C13189 + C12186 * C13256 * C13214;
    const double gx101210 = C12282 * C12451 * C12124 -
                            (C12124 * C13370 * C13522) / 2.0 +
                            C12282 * C13370 * C12908;
    const double gx101201 = C12282 * C12236 * C13326 -
                            (C13326 * C13256 * C13522) / 2.0 +
                            C12282 * C13256 * C13040;
    const double gx101021 = (C13326 * C13389 * C13447) / 2.0 +
                            C12186 * C12481 * C13326 + C12186 * C13389 * C13040;
    const double gx101120 = C12234 * C12481 * C12124 -
                            (C12124 * C13389 * C12372) / 2.0 +
                            C12234 * C13389 * C12908;
    const double gx101102 = C12234 * C12236 * C13398 -
                            (C13398 * C13256 * C12372) / 2.0 +
                            C12234 * C13256 * C13081;
    const double gx101012 = (C13398 * C13370 * C13447) / 2.0 +
                            C12186 * C12451 * C13398 + C12186 * C13370 * C13081;
    const double gx101111 = C12234 * C12451 * C13326 -
                            (C13326 * C13370 * C12372) / 2.0 +
                            C12234 * C13370 * C13040;
    const double gx011300 = C12678 * C12669 * C12124 -
                            (C12124 * C12122 * C13581) / 2.0 +
                            C12678 * C12122 * C12908;
    const double gx011030 = (C12124 * C13140 * C13429) / 2.0 +
                            2 * C12125 * C13165 * C12124 +
                            2 * C12125 * C13140 * C12908;
    const double gx011003 = (C13189 * C12122 * C13429) / 2.0 +
                            2 * C12125 * C12669 * C13189 +
                            2 * C12125 * C12122 * C13214;
    const double gx011210 = C12662 * C12815 * C12124 -
                            (C12124 * C13307 * C13528) / 2.0 +
                            C12662 * C13307 * C12908;
    const double gx011201 = C12662 * C12669 * C13326 -
                            (C13326 * C12122 * C13528) / 2.0 +
                            C12662 * C12122 * C13040;
    const double gx011021 = (C13326 * C13397 * C13429) / 2.0 +
                            2 * C12125 * C12856 * C13326 +
                            2 * C12125 * C13397 * C13040;
    const double gx011120 = C12187 * C12856 * C12124 -
                            (C12124 * C13397 * C12658) / 2.0 +
                            C12187 * C13397 * C12908;
    const double gx011102 = C12187 * C12669 * C13398 -
                            (C13398 * C12122 * C12658) / 2.0 +
                            C12187 * C12122 * C13081;
    const double gx011012 = (C13398 * C13307 * C13429) / 2.0 +
                            2 * C12125 * C12815 * C13398 +
                            2 * C12125 * C13307 * C13081;
    const double gx011111 = C12187 * C12815 * C13326 -
                            (C13326 * C13307 * C12658) / 2.0 +
                            C12187 * C13307 * C13040;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gx110210 - std::sqrt(15. / 8.0) * gx110030);
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx110111;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gx110012 - (std::sqrt(9. / 8.0) * gx110210 +
                                           std::sqrt(9. / 8.0) * gx110030));
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx110003 - std::sqrt(6.75) * gx110201 -
              std::sqrt(6.75) * gx110021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gx110102 - (std::sqrt(9. / 8.0) * gx110120 +
                                           std::sqrt(9. / 8.0) * gx110300));
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gx110201 - std::sqrt(45. / 4.) * gx110021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gx110300 - std::sqrt(135. / 8.0) * gx110120);
    gx[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gx011210 - std::sqrt(15. / 8.0) * gx011030);
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx011111;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gx011012 - (std::sqrt(9. / 8.0) * gx011210 +
                                           std::sqrt(9. / 8.0) * gx011030));
    gx[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx011003 - std::sqrt(6.75) * gx011201 -
              std::sqrt(6.75) * gx011021);
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gx011102 - (std::sqrt(9. / 8.0) * gx011120 +
                                           std::sqrt(9. / 8.0) * gx011300));
    gx[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gx011201 - std::sqrt(45. / 4.) * gx011021);
    gx[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gx011300 - std::sqrt(135. / 8.0) * gx011120);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(1.25 / 8.0) * gx200030 - std::sqrt(11.25 / 8.0) * gx200210 +
         std::sqrt(1.25 / 8.0) * gx020030 - std::sqrt(11.25 / 8.0) * gx020210 -
         std::sqrt(5.0 / 8.0) * gx002030 + std::sqrt(45. / 8.0) * gx002210);
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gx002111 -
              (std::sqrt(3.75) * gx020111 + std::sqrt(3.75) * gx200111));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gx200030 + std::sqrt(0.75 / 8.0) * gx200210 -
         std::sqrt(1.5) * gx200012 + std::sqrt(0.75 / 8.0) * gx020030 +
         std::sqrt(0.75 / 8.0) * gx020210 - std::sqrt(1.5) * gx020012 -
         std::sqrt(3.0 / 8.0) * gx002030 - std::sqrt(3.0 / 8.0) * gx002210 +
         std::sqrt(6.0) * gx002012);
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (-0.5 * gx200003 + 0.75 * gx200201 + 0.75 * gx200021 -
              0.5 * gx020003 + 0.75 * gx020201 + 0.75 * gx020021 + gx002003 -
              1.5 * gx002201 - 1.5 * gx002021);
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gx200300 + std::sqrt(0.75 / 8.0) * gx200120 -
         std::sqrt(1.5) * gx200102 + std::sqrt(0.75 / 8.0) * gx020300 +
         std::sqrt(0.75 / 8.0) * gx020120 - std::sqrt(1.5) * gx020102 -
         std::sqrt(3.0 / 8.0) * gx002300 - std::sqrt(3.0 / 8.0) * gx002120 +
         std::sqrt(6.0) * gx002102);
    gx[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(3.75 / 4.) * gx200021 - std::sqrt(3.75 / 4.) * gx200201 -
         std::sqrt(3.75 / 4.) * gx020201 + std::sqrt(3.75 / 4.) * gx020021 +
         std::sqrt(15.0 / 4.) * gx002201 - std::sqrt(15.0 / 4.) * gx002021);
    gx[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(11.25 / 8.0) * gx200120 - std::sqrt(1.25 / 8.0) * gx200300 -
         std::sqrt(1.25 / 8.0) * gx020300 + std::sqrt(11.25 / 8.0) * gx020120 +
         std::sqrt(5.0 / 8.0) * gx002300 - std::sqrt(45.0 / 8.0) * gx002120);
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gx101210 - std::sqrt(15. / 8.0) * gx101030);
    gx[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gx101111;
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gx101012 - (std::sqrt(9. / 8.0) * gx101210 +
                                           std::sqrt(9. / 8.0) * gx101030));
    gx[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gx101003 - std::sqrt(6.75) * gx101201 -
              std::sqrt(6.75) * gx101021);
    gx[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gx101102 - (std::sqrt(9. / 8.0) * gx101120 +
                                           std::sqrt(9. / 8.0) * gx101300));
    gx[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gx101201 - std::sqrt(45. / 4.) * gx101021);
    gx[(Ai + 3) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gx101300 - std::sqrt(135. / 8.0) * gx101120);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(33.75 / 8.0) * gx200210 - std::sqrt(3.75 / 8.0) * gx200030 +
         std::sqrt(3.75 / 8.0) * gx020030 - std::sqrt(33.75 / 8.0) * gx020210);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gx200111 - std::sqrt(11.25) * gx020111);
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(4.5) * gx200012 -
         (std::sqrt(2.25 / 8.0) * gx200210 + std::sqrt(2.25 / 8.0) * gx200030) +
         std::sqrt(2.25 / 8.0) * gx020030 + std::sqrt(2.25 / 8.0) * gx020210 -
         std::sqrt(4.5) * gx020012);
    gx[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.75) * gx200003 - std::sqrt(1.6875) * gx200201 -
              std::sqrt(1.6875) * gx200021 - std::sqrt(0.75) * gx020003 +
              std::sqrt(1.6875) * gx020201 + std::sqrt(1.6875) * gx020021);
    gx[(Ai + 4) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(4.5) * gx200102 -
         (std::sqrt(2.25 / 8.0) * gx200120 + std::sqrt(2.25 / 8.0) * gx200300) +
         std::sqrt(2.25 / 8.0) * gx020300 + std::sqrt(2.25 / 8.0) * gx020120 -
         std::sqrt(4.5) * gx020102);
    gx[(Ai + 4) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(11.25 / 4.) * gx200201 - std::sqrt(11.25 / 4.) * gx200021 -
         std::sqrt(11.25 / 4.) * gx020201 + std::sqrt(11.25 / 4.) * gx020021);
    gx[(Ai + 4) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gx200300 - std::sqrt(33.75 / 8.0) * gx200120 -
         std::sqrt(3.75 / 8.0) * gx020300 + std::sqrt(33.75 / 8.0) * gx020120);
    const double gy200300 = C12395 * C12159 * C13256 +
                            (C13256 * C12123 * C13409) / 2.0 +
                            C12123 * C12159 * C12241;
    const double gy200030 = C12346 * C12483 * C13256 -
                            (C13256 * C12116 * C13579) / 2.0 +
                            C12116 * C12483 * C12241;
    const double gy200003 = C12346 * C12159 * C12496 +
                            (C12496 * C12116 * C13409) / 2.0 +
                            (C12116 * C12159 * C12587) / C12127;
    const double gy200210 = C12390 * C12443 * C13256 -
                            (C13256 * C12119 * C12492) / 2.0 +
                            C12119 * C12443 * C12241;
    const double gy200201 = C12390 * C12159 * C13372 +
                            (C13372 * C12119 * C13409) / 2.0 +
                            C12119 * C12159 * C12548;
    const double gy200021 = C12346 * C12462 * C13372 -
                            (C13372 * C12116 * C13524) / 2.0 +
                            C12116 * C12462 * C12548;
    const double gy200120 = (C13256 * C12462 * C12373) / C12127 -
                            (C13256 * C12117 * C13524) / 2.0 +
                            C12117 * C12462 * C12241;
    const double gy200102 = (C13390 * 2 * C12139 * C12373) / C12127 +
                            (C13390 * C12117 * C13409) / 2.0 +
                            C12117 * C12159 * C12578;
    const double gy200012 = C12346 * C12443 * C13390 -
                            (C13390 * C12116 * C12492) / 2.0 +
                            C12116 * C12443 * C12578;
    const double gy200111 = (C13372 * C12443 * C12373) / C12127 -
                            (C13372 * C12117 * C12492) / 2.0 +
                            C12117 * C12443 * C12548;
    const double gy020300 = (C13256 * C12665 * C12693) / C12127 +
                            (C13256 * C12610 * C13428) / 2.0 +
                            C12610 * C12665 * C12241;
    const double gy020030 =
        C12242 * C12852 * C13256 -
        (C13256 * C13365 *
         ((C13530 * C12402) / C12127 +
          (2 * C13531 + 2 * C12853 +
           6 * ae *
               ((C12826 * C12402) / C12127 +
                (2 * C12764 + C12788 + 4 * ae * C12784) / C12143)) /
              C12143)) /
            2.0 +
        C13365 * C12852 * C12241;
    const double gy020003 = C12242 * C12665 * C12496 +
                            (C12496 * C13365 * C13428) / 2.0 +
                            (C13365 * C12665 * C12587) / C12127;
    const double gy020210 = C12688 * C12784 * C13256 -
                            (C13256 * C13391 * C12853) / 2.0 +
                            C13391 * C12784 * C12241;
    const double gy020201 = C12688 * C12665 * C13372 +
                            (C13372 * C13391 * C13428) / 2.0 +
                            C13391 * C12665 * C12548;
    const double gy020021 = C12242 * C12821 * C13372 -
                            (C13372 * C13365 * C13530) / 2.0 +
                            C13365 * C12821 * C12548;
    const double gy020120 = C12294 * C12821 * C13256 -
                            (C13256 * C13368 * C13530) / 2.0 +
                            C13368 * C12821 * C12241;
    const double gy020102 = C12294 * C12665 * C13390 +
                            (C13390 * C13368 * C13428) / 2.0 +
                            C13368 * C12665 * C12578;
    const double gy020012 = C12242 * C12784 * C13390 -
                            (C13390 * C13365 * C12853) / 2.0 +
                            C13365 * C12784 * C12578;
    const double gy020111 = C12294 * C12784 * C13372 -
                            (C13372 * C13368 * C12853) / 2.0 +
                            C13368 * C12784 * C12548;
    const double gy002300 = (C12888 * 2 * C12139 * C12693) / C12127 +
                            (C12888 * C12610 * C13409) / 2.0 +
                            C12610 * C12159 * C12916;
    const double gy002030 = C12242 * C12483 * C12888 -
                            (C12888 * C13365 * C13579) / 2.0 +
                            C13365 * C12483 * C12916;
    const double gy002003 = C12242 * C12159 * C12922 +
                            (C12922 * C13365 * C13409) / 2.0 +
                            C13365 * C12159 * C13093;
    const double gy002210 = C12688 * C12443 * C12888 -
                            (C12888 * C13391 * C12492) / 2.0 +
                            C13391 * C12443 * C12916;
    const double gy002201 = C12688 * C12159 * C13329 +
                            (C13329 * C13391 * C13409) / 2.0 +
                            (C13391 * C12159 * C13027) / C12127;
    const double gy002021 = C12242 * C12462 * C13329 -
                            (C13329 * C13365 * C13524) / 2.0 +
                            (C13365 * C12462 * C13027) / C12127;
    const double gy002120 = C12294 * C12462 * C12888 -
                            (C12888 * C13368 * C13524) / 2.0 +
                            C13368 * C12462 * C12916;
    const double gy002102 = C12294 * C12159 * C13394 +
                            (C13394 * C13368 * C13409) / 2.0 +
                            C13368 * C12159 * C13083;
    const double gy002012 = C12242 * C12443 * C13394 -
                            (C13394 * C13365 * C12492) / 2.0 +
                            C13365 * C12443 * C13083;
    const double gy002111 = C12294 * C12443 * C13329 -
                            (C13329 * C13368 * C12492) / 2.0 +
                            (C13368 * C12443 * C13027) / C12127;
    const double gy110300 = C13136 * C12444 * C13256 +
                            (C13256 * C13112 * C13446) / 2.0 +
                            C13112 * C12444 * C12241;
    const double gy110030 = C12289 * C13161 * C13256 -
                            (C13256 * C12114 * C13583) / 2.0 +
                            C12114 * C13161 * C12241;
    const double gy110003 = C12289 * C12444 * C12496 +
                            (C12496 * C12114 * C13446) / 2.0 +
                            (C12114 * C12444 * C12587) / C12127;
    const double gy110210 = C12379 * C12757 * C13256 -
                            (C13256 * C13396 * C12825) / 2.0 +
                            C13396 * C12757 * C12241;
    const double gy110201 = C12379 * C12444 * C13372 +
                            (C13372 * C13396 * C13446) / 2.0 +
                            C13396 * C12444 * C12548;
    const double gy110021 = C12289 * C12795 * C13372 -
                            (C13372 * C12114 * C13531) / 2.0 +
                            C12114 * C12795 * C12548;
    const double gy110120 = C12347 * C12795 * C13256 -
                            (C13256 * C12118 * C13531) / 2.0 +
                            C12118 * C12795 * C12241;
    const double gy110102 = C12347 * C12444 * C13390 +
                            (C13390 * C12118 * C13446) / 2.0 +
                            C12118 * C12444 * C12578;
    const double gy110012 = C12289 * C12757 * C13390 -
                            (C13390 * C12114 * C12825) / 2.0 +
                            C12114 * C12757 * C12578;
    const double gy110111 = C12347 * C12757 * C13372 -
                            (C13372 * C12118 * C12825) / 2.0 +
                            C12118 * C12757 * C12548;
    const double gy101300 = C13136 * C12159 * C12124 +
                            (C12124 * C13112 * C13409) / 2.0 +
                            C13112 * C12159 * C12908;
    const double gy101030 = C12289 * C12483 * C12124 -
                            (C12124 * C12114 * C13579) / 2.0 +
                            C12114 * C12483 * C12908;
    const double gy101003 = C12289 * C12159 * C13189 +
                            (C13189 * C12114 * C13409) / 2.0 +
                            C12114 * C12159 * C13214;
    const double gy101210 = C12379 * C12443 * C12124 -
                            (C12124 * C13396 * C12492) / 2.0 +
                            C13396 * C12443 * C12908;
    const double gy101201 = C12379 * C12159 * C13326 +
                            (C13326 * C13396 * C13409) / 2.0 +
                            C13396 * C12159 * C13040;
    const double gy101021 = C12289 * C12462 * C13326 -
                            (C13326 * C12114 * C13524) / 2.0 +
                            C12114 * C12462 * C13040;
    const double gy101120 = C12347 * C12462 * C12124 -
                            (C12124 * C12118 * C13524) / 2.0 +
                            C12118 * C12462 * C12908;
    const double gy101102 = C12347 * C12159 * C13398 +
                            (C13398 * C12118 * C13409) / 2.0 +
                            C12118 * C12159 * C13081;
    const double gy101012 = C12289 * C12443 * C13398 -
                            (C13398 * C12114 * C12492) / 2.0 +
                            C12114 * C12443 * C13081;
    const double gy101111 = C12347 * C12443 * C13326 -
                            (C13326 * C12118 * C12492) / 2.0 +
                            C12118 * C12443 * C13040;
    const double gy011300 = (C12124 * C12444 * C12693) / C12127 +
                            (C12124 * C12610 * C13446) / 2.0 +
                            C12610 * C12444 * C12908;
    const double gy011030 = C12242 * C13161 * C12124 -
                            (C12124 * C13365 * C13583) / 2.0 +
                            C13365 * C13161 * C12908;
    const double gy011003 = C12242 * C12444 * C13189 +
                            (C13189 * C13365 * C13446) / 2.0 +
                            C13365 * C12444 * C13214;
    const double gy011210 = C12688 * C12757 * C12124 -
                            (C12124 * C13391 * C12825) / 2.0 +
                            C13391 * C12757 * C12908;
    const double gy011201 = C12688 * C12444 * C13326 +
                            (C13326 * C13391 * C13446) / 2.0 +
                            C13391 * C12444 * C13040;
    const double gy011021 = C12242 * C12795 * C13326 -
                            (C13326 * C13365 * C13531) / 2.0 +
                            C13365 * C12795 * C13040;
    const double gy011120 = C12294 * C12795 * C12124 -
                            (C12124 * C13368 * C13531) / 2.0 +
                            C13368 * C12795 * C12908;
    const double gy011102 = C12294 * C12444 * C13398 +
                            (C13398 * C13368 * C13446) / 2.0 +
                            C13368 * C12444 * C13081;
    const double gy011012 = C12242 * C12757 * C13398 -
                            (C13398 * C13365 * C12825) / 2.0 +
                            C13365 * C12757 * C13081;
    const double gy011111 = C12294 * C12757 * C13326 -
                            (C13326 * C13368 * C12825) / 2.0 +
                            C13368 * C12757 * C13040;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gy110210 - std::sqrt(15. / 8.0) * gy110030);
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy110111;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gy110012 - (std::sqrt(9. / 8.0) * gy110210 +
                                           std::sqrt(9. / 8.0) * gy110030));
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy110003 - std::sqrt(6.75) * gy110201 -
              std::sqrt(6.75) * gy110021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gy110102 - (std::sqrt(9. / 8.0) * gy110120 +
                                           std::sqrt(9. / 8.0) * gy110300));
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gy110201 - std::sqrt(45. / 4.) * gy110021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gy110300 - std::sqrt(135. / 8.0) * gy110120);
    gy[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gy011210 - std::sqrt(15. / 8.0) * gy011030);
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy011111;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gy011012 - (std::sqrt(9. / 8.0) * gy011210 +
                                           std::sqrt(9. / 8.0) * gy011030));
    gy[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy011003 - std::sqrt(6.75) * gy011201 -
              std::sqrt(6.75) * gy011021);
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gy011102 - (std::sqrt(9. / 8.0) * gy011120 +
                                           std::sqrt(9. / 8.0) * gy011300));
    gy[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gy011201 - std::sqrt(45. / 4.) * gy011021);
    gy[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gy011300 - std::sqrt(135. / 8.0) * gy011120);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(1.25 / 8.0) * gy200030 - std::sqrt(11.25 / 8.0) * gy200210 +
         std::sqrt(1.25 / 8.0) * gy020030 - std::sqrt(11.25 / 8.0) * gy020210 -
         std::sqrt(5.0 / 8.0) * gy002030 + std::sqrt(45. / 8.0) * gy002210);
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gy002111 -
              (std::sqrt(3.75) * gy020111 + std::sqrt(3.75) * gy200111));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gy200030 + std::sqrt(0.75 / 8.0) * gy200210 -
         std::sqrt(1.5) * gy200012 + std::sqrt(0.75 / 8.0) * gy020030 +
         std::sqrt(0.75 / 8.0) * gy020210 - std::sqrt(1.5) * gy020012 -
         std::sqrt(3.0 / 8.0) * gy002030 - std::sqrt(3.0 / 8.0) * gy002210 +
         std::sqrt(6.0) * gy002012);
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (-0.5 * gy200003 + 0.75 * gy200201 + 0.75 * gy200021 -
              0.5 * gy020003 + 0.75 * gy020201 + 0.75 * gy020021 + gy002003 -
              1.5 * gy002201 - 1.5 * gy002021);
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gy200300 + std::sqrt(0.75 / 8.0) * gy200120 -
         std::sqrt(1.5) * gy200102 + std::sqrt(0.75 / 8.0) * gy020300 +
         std::sqrt(0.75 / 8.0) * gy020120 - std::sqrt(1.5) * gy020102 -
         std::sqrt(3.0 / 8.0) * gy002300 - std::sqrt(3.0 / 8.0) * gy002120 +
         std::sqrt(6.0) * gy002102);
    gy[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(3.75 / 4.) * gy200021 - std::sqrt(3.75 / 4.) * gy200201 -
         std::sqrt(3.75 / 4.) * gy020201 + std::sqrt(3.75 / 4.) * gy020021 +
         std::sqrt(15.0 / 4.) * gy002201 - std::sqrt(15.0 / 4.) * gy002021);
    gy[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(11.25 / 8.0) * gy200120 - std::sqrt(1.25 / 8.0) * gy200300 -
         std::sqrt(1.25 / 8.0) * gy020300 + std::sqrt(11.25 / 8.0) * gy020120 +
         std::sqrt(5.0 / 8.0) * gy002300 - std::sqrt(45.0 / 8.0) * gy002120);
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gy101210 - std::sqrt(15. / 8.0) * gy101030);
    gy[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gy101111;
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gy101012 - (std::sqrt(9. / 8.0) * gy101210 +
                                           std::sqrt(9. / 8.0) * gy101030));
    gy[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gy101003 - std::sqrt(6.75) * gy101201 -
              std::sqrt(6.75) * gy101021);
    gy[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gy101102 - (std::sqrt(9. / 8.0) * gy101120 +
                                           std::sqrt(9. / 8.0) * gy101300));
    gy[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gy101201 - std::sqrt(45. / 4.) * gy101021);
    gy[(Ai + 3) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gy101300 - std::sqrt(135. / 8.0) * gy101120);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(33.75 / 8.0) * gy200210 - std::sqrt(3.75 / 8.0) * gy200030 +
         std::sqrt(3.75 / 8.0) * gy020030 - std::sqrt(33.75 / 8.0) * gy020210);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gy200111 - std::sqrt(11.25) * gy020111);
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(4.5) * gy200012 -
         (std::sqrt(2.25 / 8.0) * gy200210 + std::sqrt(2.25 / 8.0) * gy200030) +
         std::sqrt(2.25 / 8.0) * gy020030 + std::sqrt(2.25 / 8.0) * gy020210 -
         std::sqrt(4.5) * gy020012);
    gy[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.75) * gy200003 - std::sqrt(1.6875) * gy200201 -
              std::sqrt(1.6875) * gy200021 - std::sqrt(0.75) * gy020003 +
              std::sqrt(1.6875) * gy020201 + std::sqrt(1.6875) * gy020021);
    gy[(Ai + 4) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(4.5) * gy200102 -
         (std::sqrt(2.25 / 8.0) * gy200120 + std::sqrt(2.25 / 8.0) * gy200300) +
         std::sqrt(2.25 / 8.0) * gy020300 + std::sqrt(2.25 / 8.0) * gy020120 -
         std::sqrt(4.5) * gy020102);
    gy[(Ai + 4) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(11.25 / 4.) * gy200201 - std::sqrt(11.25 / 4.) * gy200021 -
         std::sqrt(11.25 / 4.) * gy020201 + std::sqrt(11.25 / 4.) * gy020021);
    gy[(Ai + 4) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gy200300 - std::sqrt(33.75 / 8.0) * gy200120 -
         std::sqrt(3.75 / 8.0) * gy020300 + std::sqrt(33.75 / 8.0) * gy020120);
    const double gz200300 = C12395 * C13256 * C12160 +
                            C12123 * C12236 * C12160 +
                            (C12123 * C13256 * C13566) / 2.0;
    const double gz200030 = C12346 * C12399 * C12160 +
                            (2 * C12140 * C12116 * C12490) / C12127 +
                            (C12116 * C12399 * C13566) / 2.0;
    const double gz200003 = C12346 * C13256 * C12580 +
                            C12116 * C12236 * C12580 -
                            (C12116 * C13256 * C13580) / 2.0;
    const double gz200210 = C12390 * C13370 * C12160 +
                            C12119 * C12451 * C12160 +
                            (C12119 * C13370 * C13422) / 2.0;
    const double gz200201 = C12390 * C13256 * C12540 +
                            C12119 * C12236 * C12540 -
                            (C12119 * C13256 * C12589) / 2.0;
    const double gz200021 = C12346 * C13389 * C12540 +
                            C12116 * C12481 * C12540 -
                            (C12116 * C13389 * C12589) / 2.0;
    const double gz200120 = (2 * C12140 * C13389 * C12373) / C12127 +
                            C12117 * C12481 * C12160 +
                            (C12117 * C13389 * C13422) / 2.0;
    const double gz200102 = (C12559 * C13256 * C12373) / C12127 +
                            C12117 * C12236 * C12559 -
                            (C12117 * C13256 * C13526) / 2.0;
    const double gz200012 = C12346 * C13370 * C12559 +
                            C12116 * C12451 * C12559 -
                            (C12116 * C13370 * C13526) / 2.0;
    const double gz200111 = (C12540 * C13370 * C12373) / C12127 +
                            C12117 * C12451 * C12540 -
                            (C12117 * C13370 * C12589) / 2.0;
    const double gz020300 = (2 * C12140 * C12609 * C12693) / C12127 +
                            C12610 * C12687 * C12160 +
                            (C12610 * C12609 * C13422) / 2.0;
    const double gz020030 = C12242 * C12697 * C12160 +
                            C13365 * C12868 * C12160 +
                            (C13365 * C12697 * C13422) / 2.0;
    const double gz020003 = C12242 * C12609 * C12580 +
                            C13365 * C12687 * C12580 -
                            (C13365 * C12609 * C13580) / 2.0;
    const double gz020210 = C12688 * C13310 * C12160 +
                            (2 * C12140 * C13391 * C12802) / C12127 +
                            (C13391 * C13310 * C13422) / 2.0;
    const double gz020201 = C12688 * C12609 * C12540 +
                            C13391 * C12687 * C12540 -
                            (C13391 * C12609 * C12589) / 2.0;
    const double gz020021 = C12242 * C13392 * C12540 +
                            C13365 * C12858 * C12540 -
                            (C13365 * C13392 * C12589) / 2.0;
    const double gz020120 = C12294 * C13392 * C12160 +
                            C13368 * C12858 * C12160 +
                            (C13368 * C13392 * C13422) / 2.0;
    const double gz020102 = C12294 * C12609 * C12559 +
                            C13368 * C12687 * C12559 -
                            (C13368 * C12609 * C13526) / 2.0;
    const double gz020012 = C12242 * C13310 * C12559 +
                            (C12559 * C13365 * C12802) / C12127 -
                            (C13365 * C13310 * C13526) / 2.0;
    const double gz020111 = C12294 * C13310 * C12540 +
                            (C12540 * C13368 * C12802) / C12127 -
                            (C13368 * C13310 * C12589) / 2.0;
    const double gz002300 = (C12907 * C13256 * C12693) / C12127 +
                            C12610 * C12236 * C12907 +
                            (C12610 * C13256 * C13436) / 2.0;
    const double gz002030 = C12242 * C12399 * C12907 +
                            (C12907 * C13365 * C12490) / C12127 +
                            (C13365 * C12399 * C13436) / 2.0;
    const double gz002003 =
        C12242 * C13256 * C13077 + C13365 * C12236 * C13077 -
        (C13365 * C13256 *
         ((C13532 * C12499) / C12127 +
          (2 * C13533 + 2 * C13078 +
           6 * ae *
               ((C13051 * C12499) / C12127 +
                (2 * C12989 + C13013 + 4 * ae * C13009) / C12143)) /
              C12143)) /
            2.0;
    const double gz002210 = C12688 * C13370 * C12907 +
                            C13391 * C12451 * C12907 +
                            (C13391 * C13370 * C13436) / 2.0;
    const double gz002201 = C12688 * C13256 * C13009 +
                            C13391 * C12236 * C13009 -
                            (C13391 * C13256 * C13078) / 2.0;
    const double gz002021 = C12242 * C13389 * C13009 +
                            C13365 * C12481 * C13009 -
                            (C13365 * C13389 * C13078) / 2.0;
    const double gz002120 = C12294 * C13389 * C12907 +
                            C13368 * C12481 * C12907 +
                            (C13368 * C13389 * C13436) / 2.0;
    const double gz002102 = C12294 * C13256 * C13046 +
                            C13368 * C12236 * C13046 -
                            (C13368 * C13256 * C13532) / 2.0;
    const double gz002012 = C12242 * C13370 * C13046 +
                            C13365 * C12451 * C13046 -
                            (C13365 * C13370 * C13532) / 2.0;
    const double gz002111 = C12294 * C13370 * C13009 +
                            C13368 * C12451 * C13009 -
                            (C13368 * C13370 * C13078) / 2.0;
    const double gz110300 = C13136 * C12122 * C12160 +
                            C13112 * C12669 * C12160 +
                            (C13112 * C12122 * C13422) / 2.0;
    const double gz110030 = C12289 * C13140 * C12160 +
                            C12114 * C13165 * C12160 +
                            (C12114 * C13140 * C13422) / 2.0;
    const double gz110003 = C12289 * C12122 * C12580 +
                            C12114 * C12669 * C12580 -
                            (C12114 * C12122 * C13580) / 2.0;
    const double gz110210 = C12379 * C13307 * C12160 +
                            C13396 * C12815 * C12160 +
                            (C13396 * C13307 * C13422) / 2.0;
    const double gz110201 = C12379 * C12122 * C12540 +
                            C13396 * C12669 * C12540 -
                            (C13396 * C12122 * C12589) / 2.0;
    const double gz110021 = C12289 * C13397 * C12540 +
                            C12114 * C12856 * C12540 -
                            (C12114 * C13397 * C12589) / 2.0;
    const double gz110120 = C12347 * C13397 * C12160 +
                            C12118 * C12856 * C12160 +
                            (C12118 * C13397 * C13422) / 2.0;
    const double gz110102 = C12347 * C12122 * C12559 +
                            C12118 * C12669 * C12559 -
                            (C12118 * C12122 * C13526) / 2.0;
    const double gz110012 = C12289 * C13307 * C12559 +
                            C12114 * C12815 * C12559 -
                            (C12114 * C13307 * C13526) / 2.0;
    const double gz110111 = C12347 * C13307 * C12540 +
                            C12118 * C12815 * C12540 -
                            (C12118 * C13307 * C12589) / 2.0;
    const double gz101300 = C13136 * C13256 * C12541 +
                            C13112 * C12236 * C12541 +
                            (C13112 * C13256 * C13451) / 2.0;
    const double gz101030 = C12289 * C12399 * C12541 +
                            (C12541 * C12114 * C12490) / C12127 +
                            (C12114 * C12399 * C13451) / 2.0;
    const double gz101003 = C12289 * C13256 * C13210 +
                            C12114 * C12236 * C13210 -
                            (C12114 * C13256 * C13584) / 2.0;
    const double gz101210 = C12379 * C13370 * C12541 +
                            C13396 * C12451 * C12541 +
                            (C13396 * C13370 * C13451) / 2.0;
    const double gz101201 = C12379 * C13256 * C12982 +
                            C13396 * C12236 * C12982 -
                            (C13396 * C13256 * C13050) / 2.0;
    const double gz101021 = C12289 * C13389 * C12982 +
                            C12114 * C12481 * C12982 -
                            (C12114 * C13389 * C13050) / 2.0;
    const double gz101120 = C12347 * C13389 * C12541 +
                            C12118 * C12481 * C12541 +
                            (C12118 * C13389 * C13451) / 2.0;
    const double gz101102 = C12347 * C13256 * C13020 +
                            C12118 * C12236 * C13020 -
                            (C12118 * C13256 * C13533) / 2.0;
    const double gz101012 = C12289 * C13370 * C13020 +
                            C12114 * C12451 * C13020 -
                            (C12114 * C13370 * C13533) / 2.0;
    const double gz101111 = C12347 * C13370 * C12982 +
                            C12118 * C12451 * C12982 -
                            (C12118 * C13370 * C13050) / 2.0;
    const double gz011300 = (C12541 * C12122 * C12693) / C12127 +
                            C12610 * C12669 * C12541 +
                            (C12610 * C12122 * C13451) / 2.0;
    const double gz011030 = C12242 * C13140 * C12541 +
                            C13365 * C13165 * C12541 +
                            (C13365 * C13140 * C13451) / 2.0;
    const double gz011003 = C12242 * C12122 * C13210 +
                            C13365 * C12669 * C13210 -
                            (C13365 * C12122 * C13584) / 2.0;
    const double gz011210 = C12688 * C13307 * C12541 +
                            C13391 * C12815 * C12541 +
                            (C13391 * C13307 * C13451) / 2.0;
    const double gz011201 = C12688 * C12122 * C12982 +
                            C13391 * C12669 * C12982 -
                            (C13391 * C12122 * C13050) / 2.0;
    const double gz011021 = C12242 * C13397 * C12982 +
                            C13365 * C12856 * C12982 -
                            (C13365 * C13397 * C13050) / 2.0;
    const double gz011120 = C12294 * C13397 * C12541 +
                            C13368 * C12856 * C12541 +
                            (C13368 * C13397 * C13451) / 2.0;
    const double gz011102 = C12294 * C12122 * C13020 +
                            C13368 * C12669 * C13020 -
                            (C13368 * C12122 * C13533) / 2.0;
    const double gz011012 = C12242 * C13307 * C13020 +
                            C13365 * C12815 * C13020 -
                            (C13365 * C13307 * C13533) / 2.0;
    const double gz011111 = C12294 * C13307 * C12982 +
                            C13368 * C12815 * C12982 -
                            (C13368 * C13307 * C13050) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gz110210 - std::sqrt(15. / 8.0) * gz110030);
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz110111;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gz110012 - (std::sqrt(9. / 8.0) * gz110210 +
                                           std::sqrt(9. / 8.0) * gz110030));
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz110003 - std::sqrt(6.75) * gz110201 -
              std::sqrt(6.75) * gz110021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gz110102 - (std::sqrt(9. / 8.0) * gz110120 +
                                           std::sqrt(9. / 8.0) * gz110300));
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gz110201 - std::sqrt(45. / 4.) * gz110021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gz110300 - std::sqrt(135. / 8.0) * gz110120);
    gz[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gz011210 - std::sqrt(15. / 8.0) * gz011030);
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz011111;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gz011012 - (std::sqrt(9. / 8.0) * gz011210 +
                                           std::sqrt(9. / 8.0) * gz011030));
    gz[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz011003 - std::sqrt(6.75) * gz011201 -
              std::sqrt(6.75) * gz011021);
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gz011102 - (std::sqrt(9. / 8.0) * gz011120 +
                                           std::sqrt(9. / 8.0) * gz011300));
    gz[(Ai + 1) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gz011201 - std::sqrt(45. / 4.) * gz011021);
    gz[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gz011300 - std::sqrt(135. / 8.0) * gz011120);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(1.25 / 8.0) * gz200030 - std::sqrt(11.25 / 8.0) * gz200210 +
         std::sqrt(1.25 / 8.0) * gz020030 - std::sqrt(11.25 / 8.0) * gz020210 -
         std::sqrt(5.0 / 8.0) * gz002030 + std::sqrt(45. / 8.0) * gz002210);
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(15.0) * gz002111 -
              (std::sqrt(3.75) * gz020111 + std::sqrt(3.75) * gz200111));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gz200030 + std::sqrt(0.75 / 8.0) * gz200210 -
         std::sqrt(1.5) * gz200012 + std::sqrt(0.75 / 8.0) * gz020030 +
         std::sqrt(0.75 / 8.0) * gz020210 - std::sqrt(1.5) * gz020012 -
         std::sqrt(3.0 / 8.0) * gz002030 - std::sqrt(3.0 / 8.0) * gz002210 +
         std::sqrt(6.0) * gz002012);
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (-0.5 * gz200003 + 0.75 * gz200201 + 0.75 * gz200021 -
              0.5 * gz020003 + 0.75 * gz020201 + 0.75 * gz020021 + gz002003 -
              1.5 * gz002201 - 1.5 * gz002021);
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(0.75 / 8.0) * gz200300 + std::sqrt(0.75 / 8.0) * gz200120 -
         std::sqrt(1.5) * gz200102 + std::sqrt(0.75 / 8.0) * gz020300 +
         std::sqrt(0.75 / 8.0) * gz020120 - std::sqrt(1.5) * gz020102 -
         std::sqrt(3.0 / 8.0) * gz002300 - std::sqrt(3.0 / 8.0) * gz002120 +
         std::sqrt(6.0) * gz002102);
    gz[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(3.75 / 4.) * gz200021 - std::sqrt(3.75 / 4.) * gz200201 -
         std::sqrt(3.75 / 4.) * gz020201 + std::sqrt(3.75 / 4.) * gz020021 +
         std::sqrt(15.0 / 4.) * gz002201 - std::sqrt(15.0 / 4.) * gz002021);
    gz[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(11.25 / 8.0) * gz200120 - std::sqrt(1.25 / 8.0) * gz200300 -
         std::sqrt(1.25 / 8.0) * gz020300 + std::sqrt(11.25 / 8.0) * gz020120 +
         std::sqrt(5.0 / 8.0) * gz002300 - std::sqrt(45.0 / 8.0) * gz002120);
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(135. / 8.0) * gz101210 - std::sqrt(15. / 8.0) * gz101030);
    gz[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(45.) * gz101111;
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(18.) * gz101012 - (std::sqrt(9. / 8.0) * gz101210 +
                                           std::sqrt(9. / 8.0) * gz101030));
    gz[(Ai + 3) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(3.0) * gz101003 - std::sqrt(6.75) * gz101201 -
              std::sqrt(6.75) * gz101021);
    gz[(Ai + 3) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(18.) * gz101102 - (std::sqrt(9. / 8.0) * gz101120 +
                                           std::sqrt(9. / 8.0) * gz101300));
    gz[(Ai + 3) * matrix_size + Bi + 5] +=
        cc * (std::sqrt(45. / 4.) * gz101201 - std::sqrt(45. / 4.) * gz101021);
    gz[(Ai + 3) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(15. / 8.0) * gz101300 - std::sqrt(135. / 8.0) * gz101120);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(33.75 / 8.0) * gz200210 - std::sqrt(3.75 / 8.0) * gz200030 +
         std::sqrt(3.75 / 8.0) * gz020030 - std::sqrt(33.75 / 8.0) * gz020210);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(11.25) * gz200111 - std::sqrt(11.25) * gz020111);
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(4.5) * gz200012 -
         (std::sqrt(2.25 / 8.0) * gz200210 + std::sqrt(2.25 / 8.0) * gz200030) +
         std::sqrt(2.25 / 8.0) * gz020030 + std::sqrt(2.25 / 8.0) * gz020210 -
         std::sqrt(4.5) * gz020012);
    gz[(Ai + 4) * matrix_size + Bi + 3] +=
        cc * (std::sqrt(0.75) * gz200003 - std::sqrt(1.6875) * gz200201 -
              std::sqrt(1.6875) * gz200021 - std::sqrt(0.75) * gz020003 +
              std::sqrt(1.6875) * gz020201 + std::sqrt(1.6875) * gz020021);
    gz[(Ai + 4) * matrix_size + Bi + 4] +=
        cc *
        (std::sqrt(4.5) * gz200102 -
         (std::sqrt(2.25 / 8.0) * gz200120 + std::sqrt(2.25 / 8.0) * gz200300) +
         std::sqrt(2.25 / 8.0) * gz020300 + std::sqrt(2.25 / 8.0) * gz020120 -
         std::sqrt(4.5) * gz020102);
    gz[(Ai + 4) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(11.25 / 4.) * gz200201 - std::sqrt(11.25 / 4.) * gz200021 -
         std::sqrt(11.25 / 4.) * gz020201 + std::sqrt(11.25 / 4.) * gz020021);
    gz[(Ai + 4) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(3.75 / 8.0) * gz200300 - std::sqrt(33.75 / 8.0) * gz200120 -
         std::sqrt(3.75 / 8.0) * gz020300 + std::sqrt(33.75 / 8.0) * gz020120);
}
