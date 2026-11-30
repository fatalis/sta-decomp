#include "common.h"

extern f32 gAngleBBss_00270560[0x278];

f32 Angle_Wrap2PiB_2_00146B90(f32 a)
{
    a -= TWO_PI * (s32)(a / TWO_PI);
    if (a < 0.0f)
        a += TWO_PI;
    return gAngleBBss_00270560[(s32)(100.0f * a)];
}

/* .bss */
f32 gAngleBBss_00270560[0x278];
