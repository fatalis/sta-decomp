#include "game/map_object.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/map.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "sdk/libdma.h"
#include "sdk/eeregs.h"

void GsPkt_BeginFrame(void) {
    GsPkt_ResetFrame();
    GsPkt_Flush();
}

static void Gfx_BuildViewMatrices(void);

GsPacket gs_pkt;
FrameMatrices frame_mtx;
Mtx vu1_world_clip;
Mtx vu1_clip_screen;
Mtx vu1_proj_view_screen;
Mtx frame_view_clip;
Mtx frame_view;
Mtx frame_view_flip;
Mtx frustum_mtx;
Mtx frustum_mtx_alt;
Mtx view_mtx;
sceGsDBuff gs_dbuff;
sceGsDBuff gs_dbuff_ctxt2;
u64 vu1_wave_giftag[4];
s32 vu1_wave1_params[4];
s32 vu1_wave0_params[4];
f32 frustum_xw;
f32 frustum_x;
f32 frustum_yw;
f32 frustum_y;
f32 guard_xw;
f32 guard_x;
f32 guard_yw;
f32 guard_y;
u32 vu1_mesh_setup_addr;
u32 vu1_mesh_light_tex_addr;
u32 vu1_mesh_clip_addr;
s32 vu1_mesh_noclip_addr;
u32 vu1_entry_2710_addr;
s32 vu1_billboard_addr;
s32 vu1_prim_addr;
u32 vu1_entry_3C70_addr;
f32 vu1_wave1_phase;
f32 vu1_wave0_phase;
s32 gs_dbuff_index;
s32 gs_alt_view;

static inline void GsPkt_PutRegInline(u64 data, u64 reg) {
    Qword qw;
    Qword *dst;

    qw.d[0] = data;
    qw.d[1] = reg;
    dst = (gs_pkt.wp += 1) - 1;
    *dst = qw;
}

static inline void GsPkt_EndADInline(void) {
    Qword dmatag;
    Qword giftag;
    s32 nloop;
    Qword *hdr;

    hdr = gs_pkt.tag;
    nloop = gs_pkt.wp - hdr - 2;
    dmatag.q = 0;
    dmatag.w[1] = 0;
    dmatag.w[0] = (nloop + 1) | 0x10000000;
    dmatag.w[3] = (nloop + 1) | 0x51000000;
    *hdr = dmatag;
    giftag.q = 0;
    giftag.d[0] = (u64)(u32)nloop | (0x8000 | ((u64)0x10000000 << 32));
    giftag.d[1] = 0xE;
    gs_pkt.tag[1] = giftag;
}

void GsPkt_ResetFrame(void) {
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }

    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 2;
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
    if ((u32)(gs_pkt.cur - gs_pkt.base) < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
}

static inline void GsPkt_PushLayerInline(s32 slot) {
    if (gs_pkt.wp) {
        GsPkt_CloseChain();
    }

    gs_pkt.cur = gs_pkt.base + slot;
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
    Qword *dst;

    GsPkt_PushLayerInline(0xE);
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }

    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 2;
    test.d[0] = 0x30000;
    test.d[1] = 0x47;
    dst = gs_pkt.wp;
    gs_pkt.wp = dst + 1;
    *dst = test;
    zbuf.d[0] = 0x3A000118;
    zbuf.d[1] = 0x4E;
    dst = gs_pkt.wp;
    gs_pkt.wp = dst + 1;
    *dst = zbuf;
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
    gs_pkt.wp += 2;
}

static inline void GsPkt_SetRegInline(s32 reg, u64 data) {
    Qword qw;
    Qword *dst;

    qw.d[0] = data;
    qw.d[1] = reg;
    dst = gs_pkt.wp;
    gs_pkt.wp = dst + 1;
    *dst = qw;
}

void GsPkt_DrawClearRect(void) {
    GsPkt_PushLayerInline(0xE);
    GsPkt_BeginADInline();
    GsPkt_SetRegInline(0x47, 0x30000);
    GsPkt_SetRegInline(0x4E, 0x3A000118);
    GsPkt_Flush();
    Draw_Rect(0, 0, 0x280, 0x1C0, gs_clear_color);
    GsPkt_PopLayerInline();
    LightTex_ResetBound();
}

s32 Gfx_SphereInFrustum(Vec *sphere) {
    Vec pos;
    f32 *pw;
    f32 radius;
    f32 x_pos, x_neg, y_pos, y_neg, gx_pos, gx_neg, gy_pos, gy_neg;

    radius = sphere->w;
    sceVu0CopyVector(&pos, sphere);
    pw = &pos.w;
    *pw = 1.0f;
    if (gs_alt_view != 0) {
        sceVu0ApplyMatrix(&pos, &frustum_mtx_alt, &pos);
    } else {
        sceVu0ApplyMatrix(&pos, &frustum_mtx, &pos);
    }

    x_pos = pos.x * frustum_x + *pw * frustum_xw;
    x_neg = pos.x * -frustum_x + *pw * frustum_xw;
    y_pos = pos.y * frustum_y + *pw * frustum_yw;
    y_neg = pos.y * -frustum_y + *pw * frustum_yw;
    gx_pos = pos.x * guard_x + *pw * guard_xw;
    gx_neg = pos.x * -guard_x + *pw * guard_xw;
    gy_pos = pos.y * guard_y + *pw * guard_yw;
    gy_neg = pos.y * -guard_y + *pw * guard_yw;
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
    Qword qw;
    Qword *dst;

    qw.d[0] = data;
    qw.d[1] = reg;
    dst = gs_pkt.wp;
    gs_pkt.wp = dst + 1;
    *dst = qw;
}

void GsPkt_EndADDirect(void) {
    Qword dmatag;
    Qword giftag;
    s32 nloop;
    Qword *hdr;

    hdr = gs_pkt.tag;
    nloop = gs_pkt.wp - hdr - 2;
    dmatag.q = 0;
    dmatag.w[1] = 0;
    dmatag.w[0] = (nloop + 1) | 0x10000000;
    dmatag.w[3] = (nloop + 1) | 0x51000000;
    *hdr = dmatag;
    giftag.q = 0;
    giftag.d[0] = (u64)(u32)nloop | (0x8000 | ((u64)0x10000000 << 32));
    giftag.d[1] = 0xE;
    gs_pkt.tag[1] = giftag;
}

void GsPkt_BeginADDirect(void) {
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }

    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 2;
}

void GsPkt_PushTag(DmaTag *pkt) {
    DmaTag tag;

    tag.q = 0;
    tag.s.id = 0x20000000;
    tag.s.addr = EE_PHYS(gs_pkt.next);
    *pkt = tag;
    tag.q = 0;
    tag.s.id = 0x20000000;
    tag.s.addr = EE_PHYS(pkt + 1);
    *(DmaTag *)gs_pkt.wp = tag;
    gs_pkt.next = gs_pkt.wp + 1;
    gs_pkt.wp = 0;
}

void GsPkt_Nop(void) {}

void *GsPkt_AllocDirect(s32 qwc) {
    Qword *ptr = gs_pkt.wp;

    if (ptr == 0) {
        ptr = gs_pkt.next;
        gs_pkt.wp = ptr;
    }

    gs_pkt.wp += qwc;

    return ptr;
}

void GsPkt_SetReg(s32 reg_in, u64 data) {
    u32 reg = (u32)reg_in;
    Qword qw;
    Qword *dst;

    qw.d[0] = data;
    qw.d[1] = reg;
    dst = gs_pkt.wp;
    gs_pkt.wp = dst + 1;
    *dst = qw;
}

void GsPkt_EndAD(void) {
    Qword dmatag;
    Qword giftag;
    s32 nloop;
    Qword *hdr;

    hdr = gs_pkt.tag;
    nloop = gs_pkt.wp - hdr - 2;
    dmatag.q = 0;
    dmatag.w[1] = 0;
    dmatag.w[0] = (nloop + 1) | 0x10000000;
    dmatag.w[3] = (nloop + 1) | 0x51000000;
    *hdr = dmatag;
    giftag.q = 0;
    giftag.d[0] = (u64)(u32)nloop | (0x8000 | ((u64)0x10000000 << 32));
    giftag.d[1] = 0xE;
    gs_pkt.tag[1] = giftag;
}

void GsPkt_Flush(void) {
    s32 nloop;
    DmaTag tag;
    DmaTag entry;
    GsLayer *layer;

    nloop = gs_pkt.wp - gs_pkt.tag - 2;
    layer = gs_pkt.cur;
    entry.q = layer->chain.q;
    tag.q = 0;
    tag.s.id = (nloop + 1) | 0x20000000;
    tag.s.addr = entry.s.first;
    tag.w[3] = (nloop + 1) | 0x51000000;
    *(DmaTag *)gs_pkt.tag = tag;
    tag.q = 0;
    tag.d[0] = (u64)(u32)nloop | (0x8000 | ((u64)0x10000000 << 32));
    tag.d[1] = 0xE;
    *(DmaTag *)&gs_pkt.tag[1] = tag;
    tag = *(DmaTag *)(uptr)entry.s.last;
    tag.s.addr = EE_PHYS(gs_pkt.next);
    *(DmaTag *)(uptr)entry.s.last = tag;
    entry.s.last = (u32)(uptr)gs_pkt.next;
    layer->chain.q = entry.q;
    gs_pkt.tag = 0;
    gs_pkt.next = gs_pkt.wp;
}

void GsPkt_BeginAD(void) {
    if (gs_pkt.wp == 0) {
        gs_pkt.wp = gs_pkt.next;
    }

    gs_pkt.tag = gs_pkt.wp;
    gs_pkt.wp += 2;
}

void GsPkt_SetLayerB(s32 layer, s32 slot) {
    GsPkt_PushLayerInline((slot + 0x10) + layer * 0x220);
}

void GsPkt_SetLayer(s32 layer, s32 slot) {
    GsPkt_PushLayerInline(slot + 0x210 + layer * 0x220);
}

void GsPkt_SetLayerRange(s32 layer, s32 slot) {
    if (gs_pkt.wp != 0) {
        GsPkt_CloseChain();
    }

    gs_pkt.cur = gs_pkt.base + (0xE - slot + layer * 0x220);
    gs_pkt.stack[gs_pkt.depth] = gs_pkt.cur;
    gs_pkt.depth++;
    if ((u32)(gs_pkt.cur - gs_pkt.base) < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
}

void GsPkt_SetLayerTop(s32 layer) {
    if (gs_pkt.wp != 0) {
        GsPkt_CloseChain();
    }

    gs_pkt.cur = gs_pkt.base + (layer * 0x220 + 0xF);
    gs_pkt.stack[gs_pkt.depth] = gs_pkt.cur;
    gs_pkt.depth++;
    if ((u32)(gs_pkt.cur - gs_pkt.base) < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
}

void GsPkt_CloseChain(void) {
    GsLayer *layer;
    DmaTag tag;
    DmaTag entry;
    Qword *end;
    GsPacket *pkt = &gs_pkt;

    if (gs_pkt.wp != 0) {
        layer = pkt->cur;
        entry.q = layer->chain.q;
        tag.q = 0;
        tag.s.id = 0x20000000;
        tag.s.addr = entry.s.first;
        *(DmaTag *)pkt->wp = tag;
        tag = *(DmaTag *)(uptr)entry.s.last;
        tag.s.addr = EE_PHYS(pkt->next);
        *(DmaTag *)(uptr)entry.s.last = tag;
        entry.s.last = (u32)(uptr)pkt->wp;
        layer->chain.q = entry.q;
        end = pkt->wp + 1;
        pkt->wp = end;
        pkt->next = end;
        pkt->wp = 0;
    }
}

void GsPkt_Commit(void) {}

/* PORTING: nothing bounds a frame's packets: Gfx_UploadVu1Program splits the region into two
   buffers, and a frame that emits more than one holds runs into the next. A host whose packets
   differ in size should bound the allocation. */
void *GsPkt_Alloc(s32 qwc) {
    Qword *ptr = gs_pkt.wp;

    if (ptr == 0) {
        ptr = gs_pkt.next;
        gs_pkt.wp = ptr;
    }

    gs_pkt.wp += qwc;

    return ptr;
}

s32 GsPkt_GetUsedQw(void) {
    return gs_pkt.next - gs_pkt.start;
}

void GsPkt_ResetLayer(void) {
    gs_pkt.depth = -1;
}

void GsPkt_UploadMatrices(void *src_in) {
    s32 src = (sptr)src_in;
    DmaTag tag;
    Qword *dst = gs_pkt.wp;

    if (dst == 0) {
        dst = gs_pkt.next;
        gs_pkt.wp = dst;
    }

    tag.q = 0;
    gs_pkt.wp += 1;
    tag.s.id = 0x30000010;
    tag.s.addr = src;
    tag.w[3] = 0x6C100000;
    dst->q = tag.q;
    GsPkt_CloseChain();
}

void Gfx_BeginFramePacket(void) {
    Qword *dst;
    Qword tag;

    gs_pkt.start = (Qword *)(gs_pkt.base + 0xCC1);
    FlushCache(0);
    Dma_SprCopy((void *)EE_PHYS(gs_pkt.base), (void *)EE_PHYS((uptr)gs_pkt.base - 0x19820), 0x1982);
    gs_pkt.wp = 0;
    gs_pkt.tag = 0;
    gs_pkt.depth = 0;
    gs_pkt.next = gs_pkt.start;
    GsPkt_PushLayerInline(0xF);
    GsPkt_PushLayerInline(2);
    if (!(dst = gs_pkt.wp)) {
        dst = gs_pkt.next;
        gs_pkt.wp = dst;
    }

    gs_pkt.wp += 5;
    tag.q = 0;
    tag.w[0] = 0x30000010;
    tag.w[1] = (uptr)frame_mtx.world_screen;
    tag.w[3] = 0x6C100000;
    dst[0].q = tag.q;
    tag.q = 0;
    tag.w[0] = 0x30000004;
    tag.w[1] = (uptr)&frame_view;
    tag.w[3] = 0x6C040010;
    dst[1].q = tag.q;
    if (!Game_IsPaused()) {
        vu1_wave0_phase += 0.02f;
    }

    if (!(vu1_wave0_phase <= 1.0f)) {
        vu1_wave0_phase -= 1.0f;
    }

    vu1_wave0_params[0] = *(s32 *)&vu1_wave0_phase;
    vu1_wave0_params[1] = *(s32 *)&vu1_wave0_pi;
    vu1_wave0_params[2] = *(s32 *)&vu1_wave0_freq;
    vu1_wave0_params[3] = *(s32 *)&vu1_wave0_amp;
    tag.q = 0;
    tag.w[0] = 0x30000001;
    tag.w[1] = (uptr)vu1_wave0_params;
    tag.w[3] = 0x6C01005B;
    dst[2].q = tag.q;
    if (!Game_IsPaused()) {
        vu1_wave1_phase += 0.02f;
    }

    if (!(vu1_wave1_phase <= 1.0f)) {
        vu1_wave1_phase -= 1.0f;
    }

    vu1_wave1_params[0] = *(s32 *)&vu1_wave1_phase;
    vu1_wave1_params[1] = *(s32 *)&vu1_wave1_pi;
    vu1_wave1_params[2] = *(s32 *)&vu1_wave1_freq;
    vu1_wave1_params[3] = *(s32 *)&vu1_wave1_amp;
    tag.q = 0;
    tag.w[0] = 0x30000001;
    tag.w[1] = (uptr)vu1_wave1_params;
    tag.w[3] = 0x6C01005E;
    dst[3].q = tag.q;
    vu1_wave_giftag[0] = 0x8001 | ((u64)0x10000000 << 32);
    vu1_wave_giftag[1] = 6 | ((u64)-1 << 32);
    vu1_wave_giftag[2] = 0x20016BC0 | ((u64)0xE << 32);
    vu1_wave_giftag[3] = 0;
    tag.q = 0;
    tag.w[0] = 0x30000002;
    tag.w[1] = (uptr)vu1_wave_giftag;
    tag.w[3] = 0x6C02005C;
    dst[4].q = tag.q;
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

    sceVu0CopyMatrix(&projection, &frame_mtx.view_screen);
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

    sceVu0CopyMatrix(&view_mtx, &view);
    sceVu0CopyMatrix(&clip, &frame_mtx.view_screen);
    Gfx_ClipProjection(&clip);
    sceVu0MulMatrix(&frustum_mtx, &clip, &view);
    sceVu0CopyMatrix(&clip, &vu1_proj_view_screen);
    Gfx_ClipProjection(&clip);
    sceVu0MulMatrix(&frustum_mtx_alt, &clip, &view_alt);
}

/* PORTING: sends the chain at gs_pkt.base on the VIF1 DMA channel by register (source-chain mode)
   and waits on D1_CHCR. A host hands gs_pkt.base to its VU1/GS emulation instead. */
void Gfx_SendPacket(void) {
    if (gs_pkt.next != 0) {
        FlushCache(0);
        sceGsSyncPath(0, 0);
        while (*D1_CHCR & 0x100) {
        }

        FlushCache(0);
        *D1_QWC = 0;
        *D1_MADR = 0;
        *D1_TADR = EE_PHYS(gs_pkt.base);
        *D1_CHCR = 0x145;
        if (gs_pkt.base == gs_pkt.bufs[0]) {
            gs_pkt.base = gs_pkt.bufs[1];
        } else {
            gs_pkt.base = gs_pkt.bufs[0];
        }

        gs_packet_sent = 1;
    }
}

/* PORTING: sceGsSwapDBuff sets the privileged GS display registers. A host must present the frame
   from the displayed environment (gs_dbuff.disp) itself. */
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

        gs_dbuff.clear1.rgbaq = gs_dbuff.clear0.rgbaq = (u32)gs_clear_color;
        FlushCache(0);
        sceGsSwapDBuff(&gs_dbuff, gs_dbuff_index);
        FlushCache(0);
        sceGsSwapDBuff(&gs_dbuff_ctxt2, gs_dbuff_index);
        gs_dbuff_index = !(gs_dbuff_index != 0);
        FlushCache(0);
    }
}

static inline void Gfx_InitLayerChain(u32 *p) {
    s32 i;

    for (i = 0; i < 0xCC0; i++, p += 8) {
        ((u128 *)p)[0] = 0;
        ((u128 *)p)[1] = 0;
        p[0] = 0x20000000;
        p[1] = EE_PHYS(p + 8);
        p[6] = (uptr)p;
        p[7] = EE_PHYS(p + 8);
    }

    *(u128 *)p = 0x70000000;
}

void Gfx_UploadVu1Program(sptr buf_in, sptr size_in) {
    uptr buf = (uptr)buf_in;
    u32 size = (u32)size_in;
    sceDmaChan *ch;

    gs_pkt.buf = buf;
    gs_pkt.size = size;
    gs_pkt.start = 0;
    gs_pkt.next = 0;
    gs_pkt.unk_64 = ((size >> 5) - 0x1982) >> 1;
    gs_pkt.wp = 0;
    gs_pkt.tag = 0;
    /* PORTING: the vu1_*_entry symbols are absolute (config/linker_syms.txt): their addresses are
       VU1 micro-memory offsets, not data. A host must define them as such. */
    gs_pkt.bufs[0] = (GsLayer *)EE_UNCACHED(buf + 0x19820);
    gs_pkt.bufs[1] = (GsLayer *)EE_UNCACHED(buf + 0x33040 + gs_pkt.unk_64 * 32);
    gs_pkt.depth = -1;
    gs_pkt.base = gs_pkt.bufs[1];
    ch = sceDmaGetChan(1);
    ch->chcr.TTE = 1;
    sceDmaSend(ch, vu1_program);
    while (*D1_CHCR & 0x100) {
    }

    vu1_mesh_setup_addr = (uptr)(vu1_mesh_light_tex_entry - 0x4A0) >> 3;
    vu1_mesh_light_tex_addr = (uptr)vu1_mesh_light_tex_entry >> 3;
    vu1_mesh_clip_addr = (uptr)vu1_mesh_clip_entry >> 3;
    vu1_mesh_noclip_addr = (uptr)vu1_mesh_noclip_entry >> 3;
    vu1_entry_2710_addr = (uptr)vu1_entry_2710 >> 3;
    vu1_billboard_addr = (uptr)vu1_billboard_entry >> 3;
    vu1_prim_addr = (uptr)vu1_prim_entry >> 3;
    vu1_entry_3C70_addr = (uptr)vu1_entry_3C70 >> 3;
    Gfx_InitLayerChain((u32 *)gs_pkt.bufs[0]);
    Gfx_InitLayerChain((u32 *)gs_pkt.bufs[1]);
    FlushCache(0);
    Dma_SprCopy((void *)EE_PHYS((uptr)gs_pkt.bufs[0] - 0x19820), (void *)EE_PHYS(gs_pkt.bufs[0]),
            0x1982);
    Dma_SprCopy((void *)EE_PHYS((uptr)gs_pkt.bufs[1] - 0x19820), (void *)EE_PHYS(gs_pkt.bufs[1]),
            0x1982);
}

void Gfx_Nop(void) {}

void GsPkt_EndLayer(void) {
    s32 entry_idx;

    if (gs_pkt.wp != 0) {
        GsPkt_CloseChain();
    }

    gs_pkt.depth--;
    gs_pkt.cur = gs_pkt.stack[gs_pkt.depth];
    entry_idx = gs_pkt.cur - gs_pkt.base;
    if ((u32)entry_idx < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }

    LightTex_ResetBound();
}

void GsPkt_PushLayer(s32 slot) {
    s32 entry_idx;

    if (gs_pkt.wp != 0) {
        GsPkt_CloseChain();
    }

    gs_pkt.cur = gs_pkt.base + slot;
    gs_pkt.stack[gs_pkt.depth] = gs_pkt.cur;
    gs_pkt.depth++;
    entry_idx = gs_pkt.cur - gs_pkt.base;
    if ((u32)entry_idx < 0x660) {
        gs_alt_view = 1;
    } else {
        gs_alt_view = 0;
    }
}

s32 GsPkt_GetLayerCount(void) {
    return gs_pkt.cur - gs_pkt.base;
}

s32 gs_packet_sent = -1;
s32 gs_clear_color = -0x80000000;
f32 cull_far = 3000.0f;
f32 vu1_wave0_pi = 3.141592f;
f32 vu1_wave0_freq = 3.0f;
f32 vu1_wave0_amp = 0.03125f;
f32 vu1_wave1_pi = 3.141592f;
f32 vu1_wave1_freq = 3.0f;
f32 vu1_wave1_amp = 0.03125f;
