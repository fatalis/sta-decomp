#include "game/core.h"
#include "game/map_object.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/map.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "sdk/libdma.h"
#include "sdk/eeregs.h"

static void Gfx_BuildViewMatrices(void);

GsPacket gs_pkt;
Mtx frame_view_screen;
Mtx frame_clip_screen;
Mtx frame_world_clip;
u8 frame_world_screen[0x40];
Mtx game_main_bss_002F1800;
Mtx game_main_bss_002F17C0;
Mtx game_main_bss_002F1780;
Mtx game_main_bss_002F1740;
Mtx frame_view_clip;
Mtx frame_view;
Mtx frame_view_flip;
Mtx frustum_mtx;
Mtx frustum_mtx_alt;
Mtx mdl_draw_with_overlay_bss_002F15C0;
sceGsDBuff gs_dbuff;
sceGsDBuff gs_dbuff_ctxt2;
u64 gs_packet_bss_002F1140[4];
s32 gs_packet_bss_002F1130[4];
s32 gs_packet_bss_002F1120[4];
f32 frustum_xw;
f32 frustum_x;
f32 frustum_yw;
f32 frustum_y;
f32 guard_xw;
f32 guard_x;
f32 guard_yw;
f32 guard_y;
u32 mdl_emit_strip_d_sbss_00201F54;
u32 model_emit_sbss_00201F50;
u32 model_emit_sbss_00201F4C;
s32 model_draw_sbss_00201F48;
u32 gfx_upload_sbss_00201F44;
s32 vu1_billboard_addr;
s32 vu1_prim_addr;
u32 gfx_upload_sbss_00201F38;
f32 gs_packet_sbss_00201F34;
f32 gs_packet_sbss_00201F30;
s32 gs_dbuff_index;
s32 gs_alt_view;

static inline void GsPkt_PutRegInline(u64 data, u64 reg) {
    Qword qw;
    s32 dst;

    qw.d[0] = data;
    qw.d[1] = reg;
    dst = (gs_pkt.wp += 0x10) - 0x10;
    *(Qword *)dst = qw;
}

static inline void GsPkt_EndADInline(void) {
    Qword dmatag;
    Qword giftag;
    s32 nloop;
    s32 hdr;

    hdr = gs_pkt.tag;
    nloop = (gs_pkt.wp - hdr) / 16 - 2;
    dmatag.q = 0;
    dmatag.w[1] = 0;
    dmatag.w[0] = (nloop + 1) | 0x10000000;
    dmatag.w[3] = (nloop + 1) | 0x51000000;
    *(Qword *)hdr = dmatag;
    giftag.q = 0;
    giftag.d[0] = (u64)(u32)nloop | (0x8000 | ((u64)0x10000000 << 32));
    giftag.d[1] = 0xE;
    *(Qword *)(gs_pkt.tag + 0x10) = giftag;
}

void GsPkt_ResetFrame(void) {
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }
    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 0x20;
    if (gs_dbuff_index) {
        GsPkt_PutRegInline(*(u64 *)&gs_dbuff.draw1.frame1, 0x4C);
        GsPkt_PutRegInline(gs_dbuff.draw1.scissor1, 0x40);
        GsPkt_PutRegInline(*(u64 *)&gs_dbuff.draw1.xyoffset1, 0x18);
        GsPkt_PutRegInline(*(u64 *)&gs_dbuff.draw1.frame1, 0x4D);
        GsPkt_PutRegInline(gs_dbuff.draw1.scissor1, 0x41);
        GsPkt_PutRegInline(*(u64 *)&gs_dbuff.draw1.xyoffset1, 0x19);
    } else {
        GsPkt_PutRegInline(*(u64 *)&gs_dbuff.draw0.frame1, 0x4C);
        GsPkt_PutRegInline(gs_dbuff.draw0.scissor1, 0x40);
        GsPkt_PutRegInline(*(u64 *)&gs_dbuff.draw0.xyoffset1, 0x18);
        GsPkt_PutRegInline(*(u64 *)&gs_dbuff.draw0.frame1, 0x4D);
        GsPkt_PutRegInline(gs_dbuff.draw0.scissor1, 0x41);
        GsPkt_PutRegInline(*(u64 *)&gs_dbuff.draw0.xyoffset1, 0x19);
    }
    GsPkt_PutRegInline(0x50000, 0x48);
    GsPkt_PutRegInline(0, 9);
    GsPkt_PutRegInline(0x48, 0x43);
    GsPkt_EndADInline();
}

static inline void GsPkt_UpdateAltView(void) {
    if ((u32)((gs_pkt.cur - gs_pkt.base) / 32) < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
}

static inline void GsPkt_PushLayerInline(s32 off) {
    if (gs_pkt.wp) {
        GsPkt_CloseChain();
    }
    gs_pkt.cur = gs_pkt.base + off;
    gs_pkt.stack[gs_pkt.depth] = gs_pkt.cur;
    gs_pkt.depth++;
    GsPkt_UpdateAltView();
}

static inline void GsPkt_PopLayerInline(void) {
    if (gs_pkt.wp) {
        GsPkt_CloseChain();
    }
    gs_pkt.depth--;
    gs_pkt.cur = gs_pkt.stack[gs_pkt.depth];
    GsPkt_UpdateAltView();
}

void GsPkt_DrawFadeRect(s32 color) {
    Qword test;
    Qword zbuf;
    s32 dst;

    GsPkt_PushLayerInline(0x1C0);
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }
    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 0x20;
    test.d[0] = 0x30000;
    test.d[1] = 0x47;
    dst = gs_pkt.wp;
    gs_pkt.wp = dst + 0x10;
    *(Qword *)dst = test;
    zbuf.d[0] = 0x3A000118;
    zbuf.d[1] = 0x4E;
    dst = gs_pkt.wp;
    gs_pkt.wp = dst + 0x10;
    *(Qword *)dst = zbuf;
    GsPkt_Flush();
    Draw_Rect(0, 0, 0x280, 0x1C0, color);
    GsPkt_PopLayerInline();
    LightTex_ResetBound();
}

static inline void GsPkt_BeginADInline(void) {
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }
    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 0x20;
}

static inline void GsPkt_SetRegInline(s32 reg, u64 data) {
    Qword qw;
    Qword *dst;

    qw.d[0] = data;
    qw.d[1] = reg;
    dst = (Qword *)gs_pkt.wp;
    gs_pkt.wp = (s32)(dst + 1);
    *dst = qw;
}

void GsPkt_DrawClearRect(void) {
    GsPkt_PushLayerInline(0x1C0);
    GsPkt_BeginADInline();
    GsPkt_SetRegInline(0x47, 0x30000);
    GsPkt_SetRegInline(0x4E, 0x3A000118);
    GsPkt_Flush();
    Draw_Rect(0, 0, 0x280, 0x1C0, gs_clear_color);
    GsPkt_PopLayerInline();
    LightTex_ResetBound();
}

s32 Gfx_SphereInFrustum(Vec *sphere_in) {
    f32 *sphere = (f32 *)sphere_in;
    f32 pos[4];
    f32 *pw;
    f32 radius;
    f32 x_pos, x_neg, y_pos, y_neg, gx_pos, gx_neg, gy_pos, gy_neg;

    radius = sphere[3];
    sceVu0CopyVector(pos, sphere);
    pw = &pos[3];
    *pw = 1.0f;
    if (gs_alt_view != 0) {
        sceVu0ApplyMatrix(pos, &frustum_mtx_alt, pos);
    } else {
        sceVu0ApplyMatrix(pos, &frustum_mtx, pos);
    }
    x_pos = pos[0] * frustum_x + *pw * frustum_xw;
    x_neg = pos[0] * -frustum_x + *pw * frustum_xw;
    y_pos = pos[1] * frustum_y + *pw * frustum_yw;
    y_neg = pos[1] * -frustum_y + *pw * frustum_yw;
    gx_pos = pos[0] * guard_x + *pw * guard_xw;
    gx_neg = pos[0] * -guard_x + *pw * guard_xw;
    gy_pos = pos[1] * guard_y + *pw * guard_yw;
    gy_neg = pos[1] * -guard_y + *pw * guard_yw;
    if (x_pos + radius < 0.0f) {
        return -1;
    }
    if (x_neg + radius < 0.0f) {
        return -1;
    }
    if (y_pos + radius < 0.0f) {
        return -1;
    }
    if (y_neg + radius < 0.0f) {
        return -1;
    }
    if (*pw + radius < 0.0f) {
        return -1;
    }
    if (!(*pw - radius <= cull_far)) {
        return -1;
    }
    if (!(x_pos - radius <= 0.0f || x_neg - radius <= 0.0f || y_pos - radius <= 0.0f ||
                y_neg - radius <= 0.0f)) {
        return 0;
    }
    if (!(gx_pos - radius <= 0.0f || gx_neg - radius <= 0.0f || gy_pos - radius <= 0.0f ||
                gy_neg - radius <= 0.0f)) {
        return 1;
    }
    return 2;
}

void Gfx_SetCullFar(f32 far) {
    cull_far = far;
}

void GsPkt_AddRegData(u32 reg, u64 data) {
    DmaTag qw;
    DmaTag *dst;

    qw.d[0] = data;
    qw.d[1] = reg;
    dst = (*(DmaTag **)&gs_pkt.wp);
    (*(DmaTag **)&gs_pkt.wp) = dst + 1;
    *dst = qw;
}

void GsPkt_EndADDirect(void) {
    Qword dmatag;
    Qword giftag;
    s32 nloop;
    s32 hdr;

    hdr = gs_pkt.tag;
    nloop = (gs_pkt.wp - hdr) / 16 - 2;
    dmatag.q = 0;
    dmatag.w[1] = 0;
    dmatag.w[0] = (nloop + 1) | 0x10000000;
    dmatag.w[3] = (nloop + 1) | 0x51000000;
    *(Qword *)hdr = dmatag;
    giftag.q = 0;
    giftag.d[0] = (u64)(u32)nloop | (0x8000 | ((u64)0x10000000 << 32));
    giftag.d[1] = 0xE;
    *(Qword *)(gs_pkt.tag + 0x10) = giftag;
}

void GsPkt_BeginADDirect(void) {
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }
    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 0x20;
}

void GsPkt_PushTag(DmaTag *pkt) {
    DmaTag tag;

    tag.q = 0;
    tag.s.id = 0x20000000;
    tag.s.addr = gs_pkt.next & 0x0FFFFFFF;
    *pkt = tag;
    tag.q = 0;
    tag.s.id = 0x20000000;
    tag.s.addr = (u32)(pkt + 1) & 0x0FFFFFFF;
    *(*(DmaTag **)&gs_pkt.wp) = tag;
    gs_pkt.next = gs_pkt.wp + 0x10;
    (*(DmaTag **)&gs_pkt.wp) = 0;
}

void GsPkt_Nop(void) {}

s32 GsPkt_AllocDirect(s32 qwc) {
    s32 ptr = gs_pkt.wp;

    if (ptr == 0) {
        ptr = gs_pkt.next;
        gs_pkt.wp = ptr;
    }
    gs_pkt.wp += qwc * 0x10;
    return ptr;
}

void GsPkt_SetReg(s32 reg_in, u64 data) {
    u32 reg = (u32)reg_in;
    DmaTag qw;
    DmaTag *dst;

    qw.d[0] = data;
    qw.d[1] = reg;
    dst = (DmaTag *)gs_pkt.wp;
    gs_pkt.wp = (s32)(dst + 1);
    *dst = qw;
}

void GsPkt_EndAD(void) {
    Qword dmatag;
    Qword giftag;
    s32 nloop;
    s32 hdr;

    hdr = gs_pkt.tag;
    nloop = (gs_pkt.wp - hdr) / 16 - 2;
    dmatag.q = 0;
    dmatag.w[1] = 0;
    dmatag.w[0] = (nloop + 1) | 0x10000000;
    dmatag.w[3] = (nloop + 1) | 0x51000000;
    *(Qword *)hdr = dmatag;
    giftag.q = 0;
    giftag.d[0] = (u64)(u32)nloop | (0x8000 | ((u64)0x10000000 << 32));
    giftag.d[1] = 0xE;
    *(Qword *)(gs_pkt.tag + 0x10) = giftag;
}

void GsPkt_Flush(void) {
    s32 nloop;
    DmaTag tag;
    DmaTag entry;
    s8 *layer;

    nloop = (gs_pkt.wp - gs_pkt.tag) / 16 - 2;
    layer = (s8 *)gs_pkt.cur;
    entry.q = *(u128 *)(layer + 0x10);
    tag.q = 0;
    tag.s.id = (nloop + 1) | 0x20000000;
    tag.s.addr = entry.s.first;
    tag.w[3] = (nloop + 1) | 0x51000000;
    *(DmaTag *)gs_pkt.tag = tag;
    tag.q = 0;
    tag.d[0] = (u64)(u32)nloop | (0x8000 | ((u64)0x10000000 << 32));
    tag.d[1] = 0xE;
    *(DmaTag *)(gs_pkt.tag + 0x10) = tag;
    tag = *entry.s.last;
    tag.s.addr = gs_pkt.next & 0x0FFFFFFF;
    *entry.s.last = tag;
    entry.s.last = (DmaTag *)gs_pkt.next;
    *(u128 *)(layer + 0x10) = entry.q;
    gs_pkt.tag = 0;
    gs_pkt.next = gs_pkt.wp;
}

void GsPkt_BeginAD(void) {
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }
    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 0x20;
}

void GsPkt_SetLayerB(s32 layer, s32 slot) {
    GsPkt_PushLayerInline(((slot + 0x10) + layer * 0x220) * 32);
}

void GsPkt_SetLayer(s32 layer, s32 slot) {
    GsPkt_PushLayerInline((slot + 0x210 + layer * 0x220) * 32);
}

void GsPkt_SetLayerRange(s32 layer, s32 slot) {
    if (gs_pkt.wp != 0) {
        GsPkt_CloseChain();
    }
    gs_pkt.cur = gs_pkt.base + (0xE - slot + layer * 0x220) * 32;
    gs_pkt.stack[gs_pkt.depth] = gs_pkt.cur;
    gs_pkt.depth++;
    if ((u32)((gs_pkt.cur - gs_pkt.base) / 32) < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
}

void GsPkt_SetLayerTop(s32 layer) {
    if (gs_pkt.wp != 0) {
        GsPkt_CloseChain();
    }
    gs_pkt.cur = gs_pkt.base + (layer * 0x220 + 0xF) * 32;
    gs_pkt.stack[gs_pkt.depth] = gs_pkt.cur;
    gs_pkt.depth++;
    if ((u32)((gs_pkt.cur - gs_pkt.base) / 32) < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
}

void GsPkt_CloseChain(void) {
    s8 *layer;
    DmaTag tag;
    DmaTag entry;
    DmaTag *end;
    GsPacket *pkt = &gs_pkt;

    if (gs_pkt.wp != 0) {
        layer = (s8 *)pkt->cur;
        entry.q = *(u128 *)(layer + 0x10);
        tag.q = 0;
        tag.s.id = 0x20000000;
        tag.s.addr = entry.s.first;
        *(DmaTag *)pkt->wp = tag;
        tag = *entry.s.last;
        tag.s.addr = pkt->next & 0x0FFFFFFF;
        *entry.s.last = tag;
        entry.s.last = (DmaTag *)pkt->wp;
        *(u128 *)(layer + 0x10) = entry.q;
        end = (DmaTag *)pkt->wp + 1;
        pkt->wp = (s32)end;
        pkt->next = (s32)end;
        pkt->wp = 0;
    }
}

void GsPkt_Commit(void) {}

void *GsPkt_Alloc(s32 qwc) {
    s32 ptr = gs_pkt.wp;

    if (ptr == 0) {
        ptr = gs_pkt.next;
        gs_pkt.wp = ptr;
    }
    gs_pkt.wp += qwc * 0x10;
    return (void *)ptr;
}

s32 GsPkt_GetUsedQw(void) {
    return (gs_pkt.next - gs_pkt.start) / 16;
}

void GsPkt_ResetLayer(void) {
    gs_pkt.depth = -1;
}

void GsPkt_UploadMatrices(void *src_in) {
    s32 src = (s32)src_in;
    DmaTag tag;
    DmaTag *dst = (DmaTag *)gs_pkt.wp;

    if (dst == 0) {
        dst = (DmaTag *)gs_pkt.next;
        gs_pkt.wp = (s32)dst;
    }
    tag.q = 0;
    gs_pkt.wp += 0x10;
    tag.s.id = 0x30000010;
    tag.s.addr = src;
    tag.w[3] = 0x6C100000;
    dst->q = tag.q;
    GsPkt_CloseChain();
}

void Gfx_BeginFramePacket(void) {
    u128 *dst;
    Qword tag;

    gs_pkt.start = (s32)((u128 *)gs_pkt.base + 0x1982);
    FlushCache(0);
    Dma_SprCopy((void *)(gs_pkt.base & 0x0FFFFFFF), (void *)((gs_pkt.base - 0x19820) & 0x0FFFFFFF),
            0x1982);
    gs_pkt.wp = 0;
    gs_pkt.tag = 0;
    gs_pkt.depth = 0;
    gs_pkt.next = gs_pkt.start;
    GsPkt_PushLayerInline(0x1E0);
    GsPkt_PushLayerInline(0x40);
    if (!(dst = (u128 *)gs_pkt.wp)) {
        dst = (u128 *)gs_pkt.next;
        gs_pkt.wp = (s32)dst;
    }
    gs_pkt.wp += 0x50;
    tag.q = 0;
    tag.w[0] = 0x30000010;
    tag.w[1] = (u32)frame_world_screen;
    tag.w[3] = 0x6C100000;
    dst[0] = tag.q;
    tag.q = 0;
    tag.w[0] = 0x30000004;
    tag.w[1] = (u32)&frame_view;
    tag.w[3] = 0x6C040010;
    dst[1] = tag.q;
    if (!Game_IsHudShown()) {
        gs_packet_sbss_00201F30 += 0.02f;
    }
    if (!(gs_packet_sbss_00201F30 <= 1.0f)) {
        gs_packet_sbss_00201F30 -= 1.0f;
    }
    gs_packet_bss_002F1120[0] = *(s32 *)&gs_packet_sbss_00201F30;
    gs_packet_bss_002F1120[1] = *(s32 *)&gs_packet_sdata_00201C64;
    gs_packet_bss_002F1120[2] = *(s32 *)&gs_packet_sdata_00201C68;
    gs_packet_bss_002F1120[3] = *(s32 *)&gs_packet_sdata_00201C6C;
    tag.q = 0;
    tag.w[0] = 0x30000001;
    tag.w[1] = (u32)gs_packet_bss_002F1120;
    tag.w[3] = 0x6C01005B;
    dst[2] = tag.q;
    if (!Game_IsHudShown()) {
        gs_packet_sbss_00201F34 += 0.02f;
    }
    if (!(gs_packet_sbss_00201F34 <= 1.0f)) {
        gs_packet_sbss_00201F34 -= 1.0f;
    }
    gs_packet_bss_002F1130[0] = *(s32 *)&gs_packet_sbss_00201F34;
    gs_packet_bss_002F1130[1] = *(s32 *)&gs_packet_sdata_00201C70;
    gs_packet_bss_002F1130[2] = *(s32 *)&gs_packet_sdata_00201C74;
    gs_packet_bss_002F1130[3] = *(s32 *)&gs_packet_sdata_00201C78;
    tag.q = 0;
    tag.w[0] = 0x30000001;
    tag.w[1] = (u32)gs_packet_bss_002F1130;
    tag.w[3] = 0x6C01005E;
    dst[3] = tag.q;
    gs_packet_bss_002F1140[0] = 0x8001 | ((u64)0x10000000 << 32);
    gs_packet_bss_002F1140[1] = 6 | ((u64)-1 << 32);
    gs_packet_bss_002F1140[2] = 0x20016BC0 | ((u64)0xE << 32);
    gs_packet_bss_002F1140[3] = 0;
    tag.q = 0;
    tag.w[0] = 0x30000002;
    tag.w[1] = (u32)gs_packet_bss_002F1140;
    tag.w[3] = 0x6C02005C;
    dst[4] = tag.q;
    GsPkt_CloseChain();
    Gfx_BuildViewMatrices();
    GsPkt_PopLayerInline();
    LightTex_ResetBound();
}

static inline void Gfx_FrustumPlane(f32 extent, f32 projection, f32 *depth, f32 *axis) {
    f32 inv_len;

    *depth = extent / projection;
    inv_len = 1.0f / sqrtf(1.0f + *depth * *depth);
    *axis = inv_len;
    *depth *= inv_len;
}

static inline void Gfx_ClipProjection(Mtx *mtx) {
    mtx->m[0].x = 1.0f;
    mtx->m[1].y = 1.0f;
    mtx->m[2].x = 0.0f;
    mtx->m[2].y = 0.0f;
}

static void Gfx_BuildViewMatrices(void) {
    Mtx projection;
    Mtx clip;
    Mtx view;
    Mtx view_alt;
    Mtx shift;

    sceVu0CopyMatrix(&projection, &frame_view_screen);
    Gfx_FrustumPlane(320.0f, projection.m[0].x, &frustum_xw, &frustum_x);
    Gfx_FrustumPlane(224.0f, projection.m[1].y, &frustum_yw, &frustum_y);
    Gfx_FrustumPlane(2000.0f, projection.m[0].x, &guard_xw, &guard_x);
    Gfx_FrustumPlane(2000.0f, projection.m[1].y, &guard_yw, &guard_y);
    sceVu0CopyMatrix(&view, &frame_view);
    sceVu0CopyMatrix(&view_alt, &frame_view_flip);
    if (recenter_state == -1) {
        sceVu0CopyMatrix(&shift, &mtx_identity);
        sceVu0ScaleVector(&shift.m[3], &recenter_offset, 1.0f);
        shift.m[3].w = 1.0f;
        sceVu0MulMatrix(&view, &view, &shift);
        sceVu0MulMatrix(&view_alt, &view_alt, &shift);
        recenter_state = 0;
    }
    sceVu0CopyMatrix(&mdl_draw_with_overlay_bss_002F15C0, &view);
    sceVu0CopyMatrix(&clip, &frame_view_screen);
    Gfx_ClipProjection(&clip);
    sceVu0MulMatrix(&frustum_mtx, &clip, &view);
    sceVu0CopyMatrix(&clip, &game_main_bss_002F1740);
    Gfx_ClipProjection(&clip);
    sceVu0MulMatrix(&frustum_mtx_alt, &clip, &view_alt);
}

void Gfx_SendPacket(void) {
    if (gs_pkt.next != 0) {
        FlushCache(0);
        sceGsSyncPath(0, 0);
        while (*D1_CHCR & 0x100) {
        }
        FlushCache(0);
        *D1_QWC = 0;
        *D1_MADR = 0;
        *D1_TADR = gs_pkt.base & 0x0FFFFFFF;
        *D1_CHCR = 0x145;
        if (gs_pkt.base == gs_pkt.bufs[0]) {
            gs_pkt.base = gs_pkt.bufs[1];
        } else {
            gs_pkt.base = gs_pkt.bufs[0];
        }
        gs_packet_sent = 1;
    }
}

void Gfx_FlipBuffers(void) {
    Res_Update();
    if (gs_packet_sent == 1) {
        gs_packet_sent = 0;
        sceGsSyncPath(0, 0);
        while (*D1_CHCR & 0x100) {
        }
        sceGsSyncPath(0, 0);
        Timer_GetTicks();
        while (sceGsSyncV(0) != 1) {
        }
        gs_dbuff.clear1.rgbaq = gs_dbuff.clear0.rgbaq = (*(u32 *)&gs_clear_color);
        FlushCache(0);
        sceGsSwapDBuff(&gs_dbuff, gs_dbuff_index);
        FlushCache(0);
        sceGsSwapDBuff(&gs_dbuff_ctxt2, gs_dbuff_index);
        gs_dbuff_index = !(gs_dbuff_index != 0);
        FlushCache(0);
    }
}

extern s8 D_4A0[];
extern s8 D_4B0[];
extern s8 D_1B90[];
extern s8 D_2710[];
extern s8 D_2770[];
extern s8 D_3C30[];
extern s8 D_3C70[];

static inline void Gfx_InitLayerChain(u32 *p) {
    s32 i;

    for (i = 0; i < 0xCC0; i++, p += 8) {
        ((u128 *)p)[0] = 0;
        ((u128 *)p)[1] = 0;
        p[0] = 0x20000000;
        p[1] = (u32)(p + 8) & 0x0FFFFFFF;
        p[6] = (u32)p;
        p[7] = (u32)(p + 8) & 0x0FFFFFFF;
    }
    *(u128 *)p = 0x70000000;
}

void Gfx_UploadVu1Program(s32 buf_in, s32 size_in) {
    u32 buf = (u32)buf_in;
    u32 size = (u32)size_in;
    s32 i;
    u32 *p;
    sceDmaChan *ch;

    gs_pkt.buf = buf;
    gs_pkt.size = size;
    gs_pkt.start = 0;
    gs_pkt.next = 0;
    gs_pkt.unk_64 = ((size >> 5) - 0x1982) >> 1;
    gs_pkt.wp = 0;
    gs_pkt.tag = 0;
    gs_pkt.bufs[0] = (buf + 0x19820) | 0x20000000;
    gs_pkt.bufs[1] = (buf + 0x33040 + gs_pkt.unk_64 * 32) | 0x20000000;
    gs_pkt.depth = -1;
    gs_pkt.base = gs_pkt.bufs[1];
    ch = sceDmaGetChan(1);
    ch->chcr.TTE = 1;
    sceDmaSend(ch, vu1_program);
    while (*D1_CHCR & 0x100) {
    }
    mdl_emit_strip_d_sbss_00201F54 = (u32)(D_4A0 - 0x4A0) >> 3;
    model_emit_sbss_00201F50 = (u32)D_4A0 >> 3;
    model_emit_sbss_00201F4C = (u32)D_4B0 >> 3;
    model_draw_sbss_00201F48 = (u32)D_1B90 >> 3;
    gfx_upload_sbss_00201F44 = (u32)D_2710 >> 3;
    vu1_billboard_addr = (u32)D_2770 >> 3;
    vu1_prim_addr = (u32)D_3C30 >> 3;
    gfx_upload_sbss_00201F38 = (u32)D_3C70 >> 3;
    Gfx_InitLayerChain((u32 *)gs_pkt.bufs[0]);
    Gfx_InitLayerChain((u32 *)gs_pkt.bufs[1]);
    FlushCache(0);
    Dma_SprCopy((void *)((gs_pkt.bufs[0] - 0x19820) & 0x0FFFFFFF),
            (void *)(gs_pkt.bufs[0] & 0x0FFFFFFF), 0x1982);
    Dma_SprCopy((void *)((gs_pkt.bufs[1] - 0x19820) & 0x0FFFFFFF),
            (void *)(gs_pkt.bufs[1] & 0x0FFFFFFF), 0x1982);
}

void Gfx_Nop(void) {}

void GsPkt_EndLayer(void) {
    s32 off;
    s32 entry_idx;

    if (gs_pkt.wp != 0) {
        GsPkt_CloseChain();
    }
    gs_pkt.depth--;
    gs_pkt.cur = gs_pkt.stack[gs_pkt.depth];
    off = gs_pkt.cur - gs_pkt.base;
    entry_idx = off / 32;
    if ((u32)entry_idx < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
    LightTex_ResetBound();
}

void GsPkt_PushLayer(s32 slot) {
    s32 off;
    s32 entry_idx;

    if (gs_pkt.wp != 0) {
        GsPkt_CloseChain();
    }
    off = slot * 32;
    gs_pkt.cur = gs_pkt.base + off;
    gs_pkt.stack[gs_pkt.depth] = gs_pkt.cur;
    gs_pkt.depth++;
    off = gs_pkt.cur - gs_pkt.base;
    entry_idx = off / 32;
    if ((u32)entry_idx < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
}

s32 GsPkt_GetLayerCount(void) {
    return (gs_pkt.cur - gs_pkt.base) / 32;
}

s32 gs_packet_sent = -1;
s32 gs_clear_color = -0x80000000;
f32 cull_far = 3000.0f;
f32 gs_packet_sdata_00201C64 = 3.141592f;
f32 gs_packet_sdata_00201C68 = 3.0f;
f32 gs_packet_sdata_00201C6C = 0.03125f;
f32 gs_packet_sdata_00201C70 = 3.141592f;
f32 gs_packet_sdata_00201C74 = 3.0f;
f32 gs_packet_sdata_00201C78 = 0.03125f;
