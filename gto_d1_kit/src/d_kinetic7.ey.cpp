/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "gto_d1_kit/gto_d1.hpp"
#include <cmath>

namespace {
    static const double Pi = M_PI;
}

void kinetic_gradient_13(double ae,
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
    const double C4355 = ae + be;
    const double C4357 = Pi / C4355;
    const double C4358 = std::sqrt(C4357);
    const double C4363 = be * xAB;
    const double C4362 = ae * xAB;
    const double C4361 = 2. * C4355;
    const double C4364 = C4358 * C4363;
    const double C4371 = std::pow(C4355, 2);
    const double C4370 = C4362 * C4364;
    const double C4369 = C4358 / C4361;
    const double C4372 = C4370 / C4371;
    const double C4373 = C4369 - C4372;
    const double C4376 = ae * yAB;
    const double C4380 = ae * zAB;
    const double C4386 = be * yAB;
    const double C4387 = C4358 * C4386;
    const double C4388 = C4376 * C4387;
    const double C4389 = C4388 / C4371;
    const double C4390 = C4369 - C4389;
    const double C4394 = be * zAB;
    const double C4395 = C4358 * C4394;
    const double C4396 = C4380 * C4395;
    const double C4397 = C4396 / C4371;
    const double C4398 = C4369 - C4397;
    const double C4416 = C4395 / C4355;
    const double C4415 = C4398 * C4380;
    const double C4414 = C4387 / C4355;
    const double C4413 = C4390 * C4376;
    const double C4412 = C4358 * C4380;
    const double C4411 = std::pow(C4380, 2);
    const double C4410 = 2. * C4371;
    const double C4409 = C4358 * C4376;
    const double C4408 = std::pow(C4376, 2);
    const double C4407 = std::pow(C4362, 2);
    const double C4406 = C4364 / C4355;
    const double C4405 = C4358 * C4362;
    const double C4404 = std::pow(C4355, 2);
    const double C4403 = ae * xAB;
    const double C4402 = be * xAB;
    const double C4424 = C4415 / C4355;
    const double C4423 = C4413 / C4355;
    const double C4422 = C4412 / C4355;
    const double C4421 = C4358 * C4411;
    const double C4420 = C4409 / C4355;
    const double C4419 = C4358 * C4408;
    const double C4418 = C4358 * C4407;
    const double C4417 = C4405 / C4355;
    const double C4430 = C4422 - C4416;
    const double C4429 = C4420 - C4414;
    const double C4428 = C4421 / C4371;
    const double C4427 = C4419 / C4371;
    const double C4426 = C4418 / C4371;
    const double C4425 = C4417 - C4406;
    const double C4436 = C4430 / C4361;
    const double C4435 = C4429 / C4361;
    const double C4434 = C4428 + C4369;
    const double C4433 = C4427 + C4369;
    const double C4432 = C4426 + C4369;
    const double C4431 = C4425 / C4361;
    const double C4438 = C4424 + C4436;
    const double C4437 = C4423 + C4435;
    const double C3666 = std::sqrt(Pi / (ae + be));
    const double C3667 = -(std::sqrt(Pi / C4355) * C4402) / C4355;
    const double C3668 = C4358 / (2. * C4355) - (C4403 * C4358 * C4402) / C4404;
    const double C3669 = (C4358 * C4403) / C4355;
    const double C3670 =
        ((C4358 / C4361 - (C4362 * C4364) / C4404) * C4362) / C4355 + C4431;
    const double C3673 = -(C4358 * be * yAB) / C4355;
    const double C3674 = (((C4373 * C4362) / C4355 + C4431) * C4362) / C4355 +
                         (C4432 + 2 * C4373) / C4361;
    const double C3675 = -(C4358 * be * zAB) / C4355;
    const double C3882 = (C4433 * C4376) / C4355 + (2. * C4409) / C4410;
    const double C3980 = (C4434 * C4380) / C4355 + (2. * C4412) / C4410;
    const double C4092 = (C4432 * C4362) / C4355 + (2. * C4405) / C4410;
    const double C4125 = (C4437 * C4376) / C4355 + (C4433 + 2 * C4390) / C4361;
    const double C4247 = (C4438 * C4380) / C4355 + (C4434 + 2 * C4398) / C4361;
    const double C3689 = ae * C3675;
    const double C3688 = ae * C3673;
    const double C3687 = be * zAB;
    const double C3686 = be * yAB;
    const double C3685 = std::pow(ae, 2);
    const double C3684 = ae * C3670;
    const double C3683 = ae * C3669;
    const double C3682 = ae * C3668;
    const double C3681 = ae * C3666;
    const double C3680 = ae * xAB;
    const double C3679 = be * xAB;
    const double C3678 = ae * C3667;
    const double C3677 = ae + be;
    const double C3676 = be * C3666;
    const double C3707 = 2 * C3689;
    const double C3706 = 2 * C3688;
    const double C3705 = std::pow(C3680, 2);
    const double C3704 = C3679 / C3677;
    const double C3703 = std::pow(C3677, 2);
    const double C3702 = C3687 / C3677;
    const double C3701 = Pi / C3677;
    const double C3700 = C3686 / C3677;
    const double C3699 = 2 * C3684;
    const double C3698 = 2 * C3683;
    const double C3697 = 2 * C3678;
    const double C3696 = 2 * C3682;
    const double C3695 = 2. * C3681;
    const double C3694 = C3678 * C3680;
    const double C3693 = 4. * C3678;
    const double C3692 = C3678 * C3679;
    const double C3691 = 2. * C3677;
    const double C3690 = 2 * C3676;
    const double C3720 = std::pow(C3704, 2);
    const double C3719 = std::pow(C3702, 2);
    const double C3718 = ae * C3697;
    const double C3717 = be * C3697;
    const double C3716 = std::sqrt(C3701);
    const double C3715 = 1 / C3691;
    const double C3714 = std::pow(C3700, 2);
    const double C3713 = C3697 + C3698;
    const double C3712 = C3695 / C3691;
    const double C3711 = 2 * C3694;
    const double C3710 = C3693 / C3691;
    const double C3709 = 2 * C3692;
    const double C3708 = -C3690;
    const double C3733 = C3716 * C3705;
    const double C3732 = C3716 * C3680;
    const double C3731 = C3716 / C3691;
    const double C3730 = C3720 + C3715;
    const double C3729 = C3716 * C3679;
    const double C3728 = C3719 + C3715;
    const double C3727 = 4. * C3718;
    const double C3726 = 4 * C3717;
    const double C3725 = C3714 + C3715;
    const double C3724 = C3713 / C3691;
    const double C3723 = C3711 / C3677;
    const double C3722 = C3709 / C3677;
    const double C3721 = C3708 / C3691;
    const double C3746 = C3733 / C3703;
    const double C3745 = C3729 / C3677;
    const double C3744 = C3732 / C3677;
    const double C3743 = be * C3732;
    const double C3742 = C3680 * C3729;
    const double C3741 = C3685 * C3730;
    const double C3740 = ae * C3729;
    const double C3739 = C3685 * C3728;
    const double C3738 = C3727 / C3691;
    const double C3737 = -C3726;
    const double C3736 = C3685 * C3725;
    const double C3735 = C3723 + C3712;
    const double C3734 = C3721 - C3722;
    const double C3759 = C3746 + C3731;
    const double C3758 = C3744 - C3745;
    const double C3757 = 2 * C3743;
    const double C3756 = C3742 / C3703;
    const double C3755 = 2 * C3741;
    const double C3754 = -2 * C3740;
    const double C3753 = 2 * C3739;
    const double C3752 = C3737 / C3691;
    const double C3751 = ae * C3734;
    const double C3750 = 2 * C3736;
    const double C3749 = C3735 * C3680;
    const double C3748 = C3735 + C3734;
    const double C3747 = C3734 * C3680;
    const double C3774 = be * C3759;
    const double C3773 = C3758 / C3691;
    const double C3772 = ae * C3757;
    const double C3771 = C3731 - C3756;
    const double C3770 = ae - C3755;
    const double C3769 = be * C3754;
    const double C3768 = ae - C3753;
    const double C3767 = C3751 * C3680;
    const double C3766 = 6. * C3751;
    const double C3765 = C3751 * C3679;
    const double C3764 = 2 * C3751;
    const double C3763 = ae - C3750;
    const double C3762 = C3749 / C3677;
    const double C3761 = C3748 + C3696;
    const double C3760 = C3747 / C3677;
    const double C3791 = 2 * C3771;
    const double C3790 = 2 * C3774;
    const double C3789 = C3771 * C3680;
    const double C3788 = C3772 / C3703;
    const double C3787 = be * C3771;
    const double C3786 = C3770 * C3716;
    const double C3785 = C3769 / C3703;
    const double C3784 = C3768 * C3716;
    const double C3783 = 2 * C3767;
    const double C3782 = C3766 / C3691;
    const double C3781 = ae * C3764;
    const double C3780 = 2 * C3765;
    const double C3779 = be * C3764;
    const double C3778 = C3763 * C3716;
    const double C3777 = C3762 + C3724;
    const double C3776 = C3761 / C3691;
    const double C3775 = C3760 + C3710;
    const double C3804 = C3759 + C3791;
    const double C3803 = C3790 - C3716;
    const double C3802 = C3789 / C3677;
    const double C3801 = C3786 * C3680;
    const double C3800 = C3787 * ae;
    const double C3799 = C3786 / C3691;
    const double C3798 = C3786 * C3679;
    const double C3797 = C3783 / C3677;
    const double C3796 = 6. * C3781;
    const double C3795 = C3780 / C3677;
    const double C3794 = 6 * C3779;
    const double C3793 = 2 * C3775;
    const double C3792 = C3775 * C3680;
    const double C3816 = C3804 / C3691;
    const double C3815 = C3803 * ae;
    const double C3814 = C3802 + C3773;
    const double C3813 = C3801 / C3677;
    const double C3812 = 2 * C3800;
    const double C3811 = C3798 / C3677;
    const double C3810 = C3797 + C3738;
    const double C3809 = C3796 / C3691;
    const double C3808 = C3752 - C3795;
    const double C3807 = -C3794;
    const double C3806 = C3777 + C3793;
    const double C3805 = C3792 / C3677;
    const double C3827 = C3814 * C3680;
    const double C3826 = C3815 / C3677;
    const double C3825 = be * C3814;
    const double C3824 = C3813 + C3788;
    const double C3823 = C3812 / C3677;
    const double C3822 = C3785 - C3811;
    const double C3821 = C3808 * C3680;
    const double C3820 = ae * C3808;
    const double C3819 = C3807 / C3691;
    const double C3818 = C3806 + C3699;
    const double C3817 = C3805 + C3776;
    const double C3838 = C3827 / C3677;
    const double C3837 = C3824 * C3680;
    const double C3836 = 2 * C3825;
    const double C3835 = C3824 + C3822;
    const double C3834 = C3822 * C3680;
    const double C3833 = C3821 / C3677;
    const double C3832 = C3820 * C3680;
    const double C3831 = 8. * C3820;
    const double C3830 = C3820 * C3679;
    const double C3829 = C3818 / C3691;
    const double C3828 = C3817 * C3680;
    const double C3848 = C3838 + C3816;
    const double C3847 = C3837 / C3677;
    const double C3846 = C3836 + C3745;
    const double C3845 = C3835 / C3691;
    const double C3844 = C3834 / C3677;
    const double C3843 = C3833 + C3782;
    const double C3842 = 2 * C3832;
    const double C3841 = C3831 / C3691;
    const double C3840 = 2 * C3830;
    const double C3839 = C3828 / C3677;
    const double C3855 = be * C3848;
    const double C3854 = C3847 + C3799;
    const double C3853 = C3846 * ae;
    const double C3852 = C3844 + C3799;
    const double C3851 = C3842 / C3677;
    const double C3850 = C3840 / C3677;
    const double C3849 = C3839 + C3829;
    const double C3861 = 2 * C3855;
    const double C3860 = C3854 + C3826;
    const double C3859 = C3853 / C3677;
    const double C3858 = C3852 + C3823;
    const double C3857 = C3851 + C3809;
    const double C3856 = C3819 - C3850;
    const double C3865 = C3861 - C3791;
    const double C3864 = 2 * C3858;
    const double C3863 = C3858 * C3680;
    const double C3862 = C3856 * C3680;
    const double C3869 = C3865 * ae;
    const double C3868 = C3860 + C3864;
    const double C3867 = C3863 / C3677;
    const double C3866 = C3862 / C3677;
    const double C3873 = C3869 / C3677;
    const double C3872 = C3868 / C3691;
    const double C3871 = C3867 + C3845;
    const double C3870 = C3866 + C3841;
    const double C3874 = C3871 + C3859;
    const double C3875 = C3874 * C3680;
    const double C3876 = C3875 / C3677;
    const double C3877 = C3876 + C3872;
    const double C3878 = C3877 + C3873;
    const double C3894 = ae * C3706;
    const double C3893 = C3688 * C3686;
    const double C3892 = be * C4358;
    const double C3891 = be * C3706;
    const double C3890 = ae * C4433;
    const double C3889 = ae * C4420;
    const double C3888 = ae * C4358;
    const double C3887 = 2. * C3703;
    const double C3886 = C3778 / C3691;
    const double C3885 = ae * yAB;
    const double C3905 = 4. * C3894;
    const double C3904 = 2 * C3893;
    const double C3903 = 2 * C3892;
    const double C3902 = 4 * C3891;
    const double C3901 = 2 * C3890;
    const double C3900 = 2 * C3889;
    const double C3899 = 2. * C3888;
    const double C3898 = C3688 * C3885;
    const double C3897 = std::pow(C3885, 2);
    const double C3896 = C3716 * C3885;
    const double C3895 = C3778 * C3885;
    const double C3916 = C3905 / C3691;
    const double C3915 = C3904 / C3677;
    const double C3914 = -C3903;
    const double C3913 = -C3902;
    const double C3912 = C3706 + C3900;
    const double C3911 = C3899 / C3691;
    const double C3910 = 2 * C3898;
    const double C3909 = 2. * C3896;
    const double C3908 = C3716 * C3897;
    const double C3907 = be * C3896;
    const double C3906 = C3895 / C3677;
    const double C3924 = C3914 / C3691;
    const double C3923 = C3913 / C3691;
    const double C3922 = C3912 / C3691;
    const double C3921 = C3910 / C3677;
    const double C3920 = C3909 / C3677;
    const double C3919 = C3909 / C3887;
    const double C3918 = C3908 / C3703;
    const double C3917 = 2 * C3907;
    const double C3928 = C3924 - C3915;
    const double C3927 = C3921 + C3911;
    const double C3926 = C3918 + C3731;
    const double C3925 = ae * C3917;
    const double C3934 = ae * C3928;
    const double C3933 = 2 * C3927;
    const double C3932 = C3927 * C3885;
    const double C3931 = C3926 * C3885;
    const double C3930 = be * C3926;
    const double C3929 = C3925 / C3703;
    const double C3942 = C3934 * C3885;
    const double C3941 = 2 * C3934;
    const double C3940 = C3934 * C3686;
    const double C3939 = C3933 + C3901;
    const double C3938 = C3932 / C3677;
    const double C3937 = C3931 / C3677;
    const double C3936 = 2 * C3930;
    const double C3935 = C3906 + C3929;
    const double C3950 = 2 * C3942;
    const double C3949 = ae * C3941;
    const double C3948 = 2 * C3940;
    const double C3947 = C3939 / C3691;
    const double C3946 = C3938 + C3922;
    const double C3945 = C3937 + C3919;
    const double C3944 = C3936 - C3716;
    const double C3943 = C3935 * C3885;
    const double C3957 = C3950 / C3677;
    const double C3956 = 6. * C3949;
    const double C3955 = C3948 / C3677;
    const double C3954 = C3946 * C3885;
    const double C3953 = be * C3945;
    const double C3952 = C3944 * ae;
    const double C3951 = C3943 / C3677;
    const double C3964 = C3957 + C3916;
    const double C3963 = C3956 / C3691;
    const double C3962 = C3923 - C3955;
    const double C3961 = C3954 / C3677;
    const double C3960 = 2 * C3953;
    const double C3959 = C3952 / C3677;
    const double C3958 = C3951 + C3886;
    const double C3968 = ae * C3962;
    const double C3967 = C3961 + C3947;
    const double C3966 = C3960 - C3920;
    const double C3965 = C3958 + C3959;
    const double C3971 = C3968 * C3885;
    const double C3970 = C3966 * ae;
    const double C3969 = C3965 * C3885;
    const double C3973 = 2 * C3971;
    const double C3972 = C3969 + C3935;
    const double C3975 = C3973 / C3677;
    const double C3974 = C3972 + C3970;
    const double C3976 = C3975 + C3963;
    const double C3991 = ae * C3707;
    const double C3990 = C3689 * C3687;
    const double C3989 = be * C4358;
    const double C3988 = be * C3707;
    const double C3987 = ae * C4434;
    const double C3986 = ae * C4422;
    const double C3985 = ae * C4358;
    const double C3984 = C3784 / C3691;
    const double C3983 = ae * zAB;
    const double C4002 = 4. * C3991;
    const double C4001 = 2 * C3990;
    const double C4000 = 2 * C3989;
    const double C3999 = 4 * C3988;
    const double C3998 = 2 * C3987;
    const double C3997 = 2 * C3986;
    const double C3996 = 2. * C3985;
    const double C3995 = C3689 * C3983;
    const double C3994 = std::pow(C3983, 2);
    const double C3993 = C3716 * C3983;
    const double C3992 = C3784 * C3983;
    const double C4013 = C4002 / C3691;
    const double C4012 = C4001 / C3677;
    const double C4011 = -C4000;
    const double C4010 = -C3999;
    const double C4009 = C3707 + C3997;
    const double C4008 = C3996 / C3691;
    const double C4007 = 2 * C3995;
    const double C4006 = 2. * C3993;
    const double C4005 = C3716 * C3994;
    const double C4004 = be * C3993;
    const double C4003 = C3992 / C3677;
    const double C4021 = C4011 / C3691;
    const double C4020 = C4010 / C3691;
    const double C4019 = C4009 / C3691;
    const double C4018 = C4007 / C3677;
    const double C4017 = C4006 / C3677;
    const double C4016 = C4006 / C3887;
    const double C4015 = C4005 / C3703;
    const double C4014 = 2 * C4004;
    const double C4025 = C4021 - C4012;
    const double C4024 = C4018 + C4008;
    const double C4023 = C4015 + C3731;
    const double C4022 = ae * C4014;
    const double C4031 = ae * C4025;
    const double C4030 = 2 * C4024;
    const double C4029 = C4024 * C3983;
    const double C4028 = C4023 * C3983;
    const double C4027 = be * C4023;
    const double C4026 = C4022 / C3703;
    const double C4039 = C4031 * C3983;
    const double C4038 = 2 * C4031;
    const double C4037 = C4031 * C3687;
    const double C4036 = C4030 + C3998;
    const double C4035 = C4029 / C3677;
    const double C4034 = C4028 / C3677;
    const double C4033 = 2 * C4027;
    const double C4032 = C4003 + C4026;
    const double C4047 = 2 * C4039;
    const double C4046 = ae * C4038;
    const double C4045 = 2 * C4037;
    const double C4044 = C4036 / C3691;
    const double C4043 = C4035 + C4019;
    const double C4042 = C4034 + C4016;
    const double C4041 = C4033 - C3716;
    const double C4040 = C4032 * C3983;
    const double C4054 = C4047 / C3677;
    const double C4053 = 6. * C4046;
    const double C4052 = C4045 / C3677;
    const double C4051 = C4043 * C3983;
    const double C4050 = be * C4042;
    const double C4049 = C4041 * ae;
    const double C4048 = C4040 / C3677;
    const double C4061 = C4054 + C4013;
    const double C4060 = C4053 / C3691;
    const double C4059 = C4020 - C4052;
    const double C4058 = C4051 / C3677;
    const double C4057 = 2 * C4050;
    const double C4056 = C4049 / C3677;
    const double C4055 = C4048 + C3984;
    const double C4065 = ae * C4059;
    const double C4064 = C4058 + C4044;
    const double C4063 = C4057 - C4017;
    const double C4062 = C4055 + C4056;
    const double C4068 = C4065 * C3983;
    const double C4067 = C4063 * ae;
    const double C4066 = C4062 * C3983;
    const double C4070 = 2 * C4068;
    const double C4069 = C4066 + C4032;
    const double C4072 = C4070 / C3677;
    const double C4071 = C4069 + C4067;
    const double C4073 = C4072 + C4060;
    const double C4100 = 2. * C3732;
    const double C4099 = C3759 * C3680;
    const double C4098 = C3860 * C3680;
    const double C4097 = C3778 * C3686;
    const double C4096 = C3716 * C3686;
    const double C4095 = ae * C4432;
    const double C4094 = 2 * C3735;
    const double C4093 = C3777 * C3680;
    const double C4108 = C4100 / C3677;
    const double C4107 = C4100 / C3887;
    const double C4106 = C4099 / C3677;
    const double C4105 = C4098 + C3824;
    const double C4104 = C4097 / C3677;
    const double C4103 = ae * C4096;
    const double C4102 = 2 * C4095;
    const double C4101 = C4093 / C3677;
    const double C4111 = C4106 + C4107;
    const double C4110 = -2 * C4103;
    const double C4109 = C4094 + C4102;
    const double C4114 = be * C4111;
    const double C4113 = be * C4110;
    const double C4112 = C4109 / C3691;
    const double C4117 = 2 * C4114;
    const double C4116 = C4113 / C3703;
    const double C4115 = C4101 + C4112;
    const double C4119 = C4117 - C4108;
    const double C4118 = C4116 - C4104;
    const double C4120 = C4119 * ae;
    const double C4121 = C4105 + C4120;
    const double C4142 = 6. * C3934;
    const double C4141 = C3962 * C3885;
    const double C4140 = 8. * C3968;
    const double C4139 = C3968 * C3686;
    const double C4138 = be * C3941;
    const double C4137 = ae * C4437;
    const double C4136 = ae * C4390;
    const double C4135 = C3927 + C3928;
    const double C4134 = 4. * C3688;
    const double C4133 = C3928 * C3885;
    const double C4132 = C4096 / C3677;
    const double C4131 = C3896 / C3677;
    const double C4130 = C3935 + C4118;
    const double C4129 = C3885 * C4096;
    const double C4128 = C4118 * C3885;
    const double C4155 = C4142 / C3691;
    const double C4154 = C4141 / C3677;
    const double C4153 = C4140 / C3691;
    const double C4152 = 2 * C4139;
    const double C4151 = 6 * C4138;
    const double C4150 = 2 * C4137;
    const double C4149 = 2 * C4136;
    const double C4148 = C4134 / C3691;
    const double C4147 = C4133 / C3677;
    const double C4146 = C4131 - C4132;
    const double C4145 = C4130 / C3691;
    const double C4144 = C4129 / C3703;
    const double C4143 = C4128 / C3677;
    const double C4163 = C4154 + C4155;
    const double C4162 = C4152 / C3677;
    const double C4161 = -C4151;
    const double C4160 = C4135 + C4149;
    const double C4159 = C4147 + C4148;
    const double C4158 = C4146 / C3691;
    const double C4157 = C3731 - C4144;
    const double C4156 = C4143 + C3886;
    const double C4170 = C4161 / C3691;
    const double C4169 = 2 * C4159;
    const double C4168 = C4160 / C3691;
    const double C4167 = C4159 * C3885;
    const double C4166 = 2 * C4157;
    const double C4165 = C4157 * C3885;
    const double C4164 = be * C4157;
    const double C4176 = C4170 - C4162;
    const double C4175 = C3946 + C4169;
    const double C4174 = C4167 / C3677;
    const double C4173 = C3926 + C4166;
    const double C4172 = C4165 / C3677;
    const double C4171 = C4164 * ae;
    const double C4182 = C4176 * C3885;
    const double C4181 = C4175 + C4150;
    const double C4180 = C4174 + C4168;
    const double C4179 = C4173 / C3691;
    const double C4178 = C4172 + C4158;
    const double C4177 = 2 * C4171;
    const double C4188 = C4182 / C3677;
    const double C4187 = C4181 / C3691;
    const double C4186 = C4180 * C3885;
    const double C4185 = C4178 * C3885;
    const double C4184 = be * C4178;
    const double C4183 = C4177 / C3677;
    const double C4193 = C4188 + C4153;
    const double C4192 = C4186 / C3677;
    const double C4191 = C4185 / C3677;
    const double C4190 = 2 * C4184;
    const double C4189 = C4156 + C4183;
    const double C4198 = C4192 + C4187;
    const double C4197 = C4191 + C4179;
    const double C4196 = 2 * C4189;
    const double C4195 = C4190 + C4132;
    const double C4194 = C4189 * C3885;
    const double C4202 = be * C4197;
    const double C4201 = C3965 + C4196;
    const double C4200 = C4195 * ae;
    const double C4199 = C4194 / C3677;
    const double C4206 = 2 * C4202;
    const double C4205 = C4201 / C3691;
    const double C4204 = C4200 / C3677;
    const double C4203 = C4199 + C4145;
    const double C4208 = C4206 - C4166;
    const double C4207 = C4203 + C4204;
    const double C4210 = C4208 * ae;
    const double C4209 = C4207 * C3885;
    const double C4212 = C4210 / C3677;
    const double C4211 = C4209 / C3677;
    const double C4213 = C4211 + C4205;
    const double C4214 = C4213 + C4212;
    const double C4235 = C3784 * C3687;
    const double C4234 = C3716 * C3687;
    const double C4237 = C4235 / C3677;
    const double C4236 = ae * C4234;
    const double C4238 = -2 * C4236;
    const double C4239 = be * C4238;
    const double C4240 = C4239 / C3703;
    const double C4241 = C4240 - C4237;
    const double C4264 = 6. * C4031;
    const double C4263 = C4059 * C3983;
    const double C4262 = 8. * C4065;
    const double C4261 = C4065 * C3687;
    const double C4260 = be * C4038;
    const double C4259 = ae * C4438;
    const double C4258 = ae * C4398;
    const double C4257 = C4024 + C4025;
    const double C4256 = 4. * C3689;
    const double C4255 = C4025 * C3983;
    const double C4254 = C4234 / C3677;
    const double C4253 = C3993 / C3677;
    const double C4252 = C4032 + C4241;
    const double C4251 = C3983 * C4234;
    const double C4250 = C4241 * C3983;
    const double C4277 = C4264 / C3691;
    const double C4276 = C4263 / C3677;
    const double C4275 = C4262 / C3691;
    const double C4274 = 2 * C4261;
    const double C4273 = 6 * C4260;
    const double C4272 = 2 * C4259;
    const double C4271 = 2 * C4258;
    const double C4270 = C4256 / C3691;
    const double C4269 = C4255 / C3677;
    const double C4268 = C4253 - C4254;
    const double C4267 = C4252 / C3691;
    const double C4266 = C4251 / C3703;
    const double C4265 = C4250 / C3677;
    const double C4285 = C4276 + C4277;
    const double C4284 = C4274 / C3677;
    const double C4283 = -C4273;
    const double C4282 = C4257 + C4271;
    const double C4281 = C4269 + C4270;
    const double C4280 = C4268 / C3691;
    const double C4279 = C3731 - C4266;
    const double C4278 = C4265 + C3984;
    const double C4292 = C4283 / C3691;
    const double C4291 = 2 * C4281;
    const double C4290 = C4282 / C3691;
    const double C4289 = C4281 * C3983;
    const double C4288 = 2 * C4279;
    const double C4287 = C4279 * C3983;
    const double C4286 = be * C4279;
    const double C4298 = C4292 - C4284;
    const double C4297 = C4043 + C4291;
    const double C4296 = C4289 / C3677;
    const double C4295 = C4023 + C4288;
    const double C4294 = C4287 / C3677;
    const double C4293 = C4286 * ae;
    const double C4304 = C4298 * C3983;
    const double C4303 = C4297 + C4272;
    const double C4302 = C4296 + C4290;
    const double C4301 = C4295 / C3691;
    const double C4300 = C4294 + C4280;
    const double C4299 = 2 * C4293;
    const double C4310 = C4304 / C3677;
    const double C4309 = C4303 / C3691;
    const double C4308 = C4302 * C3983;
    const double C4307 = C4300 * C3983;
    const double C4306 = be * C4300;
    const double C4305 = C4299 / C3677;
    const double C4315 = C4310 + C4275;
    const double C4314 = C4308 / C3677;
    const double C4313 = C4307 / C3677;
    const double C4312 = 2 * C4306;
    const double C4311 = C4278 + C4305;
    const double C4320 = C4314 + C4309;
    const double C4319 = C4313 + C4301;
    const double C4318 = 2 * C4311;
    const double C4317 = C4312 + C4254;
    const double C4316 = C4311 * C3983;
    const double C4324 = be * C4319;
    const double C4323 = C4062 + C4318;
    const double C4322 = C4317 * ae;
    const double C4321 = C4316 / C3677;
    const double C4328 = 2 * C4324;
    const double C4327 = C4323 / C3691;
    const double C4326 = C4322 / C3677;
    const double C4325 = C4321 + C4267;
    const double C4330 = C4328 - C4288;
    const double C4329 = C4325 + C4326;
    const double C4332 = C4330 * ae;
    const double C4331 = C4329 * C3983;
    const double C4334 = C4332 / C3677;
    const double C4333 = C4331 / C3677;
    const double C4335 = C4333 + C4327;
    const double C4336 = C4335 + C4334;
    const double C4476 = ae * C4285;
    const double C4475 = C4073 + C4298;
    const double C4474 = C4315 * C3983;
    const double C4473 = C4284 - C4292;
    const double C4472 = ae * C4163;
    const double C4471 = C3976 + C4176;
    const double C4470 = C4193 * C3885;
    const double C4469 = -2 * C3820;
    const double C4468 = C4162 - C4170;
    const double C4467 = ae * C3735;
    const double C4466 = C3810 * C3680;
    const double C4465 = 2 * C3857;
    const double C4464 = -2 * C4065;
    const double C4463 = ae * C4024;
    const double C4462 = C4061 * C3983;
    const double C4461 = 2 * C4073;
    const double C4460 = ae * C4061;
    const double C4459 = 2 * C4065;
    const double C4458 = C4073 * C3983;
    const double C4457 = ae * C3927;
    const double C4456 = C3964 * C3885;
    const double C4455 = 2 * C3976;
    const double C4454 = ae * C3964;
    const double C4453 = 2 * C3968;
    const double C4452 = C3976 * C3885;
    const double C4451 = C3850 - C3819;
    const double C4450 = C3924 - C4012;
    const double C4449 = -2 * C3968;
    const double C4448 = ae * C3810;
    const double C4447 = 2 * C3820;
    const double C4446 = C3857 * C3680;
    const double C4445 = ae * C3843;
    const double C4444 = C3857 + C3856;
    const double C4443 = C3870 * C3680;
    const double C4495 = 6 * C4476;
    const double C4494 = C4474 / C3677;
    const double C4493 = 6 * C4472;
    const double C4492 = C4470 / C3677;
    const double C4491 = 4 * C4467;
    const double C4490 = C4466 / C3677;
    const double C4489 = 4 * C4463;
    const double C4488 = C4462 / C3677;
    const double C4487 = 6 * C4460;
    const double C4486 = C4458 / C3677;
    const double C4485 = 4 * C4457;
    const double C4484 = C4456 / C3677;
    const double C4483 = 6 * C4454;
    const double C4482 = C4452 / C3677;
    const double C4481 = ae * C4450;
    const double C4480 = 6 * C4448;
    const double C4479 = C4446 / C3677;
    const double C4478 = 6 * C4445;
    const double C4477 = C4443 / C3677;
    const double C4505 = C4475 + C4495;
    const double C4504 = C4471 + C4493;
    const double C4503 = C3764 + C4491;
    const double C4502 = C4038 + C4489;
    const double C4501 = C4459 + C4487;
    const double C4500 = C3941 + C4485;
    const double C4499 = C4453 + C4483;
    const double C4498 = C4481 * C3687;
    const double C4497 = C4447 + C4480;
    const double C4496 = C4444 + C4478;
    const double C4515 = C4505 / C3691;
    const double C4514 = C4504 / C3691;
    const double C4513 = C4503 / C3691;
    const double C4512 = C4502 / C3691;
    const double C4511 = C4501 / C3691;
    const double C4510 = C4500 / C3691;
    const double C4509 = C4499 / C3691;
    const double C4508 = 2 * C4498;
    const double C4507 = C4497 / C3691;
    const double C4506 = C4496 / C3691;
    const double C4525 = C4494 + C4515;
    const double C4524 = C4492 + C4514;
    const double C4523 = C4490 + C4513;
    const double C4522 = C4488 + C4512;
    const double C4521 = C4486 + C4511;
    const double C4520 = C4484 + C4510;
    const double C4519 = C4482 + C4509;
    const double C4518 = C4508 / C3677;
    const double C4517 = C4479 + C4507;
    const double C4516 = C4477 + C4506;
    const double C4532 = ae * C4523;
    const double C4531 = C4517 * C3680;
    const double C4530 = ae * C4522;
    const double C4529 = C4521 * C3983;
    const double C4528 = ae * C4520;
    const double C4527 = C4519 * C3885;
    const double C4526 = C4020 - C4518;
    const double C4539 = 6 * C4532;
    const double C4538 = C4531 / C3677;
    const double C4537 = 6 * C4530;
    const double C4536 = C4529 / C3677;
    const double C4535 = 6 * C4528;
    const double C4534 = C4527 / C3677;
    const double C4533 = ae * C4526;
    const double C4543 = C4465 + C4539;
    const double C4542 = C4461 + C4537;
    const double C4541 = C4455 + C4535;
    const double C4540 = -2 * C4533;
    const double C4546 = C4543 / C3691;
    const double C4545 = C4542 / C3691;
    const double C4544 = C4541 / C3691;
    const double C4549 = C4538 + C4546;
    const double C4548 = C4536 + C4545;
    const double C4547 = C4534 + C4544;
    const double gx100300 = C3849 * C3778 * C4358 -
                            (((C4516 * C3680) / C3677 +
                              (C4517 + 2 * C3870 +
                               6 * ae *
                                   ((C3843 * C3680) / C3677 +
                                    (C3810 + C3808 + 4 * ae * C3775) / C3691)) /
                                  C3691) *
                             std::pow(C4358, 2)) /
                                2.0 +
                            C3849 * C4358 * C3784;
    const double gx100030 = (C4358 * C3882 * C4451) / 2.0 +
                            (C4358 * C3734 * C3974) / C3677 +
                            C3734 * C3882 * C3784;
    const double gx100003 = (C3980 * C4358 * C4451) / 2.0 +
                            C3734 * C3778 * C3980 +
                            (C3734 * C4358 * C4071) / C3677;
    const double gx100210 = C3817 * C3935 * C4358 -
                            (C4358 * C4420 * C4516) / 2.0 +
                            C3817 * C4420 * C3784;
    const double gx100201 = C3817 * C3778 * C4422 -
                            (C4422 * C4358 * C4516) / 2.0 +
                            C3817 * C4358 * C4032;
    const double gx100021 = (C4422 * C4433 * C4451) / 2.0 +
                            C3734 * C3965 * C4422 + C3734 * C4433 * C4032;
    const double gx100120 = C3775 * C3965 * C4358 -
                            (C4358 * C4433 * C3870) / 2.0 +
                            C3775 * C4433 * C3784;
    const double gx100102 = C3775 * C3778 * C4434 -
                            (C4434 * C4358 * C3870) / 2.0 +
                            C3775 * C4358 * C4062;
    const double gx100012 = (C4434 * C4420 * C4451) / 2.0 +
                            C3734 * C3935 * C4434 + C3734 * C4420 * C4062;
    const double gx100111 = C3775 * C3935 * C4422 -
                            (C4422 * C4420 * C3870) / 2.0 +
                            C3775 * C4420 * C4032;
    const double gx010300 = C4115 * C4118 * C4358 -
                            (C4358 * C3673 * C4549) / 2.0 +
                            C4115 * C3673 * C3784;
    const double gx010030 = (C4358 * C4125 * C4469) / 2.0 +
                            2 * C3678 * C4214 * C4358 +
                            2 * C3678 * C4125 * C3784;
    const double gx010003 = (C3980 * C3673 * C4469) / 2.0 +
                            2 * C3678 * C4118 * C3980 +
                            (2 * C3678 * C3673 * C4071) / C3677;
    const double gx010210 = C3777 * C4189 * C4358 -
                            (C4358 * C4390 * C4517) / 2.0 +
                            C3777 * C4390 * C3784;
    const double gx010201 = C3777 * C4118 * C4422 -
                            (C4422 * C3673 * C4517) / 2.0 +
                            C3777 * C3673 * C4032;
    const double gx010021 = (C4422 * C4437 * C4469) / 2.0 +
                            2 * C3678 * C4207 * C4422 +
                            2 * C3678 * C4437 * C4032;
    const double gx010120 = C3735 * C4207 * C4358 -
                            (C4358 * C4437 * C3857) / 2.0 +
                            C3735 * C4437 * C3784;
    const double gx010102 = C3735 * C4118 * C4434 -
                            (C4434 * C3673 * C3857) / 2.0 +
                            C3735 * C3673 * C4062;
    const double gx010012 = (C4434 * C4390 * C4469) / 2.0 +
                            2 * C3678 * C4189 * C4434 +
                            2 * C3678 * C4390 * C4062;
    const double gx010111 = C3735 * C4189 * C4422 -
                            (C4422 * C4390 * C3857) / 2.0 +
                            C3735 * C4390 * C4032;
    const double gx001300 = C4115 * C3778 * C3675 -
                            (C3675 * C4358 * C4549) / 2.0 +
                            C4115 * C4358 * C4241;
    const double gx001030 = (C3675 * C3882 * C4469) / 2.0 +
                            (C3675 * 2 * C3678 * C3974) / C3677 +
                            2 * C3678 * C3882 * C4241;
    const double gx001003 = (C4247 * C4358 * C4469) / 2.0 +
                            2 * C3678 * C3778 * C4247 +
                            2 * C3678 * C4358 * C4336;
    const double gx001210 = C3777 * C3935 * C3675 -
                            (C3675 * C4420 * C4517) / 2.0 +
                            C3777 * C4420 * C4241;
    const double gx001201 = C3777 * C3778 * C4398 -
                            (C4398 * C4358 * C4517) / 2.0 +
                            C3777 * C4358 * C4311;
    const double gx001021 = (C4398 * C4433 * C4469) / 2.0 +
                            2 * C3678 * C3965 * C4398 +
                            2 * C3678 * C4433 * C4311;
    const double gx001120 = C3735 * C3965 * C3675 -
                            (C3675 * C4433 * C3857) / 2.0 +
                            C3735 * C4433 * C4241;
    const double gx001102 = C3735 * C3778 * C4438 -
                            (C4438 * C4358 * C3857) / 2.0 +
                            C3735 * C4358 * C4329;
    const double gx001012 = (C4438 * C4420 * C4469) / 2.0 +
                            2 * C3678 * C3935 * C4438 +
                            2 * C3678 * C4420 * C4329;
    const double gx001111 = C3735 * C3935 * C4398 -
                            (C4398 * C4420 * C3857) / 2.0 +
                            C3735 * C4420 * C4311;
    gx[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gx100210 - std::sqrt(5.0 / 8.0) * gx100030);
    gx[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx100111;
    gx[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx100012 - (std::sqrt(3.0 / 8.0) * gx100210 +
                                           std::sqrt(3.0 / 8.0) * gx100030));
    gx[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gx100003 - 1.5 * gx100201 - 1.5 * gx100021);
    gx[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx100102 - (std::sqrt(3.0 / 8.0) * gx100120 +
                                           std::sqrt(3.0 / 8.0) * gx100300));
    gx[(Ai + 0) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx100201 - std::sqrt(15.0 / 4.) * gx100021);
    gx[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx100300 - std::sqrt(45.0 / 8.0) * gx100120);
    gx[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gx010210 - std::sqrt(5.0 / 8.0) * gx010030);
    gx[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx010111;
    gx[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx010012 - (std::sqrt(3.0 / 8.0) * gx010210 +
                                           std::sqrt(3.0 / 8.0) * gx010030));
    gx[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gx010003 - 1.5 * gx010201 - 1.5 * gx010021);
    gx[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx010102 - (std::sqrt(3.0 / 8.0) * gx010120 +
                                           std::sqrt(3.0 / 8.0) * gx010300));
    gx[(Ai + 1) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx010201 - std::sqrt(15.0 / 4.) * gx010021);
    gx[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx010300 - std::sqrt(45.0 / 8.0) * gx010120);
    gx[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gx001210 - std::sqrt(5.0 / 8.0) * gx001030);
    gx[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gx001111;
    gx[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gx001012 - (std::sqrt(3.0 / 8.0) * gx001210 +
                                           std::sqrt(3.0 / 8.0) * gx001030));
    gx[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gx001003 - 1.5 * gx001201 - 1.5 * gx001021);
    gx[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gx001102 - (std::sqrt(3.0 / 8.0) * gx001120 +
                                           std::sqrt(3.0 / 8.0) * gx001300));
    gx[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gx001201 - std::sqrt(15.0 / 4.) * gx001021);
    gx[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gx001300 - std::sqrt(45.0 / 8.0) * gx001120);
    const double gy100300 = C3878 * C3706 * C4358 +
                            (C4358 * C3674 * C4449) / 2.0 +
                            C3674 * C3706 * C3784;
    const double gy100030 = C3822 * C3967 * C4358 -
                            (C4358 * C3667 * C4547) / 2.0 +
                            C3667 * C3967 * C3784;
    const double gy100003 = C3822 * C3706 * C3980 +
                            (C3980 * C3667 * C4449) / 2.0 +
                            (C3667 * C3706 * C4071) / C3677;
    const double gy100210 = C3874 * C3927 * C4358 -
                            (C4358 * C3670 * C3976) / 2.0 +
                            C3670 * C3927 * C3784;
    const double gy100201 = C3874 * C3706 * C4422 +
                            (C4422 * C3670 * C4449) / 2.0 +
                            C3670 * C3706 * C4032;
    const double gy100021 = C3822 * C3946 * C4422 -
                            (C4422 * C3667 * C4519) / 2.0 +
                            C3667 * C3946 * C4032;
    const double gy100120 = C3858 * C3946 * C4358 -
                            (C4358 * C3668 * C4519) / 2.0 +
                            C3668 * C3946 * C3784;
    const double gy100102 = C3858 * C3706 * C4434 +
                            (C4434 * C3668 * C4449) / 2.0 +
                            C3668 * C3706 * C4062;
    const double gy100012 = C3822 * C3927 * C4434 -
                            (C4434 * C3667 * C3976) / 2.0 +
                            C3667 * C3927 * C4062;
    const double gy100111 = C3858 * C3927 * C4422 -
                            (C4422 * C3668 * C3976) / 2.0 +
                            C3668 * C3927 * C4032;
    const double gy010300 = (C4358 * C3928 * C4121) / C3677 +
                            (C4358 * C4092 * C4468) / 2.0 +
                            C4092 * C3928 * C3784;
    const double gy010030 = C3786 * C4198 * C4358 -
                            (C4358 * C3666 *
                             ((C4524 * C3885) / C3677 +
                              (C4519 + 2 * C4193 +
                               6 * ae *
                                   ((C4163 * C3885) / C3677 +
                                    (C3964 + C3962 + 4 * ae * C4159) / C3691)) /
                                  C3691)) /
                                2.0 +
                            C3666 * C4198 * C3784;
    const double gy010003 = C3786 * C3928 * C3980 +
                            (C3980 * C3666 * C4468) / 2.0 +
                            (C3666 * C3928 * C4071) / C3677;
    const double gy010210 = C3860 * C4159 * C4358 -
                            (C4358 * C4432 * C4193) / 2.0 +
                            C4432 * C4159 * C3784;
    const double gy010201 = C3860 * C3928 * C4422 +
                            (C4422 * C4432 * C4468) / 2.0 +
                            C4432 * C3928 * C4032;
    const double gy010021 = C3786 * C4180 * C4422 -
                            (C4422 * C3666 * C4524) / 2.0 +
                            C3666 * C4180 * C4032;
    const double gy010120 = C3824 * C4180 * C4358 -
                            (C4358 * C3669 * C4524) / 2.0 +
                            C3669 * C4180 * C3784;
    const double gy010102 = C3824 * C3928 * C4434 +
                            (C4434 * C3669 * C4468) / 2.0 +
                            C3669 * C3928 * C4062;
    const double gy010012 = C3786 * C4159 * C4434 -
                            (C4434 * C3666 * C4193) / 2.0 +
                            C3666 * C4159 * C4062;
    const double gy010111 = C3824 * C4159 * C4422 -
                            (C4422 * C3669 * C4193) / 2.0 +
                            C3669 * C4159 * C4032;
    const double gy001300 = (C3675 * 2 * C3688 * C4121) / C3677 +
                            (C3675 * C4092 * C4449) / 2.0 +
                            C4092 * C3706 * C4241;
    const double gy001030 = C3786 * C3967 * C3675 -
                            (C3675 * C3666 * C4547) / 2.0 +
                            C3666 * C3967 * C4241;
    const double gy001003 = C3786 * C3706 * C4247 +
                            (C4247 * C3666 * C4449) / 2.0 +
                            C3666 * C3706 * C4336;
    const double gy001210 = C3860 * C3927 * C3675 -
                            (C3675 * C4432 * C3976) / 2.0 +
                            C4432 * C3927 * C4241;
    const double gy001201 = C3860 * C3706 * C4398 +
                            (C4398 * C4432 * C4449) / 2.0 +
                            C4432 * C3706 * C4311;
    const double gy001021 = C3786 * C3946 * C4398 -
                            (C4398 * C3666 * C4519) / 2.0 +
                            C3666 * C3946 * C4311;
    const double gy001120 = C3824 * C3946 * C3675 -
                            (C3675 * C3669 * C4519) / 2.0 +
                            C3669 * C3946 * C4241;
    const double gy001102 = C3824 * C3706 * C4438 +
                            (C4438 * C3669 * C4449) / 2.0 +
                            C3669 * C3706 * C4329;
    const double gy001012 = C3786 * C3927 * C4438 -
                            (C4438 * C3666 * C3976) / 2.0 +
                            C3666 * C3927 * C4329;
    const double gy001111 = C3824 * C3927 * C4398 -
                            (C4398 * C3669 * C3976) / 2.0 +
                            C3669 * C3927 * C4311;
    gy[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gy100210 - std::sqrt(5.0 / 8.0) * gy100030);
    gy[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy100111;
    gy[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy100012 - (std::sqrt(3.0 / 8.0) * gy100210 +
                                           std::sqrt(3.0 / 8.0) * gy100030));
    gy[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gy100003 - 1.5 * gy100201 - 1.5 * gy100021);
    gy[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy100102 - (std::sqrt(3.0 / 8.0) * gy100120 +
                                           std::sqrt(3.0 / 8.0) * gy100300));
    gy[(Ai + 0) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy100201 - std::sqrt(15.0 / 4.) * gy100021);
    gy[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy100300 - std::sqrt(45.0 / 8.0) * gy100120);
    gy[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gy010210 - std::sqrt(5.0 / 8.0) * gy010030);
    gy[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy010111;
    gy[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy010012 - (std::sqrt(3.0 / 8.0) * gy010210 +
                                           std::sqrt(3.0 / 8.0) * gy010030));
    gy[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gy010003 - 1.5 * gy010201 - 1.5 * gy010021);
    gy[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy010102 - (std::sqrt(3.0 / 8.0) * gy010120 +
                                           std::sqrt(3.0 / 8.0) * gy010300));
    gy[(Ai + 1) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy010201 - std::sqrt(15.0 / 4.) * gy010021);
    gy[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy010300 - std::sqrt(45.0 / 8.0) * gy010120);
    gy[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gy001210 - std::sqrt(5.0 / 8.0) * gy001030);
    gy[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gy001111;
    gy[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gy001012 - (std::sqrt(3.0 / 8.0) * gy001210 +
                                           std::sqrt(3.0 / 8.0) * gy001030));
    gy[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gy001003 - 1.5 * gy001201 - 1.5 * gy001021);
    gy[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gy001102 - (std::sqrt(3.0 / 8.0) * gy001120 +
                                           std::sqrt(3.0 / 8.0) * gy001300));
    gy[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gy001201 - std::sqrt(15.0 / 4.) * gy001021);
    gy[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gy001300 - std::sqrt(45.0 / 8.0) * gy001120);
    const double gz100300 = C3878 * C4358 * C3707 + C3674 * C3778 * C3707 +
                            (C3674 * C4358 * C4540) / 2.0;
    const double gz100030 = C3822 * C3882 * C3707 +
                            (2 * C3689 * C3667 * C3974) / C3677 +
                            (C3667 * C3882 * C4540) / 2.0;
    const double gz100003 = C3822 * C4358 * C4064 + C3667 * C3778 * C4064 -
                            (C3667 * C4358 * C4548) / 2.0;
    const double gz100210 = C3874 * C4420 * C3707 + C3670 * C3935 * C3707 +
                            (C3670 * C4420 * C4464) / 2.0;
    const double gz100201 = C3874 * C4358 * C4024 + C3670 * C3778 * C4024 -
                            (C3670 * C4358 * C4073) / 2.0;
    const double gz100021 = C3822 * C4433 * C4024 + C3667 * C3965 * C4024 -
                            (C3667 * C4433 * C4073) / 2.0;
    const double gz100120 = C3858 * C4433 * C3707 + C3668 * C3965 * C3707 +
                            (C3668 * C4433 * C4464) / 2.0;
    const double gz100102 = C3858 * C4358 * C4043 + C3668 * C3778 * C4043 -
                            (C3668 * C4358 * C4521) / 2.0;
    const double gz100012 = C3822 * C4420 * C4043 + C3667 * C3935 * C4043 -
                            (C3667 * C4420 * C4521) / 2.0;
    const double gz100111 = C3858 * C4420 * C4024 + C3668 * C3935 * C4024 -
                            (C3668 * C4420 * C4073) / 2.0;
    const double gz010300 = (2 * C3689 * C3673 * C4121) / C3677 +
                            C4092 * C4118 * C3707 +
                            (C4092 * C3673 * C4464) / 2.0;
    const double gz010030 = C3786 * C4125 * C3707 + C3666 * C4214 * C3707 +
                            (C3666 * C4125 * C4464) / 2.0;
    const double gz010003 = C3786 * C3673 * C4064 + C3666 * C4118 * C4064 -
                            (C3666 * C3673 * C4548) / 2.0;
    const double gz010210 = C3860 * C4390 * C3707 + C4432 * C4189 * C3707 +
                            (C4432 * C4390 * C4464) / 2.0;
    const double gz010201 = C3860 * C3673 * C4024 + C4432 * C4118 * C4024 -
                            (C4432 * C3673 * C4073) / 2.0;
    const double gz010021 = C3786 * C4437 * C4024 + C3666 * C4207 * C4024 -
                            (C3666 * C4437 * C4073) / 2.0;
    const double gz010120 = C3824 * C4437 * C3707 + C3669 * C4207 * C3707 +
                            (C3669 * C4437 * C4464) / 2.0;
    const double gz010102 = C3824 * C3673 * C4043 + C3669 * C4118 * C4043 -
                            (C3669 * C3673 * C4521) / 2.0;
    const double gz010012 = C3786 * C4390 * C4043 + C3666 * C4189 * C4043 -
                            (C3666 * C4390 * C4521) / 2.0;
    const double gz010111 = C3824 * C4390 * C4024 + C3669 * C4189 * C4024 -
                            (C3669 * C4390 * C4073) / 2.0;
    const double gz001300 = (C4025 * C4358 * C4121) / C3677 +
                            C4092 * C3778 * C4025 +
                            (C4092 * C4358 * C4473) / 2.0;
    const double gz001030 = C3786 * C3882 * C4025 +
                            (C4025 * C3666 * C3974) / C3677 +
                            (C3666 * C3882 * C4473) / 2.0;
    const double gz001003 = C3786 * C4358 * C4320 + C3666 * C3778 * C4320 -
                            (C3666 * C4358 *
                             ((C4525 * C3983) / C3677 +
                              (C4521 + 2 * C4315 +
                               6 * ae *
                                   ((C4285 * C3983) / C3677 +
                                    (C4061 + C4059 + 4 * ae * C4281) / C3691)) /
                                  C3691)) /
                                2.0;
    const double gz001210 = C3860 * C4420 * C4025 + C4432 * C3935 * C4025 +
                            (C4432 * C4420 * C4473) / 2.0;
    const double gz001201 = C3860 * C4358 * C4281 + C4432 * C3778 * C4281 -
                            (C4432 * C4358 * C4315) / 2.0;
    const double gz001021 = C3786 * C4433 * C4281 + C3666 * C3965 * C4281 -
                            (C3666 * C4433 * C4315) / 2.0;
    const double gz001120 = C3824 * C4433 * C4025 + C3669 * C3965 * C4025 +
                            (C3669 * C4433 * C4473) / 2.0;
    const double gz001102 = C3824 * C4358 * C4302 + C3669 * C3778 * C4302 -
                            (C3669 * C4358 * C4525) / 2.0;
    const double gz001012 = C3786 * C4420 * C4302 + C3666 * C3935 * C4302 -
                            (C3666 * C4420 * C4525) / 2.0;
    const double gz001111 = C3824 * C4420 * C4281 + C3669 * C3935 * C4281 -
                            (C3669 * C4420 * C4315) / 2.0;
    gz[(Ai + 0) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gz100210 - std::sqrt(5.0 / 8.0) * gz100030);
    gz[(Ai + 0) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz100111;
    gz[(Ai + 0) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz100012 - (std::sqrt(3.0 / 8.0) * gz100210 +
                                           std::sqrt(3.0 / 8.0) * gz100030));
    gz[(Ai + 0) * matrix_size + Bi + 3] +=
        cc * (gz100003 - 1.5 * gz100201 - 1.5 * gz100021);
    gz[(Ai + 0) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz100102 - (std::sqrt(3.0 / 8.0) * gz100120 +
                                           std::sqrt(3.0 / 8.0) * gz100300));
    gz[(Ai + 0) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz100201 - std::sqrt(15.0 / 4.) * gz100021);
    gz[(Ai + 0) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz100300 - std::sqrt(45.0 / 8.0) * gz100120);
    gz[(Ai + 1) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gz010210 - std::sqrt(5.0 / 8.0) * gz010030);
    gz[(Ai + 1) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz010111;
    gz[(Ai + 1) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz010012 - (std::sqrt(3.0 / 8.0) * gz010210 +
                                           std::sqrt(3.0 / 8.0) * gz010030));
    gz[(Ai + 1) * matrix_size + Bi + 3] +=
        cc * (gz010003 - 1.5 * gz010201 - 1.5 * gz010021);
    gz[(Ai + 1) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz010102 - (std::sqrt(3.0 / 8.0) * gz010120 +
                                           std::sqrt(3.0 / 8.0) * gz010300));
    gz[(Ai + 1) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz010201 - std::sqrt(15.0 / 4.) * gz010021);
    gz[(Ai + 1) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz010300 - std::sqrt(45.0 / 8.0) * gz010120);
    gz[(Ai + 2) * matrix_size + Bi + 0] +=
        cc *
        (std::sqrt(45. / 8.0) * gz001210 - std::sqrt(5.0 / 8.0) * gz001030);
    gz[(Ai + 2) * matrix_size + Bi + 1] += cc * std::sqrt(15.0) * gz001111;
    gz[(Ai + 2) * matrix_size + Bi + 2] +=
        cc * (std::sqrt(6.0) * gz001012 - (std::sqrt(3.0 / 8.0) * gz001210 +
                                           std::sqrt(3.0 / 8.0) * gz001030));
    gz[(Ai + 2) * matrix_size + Bi + 3] +=
        cc * (gz001003 - 1.5 * gz001201 - 1.5 * gz001021);
    gz[(Ai + 2) * matrix_size + Bi + 4] +=
        cc * (std::sqrt(6.0) * gz001102 - (std::sqrt(3.0 / 8.0) * gz001120 +
                                           std::sqrt(3.0 / 8.0) * gz001300));
    gz[(Ai + 2) * matrix_size + Bi + 5] +=
        cc *
        (std::sqrt(15.0 / 4.) * gz001201 - std::sqrt(15.0 / 4.) * gz001021);
    gz[(Ai + 2) * matrix_size + Bi + 6] +=
        cc *
        (std::sqrt(5.0 / 8.0) * gz001300 - std::sqrt(45.0 / 8.0) * gz001120);
}
