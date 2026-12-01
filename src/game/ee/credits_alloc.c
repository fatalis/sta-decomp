#include "game/ee.h"
extern s32 gCreditsLoadBss_004BC2F0[];
s32 Credits_Alloc(s32 arg0, s32 arg1) {
    s32 v = gCreditsLoadBss_004BC2F0[5];
    if (arg1 != 0) {
        v = AlignUpB(v, 0x10);
    }
    gCreditsLoadBss_004BC2F0[5] = v + arg0;
    return v;
}
