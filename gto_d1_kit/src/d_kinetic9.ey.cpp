/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_21(double ae,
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
    const double C7337 = ae + be;
    const double C7340 = Pi / C7337;
    const double C7341 = std::sqrt(C7340);
    const double C7347 = std::pow(C7337, 2);
    const double C7346 = be * xAB;
    const double C7354 = be * yAB;
    const double C7357 = be * zAB;
    const double C7373 = C7341 * C7357;
    const double C7372 = C7341 * C7354;
    const double C7371 = ae * zAB;
    const double C7370 = ae * yAB;
    const double C7369 = be * zAB;
    const double C7368 = 2. * C7347;
    const double C7367 = C7341 * C7346;
    const double C7366 = ae * xAB;
    const double C7365 = be * yAB;
    const double C7364 = 2. * C7337;
    const double C7363 = be * xAB;
    const double C7362 = Pi / C7337;
    const double C7375 = C7341 / C7364;
    const double C7374 = std::sqrt(C7362);
    const double C6913 = -(C7374 * C7363) / C7337;
    const double C6915 =
        (C7341 * std::pow(C7363, 2)) / std::pow(C7337, 2) + C7375;
    const double C6918 = -(C7341 * C7365) / C7337;
    const double C6919 =
        (((C7341 * std::pow(C7346, 2)) / C7347 + C7375) * C7366) / C7337 +
        (-2. * C7367) / C7368;
    const double C6920 = -(C7341 * C7369) / C7337;
    const double C7039 = (C7341 * C7370) / C7337;
    const double C7068 = (C7341 * C7371) / C7337;
    const double C7097 = (C7341 * std::pow(C7365, 2)) / C7347 + C7375;
    const double C7098 = (C7341 * C7366) / C7337;
    const double C7155 =
        (((C7341 * std::pow(C7354, 2)) / C7347 + C7375) * C7370) / C7337 +
        (-2. * C7372) / C7368;
    const double C7189 = (C7341 * std::pow(C7369, 2)) / C7347 + C7375;
    const double C7233 =
        (((C7341 * std::pow(C7357, 2)) / C7347 + C7375) * C7371) / C7337 +
        (-2. * C7373) / C7368;
    const double C7265 = C7375 - (C7366 * C7367) / C7347;
    const double C7285 = C7375 - (C7370 * C7372) / C7347;
    const double C7311 = C7375 - (C7371 * C7373) / C7347;
    const double C6932 = ae * C6920;
    const double C6931 = ae * C6918;
    const double C6930 = be * zAB;
    const double C6929 = be * yAB;
    const double C6928 = std::pow(ae, 2);
    const double C6927 = ae * C6915;
    const double C6926 = ae * xAB;
    const double C6925 = be * xAB;
    const double C6924 = be * C7374;
    const double C6923 = ae + be;
    const double C6922 = be * C6913;
    const double C6921 = ae * C6913;
    const double C6946 = 2 * C6932;
    const double C6945 = 2 * C6931;
    const double C6944 = std::pow(C6925, 2);
    const double C6943 = std::pow(C6923, 2);
    const double C6942 = C6925 / C6923;
    const double C6941 = C6930 / C6923;
    const double C6940 = Pi / C6923;
    const double C6939 = C6929 / C6923;
    const double C6938 = 2 * C6927;
    const double C6937 = C6921 * C6925;
    const double C6936 = 2 * C6924;
    const double C6935 = 2. * C6923;
    const double C6934 = 2 * C6922;
    const double C6933 = 2 * C6921;
    const double C6956 = 2. * C6943;
    const double C6955 = std::pow(C6942, 2);
    const double C6954 = std::pow(C6941, 2);
    const double C6953 = be * C6933;
    const double C6952 = std::sqrt(C6940);
    const double C6951 = 1 / C6935;
    const double C6950 = std::pow(C6939, 2);
    const double C6949 = 2 * C6937;
    const double C6948 = -C6936;
    const double C6947 = C6933 - C6934;
    const double C6966 = C6952 / C6935;
    const double C6965 = C6952 * C6944;
    const double C6964 = C6952 * C6925;
    const double C6963 = C6955 + C6951;
    const double C6962 = C6954 + C6951;
    const double C6961 = 4 * C6953;
    const double C6960 = C6950 + C6951;
    const double C6959 = C6949 / C6923;
    const double C6958 = C6948 / C6935;
    const double C6957 = C6947 / C6935;
    const double C6974 = -2. * C6964;
    const double C6973 = C6965 / C6943;
    const double C6972 = ae * C6964;
    const double C6971 = C6928 * C6963;
    const double C6970 = C6928 * C6962;
    const double C6969 = -C6961;
    const double C6968 = C6928 * C6960;
    const double C6967 = C6958 - C6959;
    const double C6984 = C6974 / C6956;
    const double C6983 = C6973 + C6966;
    const double C6982 = -2 * C6972;
    const double C6981 = 2 * C6971;
    const double C6980 = 2 * C6970;
    const double C6979 = ae * C6967;
    const double C6978 = C6969 / C6935;
    const double C6977 = 2 * C6968;
    const double C6976 = 2 * C6967;
    const double C6975 = C6967 * C6925;
    const double C6994 = C6983 * C6926;
    const double C6993 = ae * C6983;
    const double C6992 = be * C6982;
    const double C6991 = ae - C6981;
    const double C6990 = ae - C6980;
    const double C6989 = 2 * C6979;
    const double C6988 = C6979 * C6925;
    const double C6987 = ae - C6977;
    const double C6986 = C6976 + C6938;
    const double C6985 = C6975 / C6923;
    const double C7004 = C6994 / C6923;
    const double C7003 = 2 * C6993;
    const double C7002 = C6992 / C6943;
    const double C7001 = C6991 * C6952;
    const double C7000 = C6990 * C6952;
    const double C6999 = be * C6989;
    const double C6998 = 2 * C6988;
    const double C6997 = C6987 * C6952;
    const double C6996 = C6986 / C6935;
    const double C6995 = C6957 - C6985;
    const double C7011 = C7004 + C6984;
    const double C7010 = C7003 - C6952;
    const double C7009 = C7001 * C6925;
    const double C7008 = C7001 / C6935;
    const double C7007 = 6 * C6999;
    const double C7006 = C6998 / C6923;
    const double C7005 = C6995 * C6926;
    const double C7017 = be * C7011;
    const double C7016 = C7010 * be;
    const double C7015 = C7009 / C6923;
    const double C7014 = -C7007;
    const double C7013 = C6978 - C7006;
    const double C7012 = C7005 / C6923;
    const double C7023 = C7017 * ae;
    const double C7022 = C7016 / C6923;
    const double C7021 = C7002 - C7015;
    const double C7020 = C7014 / C6935;
    const double C7019 = ae * C7013;
    const double C7018 = C7012 + C6996;
    const double C7026 = 2 * C7023;
    const double C7025 = C7021 * C6925;
    const double C7024 = C7019 * C6925;
    const double C7028 = C7025 / C6923;
    const double C7027 = 2 * C7024;
    const double C7030 = C7008 - C7028;
    const double C7029 = C7027 / C6923;
    const double C7032 = C7030 + C7022;
    const double C7031 = C7020 - C7029;
    const double C7033 = C7032 * C6926;
    const double C7034 = C7033 + C7021;
    const double C7035 = C7034 + C7026;
    const double C7043 = C6931 * C6929;
    const double C7042 = be * C7341;
    const double C7041 = ae * C7341;
    const double C7040 = ae * yAB;
    const double C7049 = 2 * C7043;
    const double C7048 = 2 * C7042;
    const double C7047 = 2. * C7041;
    const double C7046 = C6931 * C7040;
    const double C7045 = C6952 * C7040;
    const double C7044 = C6997 * C7040;
    const double C7055 = C7049 / C6923;
    const double C7054 = -C7048;
    const double C7053 = C7047 / C6935;
    const double C7052 = 2 * C7046;
    const double C7051 = be * C7045;
    const double C7050 = C7044 / C6923;
    const double C7058 = C7054 / C6935;
    const double C7057 = C7052 / C6923;
    const double C7056 = 2 * C7051;
    const double C7061 = C7058 - C7055;
    const double C7060 = C7057 + C7053;
    const double C7059 = ae * C7056;
    const double C7063 = ae * C7061;
    const double C7062 = C7059 / C6943;
    const double C7064 = C7050 + C7062;
    const double C7072 = C6932 * C6930;
    const double C7071 = be * C7341;
    const double C7070 = ae * C7341;
    const double C7069 = ae * zAB;
    const double C7078 = 2 * C7072;
    const double C7077 = 2 * C7071;
    const double C7076 = 2. * C7070;
    const double C7075 = C6932 * C7069;
    const double C7074 = C6952 * C7069;
    const double C7073 = C7000 * C7069;
    const double C7084 = C7078 / C6923;
    const double C7083 = -C7077;
    const double C7082 = C7076 / C6935;
    const double C7081 = 2 * C7075;
    const double C7080 = be * C7074;
    const double C7079 = C7073 / C6923;
    const double C7087 = C7083 / C6935;
    const double C7086 = C7081 / C6923;
    const double C7085 = 2 * C7080;
    const double C7090 = C7087 - C7084;
    const double C7089 = C7086 + C7082;
    const double C7088 = ae * C7085;
    const double C7092 = ae * C7090;
    const double C7091 = C7088 / C6943;
    const double C7093 = C7079 + C7091;
    const double C7110 = C7063 * C6929;
    const double C7109 = be * C6945;
    const double C7108 = C7061 * C6929;
    const double C7107 = be * C6918;
    const double C7106 = C6952 * C6926;
    const double C7105 = C7001 * C6926;
    const double C7104 = std::pow(C6929, 2);
    const double C7103 = C6997 * C6929;
    const double C7102 = C6952 * C6929;
    const double C7101 = C6997 / C6935;
    const double C7100 = ae * C7374;
    const double C7099 = C6921 * C6926;
    const double C7121 = 2 * C7110;
    const double C7120 = 4 * C7109;
    const double C7119 = C7108 / C6923;
    const double C7118 = 2 * C7107;
    const double C7117 = be * C7106;
    const double C7116 = C7105 / C6923;
    const double C7115 = C6952 * C7104;
    const double C7114 = C7103 / C6923;
    const double C7113 = ae * C7102;
    const double C7112 = 2. * C7100;
    const double C7111 = 2 * C7099;
    const double C7129 = C7121 / C6923;
    const double C7128 = -C7120;
    const double C7127 = C6945 - C7118;
    const double C7126 = 2 * C7117;
    const double C7125 = C7115 / C6943;
    const double C7124 = -2 * C7113;
    const double C7123 = C7112 / C6935;
    const double C7122 = C7111 / C6923;
    const double C7135 = C7128 / C6935;
    const double C7134 = C7127 / C6935;
    const double C7133 = ae * C7126;
    const double C7132 = C7125 + C6966;
    const double C7131 = be * C7124;
    const double C7130 = C7122 + C7123;
    const double C7140 = C7135 - C7129;
    const double C7139 = C7134 - C7119;
    const double C7138 = C7133 / C6943;
    const double C7137 = ae * C7132;
    const double C7136 = C7131 / C6943;
    const double C7144 = ae * C7140;
    const double C7143 = C7116 + C7138;
    const double C7142 = 2 * C7137;
    const double C7141 = C7136 - C7114;
    const double C7146 = C7142 - C6952;
    const double C7145 = C7141 * C6929;
    const double C7148 = C7146 * be;
    const double C7147 = C7145 / C6923;
    const double C7150 = C7148 / C6923;
    const double C7149 = C7101 - C7147;
    const double C7151 = C7149 + C7150;
    const double C7163 = C7144 * C6929;
    const double C7162 = 2 * C7063;
    const double C7161 = ae * C7097;
    const double C7160 = 2 * C7061;
    const double C7159 = C7139 * C7040;
    const double C7158 = -2. * C7102;
    const double C7157 = C7132 * C7040;
    const double C7156 = C7151 * C7040;
    const double C7170 = 2 * C7163;
    const double C7169 = be * C7162;
    const double C7168 = 2 * C7161;
    const double C7167 = C7159 / C6923;
    const double C7166 = C7158 / C6956;
    const double C7165 = C7157 / C6923;
    const double C7164 = C7156 + C7141;
    const double C7174 = C7170 / C6923;
    const double C7173 = 6 * C7169;
    const double C7172 = C7160 + C7168;
    const double C7171 = C7165 + C7166;
    const double C7177 = -C7173;
    const double C7176 = C7172 / C6935;
    const double C7175 = be * C7171;
    const double C7180 = C7177 / C6935;
    const double C7179 = C7167 + C7176;
    const double C7178 = C7175 * ae;
    const double C7182 = C7180 - C7174;
    const double C7181 = 2 * C7178;
    const double C7183 = C7164 + C7181;
    const double C7197 = C7092 * C6930;
    const double C7196 = be * C6946;
    const double C7195 = C7090 * C6930;
    const double C7194 = be * C6920;
    const double C7193 = std::pow(C6930, 2);
    const double C7192 = C7000 * C6930;
    const double C7191 = C6952 * C6930;
    const double C7190 = C7000 / C6935;
    const double C7204 = 2 * C7197;
    const double C7203 = 4 * C7196;
    const double C7202 = C7195 / C6923;
    const double C7201 = 2 * C7194;
    const double C7200 = C6952 * C7193;
    const double C7199 = C7192 / C6923;
    const double C7198 = ae * C7191;
    const double C7209 = C7204 / C6923;
    const double C7208 = -C7203;
    const double C7207 = C6946 - C7201;
    const double C7206 = C7200 / C6943;
    const double C7205 = -2 * C7198;
    const double C7213 = C7208 / C6935;
    const double C7212 = C7207 / C6935;
    const double C7211 = C7206 + C6966;
    const double C7210 = be * C7205;
    const double C7217 = C7213 - C7209;
    const double C7216 = C7212 - C7202;
    const double C7215 = ae * C7211;
    const double C7214 = C7210 / C6943;
    const double C7220 = ae * C7217;
    const double C7219 = 2 * C7215;
    const double C7218 = C7214 - C7199;
    const double C7222 = C7219 - C6952;
    const double C7221 = C7218 * C6930;
    const double C7224 = C7222 * be;
    const double C7223 = C7221 / C6923;
    const double C7226 = C7224 / C6923;
    const double C7225 = C7190 - C7223;
    const double C7227 = C7225 + C7226;
    const double C7241 = C7220 * C6930;
    const double C7240 = 2 * C7092;
    const double C7239 = ae * C7189;
    const double C7238 = 2 * C7090;
    const double C7237 = C7216 * C7069;
    const double C7236 = -2. * C7191;
    const double C7235 = C7211 * C7069;
    const double C7234 = C7227 * C7069;
    const double C7248 = 2 * C7241;
    const double C7247 = be * C7240;
    const double C7246 = 2 * C7239;
    const double C7245 = C7237 / C6923;
    const double C7244 = C7236 / C6956;
    const double C7243 = C7235 / C6923;
    const double C7242 = C7234 + C7218;
    const double C7252 = C7248 / C6923;
    const double C7251 = 6 * C7247;
    const double C7250 = C7238 + C7246;
    const double C7249 = C7243 + C7244;
    const double C7255 = -C7251;
    const double C7254 = C7250 / C6935;
    const double C7253 = be * C7249;
    const double C7258 = C7255 / C6935;
    const double C7257 = C7245 + C7254;
    const double C7256 = C7253 * ae;
    const double C7260 = C7258 - C7252;
    const double C7259 = 2 * C7256;
    const double C7261 = C7242 + C7259;
    const double C7269 = C6926 * C6964;
    const double C7268 = C7021 * C6926;
    const double C7267 = 4. * C6921;
    const double C7266 = C6967 * C6926;
    const double C7273 = C7269 / C6943;
    const double C7272 = C7268 / C6923;
    const double C7271 = C7267 / C6935;
    const double C7270 = C7266 / C6923;
    const double C7276 = C6966 - C7273;
    const double C7275 = C7272 + C7008;
    const double C7274 = C7270 + C7271;
    const double C7277 = be * C7276;
    const double C7278 = C7277 * ae;
    const double C7279 = 2 * C7278;
    const double C7280 = C7279 / C6923;
    const double C7281 = C7275 + C7280;
    const double C7289 = 4. * C6931;
    const double C7288 = C7061 * C7040;
    const double C7287 = C7040 * C7102;
    const double C7286 = C7141 * C7040;
    const double C7293 = C7289 / C6935;
    const double C7292 = C7288 / C6923;
    const double C7291 = C7287 / C6943;
    const double C7290 = C7286 / C6923;
    const double C7296 = C7292 + C7293;
    const double C7295 = C6966 - C7291;
    const double C7294 = C7290 + C7101;
    const double C7297 = be * C7295;
    const double C7298 = C7297 * ae;
    const double C7299 = 2 * C7298;
    const double C7300 = C7299 / C6923;
    const double C7301 = C7294 + C7300;
    const double C7315 = 4. * C6932;
    const double C7314 = C7090 * C7069;
    const double C7313 = C7069 * C7191;
    const double C7312 = C7218 * C7069;
    const double C7319 = C7315 / C6935;
    const double C7318 = C7314 / C6923;
    const double C7317 = C7313 / C6943;
    const double C7316 = C7312 / C6923;
    const double C7322 = C7318 + C7319;
    const double C7321 = C6966 - C7317;
    const double C7320 = C7316 + C7190;
    const double C7323 = be * C7321;
    const double C7324 = C7323 * ae;
    const double C7325 = 2 * C7324;
    const double C7326 = C7325 / C6923;
    const double C7327 = C7320 + C7326;
    const double C7407 = 8. * C7220;
    const double C7406 = C7260 * C7069;
    const double C7405 = C7252 - C7258;
    const double C7404 = 8. * C7144;
    const double C7403 = C7182 * C7040;
    const double C7402 = C7029 - C7020;
    const double C7401 = C7174 - C7180;
    const double C7400 = 8. * C7019;
    const double C7399 = C7031 * C6926;
    const double C7398 = be * C7217;
    const double C7397 = 2 * C7220;
    const double C7396 = C7260 * C6930;
    const double C7395 = -2 * C7019;
    const double C7394 = -2 * C7220;
    const double C7393 = be * C7140;
    const double C7392 = 2 * C7144;
    const double C7391 = C7182 * C6929;
    const double C7390 = ae * C6989;
    const double C7389 = C7019 * C6926;
    const double C7388 = ae * C7240;
    const double C7387 = C7220 * C7069;
    const double C7386 = ae * C7162;
    const double C7385 = C7144 * C7040;
    const double C7384 = C7058 - C7084;
    const double C7383 = -2 * C7144;
    const double C7382 = C7031 * C6925;
    const double C7381 = be * C7013;
    const double C7380 = 2 * C7019;
    const double C7426 = C7407 / C6935;
    const double C7425 = C7406 / C6923;
    const double C7424 = C7404 / C6935;
    const double C7423 = C7403 / C6923;
    const double C7422 = C7400 / C6935;
    const double C7421 = C7399 / C6923;
    const double C7420 = 6 * C7398;
    const double C7419 = C7396 / C6923;
    const double C7418 = 6 * C7393;
    const double C7417 = C7391 / C6923;
    const double C7416 = 6. * C7390;
    const double C7415 = 2 * C7389;
    const double C7414 = 6. * C7388;
    const double C7413 = 2 * C7387;
    const double C7412 = 6. * C7386;
    const double C7411 = 2 * C7385;
    const double C7410 = ae * C7384;
    const double C7409 = C7382 / C6923;
    const double C7408 = 6 * C7381;
    const double C7439 = C7425 + C7426;
    const double C7438 = C7423 + C7424;
    const double C7437 = C7421 + C7422;
    const double C7436 = C7397 - C7420;
    const double C7435 = C7392 - C7418;
    const double C7434 = C7416 / C6935;
    const double C7433 = C7415 / C6923;
    const double C7432 = C7414 / C6935;
    const double C7431 = C7413 / C6923;
    const double C7430 = C7412 / C6935;
    const double C7429 = C7411 / C6923;
    const double C7428 = C7410 * C6930;
    const double C7427 = C7380 - C7408;
    const double C7446 = C7436 / C6935;
    const double C7445 = C7435 / C6935;
    const double C7444 = C7433 + C7434;
    const double C7443 = C7431 + C7432;
    const double C7442 = C7429 + C7430;
    const double C7441 = 2 * C7428;
    const double C7440 = C7427 / C6935;
    const double C7450 = C7419 - C7446;
    const double C7449 = C7417 - C7445;
    const double C7448 = C7409 - C7440;
    const double C7447 = C7441 / C6923;
    const double C7451 = C7213 - C7447;
    const double C7452 = ae * C7451;
    const double C7453 = -2 * C7452;
    const double gx200100 =
        C7018 * C6997 * C7341 -
        ((((C7440 - C7409) * C6926) / C6923 +
          (2 * C7031 +
           6 * ae *
               ((C6989 - 4 * be * C6967) / C6935 - (C7013 * C6925) / C6923)) /
              C6935) *
         std::pow(C7341, 2)) /
            2.0 +
        C7018 * C7341 * C7000;
    const double gx200010 = (C7341 * C7039 * C7448) / 2.0 +
                            C6995 * C7064 * C7341 + C6995 * C7039 * C7000;
    const double gx200001 = (C7068 * C7341 * C7448) / 2.0 +
                            C6995 * C6997 * C7068 + C6995 * C7341 * C7093;
    const double gx020100 = C7130 * C7151 * C7341 -
                            (C7341 * C7097 * C7444) / 2.0 +
                            C7130 * C7097 * C7000;
    const double gx020010 = (C7341 * C7155 * C7395) / 2.0 +
                            (C7341 * 2 * C6921 * C7183) / C6923 +
                            2 * C6921 * C7155 * C7000;
    const double gx020001 = (C7068 * C7097 * C7395) / 2.0 +
                            2 * C6921 * C7151 * C7068 +
                            2 * C6921 * C7097 * C7093;
    const double gx002100 = C7130 * C6997 * C7189 -
                            (C7189 * C7341 * C7444) / 2.0 +
                            C7130 * C7341 * C7227;
    const double gx002010 = (C7189 * C7039 * C7395) / 2.0 +
                            2 * C6921 * C7064 * C7189 +
                            2 * C6921 * C7039 * C7227;
    const double gx002001 = (C7233 * C7341 * C7395) / 2.0 +
                            2 * C6921 * C6997 * C7233 +
                            (2 * C6921 * C7341 * C7261) / C6923;
    const double gx110100 = C7274 * C7141 * C7341 -
                            (C7341 * C6918 * C7437) / 2.0 +
                            C7274 * C6918 * C7000;
    const double gx110010 = (C7341 * C7285 * C7402) / 2.0 +
                            C6967 * C7301 * C7341 + C6967 * C7285 * C7000;
    const double gx110001 = (C7068 * C6918 * C7402) / 2.0 +
                            C6967 * C7141 * C7068 + C6967 * C6918 * C7093;
    const double gx101100 = C7274 * C6997 * C6920 -
                            (C6920 * C7341 * C7437) / 2.0 +
                            C7274 * C7341 * C7218;
    const double gx101010 = (C6920 * C7039 * C7402) / 2.0 +
                            C6967 * C7064 * C6920 + C6967 * C7039 * C7218;
    const double gx101001 = (C7311 * C7341 * C7402) / 2.0 +
                            C6967 * C6997 * C7311 + C6967 * C7341 * C7327;
    const double gx011100 = C7130 * C7141 * C6920 -
                            (C6920 * C6918 * C7444) / 2.0 +
                            C7130 * C6918 * C7218;
    const double gx011010 = (C6920 * C7285 * C7395) / 2.0 +
                            2 * C6921 * C7301 * C6920 +
                            2 * C6921 * C7285 * C7218;
    const double gx011001 = (C7311 * C6918 * C7395) / 2.0 +
                            2 * C6921 * C7141 * C7311 +
                            2 * C6921 * C6918 * C7327;
    gx[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx110100;
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx110010;
    gx[(Ai + 0) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gx110001;
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx011100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx011010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gx011001;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gx200100 - 0.5 * gx020100 + gx002100);
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (-0.5 * gx200010 - 0.5 * gx020010 + gx002010);
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gx200001 - 0.5 * gx020001 + gx002001);
    gx[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gx101100;
    gx[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gx101010;
    gx[(Ai + 3) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gx101001;
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gx200100 - std::sqrt(0.75) * gx020100);
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.75) * gx200010 - std::sqrt(0.75) * gx020010);
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gx200001 - std::sqrt(0.75) * gx020001);
    const double gy200100 = (C7341 * 2 * C6931 * C7035) / C6923 +
                            (C7341 * C6919 * C7383) / 2.0 +
                            C6919 * C6945 * C7000;
    const double gy200010 = C7032 * C7060 * C7341 -
                            (C7341 * C6915 * C7442) / 2.0 +
                            C6915 * C7060 * C7000;
    const double gy200001 = C7032 * C6945 * C7068 +
                            (C7068 * C6915 * C7383) / 2.0 +
                            C6915 * C6945 * C7093;
    const double gy020100 = C7143 * C7139 * C7341 +
                            (C7341 * C7098 * C7449) / 2.0 +
                            C7098 * C7139 * C7000;
    const double gy020010 =
        C7001 * C7179 * C7341 -
        (C7341 * C7374 *
         (((C7445 - C7417) * C7040) / C6923 +
          (2 * C7182 +
           6 * ae *
               ((C7162 - 4 * be * C7061) / C6935 - (C7140 * C6929) / C6923)) /
              C6935)) /
            2.0 +
        C7374 * C7179 * C7000;
    const double gy020001 = C7001 * C7139 * C7068 +
                            (C7068 * C7374 * C7449) / 2.0 +
                            C7374 * C7139 * C7093;
    const double gy002100 = C7143 * C6945 * C7189 +
                            (C7189 * C7098 * C7383) / 2.0 +
                            C7098 * C6945 * C7227;
    const double gy002010 = C7001 * C7060 * C7189 -
                            (C7189 * C7374 * C7442) / 2.0 +
                            C7374 * C7060 * C7227;
    const double gy002001 = C7001 * C6945 * C7233 +
                            (C7233 * C7374 * C7383) / 2.0 +
                            (C7374 * C6945 * C7261) / C6923;
    const double gy110100 = C7281 * C7061 * C7341 +
                            (C7341 * C7265 * C7401) / 2.0 +
                            C7265 * C7061 * C7000;
    const double gy110010 = C7021 * C7296 * C7341 -
                            (C7341 * C6913 * C7438) / 2.0 +
                            C6913 * C7296 * C7000;
    const double gy110001 = C7021 * C7061 * C7068 +
                            (C7068 * C6913 * C7401) / 2.0 +
                            C6913 * C7061 * C7093;
    const double gy101100 = C7281 * C6945 * C6920 +
                            (C6920 * C7265 * C7383) / 2.0 +
                            C7265 * C6945 * C7218;
    const double gy101010 = C7021 * C7060 * C6920 -
                            (C6920 * C6913 * C7442) / 2.0 +
                            C6913 * C7060 * C7218;
    const double gy101001 = C7021 * C6945 * C7311 +
                            (C7311 * C6913 * C7383) / 2.0 +
                            C6913 * C6945 * C7327;
    const double gy011100 = C7143 * C7061 * C6920 +
                            (C6920 * C7098 * C7401) / 2.0 +
                            C7098 * C7061 * C7218;
    const double gy011010 = C7001 * C7296 * C6920 -
                            (C6920 * C7374 * C7438) / 2.0 +
                            C7374 * C7296 * C7218;
    const double gy011001 = C7001 * C7061 * C7311 +
                            (C7311 * C7374 * C7401) / 2.0 +
                            C7374 * C7061 * C7327;
    gy[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy110100;
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy110010;
    gy[(Ai + 0) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gy110001;
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy011100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy011010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gy011001;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gy200100 - 0.5 * gy020100 + gy002100);
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (-0.5 * gy200010 - 0.5 * gy020010 + gy002010);
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gy200001 - 0.5 * gy020001 + gy002001);
    gy[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gy101100;
    gy[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gy101010;
    gy[(Ai + 3) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gy101001;
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gy200100 - std::sqrt(0.75) * gy020100);
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.75) * gy200010 - std::sqrt(0.75) * gy020010);
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gy200001 - std::sqrt(0.75) * gy020001);
    const double gz200100 = (2 * C6932 * C7341 * C7035) / C6923 +
                            C6919 * C6997 * C6946 +
                            (C6919 * C7341 * C7453) / 2.0;
    const double gz200010 = C7032 * C7039 * C6946 + C6915 * C7064 * C6946 +
                            (C6915 * C7039 * C7453) / 2.0;
    const double gz200001 = C7032 * C7341 * C7089 + C6915 * C6997 * C7089 -
                            (C6915 * C7341 * C7443) / 2.0;
    const double gz020100 = C7143 * C7097 * C6946 + C7098 * C7151 * C6946 +
                            (C7098 * C7097 * C7394) / 2.0;
    const double gz020010 = C7001 * C7155 * C6946 +
                            (2 * C6932 * C7374 * C7183) / C6923 +
                            (C7374 * C7155 * C7394) / 2.0;
    const double gz020001 = C7001 * C7097 * C7089 + C7374 * C7151 * C7089 -
                            (C7374 * C7097 * C7443) / 2.0;
    const double gz002100 = C7143 * C7341 * C7216 + C7098 * C6997 * C7216 +
                            (C7098 * C7341 * C7450) / 2.0;
    const double gz002010 = C7001 * C7039 * C7216 + C7374 * C7064 * C7216 +
                            (C7374 * C7039 * C7450) / 2.0;
    const double gz002001 =
        C7001 * C7341 * C7257 + C7374 * C6997 * C7257 -
        (C7374 * C7341 *
         (((C7446 - C7419) * C7069) / C6923 +
          (2 * C7260 +
           6 * ae *
               ((C7240 - 4 * be * C7090) / C6935 - (C7217 * C6930) / C6923)) /
              C6935)) /
            2.0;
    const double gz110100 = C7281 * C6918 * C6946 + C7265 * C7141 * C6946 +
                            (C7265 * C6918 * C7394) / 2.0;
    const double gz110010 = C7021 * C7285 * C6946 + C6913 * C7301 * C6946 +
                            (C6913 * C7285 * C7394) / 2.0;
    const double gz110001 = C7021 * C6918 * C7089 + C6913 * C7141 * C7089 -
                            (C6913 * C6918 * C7443) / 2.0;
    const double gz101100 = C7281 * C7341 * C7090 + C7265 * C6997 * C7090 +
                            (C7265 * C7341 * C7405) / 2.0;
    const double gz101010 = C7021 * C7039 * C7090 + C6913 * C7064 * C7090 +
                            (C6913 * C7039 * C7405) / 2.0;
    const double gz101001 = C7021 * C7341 * C7322 + C6913 * C6997 * C7322 -
                            (C6913 * C7341 * C7439) / 2.0;
    const double gz011100 = C7143 * C6918 * C7090 + C7098 * C7141 * C7090 +
                            (C7098 * C6918 * C7405) / 2.0;
    const double gz011010 = C7001 * C7285 * C7090 + C7374 * C7301 * C7090 +
                            (C7374 * C7285 * C7405) / 2.0;
    const double gz011001 = C7001 * C6918 * C7322 + C7374 * C7141 * C7322 -
                            (C7374 * C6918 * C7439) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz110100;
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz110010;
    gz[(Ai + 0) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gz110001;
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz011100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz011010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gz011001;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (-0.5 * gz200100 - 0.5 * gz020100 + gz002100);
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (-0.5 * gz200010 - 0.5 * gz020010 + gz002010);
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (-0.5 * gz200001 - 0.5 * gz020001 + gz002001);
    gz[(Ai + 3) * matrix_size + Bi + 0] += cc * std::sqrt(3.0) * gz101100;
    gz[(Ai + 3) * matrix_size + Bi + 1] += cc * std::sqrt(3.0) * gz101010;
    gz[(Ai + 3) * matrix_size + Bi + 2] += cc * std::sqrt(3.0) * gz101001;
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(0.75) * gz200100 - std::sqrt(0.75) * gz020100);
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(0.75) * gz200010 - std::sqrt(0.75) * gz020010);
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(0.75) * gz200001 - std::sqrt(0.75) * gz020001);
}
