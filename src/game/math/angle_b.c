#include "common.h"

extern f32 gAngleBBss_00270560[];

f32 Angle_Wrap2PiB_2_00146B90(f32 a)
{
    a -= 6.2831855f * (s32)(a / 6.2831855f);
    if (a < 0.0f)
        a += 6.2831855f;
    return gAngleBBss_00270560[(s32)(100.0f * a)];
}

/* .bss */
f32 gAngleBBss_00270560[0x278] __attribute__((section(".bss"))) __attribute__((aligned(16)));
