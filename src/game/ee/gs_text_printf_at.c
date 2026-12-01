#include "game/ee.h"
void vsnprintf(char *, s32, const char *, void *);
extern GsTextState *gGsText_00201E5C;
extern f32 *gGsTextStyle_00201E60;
void GsText_PrintfAt_1_001E2650(f32 *a, const char *fmt, ...) {
    char buf[0x200];
    vsnprintf(buf, 0x1FF, fmt, (char *)__builtin_next_arg(fmt) - 0x30);
    buf[0x1FF] = 0;
    Sjis_ToWide_2_001E5C60((u16 *)(gGsText_00201E5C->x134), (s32)(0x100), (u8 *)(buf), (s32)(-1));
    *gGsTextStyle_00201E60 = *a;
    GsText_DrawString_2_001E2748(a, gGsText_00201E5C->x134);
}
