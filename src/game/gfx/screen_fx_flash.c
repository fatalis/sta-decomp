#include "game/gfx.h"
#include "game/core.h"

static inline s32 ScreenFx_DrawBufAddr(void) {
    return gs_dbuff_index ? 0 : 0x1180;
}

void ScreenFx_DrawFlash(void) {
    Qword qw;
    Qword *dst;
    f32 top;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (s64)(ScreenFx_DrawBufAddr() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    top = letterbox_height;
    GsPkt_SetReg(0x40, 0x27F0000 | ((u64)top << 32) | ((u64)(448.0f - top - 1.0f) << 48));
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(6, 0xA8016BC0 | ((u64)0xA << 32));
    GsPkt_SetReg(0x14, 0x60);
    GsPkt_SetReg(1, 5);
    GsPkt_EndAD();
    dst = (Qword *)GsPkt_Alloc(6);
    qw.q = 0;
    qw.w[0] = 0x10000005;
    qw.w[3] = 0x50000005;
    dst[0].q = qw.q;
    qw.d[0] = ((u64)0x408B4000 << 32) | 0x8001;
    qw.d[1] = 0x5353;
    dst[1].q = qw.q;
    qw.w[0] = 0;
    qw.w[1] = 0;
    qw.d[1] = 0;
    dst[2].q = qw.q;
    qw.w[0] = 0x6BF0;
    qw.w[1] = 0x71F0;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[3].q = qw.q;
    qw.w[0] = 0x1400;
    qw.w[1] = 0xE00;
    qw.d[1] = 0;
    dst[4].q = qw.q;
    qw.w[0] = 0x9410;
    qw.w[1] = 0x8E10;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[5].q = qw.q;
    GsPkt_Commit();
    Tex_FlushAll();
}

void ScreenFx_DrawDistort(void) {
    Qword qw;
    Qword *dst;
    f32 top;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x4C, 0x5015E);
    GsPkt_SetReg(0x4E, ((u64)1 << 32) | 0x3A00015E);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x40, ((u64)0xDF0000 << 32) | 0x13F0000);
    GsPkt_EndAD();
    dst = (Qword *)GsPkt_Alloc(9);
    qw.q = 0;
    qw.w[0] = 0x10000008;
    qw.w[3] = 0x50000008;
    dst[0].q = qw.q;
    qw.d[0] = ((u64)0x708B4000 << 32) | 0x8001;
    qw.d[1] = 0x53538E6;
    dst[1].q = qw.q;
    qw.d[0] = ((u64)0xA << 32) | 0xA8028000 | (s64)ScreenFx_DrawBufAddr();
    qw.d[1] = 0;
    dst[2].q = qw.q;
    qw.d[0] = 0;
    qw.d[1] = 0x14;
    dst[3].q = qw.q;
    qw.d[0] = 5;
    qw.d[1] = 0;
    dst[4].q = qw.q;
    qw.w[0] = 0;
    qw.w[1] = 0;
    qw.d[1] = 0;
    dst[5].q = qw.q;
    qw.w[0] = 0x6BF0;
    qw.w[1] = 0x71F0;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[6].q = qw.q;
    qw.w[0] = 0x2810;
    qw.w[1] = 0x1C10;
    qw.d[1] = 0;
    dst[7].q = qw.q;
    qw.w[0] = 0x8000;
    qw.w[1] = 0x8000;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[8].q = qw.q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (s64)(ScreenFx_DrawBufAddr() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    top = letterbox_height;
    GsPkt_SetReg(0x40, 0x27F0000 | ((u64)top << 32) | ((u64)(448.0f - top - 1.0f) << 48));
    GsPkt_EndAD();
    Tex_FlushAll();
}

void ScreenFx_DrawLetterbox(void) {
    Qword qw;
    Qword *dst;

    if (game_settings.screen_ratio == 2) {
        GsPkt_BeginAD();
        GsPkt_SetReg(0x4C, (s64)(ScreenFx_DrawBufAddr() / 32) | 0xA0000);
        GsPkt_SetReg(0x4E, 0x3A000118);
        GsPkt_SetReg(0x40, 0x027F0000 | ((s64)0x01BF0000 << 32));
        GsPkt_SetReg(0x47, 0x31001);
        GsPkt_EndAD();
        dst = (Qword *)GsPkt_Alloc(7);
        qw.q = 0;
        qw.w[0] = 0x10000006;
        qw.w[3] = 0x50000006;
        dst[0].q = qw.q;
        qw.d[0] = ((u64)0x50834000 << 32) | 0x8001;
        qw.d[1] = 0x55551;
        dst[1].q = qw.q;
        qw.w[0] = 0;
        qw.w[1] = 0;
        qw.w[2] = 0;
        qw.w[3] = 0;
        dst[2].q = qw.q;
        qw.w[0] = 0x6C00;
        qw.w[1] = 0x7200;
        qw.w[2] = 0;
        qw.w[3] = 0;
        dst[3].q = qw.q;
        qw.w[0] = 0x9400;
        qw.w[1] = 0x74C0;
        qw.w[2] = 0;
        qw.w[3] = 0;
        dst[4].q = qw.q;
        qw.w[0] = 0x6C00;
        qw.w[1] = 0x8B40;
        qw.w[2] = 0;
        qw.w[3] = 0;
        dst[5].q = qw.q;
        qw.w[0] = 0x9400;
        qw.w[1] = 0x8E00;
        qw.w[2] = 0;
        qw.w[3] = 0;
        dst[6].q = qw.q;
        GsPkt_Commit();
        Tex_FlushAll();
    }
}

void ScreenFx_DrawFade(u8 level) {
    Qword *dst;
    Qword qw;
    u16 x;

    if (level != 0x80) {
        GsPkt_BeginAD();
        GsPkt_SetReg(0x4C, (s64)((gs_dbuff_index ? 0 : 0x1180) / 32) | 0xA0000);
        GsPkt_SetReg(0x4E, 0x3A000118);
        GsPkt_SetReg(0x40, 0x027F0000 | ((s64)0x01BF0000 << 32));
        GsPkt_SetReg(0x47, 0x31001);
        if (level > 0x80) {
            GsPkt_SetReg(0x42, 0x49 | ((s64)0x80 << 32));
        } else {
            GsPkt_SetReg(0x42, 0x46 | ((s64)0x80 << 32));
        }
        GsPkt_EndAD();
        dst = (Qword *)(Qword *)GsPkt_Alloc(0x20);
        qw.q = 0;
        qw.w[0] = 0x1000001F;
        qw.w[3] = 0x5000001F;
        dst[0].q = qw.q;
        qw.d[0] = 0x800A | ((u64)0x30A34000 << 32);
        qw.d[1] = 0x551;
        dst[1].q = qw.q;
        dst += 2;
        x = 0;
        do {
            qw.w[0] = 0;
            qw.w[1] = 0;
            qw.w[2] = 0;
            qw.w[3] = (level > 0x80) ? level - 0x80 : 0x80 - level;
            dst[0].q = qw.q;
            qw.w[0] = (x + 0x6C0) << 4;
            qw.w[1] = 0x7200;
            qw.w[2] = 0;
            qw.w[3] = 0;
            dst[1].q = qw.q;
            qw.w[0] = (x + 0x700) << 4;
            qw.w[1] = 0x8E00;
            qw.w[2] = 0;
            qw.w[3] = 0;
            dst[2].q = qw.q;
            x += 0x40;
            dst += 3;
        } while (x < 0x280);
        GsPkt_Commit();
        Tex_FlushAll();
    }
}
