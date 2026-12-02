#include "game/gfx.h"
#include "sdk/string.h"

static inline s32 ScreenFx_DrawBufAddr(void) {
    return gs_dbuff_index ? 0 : 0x1180;
}

void ScreenFx_DrawBlurPasses(s32 w, s32 h, f32 *color) {
    Qword q1;
    Qword q2;
    Qword q3;
    Qword q4;
    Qword q5;
    Qword *dst;
    f32 top;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (u64)offscreen_fbp | ((s64)(s32)((u32)(u16)w >> 6) << 16) | 0xA000000);
    GsPkt_SetReg(0x4E, (u64)offscreen_zbp | 0x3A000000);
    GsPkt_SetReg(0x47, 0x32001);
    GsPkt_SetReg(0x40, ((s64)((u16)w - 1) << 16) | ((s64)((u16)h - 1) << 48));
    GsPkt_SetReg(0x41, ((s64)((u16)w - 1) << 16) | ((s64)((u16)h - 1) << 48));
    GsPkt_EndAD();
    dst = GsPkt_Alloc(4);
    q1.q = 0;
    q1.w[0] = 0x10000003;
    q1.w[3] = 0x50000003;
    dst[0].q = q1.q;
    q1.d[0] = ((u64)0x20034000 << 32) | 0x8001;
    q1.d[1] = 0x55;
    dst[1].q = q1.q;
    q1.w[0] = 0x6C00;
    q1.w[1] = 0x7200;
    q1.w[2] = -1;
    q1.w[3] = 0;
    dst[2].q = q1.q;
    q1.w[0] = ((u16)w + 0x6C0) << 4;
    q1.w[1] = ((u16)h + 0x720) << 4;
    q1.w[2] = -1;
    q1.w[3] = 0;
    dst[3].q = q1.q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (u64)offscreen_zbp | ((s64)(s32)((u32)(u16)w >> 6) << 16) | 0xA000000);
    GsPkt_SetReg(0x4E, (u64)offscreen_fbp | 0x3A000000);
    GsPkt_SetReg(0x47, 0x71001);
    GsPkt_EndAD();
    dst = GsPkt_Alloc(5);
    q2.q = 0;
    q2.w[0] = 0x10000004;
    q2.w[3] = 0x50000004;
    dst[0].q = q2.q;
    q2.d[0] = ((u64)0x30034000 << 32) | 0x8001;
    q2.d[1] = 0x551;
    dst[1].q = q2.q;
    q2.w[0] = 0;
    q2.w[1] = 0;
    q2.w[2] = 0;
    q2.w[3] = 0;
    dst[2].q = q2.q;
    q2.w[0] = 0x6C00;
    q2.w[1] = 0x7200;
    q2.w[2] = 0x7400;
    q2.w[3] = 0;
    dst[3].q = q2.q;
    q2.w[0] = ((u16)w + 0x6C0) << 4;
    q2.w[1] = ((u16)h + 0x720) << 4;
    q2.w[2] = 0x7400;
    q2.w[3] = 0;
    dst[4].q = q2.q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (u64)offscreen_fbp | ((s64)(s32)((u32)(u16)w >> 6) << 16) | 0xA000000);
    GsPkt_SetReg(0x4E, (u64)offscreen_zbp | 0x3A000000);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_EndAD();
    dst = GsPkt_Alloc(5);
    q3.q = 0;
    q3.w[0] = 0x10000004;
    q3.w[3] = 0x50000004;
    dst[0].q = q3.q;
    q3.d[0] = ((u64)0x30034000 << 32) | 0x8001;
    q3.d[1] = 0x551;
    dst[1].q = q3.q;
    q3.w[0] = 0;
    q3.w[1] = 0;
    q3.w[2] = 0;
    q3.w[3] = 0;
    dst[2].q = q3.q;
    q3.w[0] = 0x6C00;
    q3.w[1] = 0x7200;
    q3.w[2] = 0;
    q3.w[3] = 0;
    dst[3].q = q3.q;
    q3.w[0] = ((u16)w + 0x6C0) << 4;
    q3.w[1] = ((u16)h + 0x720) << 4;
    q3.w[2] = 0;
    q3.w[3] = 0;
    dst[4].q = q3.q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (u64)offscreen_fbp | ((s64)(s32)((u32)(u16)w >> 6) << 16) | 0xA000000);
    GsPkt_SetReg(0x4E, (u64)offscreen_zbp | 0x3A000000);
    GsPkt_SetReg(0x47, 0x71001);
    GsPkt_EndAD();
    dst = GsPkt_Alloc(5);
    q4.q = 0;
    q4.w[0] = 0x10000004;
    q4.w[3] = 0x50000004;
    dst[0].q = q4.q;
    q4.d[0] = ((u64)0x30034000 << 32) | 0x8001;
    q4.d[1] = 0x551;
    dst[1].q = q4.q;
    q4.w[0] = 0xFF;
    q4.w[1] = 0xFF;
    q4.w[2] = 0xFF;
    q4.w[3] = 0xFF;
    dst[2].q = q4.q;
    q4.w[0] = 0x6C00;
    q4.w[1] = 0x7200;
    q4.w[2] = 0x3C00;
    q4.w[3] = 0;
    dst[3].q = q4.q;
    q4.w[0] = ((u16)w + 0x6C0) << 4;
    q4.w[1] = ((u16)h + 0x720) << 4;
    q4.w[2] = 0x3C00;
    q4.w[3] = 0;
    dst[4].q = q4.q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (s64)(ScreenFx_DrawBufAddr() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    top = letterbox_height;
    GsPkt_SetReg(0x40, 0x27F0000 | ((u64)top << 32) | ((u64)(448.0f - top - 1.0f) << 48));
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x42, ((u64)0x80 << 32) | 0x44);
    GsPkt_EndAD();
    dst = GsPkt_Alloc(10);
    q5.q = 0;
    q5.w[0] = 0x10000009;
    q5.w[3] = 0x50000009;
    dst[0].q = q5.q;
    q5.d[0] = ((u64)0x80AB4000 << 32) | 0x8001;
    q5.d[1] = 0x535318E6;
    dst[1].q = q5.q;
    q5.d[0] = (u64)offscreen_tbp | ((s64)(s32)((u32)(u16)w >> 6) << 14) |
              (((u64)6 << 32) | 0xA8A00000);
    q5.d[1] = 0;
    dst[2].q = q5.q;
    q5.d[0] = 0x60;
    q5.d[1] = 0x14;
    dst[3].q = q5.q;
    q5.d[0] = 5;
    q5.d[1] = 0;
    dst[4].q = q5.q;
    q5.w[0] = 255.0f * color[0];
    q5.w[1] = 255.0f * color[1];
    q5.w[2] = 255.0f * color[2];
    q5.w[3] = 128.0f * color[3];
    dst[5].q = q5.q;
    q5.w[0] = 8;
    q5.w[1] = 8;
    q5.d[1] = 0;
    dst[6].q = q5.q;
    q5.w[0] = 0x6C00;
    q5.w[1] = 0x7200;
    q5.w[2] = 0;
    q5.w[3] = 0;
    dst[7].q = q5.q;
    q5.w[0] = (u16)w << 4;
    q5.w[1] = (u16)h << 4;
    q5.d[1] = 0;
    dst[8].q = q5.q;
    q5.w[0] = 0x93F0;
    q5.w[1] = 0x8DF0;
    q5.w[2] = 0;
    q5.w[3] = 0;
    dst[9].q = q5.q;
    GsPkt_Commit();
    Tex_FlushAll();
}

void ScreenFx_DrawCopy(s32 w, s32 h) {
    Qword qw;
    Qword *dst;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (u64)offscreen_zbp | ((s64)(s32)((u32)(u16)w >> 6) << 16) | 0x3A000000);
    GsPkt_SetReg(0x4E, (u64)offscreen_fbp | 0x3A000000);
    GsPkt_SetReg(0x47, 0x30000);
    GsPkt_SetReg(0x42, ((u64)0x80 << 32) | 0xA8);
    GsPkt_SetReg(0x3B, (u64)0x80 << 32);
    GsPkt_SetReg(0x40, ((s64)((u16)w - 1) << 16) | ((s64)((u16)h - 1) << 48));
    GsPkt_EndAD();
    dst = GsPkt_Alloc(9);
    qw.q = 0;
    qw.w[0] = 0x10000008;
    qw.w[3] = 0x50000008;
    dst[0].q = qw.q;
    qw.d[0] = ((u64)0x70AB4000 << 32) | 0x8001;
    qw.d[1] = 0x53531E6;
    dst[1].q = qw.q;
    qw.d[0] = ((u64)0xE << 32) | 0xABA2A300;
    qw.d[1] = 0;
    dst[2].q = qw.q;
    qw.d[0] = 0;
    qw.d[1] = 0x14;
    dst[3].q = qw.q;
    qw.w[0] = 0;
    qw.w[1] = 0;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[4].q = qw.q;
    qw.w[0] = 0;
    qw.w[1] = 0;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[5].q = qw.q;
    qw.w[0] = 0x6C00;
    qw.w[1] = 0x7200;
    qw.w[2] = 0x7400;
    qw.w[3] = 0;
    dst[6].q = qw.q;
    qw.w[0] = 0x2800;
    qw.w[1] = 0x1C00;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[7].q = qw.q;
    qw.w[0] = ((u16)w + 0x6C0) << 4;
    qw.w[1] = ((u16)h + 0x720) << 4;
    qw.w[2] = 0x7400;
    qw.w[3] = 0;
    dst[8].q = qw.q;
    GsPkt_Commit();
    Tex_FlushAll();
}

void ScreenFx_DrawSprite(MdlKagg *rec, u32 width, u32 height, MdlOverlay *overlay) {
    Qword *dst;
    Qword qw;
    f32 depth;

    dst = GsPkt_Alloc(0x23);
    memset(dst, 0, 0x230);
    qw.q = 0;
    qw.w[0] = 0x10000022;
    qw.w[3] = 0x6C228121;
    dst[0].q = qw.q;
    qw.d[0] = 0x8001 | ((u64)0x24000 << 32);
    qw.d[1] = 0x4E4E4E44 | ((u64)0x4E4E44E4 << 32);
    dst[1].q = qw.q;
    dst[0x12].q = qw.q;
    qw.w[0] = rec->count - 1;
    qw.w[1] = 0x11;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[2].q = qw.q;
    qw.d[0] = 0x240;
    qw.d[1] = 0x1B;
    dst[4].q = qw.q;
    qw.d[0] = 0x40;
    qw.d[1] = 0x1B;
    dst[6].q = qw.q;
    qw.f[0] = 1728.0f;
    qw.f[1] = 1824.0f;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[3].q = qw.q;
    qw.f[0] = (f32)width / 640.0f;
    qw.f[1] = (f32)height / 448.0f;
    qw.f[2] = 1.0f;
    qw.f[3] = 1.0f;
    dst[5].q = qw.q;
    depth = overlay->dir.w;
    qw.f[0] = overlay->dir.x * depth;
    qw.f[1] = overlay->dir.y * depth;
    qw.f[2] = overlay->dir.z * depth;
    qw.f[3] = depth;
    dst[0x11].q = qw.q;
    GsPkt_Commit();
    Tex_FlushAll();
}

void ScreenFx_TargetFrame(void) {
    f32 top;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (s64)(ScreenFx_DrawBufAddr() / 32) | 0xA0000);
    GsPkt_SetReg(0x4D, (s64)(ScreenFx_DrawBufAddr() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    GsPkt_SetReg(0x4F, 0x3A000118);
    top = letterbox_height;
    GsPkt_SetReg(0x40, 0x27F0000 | ((u64)top << 32) | ((u64)(448.0f - top - 1.0f) << 48));
    top = letterbox_height;
    GsPkt_SetReg(0x41, 0x27F0000 | ((u64)top << 32) | ((u64)(448.0f - top - 1.0f) << 48));
    GsPkt_EndAD();
    Tex_FlushAll();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x1A, 1);
    GsPkt_SetReg(0x42, 0xAA);
    GsPkt_SetReg(0x43, 0x48);
    GsPkt_SetReg(0x47, 0x50000);
    GsPkt_SetReg(0x48, 0x50000);
    GsPkt_SetReg(1, 0x80000);
    GsPkt_EndAD();
    Tex_FlushAll();
}

void ScreenFx_TargetOffscreen(void) {
    u16 w;
    u16 h;
    s64 val;

    h = offscreen_h;
    w = offscreen_w;
    GsPkt_BeginAD();
    val = (s32)((u32)w >> 6);
    val = val << 16;
    GsPkt_SetReg(0x4C, (u64)offscreen_fbp | val | 0xA000000);
    GsPkt_SetReg(0x4D, (u64)offscreen_fbp | val | 0xA000000);
    GsPkt_SetReg(0x4E, (u64)offscreen_zbp | 0x3A000000);
    GsPkt_SetReg(0x4F, (u64)offscreen_zbp | 0x3A000000);
    val = (s64)(s32)(w - 1) << 16 | (s64)(s32)(h - 1) << 48;
    GsPkt_SetReg(0x40, val);
    GsPkt_SetReg(0x41, val);
    GsPkt_EndAD();
    Tex_FlushAll();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x1A, 0);
    GsPkt_SetReg(0x42, 0x68 | (s64)0x80 << 32);
    GsPkt_SetReg(0x43, 0xA1 | (s64)0x80 << 32);
    GsPkt_SetReg(0x47, 0x51001);
    GsPkt_SetReg(0x48, 0x51001);
    GsPkt_SetReg(1, 0x80000);
    GsPkt_EndAD();
    Tex_FlushAll();
}

void ScreenFx_EndOffscreen(Vec *color) {
    if (offscreen_active != 0) {
        ScreenFx_DrawBlurPasses((s32)offscreen_w, (s32)offscreen_h, (void *)color);
        GsPkt_BeginAD();
        GsPkt_SetReg(0x1A, 1);
        GsPkt_SetReg(0x42, 0xAA);
        GsPkt_SetReg(0x43, 0x48);
        GsPkt_SetReg(0x47, 0x50000);
        GsPkt_SetReg(0x48, 0x50000);
        GsPkt_SetReg(1, 0x80000);
        GsPkt_EndAD();
        Tex_FlushAll();
        offscreen_active = 0;
    }
}

u8 offscreen_active;
u16 offscreen_h;
u16 offscreen_w;
u32 offscreen_zbp;
u32 screen_fx_draw_sbss_00201EFC;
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
        screen_fx_draw_sbss_00201EFC = offscreen_end >> 8;
        offscreen_zbp = offscreen_end >> 13;
        ScreenFx_DrawCopy(width, height);
    }
}

void ScreenFx_DrawModelOverlay(MdlOverlay *ov) {
    Qword ref_tag;
    Qword mscal_tag;
    MdlKagg *rec = (MdlKagg *)ov->kagg;
    s32 reloc;
    u128 *dst;

    if (ov->model->kagg_count != 0) {
        if (rec->count != 0) {
            goto setup;
        }

        return;
loop:
        do {
            reloc = ov->reloc;
            dst = GsPkt_Alloc(1);
            ref_tag.q = 0;
            ref_tag.w[0] = rec->qwc | 0x30000000;
            ref_tag.w[1] = (u32)(rec + 1) + reloc;
            *dst = ref_tag.q;
            GsPkt_Commit();
            Tex_FlushAll();
            ScreenFx_DrawSprite(rec, offscreen_w, offscreen_h, ov);
            dst = GsPkt_Alloc(1);
            *dst = mscal_tag.q;
            GsPkt_Commit();
            Tex_FlushAll();
            if (rec->next == 0) {
                break;
            }

            rec = (MdlKagg *)((u8 *)rec + rec->next);
        } while (rec->count != 0);

        return;
setup:
        mscal_tag.q = 0;
        mscal_tag.w[0] = 0x10000000;
        mscal_tag.w[3] = 0x10000000;
        mscal_tag.w[2] = ((u32)vu1_screen_model_entry >> 3) | 0x15000000;
        goto loop;
    }

end:;
}
