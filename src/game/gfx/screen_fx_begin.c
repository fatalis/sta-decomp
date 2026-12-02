#include "game/gfx.h"

u8 offscreen_active;
u16 offscreen_h;
u16 offscreen_w;
u32 offscreen_zbp;
u32 screen_fx_begin_sbss_00201EFC;
u32 offscreen_end;
u32 offscreen_fbp;
u32 offscreen_tbp;
s32 offscreen_addr;

void ScreenFx_BeginOffscreen(s32 fbp, s32 width, s32 height) {
    if (!offscreen_active) {
        u32 w16 = (u16)width;

        offscreen_tbp = fbp << 5;
        offscreen_fbp = fbp;
        offscreen_addr = fbp << 13;
        (*(u32 *)&offscreen_w) = w16;
        (*(u32 *)&offscreen_h) = (u16)height;
        offscreen_end = offscreen_addr + (w16 * (u16)height * 2);
        offscreen_end = (offscreen_end + 0x1FFF) & ~0x1FFF;
        offscreen_active = 1;
        screen_fx_begin_sbss_00201EFC = offscreen_end >> 8;
        offscreen_zbp = offscreen_end >> 13;
        ScreenFx_DrawCopy(width, height);
    }
}
