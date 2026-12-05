#include "common.h"
#include "game/ee.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/texture.h"
#include "sdk/eeregs.h"

u32 *DmaTag_Set(u64 *p, u16 qwc, s32 id) {
    p[1] = 0;
    p[0] = ((id & 7) << 28) | qwc;

    return (u32 *)(p + 2);
}

typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 30;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS;
} G;

static inline G *GifTag_BuildInline(
        G *p, u64 nloop, u64 eop, u64 pre, u64 prim, u64 flg, u64 nreg, u64 regs) {
    p->NLOOP = nloop;
    p->EOP = eop;
    p->pad16 = 0;
    p->PRE = pre;
    p->PRIM = prim;
    p->FLG = flg;
    p->NREG = nreg;
    p->REGS = regs;

    return p + 1;
}

u32 *GifTag_Build(void *p, s32 nloop, s32 eop, s32 prim, s32 flg, s32 nreg, u64 regs) {
    return (u32 *)GifTag_BuildInline(p, nloop, eop, prim != 0, prim, flg, nreg, regs);
}

u64 *GifTag_SetReg(u64 *p, u64 addr, u64 data) {
    p[0] = data;
    p[1] = addr;

    return p + 2;
}

u32 *Vec4i_Set(u32 *p, u32 x, u32 y, u32 z, u32 w) {
    p[0] = x;
    p[1] = y;
    p[2] = z;
    p[3] = w;

    return p + 4;
}

void Gs_DrawSpriteDirect(Rect *rect, u32 *uv, CreditsNode *node) {
    u64 tex0;
    void *p;

    if (rect->x0 < 0x280 && rect->y0 < 0xE0 && rect->x1 >= 0 && rect->y1 >= 0 &&
            rect->x0 != rect->x1 && rect->y0 != rect->y1) {
        Gs_UploadTim(node->data.tim, &tex0, 0);
        p = DmaTag_Set((void *)0x70000000, 0xA, 7);
        p = GifTag_Build(p, 1, 1, 0x5E, 0, 9, 0x52521EEEEULL);
        p = GifTag_SetReg(p, 8, 5);
        p = GifTag_SetReg(p, 0x47, 0x71001);
        p = GifTag_SetReg(p, 0x42, 0x44);
        p = GifTag_SetReg(p, 6, tex0);
        p = Vec4i_Set(p, (uptr)node->u.image.color[0], (uptr)node->u.image.color[1],
                (uptr)node->u.image.color[2], (uptr)node->u.image.color[3]);
        p = Vec4i_Set(p, uv[0], uv[1], 0x3F800000, 0);
        p = Vec4i_Set(p, (rect->x0 + 0x6C0) << 4, (rect->y0 / 2 + 0x790) << 4, 0x1000000, 0);
        p = Vec4i_Set(p, uv[2], uv[3], 0x3F800000, 0);
        p = Vec4i_Set(p, (rect->x1 + 0x6C0) << 4, (rect->y1 / 2 + 0x790) << 4, 0x1000000, 0);
        sceGsSyncPath(0, 0);
        *D2_QWC = 0;
        *D2_MADR = 0;
        *D2_TADR = 0xF0000000;
        FlushCache(0);
        *D2_CHCR = 0x145;
        sceGsSyncPath(0, 0);
    }
}

typedef struct {
    u8 pad0[4];
    s32 palette_offset;
    u8 pad8[8];
    union {
        GsTexture0 fields;
        u64 bits;
    } tex0;
    u64 tex1;
} TimHeader;

enum {
    PSMT8 = 0x13,
    PSMT8H = 0x1B,
    PSMT4 = 0x14,
    PSMT4HH = 0x2C,
    PSMT4HL = 0x24
};

/* PORTING: busy-waits on the GIF DMA channel (D2_CHCR) and GIF_STAT. A host must not spin on these
   registers. */
static inline void Gs_WaitGifDma(void) {
    do {
        while (*D2_CHCR & 0x100) {
        }
    } while (*GIF_STAT & 0xC00);
}

static inline void Gs_UploadPalette(
        sceGsLoadImage *packet, TimHeader *image, s16 width, s16 height) {
    sceGsSetDefLoadImage(
            packet, image->tex0.fields.CBP, 1, image->tex0.fields.CPSM, 0, 0, width, height);
    FlushCache(0);
    sceGsExecLoadImage(packet, (u8 *)(image + 1) + image->palette_offset);
    Gs_WaitGifDma();
}

void Gs_UploadTim(void *image_data, u64 *tex0, u64 *tex1) {
    TimHeader *image = image_data;
    sceGsLoadImage packet;
    u16 width;
    u16 height;
    s32 psm;
    s32 nibbles_per_pixel;
    u64 tex0_bits;

    tex0_bits = image->tex0.bits;
    width = 1 << (s32)((tex0_bits >> 26) & 0xF);
    height = 1 << (s32)((tex0_bits >> 30) & 0xF);
    psm = (s32)((tex0_bits >> 20) & 0x3F);
    if (psm == PSMT8) {
        nibbles_per_pixel = 2;
    } else if (psm == PSMT8H) {
        nibbles_per_pixel = 2;
    } else if (psm == PSMT4) {
        nibbles_per_pixel = 1;
    } else if (psm == PSMT4HH) {
        nibbles_per_pixel = 1;
    } else if (psm == PSMT4HL) {
        nibbles_per_pixel = 1;
    } else {
        nibbles_per_pixel = 8;
    }

    /* Split transfers at 256 KiB. A half image contains width * height
     * times the number of nibbles per pixel, divided by four, in bytes. */
    if (width * height * nibbles_per_pixel > 0x7FFFF) {
        sceGsSetDefLoadImage(&packet, image->tex0.fields.TBP0, image->tex0.fields.TBW,
                image->tex0.fields.PSM, 0, 0, width, height >> 1);
        FlushCache(0);
        sceGsExecLoadImage(&packet, image + 1);
        Gs_WaitGifDma();
        sceGsSetDefLoadImage(&packet, image->tex0.fields.TBP0, image->tex0.fields.TBW,
                image->tex0.fields.PSM, 0, height >> 1, width, height >> 1);
        FlushCache(0);
        sceGsExecLoadImage(&packet, (u8 *)(image + 1) + width * height * nibbles_per_pixel / 4);
        Gs_WaitGifDma();
    } else {
        sceGsSetDefLoadImage(&packet, image->tex0.fields.TBP0, image->tex0.fields.TBW,
                image->tex0.fields.PSM, 0, 0, width, height);
        FlushCache(0);
        sceGsExecLoadImage(&packet, image + 1);
        Gs_WaitGifDma();
    }

    psm = image->tex0.fields.PSM;
    if (psm == PSMT8) {
        Gs_UploadPalette(&packet, image, 16, 16);
    } else if (psm == PSMT8H) {
        Gs_UploadPalette(&packet, image, 16, 16);
    } else if (psm == PSMT4) {
        Gs_UploadPalette(&packet, image, 8, 2);
    } else if (psm == PSMT4HH) {
        Gs_UploadPalette(&packet, image, 8, 2);
    } else if (psm == PSMT4HL) {
        Gs_UploadPalette(&packet, image, 8, 2);
    }

    if (tex0) {
        *tex0 = image->tex0.bits;
    }

    if (tex1) {
        *tex1 = image->tex1;
    }
}
