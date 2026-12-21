/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_31(double ae,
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
    const double C21340 = ae + be;
    const double C21342 = Pi / C21340;
    const double C21343 = std::sqrt(C21342);
    const double C21346 = std::pow(C21340, 2);
    const double C21345 = be * xAB;
    const double C21352 = 2. * C21340;
    const double C21351 = std::pow(C21345, 2);
    const double C21354 = C21343 / C21352;
    const double C21353 = C21343 * C21351;
    const double C21355 = C21353 / C21346;
    const double C21356 = C21355 + C21354;
    const double C21361 = be * yAB;
    const double C21365 = std::pow(C21361, 2);
    const double C21366 = C21343 * C21365;
    const double C21367 = C21366 / C21346;
    const double C21368 = C21367 + C21354;
    const double C21370 = be * zAB;
    const double C21373 = std::pow(C21370, 2);
    const double C21374 = C21343 * C21373;
    const double C21375 = C21374 / C21346;
    const double C21376 = C21375 + C21354;
    const double C21394 = std::pow(C21370, 2);
    const double C21393 = C21343 * C21370;
    const double C21392 = std::pow(C21361, 2);
    const double C21391 = C21343 * C21361;
    const double C21390 = ae * zAB;
    const double C21389 = ae * yAB;
    const double C21388 = ae * xAB;
    const double C21387 = 2. * C21346;
    const double C21386 = C21343 * C21345;
    const double C21385 = 2. * C21340;
    const double C21384 = be * xAB;
    const double C21400 = C21343 * C21394;
    const double C21399 = -2. * C21393;
    const double C21398 = C21343 * C21392;
    const double C21397 = -2. * C21391;
    const double C21396 = -2. * C21386;
    const double C21395 = C21343 / C21385;
    const double C21405 = C21400 / C21346;
    const double C21404 = C21399 / C21387;
    const double C21403 = C21398 / C21346;
    const double C21402 = C21397 / C21387;
    const double C21401 = C21396 / C21387;
    const double C21407 = C21405 + C21354;
    const double C21406 = C21403 + C21354;
    const double C20705 = std::sqrt(Pi / (ae + be));
    const double C20706 = -(std::sqrt(Pi / C21340) * C21384) / C21340;
    const double C20707 =
        (C21343 * std::pow(C21384, 2)) / std::pow(C21340, 2) + C21395;
    const double C20708 =
        C21401 -
        (((C21343 * std::pow(C21345, 2)) / C21346 + C21395) * C21345) / C21340;
    const double C20711 = -(C21343 * be * yAB) / C21340;
    const double C20712 =
        ((C21401 - (C21356 * C21345) / C21340) * C21388) / C21340 +
        (3. * C21356) / C21352;
    const double C20713 = -(C21343 * be * zAB) / C21340;
    const double C20875 = (C21343 * C21389) / C21340;
    const double C20904 = (C21343 * C21390) / C21340;
    const double C20933 = C21402 - (C21406 * C21361) / C21340;
    const double C20935 = (C21343 * C21388) / C21340;
    const double C21025 =
        ((C21402 - (C21368 * C21361) / C21340) * C21389) / C21340 +
        (3. * C21368) / C21352;
    const double C21069 = C21404 - (C21407 * C21370) / C21340;
    const double C21147 =
        ((C21404 - (C21376 * C21370) / C21340) * C21390) / C21340 +
        (3. * C21376) / C21352;
    const double C21189 = (C21356 * C21388) / C21340 + C21401;
    const double C21209 = C21354 - (C21389 * C21391) / C21346;
    const double C21235 = C21354 - (C21390 * C21393) / C21346;
    const double C21257 = (C21368 * C21389) / C21340 + C21402;
    const double C21279 = C21354 - (C21388 * C21386) / C21346;
    const double C21307 = (C21376 * C21390) / C21340 + C21404;
    const double C20726 = ae * C20713;
    const double C20725 = ae * C20711;
    const double C20724 = be * zAB;
    const double C20723 = be * yAB;
    const double C20722 = std::pow(ae, 2);
    const double C20721 = ae * C20708;
    const double C20720 = ae * xAB;
    const double C20719 = be * C20706;
    const double C20718 = be * C20707;
    const double C20717 = be * xAB;
    const double C20716 = ae * C20706;
    const double C20715 = ae + be;
    const double C20714 = be * C20705;
    const double C20741 = 2 * C20726;
    const double C20740 = 2 * C20725;
    const double C20739 = std::pow(C20717, 2);
    const double C20738 = C20717 / C20715;
    const double C20737 = std::pow(C20715, 2);
    const double C20736 = C20724 / C20715;
    const double C20735 = Pi / C20715;
    const double C20734 = C20723 / C20715;
    const double C20733 = 2 * C20721;
    const double C20732 = 2 * C20719;
    const double C20731 = 2 * C20716;
    const double C20730 = 2 * C20718;
    const double C20729 = C20716 * C20717;
    const double C20728 = 2. * C20715;
    const double C20727 = 2 * C20714;
    const double C20751 = 2. * C20737;
    const double C20750 = std::pow(C20738, 2);
    const double C20749 = std::pow(C20736, 2);
    const double C20748 = be * C20731;
    const double C20747 = std::sqrt(C20735);
    const double C20746 = 1 / C20728;
    const double C20745 = std::pow(C20734, 2);
    const double C20744 = C20731 - C20732;
    const double C20743 = 2 * C20729;
    const double C20742 = -C20727;
    const double C20761 = C20747 / C20728;
    const double C20760 = C20747 * C20739;
    const double C20759 = C20750 + C20746;
    const double C20758 = C20747 * C20717;
    const double C20757 = C20749 + C20746;
    const double C20756 = 4 * C20748;
    const double C20755 = C20745 + C20746;
    const double C20754 = C20744 / C20728;
    const double C20753 = C20743 / C20715;
    const double C20752 = C20742 / C20728;
    const double C20769 = -2. * C20758;
    const double C20768 = C20760 / C20737;
    const double C20767 = C20722 * C20759;
    const double C20766 = ae * C20758;
    const double C20765 = C20722 * C20757;
    const double C20764 = -C20756;
    const double C20763 = C20722 * C20755;
    const double C20762 = C20752 - C20753;
    const double C20781 = C20769 / C20715;
    const double C20780 = C20769 / C20751;
    const double C20779 = C20768 + C20761;
    const double C20778 = 2 * C20767;
    const double C20777 = -2 * C20766;
    const double C20776 = 2 * C20765;
    const double C20775 = be * C20762;
    const double C20774 = C20764 / C20728;
    const double C20773 = ae * C20762;
    const double C20772 = 2 * C20763;
    const double C20771 = C20762 * C20717;
    const double C20770 = 2 * C20762;
    const double C20793 = 3. * C20779;
    const double C20792 = C20779 * C20717;
    const double C20791 = ae * C20779;
    const double C20790 = ae - C20778;
    const double C20789 = be * C20777;
    const double C20788 = ae - C20776;
    const double C20787 = 4 * C20775;
    const double C20786 = C20773 * C20717;
    const double C20785 = 2 * C20773;
    const double C20784 = ae - C20772;
    const double C20783 = C20771 / C20715;
    const double C20782 = C20770 - C20730;
    const double C20805 = C20793 / C20728;
    const double C20804 = C20792 / C20715;
    const double C20803 = 2 * C20791;
    const double C20802 = C20790 * C20747;
    const double C20801 = C20789 / C20737;
    const double C20800 = C20788 * C20747;
    const double C20799 = C20785 - C20787;
    const double C20798 = 2 * C20786;
    const double C20797 = be * C20785;
    const double C20796 = C20784 * C20747;
    const double C20795 = C20754 - C20783;
    const double C20794 = C20782 / C20728;
    const double C20814 = C20780 - C20804;
    const double C20813 = C20803 - C20747;
    const double C20812 = C20802 / C20728;
    const double C20811 = C20802 * C20717;
    const double C20810 = C20799 / C20728;
    const double C20809 = C20798 / C20715;
    const double C20808 = 6 * C20797;
    const double C20807 = 3 * C20795;
    const double C20806 = C20795 * C20717;
    const double C20822 = C20814 * C20720;
    const double C20821 = ae * C20814;
    const double C20820 = C20813 * be;
    const double C20819 = C20811 / C20715;
    const double C20818 = C20774 - C20809;
    const double C20817 = -C20808;
    const double C20816 = C20807 + C20733;
    const double C20815 = C20806 / C20715;
    const double C20832 = C20822 / C20715;
    const double C20831 = 2 * C20821;
    const double C20830 = C20820 / C20715;
    const double C20829 = C20801 - C20819;
    const double C20828 = be * C20818;
    const double C20827 = C20818 * C20717;
    const double C20826 = ae * C20818;
    const double C20825 = C20817 / C20728;
    const double C20824 = C20816 / C20728;
    const double C20823 = C20794 - C20815;
    const double C20841 = C20832 + C20805;
    const double C20840 = C20831 - C20781;
    const double C20839 = C20829 * C20717;
    const double C20838 = C20829 / C20715;
    const double C20837 = 6 * C20828;
    const double C20836 = 2 * C20826;
    const double C20835 = C20827 / C20715;
    const double C20834 = C20826 * C20717;
    const double C20833 = C20823 * C20720;
    const double C20848 = be * C20841;
    const double C20847 = C20840 * be;
    const double C20846 = C20839 / C20715;
    const double C20845 = C20836 - C20837;
    const double C20844 = C20810 - C20835;
    const double C20843 = 2 * C20834;
    const double C20842 = C20833 / C20715;
    const double C20854 = C20848 * ae;
    const double C20853 = C20847 / C20715;
    const double C20852 = C20812 - C20846;
    const double C20851 = C20845 / C20728;
    const double C20850 = C20843 / C20715;
    const double C20849 = C20842 + C20824;
    const double C20857 = 2 * C20854;
    const double C20856 = C20852 + C20830;
    const double C20855 = C20825 - C20850;
    const double C20861 = C20857 / C20715;
    const double C20860 = 3 * C20856;
    const double C20859 = C20856 * C20717;
    const double C20858 = C20855 * C20717;
    const double C20864 = C20860 / C20728;
    const double C20863 = C20859 / C20715;
    const double C20862 = C20858 / C20715;
    const double C20866 = C20838 - C20863;
    const double C20865 = C20851 - C20862;
    const double C20867 = C20866 + C20853;
    const double C20868 = C20867 * C20720;
    const double C20869 = C20868 / C20715;
    const double C20870 = C20869 + C20864;
    const double C20871 = C20870 + C20861;
    const double C20879 = C20725 * C20723;
    const double C20878 = be * C21343;
    const double C20877 = ae * C21343;
    const double C20876 = ae * yAB;
    const double C20885 = 2 * C20879;
    const double C20884 = 2 * C20878;
    const double C20883 = 2. * C20877;
    const double C20882 = C20725 * C20876;
    const double C20881 = C20747 * C20876;
    const double C20880 = C20796 * C20876;
    const double C20891 = C20885 / C20715;
    const double C20890 = -C20884;
    const double C20889 = C20883 / C20728;
    const double C20888 = 2 * C20882;
    const double C20887 = be * C20881;
    const double C20886 = C20880 / C20715;
    const double C20894 = C20890 / C20728;
    const double C20893 = C20888 / C20715;
    const double C20892 = 2 * C20887;
    const double C20897 = C20894 - C20891;
    const double C20896 = C20893 + C20889;
    const double C20895 = ae * C20892;
    const double C20899 = ae * C20897;
    const double C20898 = C20895 / C20737;
    const double C20900 = C20886 + C20898;
    const double C20908 = C20726 * C20724;
    const double C20907 = be * C21343;
    const double C20906 = ae * C21343;
    const double C20905 = ae * zAB;
    const double C20914 = 2 * C20908;
    const double C20913 = 2 * C20907;
    const double C20912 = 2. * C20906;
    const double C20911 = C20726 * C20905;
    const double C20910 = C20747 * C20905;
    const double C20909 = C20800 * C20905;
    const double C20920 = C20914 / C20715;
    const double C20919 = -C20913;
    const double C20918 = C20912 / C20728;
    const double C20917 = 2 * C20911;
    const double C20916 = be * C20910;
    const double C20915 = C20909 / C20715;
    const double C20923 = C20919 / C20728;
    const double C20922 = C20917 / C20715;
    const double C20921 = 2 * C20916;
    const double C20926 = C20923 - C20920;
    const double C20925 = C20922 + C20918;
    const double C20924 = ae * C20921;
    const double C20928 = ae * C20926;
    const double C20927 = C20924 / C20737;
    const double C20929 = C20915 + C20927;
    const double C20950 = 2 * C20899;
    const double C20949 = C20899 * C20723;
    const double C20948 = be * C20740;
    const double C20947 = C20897 * C20723;
    const double C20946 = be * C20711;
    const double C20945 = be * C21406;
    const double C20944 = 2 * C20897;
    const double C20943 = C20747 * C20720;
    const double C20942 = C20802 * C20720;
    const double C20941 = std::pow(C20723, 2);
    const double C20940 = C20796 / C20728;
    const double C20939 = C20796 * C20723;
    const double C20938 = C20747 * C20723;
    const double C20937 = ae * C20705;
    const double C20936 = C20716 * C20720;
    const double C20964 = be * C20950;
    const double C20963 = 2 * C20949;
    const double C20962 = 4 * C20948;
    const double C20961 = C20947 / C20715;
    const double C20960 = 2 * C20946;
    const double C20959 = 2 * C20945;
    const double C20958 = be * C20943;
    const double C20957 = C20942 / C20715;
    const double C20956 = -2. * C20938;
    const double C20955 = C20747 * C20941;
    const double C20954 = C20939 / C20715;
    const double C20953 = ae * C20938;
    const double C20952 = 2. * C20937;
    const double C20951 = 2 * C20936;
    const double C20976 = 6 * C20964;
    const double C20975 = C20963 / C20715;
    const double C20974 = -C20962;
    const double C20973 = C20740 - C20960;
    const double C20972 = C20944 - C20959;
    const double C20971 = 2 * C20958;
    const double C20970 = C20956 / C20715;
    const double C20969 = C20956 / C20751;
    const double C20968 = C20955 / C20737;
    const double C20967 = -2 * C20953;
    const double C20966 = C20952 / C20728;
    const double C20965 = C20951 / C20715;
    const double C20984 = -C20976;
    const double C20983 = C20974 / C20728;
    const double C20982 = C20973 / C20728;
    const double C20981 = C20972 / C20728;
    const double C20980 = ae * C20971;
    const double C20979 = C20968 + C20761;
    const double C20978 = be * C20967;
    const double C20977 = C20965 + C20966;
    const double C20991 = C20984 / C20728;
    const double C20990 = C20983 - C20975;
    const double C20989 = C20982 - C20961;
    const double C20988 = C20980 / C20737;
    const double C20987 = C20979 * C20723;
    const double C20986 = ae * C20979;
    const double C20985 = C20978 / C20737;
    const double C20997 = ae * C20990;
    const double C20996 = C20989 * C20723;
    const double C20995 = C20957 + C20988;
    const double C20994 = C20987 / C20715;
    const double C20993 = 2 * C20986;
    const double C20992 = C20985 - C20954;
    const double C21003 = C20997 * C20723;
    const double C21002 = C20996 / C20715;
    const double C21001 = C20969 - C20994;
    const double C21000 = C20993 - C20747;
    const double C20999 = C20992 * C20723;
    const double C20998 = C20992 / C20715;
    const double C21008 = 2 * C21003;
    const double C21007 = C20981 - C21002;
    const double C21006 = ae * C21001;
    const double C21005 = C21000 * be;
    const double C21004 = C20999 / C20715;
    const double C21012 = C21008 / C20715;
    const double C21011 = 2 * C21006;
    const double C21010 = C21005 / C20715;
    const double C21009 = C20940 - C21004;
    const double C21015 = C20991 - C21012;
    const double C21014 = C21011 - C20970;
    const double C21013 = C21009 + C21010;
    const double C21017 = C21014 * be;
    const double C21016 = C21013 * C20723;
    const double C21019 = C21017 / C20715;
    const double C21018 = C21016 / C20715;
    const double C21020 = C20998 - C21018;
    const double C21021 = C21020 + C21019;
    const double C21037 = C21015 * C20723;
    const double C21036 = be * C20990;
    const double C21035 = 2 * C20997;
    const double C21034 = C20990 * C20723;
    const double C21033 = be * C20897;
    const double C21032 = ae * C20933;
    const double C21031 = 3 * C20989;
    const double C21030 = C21007 * C20876;
    const double C21029 = 3. * C20979;
    const double C21028 = C21001 * C20876;
    const double C21027 = 3 * C21013;
    const double C21026 = C21021 * C20876;
    const double C21047 = C21037 / C20715;
    const double C21046 = 6 * C21036;
    const double C21045 = C21034 / C20715;
    const double C21044 = 4 * C21033;
    const double C21043 = 2 * C21032;
    const double C21042 = C21030 / C20715;
    const double C21041 = C21029 / C20728;
    const double C21040 = C21028 / C20715;
    const double C21039 = C21027 / C20728;
    const double C21038 = C21026 / C20715;
    const double C21052 = C21035 - C21046;
    const double C21051 = C20950 - C21044;
    const double C21050 = C21031 + C21043;
    const double C21049 = C21040 + C21041;
    const double C21048 = C21038 + C21039;
    const double C21056 = C21052 / C20728;
    const double C21055 = C21051 / C20728;
    const double C21054 = C21050 / C20728;
    const double C21053 = be * C21049;
    const double C21060 = C21056 - C21047;
    const double C21059 = C21055 - C21045;
    const double C21058 = C21042 + C21054;
    const double C21057 = C21053 * ae;
    const double C21061 = 2 * C21057;
    const double C21062 = C21061 / C20715;
    const double C21063 = C21048 + C21062;
    const double C21081 = 2 * C20928;
    const double C21080 = C20928 * C20724;
    const double C21079 = be * C20741;
    const double C21078 = C20926 * C20724;
    const double C21077 = be * C20713;
    const double C21076 = be * C21407;
    const double C21075 = 2 * C20926;
    const double C21074 = std::pow(C20724, 2);
    const double C21073 = C20800 / C20728;
    const double C21072 = C20800 * C20724;
    const double C21071 = C20747 * C20724;
    const double C21091 = be * C21081;
    const double C21090 = 2 * C21080;
    const double C21089 = 4 * C21079;
    const double C21088 = C21078 / C20715;
    const double C21087 = 2 * C21077;
    const double C21086 = 2 * C21076;
    const double C21085 = -2. * C21071;
    const double C21084 = C20747 * C21074;
    const double C21083 = C21072 / C20715;
    const double C21082 = ae * C21071;
    const double C21100 = 6 * C21091;
    const double C21099 = C21090 / C20715;
    const double C21098 = -C21089;
    const double C21097 = C20741 - C21087;
    const double C21096 = C21075 - C21086;
    const double C21095 = C21085 / C20715;
    const double C21094 = C21085 / C20751;
    const double C21093 = C21084 / C20737;
    const double C21092 = -2 * C21082;
    const double C21106 = -C21100;
    const double C21105 = C21098 / C20728;
    const double C21104 = C21097 / C20728;
    const double C21103 = C21096 / C20728;
    const double C21102 = C21093 + C20761;
    const double C21101 = be * C21092;
    const double C21112 = C21106 / C20728;
    const double C21111 = C21105 - C21099;
    const double C21110 = C21104 - C21088;
    const double C21109 = C21102 * C20724;
    const double C21108 = ae * C21102;
    const double C21107 = C21101 / C20737;
    const double C21117 = ae * C21111;
    const double C21116 = C21110 * C20724;
    const double C21115 = C21109 / C20715;
    const double C21114 = 2 * C21108;
    const double C21113 = C21107 - C21083;
    const double C21123 = C21117 * C20724;
    const double C21122 = C21116 / C20715;
    const double C21121 = C21094 - C21115;
    const double C21120 = C21114 - C20747;
    const double C21119 = C21113 * C20724;
    const double C21118 = C21113 / C20715;
    const double C21128 = 2 * C21123;
    const double C21127 = C21103 - C21122;
    const double C21126 = ae * C21121;
    const double C21125 = C21120 * be;
    const double C21124 = C21119 / C20715;
    const double C21132 = C21128 / C20715;
    const double C21131 = 2 * C21126;
    const double C21130 = C21125 / C20715;
    const double C21129 = C21073 - C21124;
    const double C21135 = C21112 - C21132;
    const double C21134 = C21131 - C21095;
    const double C21133 = C21129 + C21130;
    const double C21137 = C21134 * be;
    const double C21136 = C21133 * C20724;
    const double C21139 = C21137 / C20715;
    const double C21138 = C21136 / C20715;
    const double C21140 = C21118 - C21138;
    const double C21141 = C21140 + C21139;
    const double C21159 = C21135 * C20724;
    const double C21158 = be * C21111;
    const double C21157 = 2 * C21117;
    const double C21156 = C21111 * C20724;
    const double C21155 = be * C20926;
    const double C21154 = ae * C21069;
    const double C21153 = 3 * C21110;
    const double C21152 = C21127 * C20905;
    const double C21151 = 3. * C21102;
    const double C21150 = C21121 * C20905;
    const double C21149 = 3 * C21133;
    const double C21148 = C21141 * C20905;
    const double C21169 = C21159 / C20715;
    const double C21168 = 6 * C21158;
    const double C21167 = C21156 / C20715;
    const double C21166 = 4 * C21155;
    const double C21165 = 2 * C21154;
    const double C21164 = C21152 / C20715;
    const double C21163 = C21151 / C20728;
    const double C21162 = C21150 / C20715;
    const double C21161 = C21149 / C20728;
    const double C21160 = C21148 / C20715;
    const double C21174 = C21157 - C21168;
    const double C21173 = C21081 - C21166;
    const double C21172 = C21153 + C21165;
    const double C21171 = C21162 + C21163;
    const double C21170 = C21160 + C21161;
    const double C21178 = C21174 / C20728;
    const double C21177 = C21173 / C20728;
    const double C21176 = C21172 / C20728;
    const double C21175 = be * C21171;
    const double C21182 = C21178 - C21169;
    const double C21181 = C21177 - C21167;
    const double C21180 = C21164 + C21176;
    const double C21179 = C21175 * ae;
    const double C21183 = 2 * C21179;
    const double C21184 = C21183 / C20715;
    const double C21185 = C21170 + C21184;
    const double C21193 = C20779 * C20720;
    const double C21192 = C20856 * C20720;
    const double C21191 = ae * C20707;
    const double C21190 = C20795 * C20720;
    const double C21197 = C21193 / C20715;
    const double C21196 = C21192 + C20829;
    const double C21195 = 2 * C21191;
    const double C21194 = C21190 / C20715;
    const double C21199 = C21197 + C20780;
    const double C21198 = C20770 + C21195;
    const double C21201 = be * C21199;
    const double C21200 = C21198 / C20728;
    const double C21203 = C21201 * ae;
    const double C21202 = C21194 + C21200;
    const double C21204 = 2 * C21203;
    const double C21205 = C21196 + C21204;
    const double C21213 = 4. * C20725;
    const double C21212 = C20897 * C20876;
    const double C21211 = C20876 * C20938;
    const double C21210 = C20992 * C20876;
    const double C21217 = C21213 / C20728;
    const double C21216 = C21212 / C20715;
    const double C21215 = C21211 / C20737;
    const double C21214 = C21210 / C20715;
    const double C21220 = C21216 + C21217;
    const double C21219 = C20761 - C21215;
    const double C21218 = C21214 + C20940;
    const double C21221 = be * C21219;
    const double C21222 = C21221 * ae;
    const double C21223 = 2 * C21222;
    const double C21224 = C21223 / C20715;
    const double C21225 = C21218 + C21224;
    const double C21239 = 4. * C20726;
    const double C21238 = C20926 * C20905;
    const double C21237 = C20905 * C21071;
    const double C21236 = C21113 * C20905;
    const double C21243 = C21239 / C20728;
    const double C21242 = C21238 / C20715;
    const double C21241 = C21237 / C20737;
    const double C21240 = C21236 / C20715;
    const double C21246 = C21242 + C21243;
    const double C21245 = C20761 - C21241;
    const double C21244 = C21240 + C21073;
    const double C21247 = be * C21245;
    const double C21248 = C21247 * ae;
    const double C21249 = 2 * C21248;
    const double C21250 = C21249 / C20715;
    const double C21251 = C21244 + C21250;
    const double C21261 = ae * C21406;
    const double C21260 = C20989 * C20876;
    const double C21259 = C20979 * C20876;
    const double C21258 = C21013 * C20876;
    const double C21265 = 2 * C21261;
    const double C21264 = C21260 / C20715;
    const double C21263 = C21259 / C20715;
    const double C21262 = C21258 + C20992;
    const double C21267 = C20944 + C21265;
    const double C21266 = C21263 + C20969;
    const double C21269 = C21267 / C20728;
    const double C21268 = be * C21266;
    const double C21271 = C21264 + C21269;
    const double C21270 = C21268 * ae;
    const double C21272 = 2 * C21270;
    const double C21273 = C21262 + C21272;
    const double C21283 = C20720 * C20758;
    const double C21282 = C20829 * C20720;
    const double C21281 = 4. * C20716;
    const double C21280 = C20762 * C20720;
    const double C21287 = C21283 / C20737;
    const double C21286 = C21282 / C20715;
    const double C21285 = C21281 / C20728;
    const double C21284 = C21280 / C20715;
    const double C21290 = C20761 - C21287;
    const double C21289 = C21286 + C20812;
    const double C21288 = C21284 + C21285;
    const double C21291 = be * C21290;
    const double C21292 = C21291 * ae;
    const double C21293 = 2 * C21292;
    const double C21294 = C21293 / C20715;
    const double C21295 = C21289 + C21294;
    const double C21311 = ae * C21407;
    const double C21310 = C21110 * C20905;
    const double C21309 = C21102 * C20905;
    const double C21308 = C21133 * C20905;
    const double C21315 = 2 * C21311;
    const double C21314 = C21310 / C20715;
    const double C21313 = C21309 / C20715;
    const double C21312 = C21308 + C21113;
    const double C21317 = C21075 + C21315;
    const double C21316 = C21313 + C21094;
    const double C21319 = C21317 / C20728;
    const double C21318 = be * C21316;
    const double C21321 = C21314 + C21319;
    const double C21320 = C21318 * ae;
    const double C21322 = 2 * C21320;
    const double C21323 = C21312 + C21322;
    const double C21449 = ae * C21181;
    const double C21448 = C21182 * C20905;
    const double C21447 = C21169 - C21178;
    const double C21446 = C20850 - C20825;
    const double C21445 = 8. * C20826;
    const double C21444 = C20855 * C20720;
    const double C21443 = ae * C21059;
    const double C21442 = C21060 * C20876;
    const double C21441 = C21047 - C21056;
    const double C21440 = 8. * C21117;
    const double C21439 = C21135 * C20905;
    const double C21438 = C21132 - C21112;
    const double C21437 = 8. * C20997;
    const double C21436 = C21015 * C20876;
    const double C21435 = C20862 - C20851;
    const double C21434 = C21012 - C20991;
    const double C21433 = ae * C20844;
    const double C21432 = C20865 * C20720;
    const double C21431 = be * C21181;
    const double C21430 = 2 * C21135;
    const double C21429 = C21182 * C20724;
    const double C21428 = -2 * C20826;
    const double C21427 = -2 * C21117;
    const double C21426 = be * C21059;
    const double C21425 = 2 * C21015;
    const double C21424 = C21060 * C20723;
    const double C21423 = ae * C20785;
    const double C21422 = C20826 * C20720;
    const double C21421 = ae * C21081;
    const double C21420 = C21117 * C20905;
    const double C21419 = ae * C20950;
    const double C21418 = C20997 * C20876;
    const double C21417 = C20894 - C20920;
    const double C21416 = -2 * C20997;
    const double C21415 = C20865 * C20717;
    const double C21414 = be * C20844;
    const double C21413 = 2 * C20855;
    const double C21474 = 6 * C21449;
    const double C21473 = C21448 / C20715;
    const double C21472 = C21445 / C20728;
    const double C21471 = C21444 / C20715;
    const double C21470 = 6 * C21443;
    const double C21469 = C21442 / C20715;
    const double C21468 = C21440 / C20728;
    const double C21467 = C21439 / C20715;
    const double C21466 = C21437 / C20728;
    const double C21465 = C21436 / C20715;
    const double C21464 = 6 * C21433;
    const double C21463 = C21432 / C20715;
    const double C21462 = 6 * C21431;
    const double C21461 = C21429 / C20715;
    const double C21460 = 6 * C21426;
    const double C21459 = C21424 / C20715;
    const double C21458 = 6. * C21423;
    const double C21457 = 2 * C21422;
    const double C21456 = 6. * C21421;
    const double C21455 = 2 * C21420;
    const double C21454 = 6. * C21419;
    const double C21453 = 2 * C21418;
    const double C21452 = ae * C21417;
    const double C21451 = C21415 / C20715;
    const double C21450 = 6 * C21414;
    const double C21490 = C21430 + C21474;
    const double C21489 = C21471 + C21472;
    const double C21488 = C21425 + C21470;
    const double C21487 = C21467 + C21468;
    const double C21486 = C21465 + C21466;
    const double C21485 = C21413 + C21464;
    const double C21484 = C21430 - C21462;
    const double C21483 = C21425 - C21460;
    const double C21482 = C21458 / C20728;
    const double C21481 = C21457 / C20715;
    const double C21480 = C21456 / C20728;
    const double C21479 = C21455 / C20715;
    const double C21478 = C21454 / C20728;
    const double C21477 = C21453 / C20715;
    const double C21476 = C21452 * C20724;
    const double C21475 = C21413 - C21450;
    const double C21500 = C21490 / C20728;
    const double C21499 = C21488 / C20728;
    const double C21498 = C21485 / C20728;
    const double C21497 = C21484 / C20728;
    const double C21496 = C21483 / C20728;
    const double C21495 = C21481 + C21482;
    const double C21494 = C21479 + C21480;
    const double C21493 = C21477 + C21478;
    const double C21492 = 2 * C21476;
    const double C21491 = C21475 / C20728;
    const double C21507 = C21473 + C21500;
    const double C21506 = C21469 + C21499;
    const double C21505 = C21463 + C21498;
    const double C21504 = C21461 - C21497;
    const double C21503 = C21459 - C21496;
    const double C21502 = C21451 - C21491;
    const double C21501 = C21492 / C20715;
    const double C21508 = C21105 - C21501;
    const double C21509 = ae * C21508;
    const double C21510 = -2 * C21509;
    const double gx300100 =
        C20849 * C20796 * C21343 -
        ((((C21491 - C21451) * C20720) / C20715 +
          (3 * C20865 + 6 * ae *
                            ((2 * C20818 - 4 * be * C20795) / C20728 -
                             (C20844 * C20717) / C20715)) /
              C20728) *
         std::pow(C21343, 2)) /
            2.0 +
        C20849 * C21343 * C20800;
    const double gx300010 = (C21343 * C20875 * C21502) / 2.0 +
                            C20823 * C20900 * C21343 + C20823 * C20875 * C20800;
    const double gx300001 = (C20904 * C21343 * C21502) / 2.0 +
                            C20823 * C20796 * C20904 + C20823 * C21343 * C20929;
    const double gx030100 = C20977 * C21021 * C21343 -
                            (C21343 * C20933 * C21495) / 2.0 +
                            C20977 * C20933 * C20800;
    const double gx030010 = (C21343 * C21025 * C21428) / 2.0 +
                            2 * C20716 * C21063 * C21343 +
                            2 * C20716 * C21025 * C20800;
    const double gx030001 = (C20904 * C20933 * C21428) / 2.0 +
                            2 * C20716 * C21021 * C20904 +
                            2 * C20716 * C20933 * C20929;
    const double gx003100 = C20977 * C20796 * C21069 -
                            (C21069 * C21343 * C21495) / 2.0 +
                            C20977 * C21343 * C21141;
    const double gx003010 = (C21069 * C20875 * C21428) / 2.0 +
                            2 * C20716 * C20900 * C21069 +
                            2 * C20716 * C20875 * C21141;
    const double gx003001 = (C21147 * C21343 * C21428) / 2.0 +
                            2 * C20716 * C20796 * C21147 +
                            2 * C20716 * C21343 * C21185;
    const double gx210100 = C21202 * C20992 * C21343 -
                            (C21343 * C20711 * C21505) / 2.0 +
                            C21202 * C20711 * C20800;
    const double gx210010 = (C21343 * C21209 * C21435) / 2.0 +
                            C20795 * C21225 * C21343 + C20795 * C21209 * C20800;
    const double gx210001 = (C20904 * C20711 * C21435) / 2.0 +
                            C20795 * C20992 * C20904 + C20795 * C20711 * C20929;
    const double gx201100 = C21202 * C20796 * C20713 -
                            (C20713 * C21343 * C21505) / 2.0 +
                            C21202 * C21343 * C21113;
    const double gx201010 = (C20713 * C20875 * C21435) / 2.0 +
                            C20795 * C20900 * C20713 + C20795 * C20875 * C21113;
    const double gx201001 = (C21235 * C21343 * C21435) / 2.0 +
                            C20795 * C20796 * C21235 + C20795 * C21343 * C21251;
    const double gx021100 = C20977 * C21013 * C20713 -
                            (C20713 * C21406 * C21495) / 2.0 +
                            C20977 * C21406 * C21113;
    const double gx021010 = (C20713 * C21257 * C21428) / 2.0 +
                            (C20713 * 2 * C20716 * C21273) / C20715 +
                            2 * C20716 * C21257 * C21113;
    const double gx021001 = (C21235 * C21406 * C21428) / 2.0 +
                            2 * C20716 * C21013 * C21235 +
                            2 * C20716 * C21406 * C21251;
    const double gx120100 = C21288 * C21013 * C21343 -
                            (C21343 * C21406 * C21489) / 2.0 +
                            C21288 * C21406 * C20800;
    const double gx120010 = (C21343 * C21257 * C21446) / 2.0 +
                            (C21343 * C20762 * C21273) / C20715 +
                            C20762 * C21257 * C20800;
    const double gx120001 = (C20904 * C21406 * C21446) / 2.0 +
                            C20762 * C21013 * C20904 + C20762 * C21406 * C20929;
    const double gx102100 = C21288 * C20796 * C21407 -
                            (C21407 * C21343 * C21489) / 2.0 +
                            C21288 * C21343 * C21133;
    const double gx102010 = (C21407 * C20875 * C21446) / 2.0 +
                            C20762 * C20900 * C21407 + C20762 * C20875 * C21133;
    const double gx102001 = (C21307 * C21343 * C21446) / 2.0 +
                            C20762 * C20796 * C21307 +
                            (C20762 * C21343 * C21323) / C20715;
    const double gx012100 = C20977 * C20992 * C21407 -
                            (C21407 * C20711 * C21495) / 2.0 +
                            C20977 * C20711 * C21133;
    const double gx012010 = (C21407 * C21209 * C21428) / 2.0 +
                            2 * C20716 * C21225 * C21407 +
                            2 * C20716 * C21209 * C21133;
    const double gx012001 = (C21307 * C20711 * C21428) / 2.0 +
                            2 * C20716 * C20992 * C21307 +
                            (2 * C20716 * C20711 * C21323) / C20715;
    const double gx111100 = C21288 * C20992 * C20713 -
                            (C20713 * C20711 * C21489) / 2.0 +
                            C21288 * C20711 * C21113;
    const double gx111010 = (C20713 * C21209 * C21446) / 2.0 +
                            C20762 * C21225 * C20713 + C20762 * C21209 * C21113;
    const double gx111001 = (C21235 * C20711 * C21446) / 2.0 +
                            C20762 * C20992 * C21235 + C20762 * C20711 * C21251;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gx210100 - std::sqrt(5.0 / 8.0) * gx030100);
    gx[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(45. / 8.0) * gx210010 - std::sqrt(5.0 / 8.0) * gx030010);
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(45. / 8.0) * gx210001 - std::sqrt(5.0 / 8.0) * gx030001);
    gx[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gx111100;
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx111010;
    gx[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(15.0) * gx111001;
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gx012100 - (std::sqrt(3.0 / 8.0) * gx210100 +
                                           std::sqrt(3.0 / 8.0) * gx030100));
    gx[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gx012010 - (std::sqrt(3.0 / 8.0) * gx210010 +
                                           std::sqrt(3.0 / 8.0) * gx030010));
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx012001 - (std::sqrt(3.0 / 8.0) * gx210001 +
                                           std::sqrt(3.0 / 8.0) * gx030001));
    gx[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gx003100 - 1.5 * gx201100 - 1.5 * gx021100);
    gx[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (gx003010 - 1.5 * gx201010 - 1.5 * gx021010);
    gx[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (gx003001 - 1.5 * gx201001 - 1.5 * gx021001);
    gx[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gx102100 - (std::sqrt(3.0 / 8.0) * gx120100 +
                                           std::sqrt(3.0 / 8.0) * gx300100));
    gx[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gx102010 - (std::sqrt(3.0 / 8.0) * gx120010 +
                                           std::sqrt(3.0 / 8.0) * gx300010));
    gx[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx102001 - (std::sqrt(3.0 / 8.0) * gx120001 +
                                           std::sqrt(3.0 / 8.0) * gx300001));
    gx[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx201100 - std::sqrt(15.0 / 4.) * gx021100);
    gx[(Ai + 5) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx201010 - std::sqrt(15.0 / 4.) * gx021010);
    gx[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx201001 - std::sqrt(15.0 / 4.) * gx021001);
    gx[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx300100 - std::sqrt(45.0 / 8.0) * gx120100);
    gx[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx300010 - std::sqrt(45.0 / 8.0) * gx120010);
    gx[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx300001 - std::sqrt(45.0 / 8.0) * gx120001);
    const double gy300100 = C20871 * C20740 * C21343 +
                            (C21343 * C20712 * C21416) / 2.0 +
                            C20712 * C20740 * C20800;
    const double gy300010 = C20867 * C20896 * C21343 -
                            (C21343 * C20708 * C21493) / 2.0 +
                            C20708 * C20896 * C20800;
    const double gy300001 = C20867 * C20740 * C20904 +
                            (C20904 * C20708 * C21416) / 2.0 +
                            C20708 * C20740 * C20929;
    const double gy030100 = C20995 * C21007 * C21343 +
                            (C21343 * C20935 * C21503) / 2.0 +
                            C20935 * C21007 * C20800;
    const double gy030010 =
        C20802 * C21058 * C21343 -
        (C21343 * C20705 *
         (((C21496 - C21459) * C20876) / C20715 +
          (3 * C21060 + 6 * ae *
                            ((2 * C20990 - 4 * be * C20989) / C20728 -
                             (C21059 * C20723) / C20715)) /
              C20728)) /
            2.0 +
        C20705 * C21058 * C20800;
    const double gy030001 = C20802 * C21007 * C20904 +
                            (C20904 * C20705 * C21503) / 2.0 +
                            C20705 * C21007 * C20929;
    const double gy003100 = C20995 * C20740 * C21069 +
                            (C21069 * C20935 * C21416) / 2.0 +
                            C20935 * C20740 * C21141;
    const double gy003010 = C20802 * C20896 * C21069 -
                            (C21069 * C20705 * C21493) / 2.0 +
                            C20705 * C20896 * C21141;
    const double gy003001 = C20802 * C20740 * C21147 +
                            (C21147 * C20705 * C21416) / 2.0 +
                            C20705 * C20740 * C21185;
    const double gy210100 = (C21343 * C20897 * C21205) / C20715 +
                            (C21343 * C21189 * C21434) / 2.0 +
                            C21189 * C20897 * C20800;
    const double gy210010 = C20856 * C21220 * C21343 -
                            (C21343 * C20707 * C21486) / 2.0 +
                            C20707 * C21220 * C20800;
    const double gy210001 = C20856 * C20897 * C20904 +
                            (C20904 * C20707 * C21434) / 2.0 +
                            C20707 * C20897 * C20929;
    const double gy201100 = (C20713 * 2 * C20725 * C21205) / C20715 +
                            (C20713 * C21189 * C21416) / 2.0 +
                            C21189 * C20740 * C21113;
    const double gy201010 = C20856 * C20896 * C20713 -
                            (C20713 * C20707 * C21493) / 2.0 +
                            C20707 * C20896 * C21113;
    const double gy201001 = C20856 * C20740 * C21235 +
                            (C21235 * C20707 * C21416) / 2.0 +
                            C20707 * C20740 * C21251;
    const double gy021100 = C20995 * C20989 * C20713 +
                            (C20713 * C20935 * C21441) / 2.0 +
                            C20935 * C20989 * C21113;
    const double gy021010 = C20802 * C21271 * C20713 -
                            (C20713 * C20705 * C21506) / 2.0 +
                            C20705 * C21271 * C21113;
    const double gy021001 = C20802 * C20989 * C21235 +
                            (C21235 * C20705 * C21441) / 2.0 +
                            C20705 * C20989 * C21251;
    const double gy120100 = C21295 * C20989 * C21343 +
                            (C21343 * C21279 * C21441) / 2.0 +
                            C21279 * C20989 * C20800;
    const double gy120010 = C20829 * C21271 * C21343 -
                            (C21343 * C20706 * C21506) / 2.0 +
                            C20706 * C21271 * C20800;
    const double gy120001 = C20829 * C20989 * C20904 +
                            (C20904 * C20706 * C21441) / 2.0 +
                            C20706 * C20989 * C20929;
    const double gy102100 = C21295 * C20740 * C21407 +
                            (C21407 * C21279 * C21416) / 2.0 +
                            C21279 * C20740 * C21133;
    const double gy102010 = C20829 * C20896 * C21407 -
                            (C21407 * C20706 * C21493) / 2.0 +
                            C20706 * C20896 * C21133;
    const double gy102001 = C20829 * C20740 * C21307 +
                            (C21307 * C20706 * C21416) / 2.0 +
                            (C20706 * C20740 * C21323) / C20715;
    const double gy012100 = C20995 * C20897 * C21407 +
                            (C21407 * C20935 * C21434) / 2.0 +
                            C20935 * C20897 * C21133;
    const double gy012010 = C20802 * C21220 * C21407 -
                            (C21407 * C20705 * C21486) / 2.0 +
                            C20705 * C21220 * C21133;
    const double gy012001 = C20802 * C20897 * C21307 +
                            (C21307 * C20705 * C21434) / 2.0 +
                            (C20705 * C20897 * C21323) / C20715;
    const double gy111100 = C21295 * C20897 * C20713 +
                            (C20713 * C21279 * C21434) / 2.0 +
                            C21279 * C20897 * C21113;
    const double gy111010 = C20829 * C21220 * C20713 -
                            (C20713 * C20706 * C21486) / 2.0 +
                            C20706 * C21220 * C21113;
    const double gy111001 = C20829 * C20897 * C21235 +
                            (C21235 * C20706 * C21434) / 2.0 +
                            C20706 * C20897 * C21251;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gy210100 - std::sqrt(5.0 / 8.0) * gy030100);
    gy[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(45. / 8.0) * gy210010 - std::sqrt(5.0 / 8.0) * gy030010);
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(45. / 8.0) * gy210001 - std::sqrt(5.0 / 8.0) * gy030001);
    gy[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gy111100;
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy111010;
    gy[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(15.0) * gy111001;
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gy012100 - (std::sqrt(3.0 / 8.0) * gy210100 +
                                           std::sqrt(3.0 / 8.0) * gy030100));
    gy[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gy012010 - (std::sqrt(3.0 / 8.0) * gy210010 +
                                           std::sqrt(3.0 / 8.0) * gy030010));
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy012001 - (std::sqrt(3.0 / 8.0) * gy210001 +
                                           std::sqrt(3.0 / 8.0) * gy030001));
    gy[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gy003100 - 1.5 * gy201100 - 1.5 * gy021100);
    gy[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (gy003010 - 1.5 * gy201010 - 1.5 * gy021010);
    gy[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (gy003001 - 1.5 * gy201001 - 1.5 * gy021001);
    gy[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gy102100 - (std::sqrt(3.0 / 8.0) * gy120100 +
                                           std::sqrt(3.0 / 8.0) * gy300100));
    gy[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gy102010 - (std::sqrt(3.0 / 8.0) * gy120010 +
                                           std::sqrt(3.0 / 8.0) * gy300010));
    gy[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy102001 - (std::sqrt(3.0 / 8.0) * gy120001 +
                                           std::sqrt(3.0 / 8.0) * gy300001));
    gy[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy201100 - std::sqrt(15.0 / 4.) * gy021100);
    gy[(Ai + 5) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy201010 - std::sqrt(15.0 / 4.) * gy021010);
    gy[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy201001 - std::sqrt(15.0 / 4.) * gy021001);
    gy[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy300100 - std::sqrt(45.0 / 8.0) * gy120100);
    gy[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy300010 - std::sqrt(45.0 / 8.0) * gy120010);
    gy[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy300001 - std::sqrt(45.0 / 8.0) * gy120001);
    const double gz300100 = C20871 * C21343 * C20741 +
                            C20712 * C20796 * C20741 +
                            (C20712 * C21343 * C21510) / 2.0;
    const double gz300010 = C20867 * C20875 * C20741 +
                            C20708 * C20900 * C20741 +
                            (C20708 * C20875 * C21510) / 2.0;
    const double gz300001 = C20867 * C21343 * C20925 +
                            C20708 * C20796 * C20925 -
                            (C20708 * C21343 * C21494) / 2.0;
    const double gz030100 = C20995 * C20933 * C20741 +
                            C20935 * C21021 * C20741 +
                            (C20935 * C20933 * C21427) / 2.0;
    const double gz030010 = C20802 * C21025 * C20741 +
                            C20705 * C21063 * C20741 +
                            (C20705 * C21025 * C21427) / 2.0;
    const double gz030001 = C20802 * C20933 * C20925 +
                            C20705 * C21021 * C20925 -
                            (C20705 * C20933 * C21494) / 2.0;
    const double gz003100 = C20995 * C21343 * C21127 +
                            C20935 * C20796 * C21127 +
                            (C20935 * C21343 * C21504) / 2.0;
    const double gz003010 = C20802 * C20875 * C21127 +
                            C20705 * C20900 * C21127 +
                            (C20705 * C20875 * C21504) / 2.0;
    const double gz003001 =
        C20802 * C21343 * C21180 + C20705 * C20796 * C21180 -
        (C20705 * C21343 *
         (((C21497 - C21461) * C20905) / C20715 +
          (3 * C21182 + 6 * ae *
                            ((2 * C21111 - 4 * be * C21110) / C20728 -
                             (C21181 * C20724) / C20715)) /
              C20728)) /
            2.0;
    const double gz210100 = (2 * C20726 * C20711 * C21205) / C20715 +
                            C21189 * C20992 * C20741 +
                            (C21189 * C20711 * C21427) / 2.0;
    const double gz210010 = C20856 * C21209 * C20741 +
                            C20707 * C21225 * C20741 +
                            (C20707 * C21209 * C21427) / 2.0;
    const double gz210001 = C20856 * C20711 * C20925 +
                            C20707 * C20992 * C20925 -
                            (C20707 * C20711 * C21494) / 2.0;
    const double gz201100 = (C20926 * C21343 * C21205) / C20715 +
                            C21189 * C20796 * C20926 +
                            (C21189 * C21343 * C21438) / 2.0;
    const double gz201010 = C20856 * C20875 * C20926 +
                            C20707 * C20900 * C20926 +
                            (C20707 * C20875 * C21438) / 2.0;
    const double gz201001 = C20856 * C21343 * C21246 +
                            C20707 * C20796 * C21246 -
                            (C20707 * C21343 * C21487) / 2.0;
    const double gz021100 = C20995 * C21406 * C20926 +
                            C20935 * C21013 * C20926 +
                            (C20935 * C21406 * C21438) / 2.0;
    const double gz021010 = C20802 * C21257 * C20926 +
                            (C20926 * C20705 * C21273) / C20715 +
                            (C20705 * C21257 * C21438) / 2.0;
    const double gz021001 = C20802 * C21406 * C21246 +
                            C20705 * C21013 * C21246 -
                            (C20705 * C21406 * C21487) / 2.0;
    const double gz120100 = C21295 * C21406 * C20741 +
                            C21279 * C21013 * C20741 +
                            (C21279 * C21406 * C21427) / 2.0;
    const double gz120010 = C20829 * C21257 * C20741 +
                            (2 * C20726 * C20706 * C21273) / C20715 +
                            (C20706 * C21257 * C21427) / 2.0;
    const double gz120001 = C20829 * C21406 * C20925 +
                            C20706 * C21013 * C20925 -
                            (C20706 * C21406 * C21494) / 2.0;
    const double gz102100 = C21295 * C21343 * C21110 +
                            C21279 * C20796 * C21110 +
                            (C21279 * C21343 * C21447) / 2.0;
    const double gz102010 = C20829 * C20875 * C21110 +
                            C20706 * C20900 * C21110 +
                            (C20706 * C20875 * C21447) / 2.0;
    const double gz102001 = C20829 * C21343 * C21321 +
                            C20706 * C20796 * C21321 -
                            (C20706 * C21343 * C21507) / 2.0;
    const double gz012100 = C20995 * C20711 * C21110 +
                            C20935 * C20992 * C21110 +
                            (C20935 * C20711 * C21447) / 2.0;
    const double gz012010 = C20802 * C21209 * C21110 +
                            C20705 * C21225 * C21110 +
                            (C20705 * C21209 * C21447) / 2.0;
    const double gz012001 = C20802 * C20711 * C21321 +
                            C20705 * C20992 * C21321 -
                            (C20705 * C20711 * C21507) / 2.0;
    const double gz111100 = C21295 * C20711 * C20926 +
                            C21279 * C20992 * C20926 +
                            (C21279 * C20711 * C21438) / 2.0;
    const double gz111010 = C20829 * C21209 * C20926 +
                            C20706 * C21225 * C20926 +
                            (C20706 * C21209 * C21438) / 2.0;
    const double gz111001 = C20829 * C20711 * C21246 +
                            C20706 * C20992 * C21246 -
                            (C20706 * C20711 * C21487) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gz210100 - std::sqrt(5.0 / 8.0) * gz030100);
    gz[(Ai + 0) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(45. / 8.0) * gz210010 - std::sqrt(5.0 / 8.0) * gz030010);
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(45. / 8.0) * gz210001 - std::sqrt(5.0 / 8.0) * gz030001);
    gz[(Ai + 1) * matrix_size + Bi + 0] += cc * std::sqrt(15.0) * gz111100;
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz111010;
    gz[(Ai + 1) * matrix_size + Bi + 2] += cc * std::sqrt(15.0) * gz111001;
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gz012100 - (std::sqrt(3.0 / 8.0) * gz210100 +
                                           std::sqrt(3.0 / 8.0) * gz030100));
    gz[(Ai + 2) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gz012010 - (std::sqrt(3.0 / 8.0) * gz210010 +
                                           std::sqrt(3.0 / 8.0) * gz030010));
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz012001 - (std::sqrt(3.0 / 8.0) * gz210001 +
                                           std::sqrt(3.0 / 8.0) * gz030001));
    gz[(Ai + 3) * matrix_size + Bi + 0] +=
        cc * (gz003100 - 1.5 * gz201100 - 1.5 * gz021100);
    gz[(Ai + 3) * matrix_size + Bi + 1] +=
        cc * (gz003010 - 1.5 * gz201010 - 1.5 * gz021010);
    gz[(Ai + 3) * matrix_size + Bi + 2] +=
        cc * (gz003001 - 1.5 * gz201001 - 1.5 * gz021001);
    gz[(Ai + 4) * matrix_size + Bi + 0] +=
        cc * (std::sqrt(6.0) * gz102100 - (std::sqrt(3.0 / 8.0) * gz120100 +
                                           std::sqrt(3.0 / 8.0) * gz300100));
    gz[(Ai + 4) * matrix_size + Bi + 1] +=
        cc * (std::sqrt(6.0) * gz102010 - (std::sqrt(3.0 / 8.0) * gz120010 +
                                           std::sqrt(3.0 / 8.0) * gz300010));
    gz[(Ai + 4) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz102001 - (std::sqrt(3.0 / 8.0) * gz120001 +
                                           std::sqrt(3.0 / 8.0) * gz300001));
    gz[(Ai + 5) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz201100 - std::sqrt(15.0 / 4.) * gz021100);
    gz[(Ai + 5) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz201010 - std::sqrt(15.0 / 4.) * gz021010);
    gz[(Ai + 5) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz201001 - std::sqrt(15.0 / 4.) * gz021001);
    gz[(Ai + 6) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz300100 - std::sqrt(45.0 / 8.0) * gz120100);
    gz[(Ai + 6) * matrix_size + Bi + 1] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz300010 - std::sqrt(45.0 / 8.0) * gz120010);
    gz[(Ai + 6) * matrix_size + Bi + 2] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz300001 - std::sqrt(45.0 / 8.0) * gz120001);
}
